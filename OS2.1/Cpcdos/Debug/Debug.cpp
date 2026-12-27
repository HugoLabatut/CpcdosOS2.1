#include "noyau.h"
#include <stdio.h>

// Ce module permet la gestion des informations de debogage
// gere l'affichage sur la console mais aussi dans des fichiers logs
// et stream TCP pour le support TELNET par exemple.

// Par Sebastien FAVIER
// 1 ere reecriture le 13/10/2016
// 2 eme reecriture le 22/09/2018
// Mise a jour le 22/09/2018

// 22-09-2018	: Refonte 2.1 beta 1.1
// 13-04-2017	: Correction de \#PAUSE qu ine fonctionnait plus
// 14-02-2016	: Adaptation creation du client & serveur + buffer

extern "C" int ccpc_k_tick(void);	// CCPC : battements de l'horloge DOS

void DEBUG(const Chaine& Message, int32_t Ecran, int32_t DansLeLOG, int32_t Prio, int32_t Retour, int32_t CRetLF, int32_t AfficherDate, int32_t Signature, const Chaine& Fichier)
{
	// Procedure de gestion des informations de debuggage
	// Message			--> Texte
	// Ecran			--> Affichage sur l'ecran (0 non/1 oui)
	// DansLeLOG		--> Ecriture dans DEBUG.LOG (0 non/1 oui/2 Par accoups)
	// Prio			--> Priorite (0 normal, 1 surbrille, 2 vert, 3 jaune, 4 rouge)
	// Retour			--> Si = 1 alors on remonte d'une ligne au dessus si = 0 alors normal
	// CRetLF 			--> Si le CRLF est applique ou pas
	// AfficherDate	--> Si la date et heure sont affiches ou pas
	// Signature		--> 0001:Texte Accululatif 0010:?? ALIAS Signature
	// Fichier			--> Redirection dans une variable ou un fichier

	entrer_section_critique();

	int32_t Couleur_SURBRILLE_R = 0;
	int32_t Couleur_SURBRILLE_V = 0;
	int32_t Couleur_SURBRILLE_B = 0;
	int32_t Couleur_VALIDATION_R = 0;
	int32_t Couleur_VALIDATION_V = 0;
	int32_t Couleur_VALIDATION_B = 0;
	int32_t Couleur_AVERTISSEMENT_R = 0;
	int32_t Couleur_AVERTISSEMENT_V = 0;
	int32_t Couleur_AVERTISSEMENT_B = 0;
	int32_t Couleur_ERREUR_R = 0;
	int32_t Couleur_ERREUR_V = 0;
	int32_t Couleur_ERREUR_B = 0;
	int32_t Couleur_OK_R = 0;
	int32_t Couleur_OK_V = 0;
	int32_t Couleur_OK_B = 0;
	int32_t Couleur_ACTION_R = 0;
	int32_t Couleur_ACTION_V = 0;
	int32_t Couleur_ACTION_B = 0;

	int32_t CURLIGNE = 0;
	int32_t CURCOLO = 0;

	Chaine Evenement(Message);
	Chaine Evenement_tmp;

	sortir_section_critique();

	if (Ecran == 0)
	{
		if (Fichier.vide() || Fichier == "0")
		{
			if (DansLeLOG == 0)
				return;
		}
	}

	// Action
	if (Evenement.cherche("A: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_Action;
	}

	// Pass
	if (Evenement.cherche("P: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_VALIDATION;
	}

	// Info
	if (Evenement.cherche("I: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_ERREUR;
	}

	// Trace
	if (Evenement.cherche("T: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_SURBRILLE;
	}

	// Log
	if (Evenement.cherche("L: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_Normal;
	}

	// Warning
	if (Evenement.cherche("W: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_AVERTISSEMENT;
	}

	// Error
	if (Evenement.cherche("E: ") == 1)
	{
		Evenement = Evenement.milieu(3);
		Prio = dbg().Couleur_ERREUR;
	}

	// Le message sera-t-il ecrit quelque part ? Mettre en forme la date coute bien
	// plus cher que tout le reste, et la plupart des messages ne servent qu'au debogage
	bool Utile = true;
	if (Fichier.vide() || Fichier == "0")
	{
		if (Ecran != 1 || sci().IMGUI_mode)
			Utile = false;
		if (sci().GUI_Exec && sci().GUI_Mode)
			Utile = false;
		if (Signature == dbg().SIGN_CPCDOS && systeme().get_DBG_DEBUG() == 0)
			Utile = false;

		// Journal DEBUG.LOG ou port COM
		if (systeme().get_DBG_DEBUG() > 1 || systeme().get_CPINTI_FD_DEBUG() > 0)
			Utile = true;
		for (int32_t Boucle_COM = 1; Boucle_COM <= 4; Boucle_COM++)
		{
			if (systeme().COM_INSTANCE[Boucle_COM].Port_COM_KeyID == 1)
				Utile = true;
		}
	}

	if (AfficherDate > 0)
	{
		// Lire l'heure RTC une fois par battement d'horloge (55 ms). Toujours necessaire :
		// c'est ici que l'heure du systeme est mise a jour
		static int32_t Dernier_Battement = -1;
		int32_t Battement = ccpc_k_tick();
		if (Battement != Dernier_Battement)
		{
			Dernier_Battement = Battement;
			systeme().get_RTC();
		}

		if (Utile)
		{
			Evenement = texte("(THREAD #", noyau().get_ThreadEnCours(), ") ", Evenement);

			entrer_section_critique();
			L_HEURE = noyau().get_Heure("HH:MM:SS");
			LA_DATE = noyau().get_Date("DD/MM/YYYY");
			sortir_section_critique();
		}
	}

	noyau().No_ISR = 1;

	{
		bool EcritureDansCOM = false;
		int32_t Boucle_COM = 0;

		// Verifier si on doit ecrire le log dans le COM
		for (Boucle_COM = 1; Boucle_COM <= 4; Boucle_COM++)
		{
			if (systeme().COM_INSTANCE[Boucle_COM].Port_COM_KeyID == 1)
			{

				// On ecrit dans le COM
				if (AfficherDate == dbg().AvecDate)
					com_ecrire(Boucle_COM, texte(LA_DATE, " ", L_HEURE, " ", Evenement), false);
				else
					com_ecrire(Boucle_COM, Evenement, false);

				EcritureDansCOM = true;
				break;
			}
		}

		// Verifier si le LOG du debuggeur est active
		if (systeme().get_DBG_DEBUG() > 1 || systeme().get_CPINTI_FD_DEBUG() > 0)
		{

			if (!EcritureDansCOM)
			{
				entrer_section_critique();

				// Autrement ecriture du LOG dans le fichier
				FILE* log = fopen("DEBUG.LOG", "ab");
				if (log)
				{
					if (AfficherDate == dbg().AvecDate)
						fprintf(log, "%s %s ", LA_DATE.texte(), L_HEURE.texte());
					fwrite(Evenement.texte(), 1, static_cast<size_t>(Evenement.longueur()), log);
					fwrite("\r\n", 1, 2, log);
					fclose(log);
				}

				sortir_section_critique();
			}
		}

	}

	if (!Fichier.vide())
	{

		if (Fichier != "0")
		{
			Chaine Trame_ROOT("#ROOT__CCP:");	// Administrateur
			Chaine Trame_MODER("#MODER_CCP:");	// Moderateur/utilisateur
			Chaine Trame_ANONY("#ANONY_CCP:");	// Annonyme

			Chaine Trame_GUI_TXTBOX("#GUI_TXTBOX:");	// Textebox --> Console graphique

			Chaine TrameReceptReseau;
			if (Fichier.cherche(Trame_ROOT) > 0)
				TrameReceptReseau = Trame_ROOT;
			if (Fichier.cherche(Trame_MODER) > 0)
				TrameReceptReseau = Trame_MODER;
			if (Fichier.cherche(Trame_ANONY) > 0)
				TrameReceptReseau = Trame_ANONY;

			// Recuperer la sortie de la console et y envoyer au textebox qui en a fait la demande
			if (Fichier.cherche(Trame_GUI_TXTBOX) > 0)
			{

				// if NOT Evenement = CPCDOS_INSTANCE._CONTENU_IMPROPABLE Then
				// Recuperer la cle index du textebox
				int32_t Index_txtbox = arrondi(Fichier.milieu(Fichier.cherche(Trame_GUI_TXTBOX) + Trame_GUI_TXTBOX.longueur()).valeur());

				// Ajouter le texte de debogage AVANT le dernier CRLF (Pour eviter d'ecraser ce que l'utilisateur est entrain d'ecrire)

				// dim ligne_exec as string = Mid(Texte_Avant, InstrREV(Texte_Avant, ToucheRecupere, len(Texte_Avant) - 2) + 2)

				if (Evenement.longueur() > 0)
				{
					// Ajouter les informations heure/date s'il faut
					Chaine InfoAEnvoyer;
					if (AfficherDate == dbg().AvecDate)
					{
						// Avec date/heure
						InfoAEnvoyer = texte(LA_DATE, " ", L_HEURE, " ", Evenement);
					}
					else
					{
						// Sans date/heure
						InfoAEnvoyer = Evenement;
					}

					if (CRetLF == dbg().CRLF)
						InfoAEnvoyer += CR;

					sci().INST_INIT_GUI.GUI__TEXTBOX[Index_txtbox].TEXTE += InfoAEnvoyer;
				}
				// end if
			}

			if (Fichier.cherche(TrameReceptReseau) > 0 && !TrameReceptReseau.vide())
			{

				int32_t PosPortClient = 0;
				int32_t PosSockClient = 0;
				int32_t PosPortSrv = 0;
				int32_t PosAvIPClient = 0;
				int32_t NumPORTSrv = 0;
				int32_t NumSockClient = 0;
				Chaine NumIPClient;
				Chaine Temp_Env;
				Chaine InfoAEnvoyer;

				// Ajouter les informations heure/date s'il faut
				if (AfficherDate == dbg().AvecDate)
				{
					// Avec date/heure
					InfoAEnvoyer = texte(LA_DATE, " ", L_HEURE, " ", Evenement);
				}
				else
				{
					// Sans date/heure
					InfoAEnvoyer = Evenement;
				}

				if (CRetLF == dbg().CRLF)
					InfoAEnvoyer += CRLF;

				PosAvIPClient = Fichier.cherche(">");
				PosPortClient = Fichier.cherche_fin(":");
				PosSockClient = Fichier.cherche(" TCP#");
				PosPortSrv = Fichier.cherche(TrameReceptReseau);

				NumIPClient = Fichier.milieu(PosAvIPClient + 2, PosPortClient - (PosAvIPClient + 2));

				// Recuperer le numero de socket du client
				NumSockClient = arrondi(Fichier.milieu(PosSockClient + 5).valeur());

				// Recuperer le numero de port du serveur
				NumPORTSrv = arrondi(Fichier.milieu(PosPortSrv + TrameReceptReseau.longueur(), PosAvIPClient - (PosPortSrv + TrameReceptReseau.longueur())).valeur());

				// On envoie au buffer du serveur
				noyau().RESEAU_INSTANCE.ENVOYER_Serveur(texte("TCP#", NumSockClient, "=", InfoAEnvoyer), static_cast<uint32_t>(NumPORTSrv), 0, "ADMIN_CCP");
			}
			else
			{
				if (Signature == dbg().SIGN_AFF)
				{

					if (Fichier.cherche("->") > 0)	// Sortie -> Variable
					{

						int32_t Niveau = 0;
						double CLE = Fichier.milieu(1, Fichier.cherche("->") - 3).valeur();

						uint32_t CleKernel = noyau().get_id_kernel(CLE);	// cle kernel
						uint32_t CleOS = noyau().get_id_OS(CLE);	// cle os
						uint32_t CleUtil = noyau().get_id_Utilisateur(CLE);	// cle utilisateur
						uint32_t ClePID = noyau().get_id_PID(CLE);	// PID
						uint32_t CleTID = noyau().get_id_TID(CLE);	// TID
						Chaine NomVar = Fichier.milieu(Fichier.cherche("->") + 2);

						if (Fichier.cherche("N1->") > 0)
							Niveau = 1;
						if (Fichier.cherche("N2->") > 0)
							Niveau = 2;
						if (Fichier.cherche("N3->") > 0)
							Niveau = 3;
						if (Fichier.cherche("N4->") > 0)
							Niveau = 4;
						if (Fichier.cherche("N5->") > 0)
							Niveau = 5;

						// Verifier si la variable existe ou pas grace a la cle d'authentification pour acceder a la variable
						if (ccp().Gest_variables_Verif(NomVar, Niveau, CleKernel, CleOS, CleUtil, ClePID, CleTID) == 0)
						{
							// Si la variable n'existe pas, alors on la declare
							ccp().CpcdosCP_SHELL(texte("FIX/ ", NomVar, " = \\#NULL"), CLE, Niveau, 0, "");	// On cree ou modifie la variable en la declarant NULL
						}
						else
						{
							// on ne touche pas a 'Evenement'
							Evenement_tmp = Evenement;
							if (Evenement_tmp.vide())
								Evenement_tmp = " ";
							// Sinon on accumule les evenements
							ccp().CpcdosCP_SHELL(texte("FIX/ ", NomVar, " = %", NomVar, "%", Evenement_tmp), CLE, Niveau, 0, "");
						}
					}
					if (Fichier.cherche("$>") > 0)	// sortie -> Fichier
					{
						Chaine NomFichier = Fichier.milieu(Fichier.cherche("->") + 3);

						afficher(texte("NomFichier:", NomFichier));
					}
					// Quitter s'il y a pas de log et de pause
					if (DansLeLOG == 0)
					{
						if (Fichier != "#PAUSE")
							return;
					}
					// Signature SIGN_AFF
				}
			}
		}
	}
	noyau().No_ISR = 1;

	// Si en mode graphique, on affiche rien
	if (sci().GUI_Exec && sci().GUI_Mode)
		return;
	if (sci().IMGUI_mode)
		return;

	if (Ecran == 1)
	{
		// rem Mode console pur

		if (Prio >= 0)
		{
			couleurs_texte(Prio, dbg().Couleur_FOND_caractere);
		}

		// Mode graphique
		Couleur_SURBRILLE_R = 255;
		Couleur_SURBRILLE_V = 255;
		Couleur_SURBRILLE_B = 255;
		Couleur_VALIDATION_R = 70;
		Couleur_VALIDATION_V = 240;
		Couleur_VALIDATION_B = 10;
		Couleur_AVERTISSEMENT_R = 240;
		Couleur_AVERTISSEMENT_V = 230;
		Couleur_AVERTISSEMENT_B = 20;
		Couleur_ERREUR_R = 255;
		Couleur_ERREUR_V = 150;
		Couleur_ERREUR_B = 150;
		Couleur_OK_R = 50;
		Couleur_OK_V = 240;
		Couleur_OK_B = 200;
		Couleur_ACTION_R = 200;
		Couleur_ACTION_V = 220;
		Couleur_ACTION_B = 10;

		if (systeme().get_EcranPTR() != nullptr)
		{
			if (Prio == dbg().Couleur_SURBRILLE)	// 1
			{
				// Color RGB(Couleur_SURBRILLE_R, Couleur_SURBRILLE_V, Couleur_SURBRILLE_B), RGB(128, 31, 56)
				sci().UTF8_INSTANCE.utf8_CouleurP_R = Couleur_SURBRILLE_R;
				sci().UTF8_INSTANCE.utf8_CouleurP_V = Couleur_SURBRILLE_V;
				sci().UTF8_INSTANCE.utf8_CouleurP_B = Couleur_SURBRILLE_B;
			}
			else if (Prio == dbg().Couleur_VALIDATION)	// 2
			{
				// Color RGB(Couleur_VALIDATION_R, Couleur_VALIDATION_V, Couleur_VALIDATION_B)
				sci().UTF8_INSTANCE.utf8_CouleurP_R = Couleur_VALIDATION_R;
				sci().UTF8_INSTANCE.utf8_CouleurP_V = Couleur_VALIDATION_V;
				sci().UTF8_INSTANCE.utf8_CouleurP_B = Couleur_VALIDATION_B;
			}
			else if (Prio == dbg().Couleur_AVERTISSEMENT)	// 3
			{
				// Color RGB(Couleur_AVERTISSEMENT_R, Couleur_AVERTISSEMENT_V, Couleur_AVERTISSEMENT_B)
				sci().UTF8_INSTANCE.utf8_CouleurP_R = Couleur_AVERTISSEMENT_R;
				sci().UTF8_INSTANCE.utf8_CouleurP_V = Couleur_AVERTISSEMENT_V;
				sci().UTF8_INSTANCE.utf8_CouleurP_B = Couleur_AVERTISSEMENT_B;
			}
			else if (Prio == dbg().Couleur_ERREUR)	// 4
			{
				// Color RGB(Couleur_ERREUR_R, Couleur_ERREUR_V, Couleur_ERREUR_B)
				sci().UTF8_INSTANCE.utf8_CouleurP_R = Couleur_ERREUR_R;
				sci().UTF8_INSTANCE.utf8_CouleurP_V = Couleur_ERREUR_V;
				sci().UTF8_INSTANCE.utf8_CouleurP_B = Couleur_ERREUR_B;
			}
			else if (Prio == dbg().Couleur_OK)	// 5
			{
				// Color RGB(Couleur_OK_R, Couleur_OK_V, Couleur_OK_B)
				sci().UTF8_INSTANCE.utf8_CouleurP_R = Couleur_OK_R;
				sci().UTF8_INSTANCE.utf8_CouleurP_V = Couleur_OK_V;
				sci().UTF8_INSTANCE.utf8_CouleurP_B = Couleur_OK_B;
			}
			else if (Prio == dbg().Couleur_Action)	// 6
			{
				// Color RGB(Couleur_ACTION_R, Couleur_ACTION_V, Couleur_ACTION_B)
				sci().UTF8_INSTANCE.utf8_CouleurP_R = Couleur_ACTION_R;
				sci().UTF8_INSTANCE.utf8_CouleurP_V = Couleur_ACTION_V;
				sci().UTF8_INSTANCE.utf8_CouleurP_B = Couleur_ACTION_B;
			}
		}

		// 0	 ' Affichage obligatoire
		// 1111 ' Debug Cpcdos
		// 1110 ' printf
		// 1100 ' Debug CPinti Core

		// Texte Acculumatif
		if (Signature == dbg().SIGN_AFF)
		{
		}

		// Texte de debuggage Cpcdos
		if (Signature == dbg().SIGN_CPCDOS)
		{
			if (systeme().get_DBG_DEBUG() == 0)
			{
				// IF CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf_Disponible + CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf_actif <> 2 Then ScreenUnlock
				return;
			}
		}

		// Texte de debuggage CPinti Core
		if (Signature == dbg().SIGN_CPINTICORE)
		{
			if (systeme().get_CPINTI_DEBUG() == 0)
			{
				// ' Pas d'affichage CPinti Core
				return;
			}
			else if (systeme().get_CPINTI_FD_DEBUG() == 1)
				AfficherDate = dbg().AvecDate;
		}

		// Texte de debuggage printf
		if (Signature == dbg().SIGN_PRINTF)
		{
			if (systeme().get_PRINTF_DEBUG() == 0)
			{
				// Pas d'affichage CPinti Core
				return;
			}
		}

		if (Signature == dbg().SIGN_TELNET)
		{
			// Pas d'affichage TELNET
			return;
		}

		// Mettre en pause le defilement de l'ecran au thread actuel si le parametre \#PAUSE est present en fin de ligne
		if (Fichier == "#PAUSE")
		{
			bool AeteAffiche = false;

			int32_t TailleX = systeme().get_Cons_X();
			int32_t TailleY = systeme().get_Cons_Y();

			int32_t PositionTexte = 1;
			int32_t TailleTexte = 0;
			Chaine Evenement2;

			Chaine Touche;
			// Verifier que le texte peut depasser le reste de l'ecran
			if (floor(static_cast<double>(Evenement.longueur()) / (TailleY - curseur_ligne())) >= TailleY)
			{
				while (TailleTexte < Evenement.longueur())
				{
					// Si on est en bas de l'ecran --> PAUSE!

					if (curseur_ligne() >= TailleY - 1)
					{
						Touche.vider();
						while (Touche.vide())
						{
							ceder(1024);
							// Recuperer la touche
							Touche = lire_clavier();
						}
					}

					// Touche echap
					if (Touche.code() == 27)
						break;
					else if (Touche.code() == 13)
					{
						Evenement2 = Evenement.milieu(PositionTexte);
						TailleTexte = Evenement.longueur() + 1;
					}
					else
					{
						// Recuperer et adapter le texte selon la taille X de l'ecran
						Evenement2 = Evenement.milieu(PositionTexte, TailleX - 1);
						TailleTexte = TailleTexte + Evenement2.longueur();
						PositionTexte = TailleTexte;
					}

					// Appel recursif de la fonction
					journal(Evenement2, Journal{ Ecran, DansLeLOG, Prio, 0, dbg().NoCRLF, dbg().SansDate, Signature, "" });
					AeteAffiche = true;
				}
				journal("", Journal{ Ecran, DansLeLOG, Prio, 0, dbg().CRLF, dbg().SansDate, Signature, "" });
				if (AeteAffiche)
					return;
			}
		}

		noyau().CONSOLE_INSTANCE.Cacher_Curseur();

		if (Retour > 0)
		{
			CURLIGNE = curseur_ligne();
			CURCOLO = curseur_colonne();
			placer_curseur(CURLIGNE - Retour, CURCOLO);
		}

		if (!noyau().PAS_DE_LIGNES_BOOT)	// Si on veut un demarrage sans lignes
		{
			if (AfficherDate == dbg().AvecDate)
			{
				// Ecriture!
				if (CRetLF == dbg().NoCRLF)
					afficher(texte(LA_DATE, " ", L_HEURE, " ", Evenement), true);
				else if (CRetLF == dbg().CR)
				{
					afficher(texte(LA_DATE, " ", L_HEURE, " ", Evenement), true);
					placer_curseur(0, 1);	// Il y a le CR donc on remet a la ligne
				}
				else
					afficher(texte(LA_DATE, " ", L_HEURE, " ", Evenement));
			}
			else	// SansDate
			{
				// Ecriture!
				if (CRetLF == dbg().NoCRLF)
					afficher(Evenement, true);
				else if (CRetLF == dbg().CR)
				{
					afficher(Evenement, true);
					placer_curseur(0, 1);	// Il y a le CR donc on remet a la ligne
				}
				else
					afficher(Evenement);
			}
		}

		couleurs_texte(dbg().Couleur_Normal, dbg().Couleur_FOND_caractere);

		// ecran = 1
	}

	if (noyau().No_ISR_P == 0)
		noyau().No_ISR = 0;
	else
		noyau().No_ISR = 1;

	// ScreenUnlock
}
