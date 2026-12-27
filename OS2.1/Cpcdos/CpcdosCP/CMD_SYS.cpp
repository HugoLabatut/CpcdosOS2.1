#include "commande.h"

// Commandes CpcdosC+ : Systeme
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// CCP/
// Commande pour configurer le CpcdosC+

void _CCP_CMD__::Cmd_Ccp()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" ccp/                       Configuration du CpcdosC+");
		Chaine tmp2(" ccp/                       CpcdosC+ configuration");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de modifier des Parametres du CpcdosC+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /fix.niveau");
			Mess_Aide += texte(CRLF, "      Permet de configurer le niveau de la variable (niveau de privacite)");
			Mess_Aide += texte(CRLF, "       Prive procedure&fonction --> ccp/ /fix.niveau = 1");
			Mess_Aide += texte(CRLF, "       Prive Application        --> ccp/ /fix.niveau = 2");
			Mess_Aide += texte(CRLF, "       Publique Utilisateur     --> ccp/ /fix.niveau = 3");
			Mess_Aide += texte(CRLF, "       Publique OS              --> ccp/ /fix.niveau = 4");
			Mess_Aide += texte(CRLF, "       Publique Kernel          --> ccp/ /fix.niveau = 5");
			Mess_Aide += texte(CRLF, "      Et toutes les variables crees seront affectes par le niveau indique");
			Mess_Aide += texte(CRLF, "      Penser donc a retablir le niveau souhaite pour ne pas affecter le reste");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /lang");
			Mess_Aide += texte(CRLF, "      Permet de definir la langue du systeme");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "      Exemples :");
			Mess_Aide += texte(CRLF, "       Retourne la langue en cours [FR] ou [EN]");
			Mess_Aide += texte(CRLF, "        ccp/ /lang");
			Mess_Aide += texte(CRLF, "       Definit la langue en Francais (French language)");
			Mess_Aide += texte(CRLF, "        ccp/ /lang = FR");
			Mess_Aide += texte(CRLF, "       Definit la langue en Anglais (English language)");
			Mess_Aide += texte(CRLF, "        ccp/ /lang = EN");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /change:Ma_Variable");
			Mess_Aide += texte(CRLF, "     Ceci permet de bloquer le thread en cours jusqu'a que 'Ma_Variable'");
			Mess_Aide += texte(CRLF, "      change de contenu");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /pause");
			Mess_Aide += texte(CRLF, "      Permet de mettre en pause le thread en cours (le programme)");
			Mess_Aide += texte(CRLF, "      pendant un temps definit en millisecondes");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "     Exemples:");
			Mess_Aide += texte(CRLF, "      Faire une pause de 500ms");
			Mess_Aide += texte(CRLF, "       ccp/ /pause 500");
			Mess_Aide += texte(CRLF, "      Faire une pause de 1 secondes et 200 millisecondes");
			Mess_Aide += texte(CRLF, "       ccp/ /pause 1200");
			Mess_Aide += texte(CRLF, "      Faire une pause de 25 micro secondes");
			Mess_Aide += texte(CRLF, "       ccp/ /pause 0.025");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /optimisation");
			Mess_Aide += texte(CRLF, "       Permet d'activer ou non l'analyse des programmes avant execution");
			Mess_Aide += texte(CRLF, "        afin de permettre de trouver une eventuelle optimisation du code");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "     Exemples:");
			Mess_Aide += texte(CRLF, "      Activer l'optimisation");
			Mess_Aide += texte(CRLF, "       ccp/ /optimisation = 1");
			Mess_Aide += texte(CRLF, "      Activer l'optimisation avec temporisation du scheduleur");
			Mess_Aide += texte(CRLF, "       ccp/ /optimisation = 2");
			Mess_Aide += texte(CRLF, "      Desactiver l'optimisation");
			Mess_Aide += texte(CRLF, "       ccp/ /optimisation = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /test");
			Mess_Aide += texte(CRLF, "      Permet de tester le noyau et CPinti avec 3 niveaux differents");
			Mess_Aide += texte(CRLF, "      Simple test     : ccp/ /test   ou  ccp/ /test1");
			Mess_Aide += texte(CRLF, "      Test difficile  : ccp/ /test2");
			Mess_Aide += texte(CRLF, "      Test tres hard  : ccp/ /test3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /DEBUT_SECTION_CRITIQUE");
			Mess_Aide += texte(CRLF, "      Permet de bloquer toutes interruptions et tous les autres threads");
			Mess_Aide += texte(CRLF, "       afin de rendre PRIORITAIRE l'execution du code CpcdosC+.");
			Mess_Aide += texte(CRLF, "       Ce qui a pour effet d'augmenter les performances d'execution, mais");
			Mess_Aide += texte(CRLF, "       en revanche, peut eventuellement 'figer' l'ecran et autres.");
			Mess_Aide += texte(CRLF, "       jusqu'a la fin de la section critique. (Voir ci-dessous)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /FIN_SECTION_CRITIQUE");
			Mess_Aide += texte(CRLF, "      Permet de debloquer toutes les interruptions et les autres threads");
			Mess_Aide += texte(CRLF, "       afin de reprendre l'execution NORMALE du code CpcdosC+.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /engine");
			Mess_Aide += texte(CRLF, "      Affiche le moteur des fichiers CpcdosC+ : VM, la machine virtuelle CCPC");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /DISCRETION = 1");
			Mess_Aide += texte(CRLF, "      Permet d'executer les instruction sans influencer le sablier de la GUI");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /DISCRETION = 0");
			Mess_Aide += texte(CRLF, "      Permet d'influencer les instruction en enfluencant le sablier de la GUI");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : sys/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to configure CpcdosC+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /set.level");
			Mess_Aide += texte(CRLF, "      Allow to configure variable level (privacity level)");
			Mess_Aide += texte(CRLF, "       Private sub&fonction     --> ccp/ /fix.niveau = 1");
			Mess_Aide += texte(CRLF, "       Private Application      --> ccp/ /fix.niveau = 2");
			Mess_Aide += texte(CRLF, "       Public  User             --> ccp/ /fix.niveau = 3");
			Mess_Aide += texte(CRLF, "       Public  OS               --> ccp/ /fix.niveau = 4");
			Mess_Aide += texte(CRLF, "       Public  Kernel           --> ccp/ /fix.niveau = 5");
			Mess_Aide += texte(CRLF, "      And all variable created will be affected by the level configured");
			Mess_Aide += texte(CRLF, "      So, you can re-define origin level, for not affect others");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /lang");
			Mess_Aide += texte(CRLF, "      Allow to define system language");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "      Exemples :");
			Mess_Aide += texte(CRLF, "       Retourn actual language [FR] or [EN]");
			Mess_Aide += texte(CRLF, "        ccp/ /lang");
			Mess_Aide += texte(CRLF, "       Define in French language (Langue Francaise)");
			Mess_Aide += texte(CRLF, "        ccp/ /lang = FR");
			Mess_Aide += texte(CRLF, "       Define in English language (Langue Anglaise)");
			Mess_Aide += texte(CRLF, "        ccp/ /lang = EN");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /change:My_Variable");
			Mess_Aide += texte(CRLF, "     This allow to block current thread and deblock if 'My_Variable'");
			Mess_Aide += texte(CRLF, "      change the content");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /pause");
			Mess_Aide += texte(CRLF, "      Allow to pause current thread (Program) for a specified time");
			Mess_Aide += texte(CRLF, "      in milliseconds");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "     Exemples:");
			Mess_Aide += texte(CRLF, "      Pause for 500ms");
			Mess_Aide += texte(CRLF, "       ccp/ /pause 500");
			Mess_Aide += texte(CRLF, "      Pause for 1 seconds and 200 microseconds");
			Mess_Aide += texte(CRLF, "       ccp/ /pause 1200");
			Mess_Aide += texte(CRLF, "      For 25 micro seconds");
			Mess_Aide += texte(CRLF, "       ccp/ /pause 0.025");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /optimization");
			Mess_Aide += texte(CRLF, "       Enable optimizing programs, before execution");
			Mess_Aide += texte(CRLF, "        for check an eventual optimizing");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "     Examples:");
			Mess_Aide += texte(CRLF, "      Enable optimization");
			Mess_Aide += texte(CRLF, "       ccp/ /optimization = 1");
			Mess_Aide += texte(CRLF, "      Disable optimization");
			Mess_Aide += texte(CRLF, "       ccp/ /optimization = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /test");
			Mess_Aide += texte(CRLF, "      Allow to test kernel and CPinti core with differents levels");
			Mess_Aide += texte(CRLF, "      Simple test     : ccp/ /test   ou  ccp/ /test1");
			Mess_Aide += texte(CRLF, "      Difficult test  : ccp/ /test2");
			Mess_Aide += texte(CRLF, "      Very hard test  : ccp/ /test3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /begin_critical_section");
			Mess_Aide += texte(CRLF, "      Allow to blocking all interrupts and threads, to make it");
			Mess_Aide += texte(CRLF, "       PRIORITY the execution of CpcdosC+ code.");
			Mess_Aide += texte(CRLF, "       This cause betters perforances, but, this can freeze your screen");
			Mess_Aide += texte(CRLF, "       and others, until the end of critical section (see below)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /end_critical_section");
			Mess_Aide += texte(CRLF, "      Allow to unblocking all interrupts and threads, in order to");
			Mess_Aide += texte(CRLF, "       run your CpcdosC+ code normally.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /engine");
			Mess_Aide += texte(CRLF, "      Display the engine of CpcdosC+ files : VM, the CCPC virtual machine");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /DISCRETION = 1");
			Mess_Aide += texte(CRLF, "      Allow to execute instruction without influence hourglass.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    ccp/ /DISCRETION = 0");
			Mess_Aide += texte(CRLF, "      Allow to influence hourglass when during execution code.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : sys/ ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Chaine privaciteDefinition;

		// Moteur des fichiers CpcdosC+. Il n'en reste qu'un : la VM CCPC
		if (Param.majuscules().cherche("/ENGINE") > 0)
		{
			Chaine Valeur_Moteur = Param.milieu(Param.cherche("=") + 1).sans_espaces_droite().sans_espaces_gauche().majuscules();
			if (Param.cherche("=") <= 0 || Valeur_Moteur == "VM" || Valeur_Moteur.vide())
			{
				Valeur_Moteur = "VM";
				journal(Valeur_Moteur, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
			{
				Message_erreur = ERRAVT("AVT_051", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ". CCP/ /ENGINE = VM"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			return;
		}

		// Mode trace CCPC (phase 0) : CCP/ /TRACE = 1 (activer) ou CCP/ /TRACE = 0 (desactiver)
		// Voir CCPC/LANGAGE.md section 12
		if (Param.majuscules().cherche("/TRACE") > 0)
		{
			Chaine Valeur_Trace = Param.milieu(Param.cherche("=") + 1).sans_espaces_droite().sans_espaces_gauche();
			if (Param.cherche("=") <= 0)
				Valeur_Trace.vider();

			if (Valeur_Trace == "1" || Valeur_Trace == "2")
			{
				ccp().TRACE_ACTIF = arrondi(Valeur_Trace.valeur());
				ccpc_k_trace(ccp().TRACE_ACTIF);
				ccp().CCP_Trace("#", "CCPC-TRACE v1", texte(noyau().get_Date("AAAA-MM-JJ"), " ", noyau().get_Heure("HH:MM:SS")), "");
				journal("[CpcdosC+] Trace CCPC active -> TRACE.LOG", dbg().Couleur_OK, DATE, RetourVAR.texte());
			}
			else if (Valeur_Trace == "0")
			{
				ccp().CCP_Trace("#", "CCPC-TRACE fin", texte(noyau().get_Date("AAAA-MM-JJ"), " ", noyau().get_Heure("HH:MM:SS")), "");
				ccp().TRACE_ACTIF = 0;
				ccpc_k_trace(0);
				journal("[CpcdosC+] Trace CCPC desactivee", dbg().Couleur_OK, DATE, RetourVAR.texte());
			}
			else
			{
				// Afficher l'etat courant
				journal(texte("[CpcdosC+] TRACE = ", ccp().TRACE_ACTIF), dbg().Couleur_Normal, DATE, RetourVAR.texte());
			}

			return;
		}

		// Configurer le niveau de privacite des variables
		if (Param.majuscules().cherche("/SET.") > 0 || Param.majuscules().cherche("/FIX.") > 0)
		{
			if (Param.majuscules().cherche(".LEVEL") > 0 || Param.majuscules().cherche(".NIVEAU") > 0)
			{
				if (Param.majuscules().cherche(" = 1") > 0)
					privaciteDefinition = "FIX_NIVEAU1";
				else if (Param.majuscules().cherche(" = 2") > 0)
					privaciteDefinition = "FIX_NIVEAU2";
				else if (Param.majuscules().cherche(" = 3") > 0)
					privaciteDefinition = "FIX_NIVEAU3";
				else if (Param.majuscules().cherche(" = 4") > 0)
					privaciteDefinition = "FIX_NIVEAU4";
				else if (Param.majuscules().cherche(" = 5") > 0)
					privaciteDefinition = "FIX_NIVEAU5";
				else if (Param.majuscules().cherche(" = ") > 0)
				{
					Message_erreur = ERRAVT("AVT_051", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					Retour_CMD = "#STOP_ERREUR#";
					return;
				}

				// Afficher le niveau en cours
				if (privaciteDefinition.vide())
				{
					journal(texte(NIVEAU_CCP), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				Retour_CMD = privaciteDefinition;
				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Definition du niveau de privacite a ", privaciteDefinition)
						: texte("[CpcdosC+] Private level defined at ", privaciteDefinition), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				return;
			}
		}

		if ((Param.majuscules().cherche("/LANG") > 0 || Param.majuscules().cherche("/LANGAGE") > 0) || Param.majuscules().cherche("/LANGUAGE") > 0)
		{
			Chaine Langgg_tmp;

			if (Param.majuscules().cherche(" = FR") > 0)
			{
				noyau().Utilisateur_Langage = 0;
				journal(" [FR] Bienvenue dans la langue Francaise! :-)", Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			if (Param.majuscules().cherche(" = EN") > 0)
			{
				noyau().Utilisateur_Langage = 1;
				journal(" [EN] Welcome to English language! :-)", Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			if (Param.majuscules().cherche(" = ") > 0)
			{
				Message_erreur = ERRAVT("AVT_051", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				Retour_CMD = "#STOP_ERREUR#";
				return;
			}

			if (en_francais())
				Langgg_tmp = "FR";
			if (noyau().Utilisateur_Langage == 1)
				Langgg_tmp = "EN";
			journal(Langgg_tmp, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Mettre en pause le thread (Peut sauver la vie du kernel)
		if (Param.majuscules().cherche("/PAUSE") > 0)
		{
			int32_t positionPause = 0;
			int32_t ValeurPause = 0;
			positionPause = Param.majuscules().cherche("/PAUSE") + 7;
			ValeurPause = arrondi(Param.milieu(positionPause).valeur() * pow(10, 3));
			if (ValeurPause < 1)
			{
				journal(selon_langue("[CpcdosC+] Nombre egale ou inferieur a 0 interdit!", "[CpcdosC+] Number equal or greater forbidden!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			ceder(static_cast<uint32_t>(ValeurPause));
			return;
		}

		// Attendre le changement d'une variable en bloquant le thread
		if (Param.majuscules().cherche("/CHANGE:") > 0)
		{
			int32_t PositionCHANGE = 0;
			Chaine VariableAttendre;
			Chaine VariableContenuAV;
			Chaine VariableContenuAP;

			PositionCHANGE = Param.majuscules().cherche("/CHANGE:");
			VariableAttendre = Param.milieu(PositionCHANGE + 8);
			VariableContenuAV = ccp().Gest_variables_LIRE(VariableAttendre, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
			VariableContenuAP = VariableContenuAV;

			// On bloque le thread tant que FIXQuestion n'est pas null
			while (VariableContenuAP == VariableContenuAV)
			{
				ceder(52803);
				VariableContenuAP = ccp().Gest_variables_LIRE(VariableAttendre, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
				if (VariableContenuAP.majuscules() == "#NULL")
					VariableContenuAP = VariableContenuAV;
			}
			return;
		}

		// Optimiser le Cc+
		if (Param.majuscules().cherche("/OPTIMISATION") > 0 || Param.majuscules().cherche("/OPTIMIZATION") > 0)
		{
			if (Param.majuscules().cherche(" = 0") > 0)
			{
				ccp().Cpcdos_Optimisation = 0;
				return;
			}
			if (Param.majuscules().cherche(" = 1") > 0)
			{
				ccp().Cpcdos_Optimisation = 1;
				return;
			}
			if (Param.majuscules().cherche(" = 2") > 0)
			{
				ccp().Cpcdos_Optimisation = 2;
				return;
			}
			if (Param.majuscules().cherche(" = ") > 0)
			{
				Message_erreur = ERRAVT("AVT_051", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				Retour_CMD = "#STOP_ERREUR#";
				return;
			}
			journal(texte(ccp().Cpcdos_Optimisation), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		if (Param.majuscules().cherche("/TEST") > 0)
		{
			// Tests de Cpcdos CPinti Core
			if (Param.majuscules().cherche("/TEST2") > 0)
			{
				// Test difficile

				journal(texte("Test tres difficile en developpement", privaciteDefinition), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			if (Param.majuscules().cherche("/TEST3") > 0)
			{
				// Test tres hard

				journal(texte("Test tres difficile en developpement", privaciteDefinition), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Simple test
			// Tester en liberant simplement le thread en cours pour executer tous les autres
			ceder(1);
			journal(texte("OK!", privaciteDefinition), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		if (Param.majuscules().cherche("/DEBUT_SECTION_CRITIQUE") > 0 || Param.majuscules().cherche("/BEGIN_CRITICAL_SECTION") > 0)
		{
			// Permet de rendre l'execution d'un morceau de code PRIORITAIRE sans autres interruptions
			ccp().SECTION_CRITIQUE = true;

			journal(en_francais()
				? texte("[CpcdosC+] Debut de la section critique. Toutes interruptions et threads sont desormais bloques durant l'execution du PID:", Auth_PID, " TID:", Auth_TID, " -> [0x", Chaine::hexa(texte(Auth_PID, Auth_TID).valeur()), "]")
				: texte("[CpcdosC+] Begining critical section. All interrupts and thread are blocked during execution of PID:", Auth_PID, " TID:", Auth_TID, " -> [0x", Chaine::hexa(texte(Auth_PID, Auth_TID).valeur()), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			return;
		}

		if (Param.majuscules().cherche("/FIN_SECTION_CRITIQUE") > 0 || Param.majuscules().cherche("/END_CRITICAL_SECTION") > 0)
		{
			// Permet de reprendre l'execution normale du code CpcdosC+
			ccp().SECTION_CRITIQUE = false;

			journal(en_francais()
				? texte("[CpcdosC+] Fin de la section critique pour PID:", Auth_PID, " TID:", Auth_TID, " -> [0x", Chaine::hexa(texte(Auth_PID, Auth_TID).valeur()), "]. Toutes interruptions et threads fonctionnent normalement.")
				: texte("[CpcdosC+] Ending critical section for PID:", Auth_PID, " TID:", Auth_TID, " -> [0x", Chaine::hexa(texte(Auth_PID, Auth_TID).valeur()), "]. All interrupts and thread are in normal execution."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			return;
		}

		// Configurer la langue du noyau
		if (Param.majuscules().cherche("/DISCRETION") > 0)
		{

			if (Param.majuscules().cherche(" = 0") > 0)
			{
				Retour_CMD = "#DISCRETION:0";
				return;
			}
			if (Param.majuscules().cherche(" = 1") > 0)
			{
				Retour_CMD = "#DISCRETION:1";
				return;
			}
			if (Param.majuscules().cherche(" = ") > 0)
			{
				Message_erreur = ERRAVT("AVT_051", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				Retour_CMD = "#STOP_ERREUR#";
				return;
			}
			return;
		}

		journal(en_francais()
			? texte("[CpcdosC+] Veuillez entrer un parametre disponible. (Tapez AIDE/ CCP/). '", Param, "'")
			: texte("[CpcdosC+] Please enter an avaiable parameter. (Type HELP/ CCP/). '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

	}
}

// SYS/
// Commande pour configurer/afficher des Parametres du systeme

void _CCP_CMD__::Cmd_Sys()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" sys/                       Configurer/afficher les informations du systeme");
		Chaine tmp2(" sys/                       Configure/display system informations");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'SYSteme'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de configurer des Parametres, ou bien afficher");
			Mess_Aide += texte(CRLF, "   des informations du systeme.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Afficher la memoire libre restante / Utilisee en octets, Ko, Mo, Go");
			Mess_Aide += texte(CRLF, "     Afficher la memoire restante en octets");
			Mess_Aide += texte(CRLF, "      sys/ /mem");
			Mess_Aide += texte(CRLF, "     Afficher la memoire Utilisee en octets");
			Mess_Aide += texte(CRLF, "      sys/ /memu");
			Mess_Aide += texte(CRLF, "     Afficher la memoire restante en Mo");
			Mess_Aide += texte(CRLF, "      sys/ /mem mo");
			Mess_Aide += texte(CRLF, "     Afficher la memoire Utilisee en Mo");
			Mess_Aide += texte(CRLF, "      sys/ /memu mo");
			Mess_Aide += texte(CRLF, "     ... aussi avec Go pour Giga Octets, To pour Tera Octets");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Charger la police d'ecriture");
			Mess_Aide += texte(CRLF, "     Sys/ /font /load_ttf");
			Mess_Aide += texte(CRLF, "     sys/ /Font /load_char");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Activer/desactiver le gestionnaire de fonts");
			Mess_Aide += texte(CRLF, "     Sys/ /font /Enable");
			Mess_Aide += texte(CRLF, "     Sys/ /font /Disable");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    Deboguer le noyau. (Affiche toutes les activites du noyau)");
			Mess_Aide += texte(CRLF, "      SYS/ /DEBUG {COMn} {/CPINTICORE} {/SERVEUR:TCP} = { 0, 1, 2, 3 }");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "      Exemples :");
			Mess_Aide += texte(CRLF, "       Affiche les activitees detaillees du noyau");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 1");
			Mess_Aide += texte(CRLF, "       Enregistre les activitees detaillees du noyau dans un fichier DEBUG.LOG");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 2");
			Mess_Aide += texte(CRLF, "       Affiche et enregistre les activitees detaillees du noyau dans un fichier DEBUG.LOG");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 3");
			Mess_Aide += texte(CRLF, "       Stoppe l'affichage des informatons detaillees");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "       Affiche les activitees detaillees de CPinti core");
			Mess_Aide += texte(CRLF, "        sys/ /debug /CPintiCore = 1");
			Mess_Aide += texte(CRLF, "       Stoppe l'affichage des activitees detaillees de CPinti core");
			Mess_Aide += texte(CRLF, "        sys/ /debug /CPintiCore = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "\t   Affiche le menu d'informations systeme CPinti Core");
			Mess_Aide += texte(CRLF, "        sys/ /debug /menu = 1");
			Mess_Aide += texte(CRLF, "\t   Desactive l'affichage du menu d'informations systeme CPinti Core");
			Mess_Aide += texte(CRLF, "        sys/ /debug /menu = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "       Active le debogage par le port COM1 avec par defaut (9600,N,8,1)");
			Mess_Aide += texte(CRLF, "        sys/ /debug /COM1 = 1");
			Mess_Aide += texte(CRLF, "       IDEM mais de maniere plus precise 9600 baud, pas de parite, 8 bits de data, 1 bit de stop");
			Mess_Aide += texte(CRLF, "        sys/ /debug /COM1:9600,N,8,1");
			Mess_Aide += texte(CRLF, "       Desactive le debogage par le port COM1");
			Mess_Aide += texte(CRLF, "        sys/ /debug /COM1 = 0");
			Mess_Aide += texte(CRLF, "     --> Vous pouvez utiliser le COM1, COM2, COM3, COM4");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "       Affiche les informations concernant le Serveur TCP");
			Mess_Aide += texte(CRLF, "        sys/ /debug /Serveur:TCP = 1");
			Mess_Aide += texte(CRLF, "       Stoppe l'affichage des informations concernant le Serveur TCP");
			Mess_Aide += texte(CRLF, "        sys/ /debug /Serveur:TCP = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Afficher la resolution CONSOLE ou GRAPHIQUE actuelle");
			Mess_Aide += texte(CRLF, "    SYS/ /ECRAN");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Changer la resolution d'ecran");
			Mess_Aide += texte(CRLF, "    Vous pouvez changer la resolution CONSOLE ou GRAPHIQUE");
			Mess_Aide += texte(CRLF, "    CONSOLE: SYS/ /ECRAN NumeroDuMode");
			Mess_Aide += texte(CRLF, "     NumeroDuMode:");
			Mess_Aide += texte(CRLF, "      - 1  : 320x200 (CGA)");
			Mess_Aide += texte(CRLF, "      - 2  : 640x200 (CGA)");
			Mess_Aide += texte(CRLF, "      - 7  : 320x200 (EGA)");
			Mess_Aide += texte(CRLF, "      - 8  : 640x200 (EGA)");
			Mess_Aide += texte(CRLF, "      - 9  : 640x350 (EGA)");
			Mess_Aide += texte(CRLF, "      - 11 : 640x480 (VGA)");
			Mess_Aide += texte(CRLF, "      - 12 : 640x480 (VGA)");
			Mess_Aide += texte(CRLF, "      - 13 : 320x200 (MCGA)");
			Mess_Aide += texte(CRLF, "      - 14 : 320x240 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 15 : 400x300 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 16 : 512x384 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 17 : 640x400 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 18 : 640x480 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 19 : 800x600 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 20 : 1024x768 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 21 : 1280x1024 (SVGA)");
			Mess_Aide += texte(CRLF, "    GRAPHIC:");
			Mess_Aide += texte(CRLF, "      Exemple: SYS/ /ECRAN 800x600");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Afficher la liste des resolutions d'ecran compatible");
			Mess_Aide += texte(CRLF, "    Cette commande doit etre utilisee en precisant une resolution de couleurs 16, 24, 32 bits");
			Mess_Aide += texte(CRLF, "     Exemples :");
			Mess_Aide += texte(CRLF, "      Affiche la liste des resolutions disponibles pour 16 bits de couleurs");
			Mess_Aide += texte(CRLF, "       SYS/ /ECRAN /LISTE 16");
			Mess_Aide += texte(CRLF, "      Pour 24 bits");
			Mess_Aide += texte(CRLF, "       SYS/ /ECRAN /LISTE 24");
			Mess_Aide += texte(CRLF, "      Et pour 32 bits");
			Mess_Aide += texte(CRLF, "       SYS/ /ECRAN /LISTE 32");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "      Afficher pour le format Listbox");
			Mess_Aide += texte(CRLF, "       sys/ /ecran /listb 32");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Obtenir le pointeur de l'affichage video");
			Mess_Aide += texte(CRLF, "     Sys/ /ecran /ptr");
			Mess_Aide += texte(CRLF, "    ou en hexadecimale");
			Mess_Aide += texte(CRLF, "     Sys/ /ecran /hexaptr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Afficher le gestionnaire de taches");
			Mess_Aide += texte(CRLF, "    sys/ /taskmgr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Utiliser une fonction wrapper (Experimentale)");
			Mess_Aide += texte(CRLF, "    Ceci est reserve aux developpeurs du SDK Cpcdos");
			Mess_Aide += texte(CRLF, "    Vous devez donc vous munir de votre FunctionID!");
			Mess_Aide += texte(CRLF, "    Exemples :");
			Mess_Aide += texte(CRLF, "\t  pour la FunctionID 1234 :");
			Mess_Aide += texte(CRLF, "      SYS/ /WRP 1234");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Recuperer le pointeur d'un tableau ARGB d'un bitmap depuis son handle");
			Mess_Aide += texte(CRLF, "     sys/ /Bitmap /obtenir /ptrbyhandle");
			Mess_Aide += texte(CRLF, "   Recuperer le bitmap ID depuis son numero de handle");
			Mess_Aide += texte(CRLF, "    sys/ /Bitmap /obtenir /idbyhandle");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Mettre a jour la liste des OS presents via OS.LST");
			Mess_Aide += texte(CRLF, "     sys/ /os /update");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Afficher la liste des OS presents via OS.LST");
			Mess_Aide += texte(CRLF, "     sys/ /os /liste");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Afficher le nombre d'OS present");
			Mess_Aide += texte(CRLF, "     sys/ /os /nb");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Switcher l'instant du shell courant sur un autre OS (OS id)");
			Mess_Aide += texte(CRLF, "     sys/ /os NomDeVotreOS");
			Mess_Aide += texte(CRLF, "    Ce qui va permettre d'utiliser l'OS id d'un autre OS pour que les");
			Mess_Aide += texte(CRLF, "     interactions/variables/ev de niveau 3 soient traite par l'OS choisis");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Mettre a jour la liste des formats de fichiers");
			Mess_Aide += texte(CRLF, "    sys/ /fileformat-update");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Mettre a jour la liste des formats de fichiers personnalisee");
			Mess_Aide += texte(CRLF, "    sys/ /fileformat-update /votreDossier/VotreConfig.ini");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Charger la liste des icones GUI");
			Mess_Aide += texte(CRLF, "    sys/ /fileformat-gui-load");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Lister les variables en memoire depuis son numero de visibilite");
			Mess_Aide += texte(CRLF, "     sys/ /listvar 5");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Charger/recharger les proprietes du curseur graphique");
			Mess_Aide += texte(CRLF, "     sys/ /load-cursor-properties");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Charger/recharger les icones des curseurs graphiques");
			Mess_Aide += texte(CRLF, "     sys/ /load-cursor-gui");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Creer un nouveau processus");
			Mess_Aide += texte(CRLF, "   Ceci va vous permettre d'executer vos threads et votre code");
			Mess_Aide += texte(CRLF, "   dans un autre processus que vous venez de creer.");
			Mess_Aide += texte(CRLF, "    sys/ /Processus NomDuProcessus");
			Mess_Aide += texte(CRLF, "     --> Cette commande renvoi le numero de PID du nouveau processus");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Verifier une nouvelle mise a jour du noyau :");
			Mess_Aide += texte(CRLF, "   SYS/ /update");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Telecharger une nouvelle version");
			Mess_Aide += texte(CRLF, "   sys/ /update-get");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Installer la version precedemment telechargee");
			Mess_Aide += texte(CRLF, "   sys/ /update-install");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Installer ET telecharger la derniere version");
			Mess_Aide += texte(CRLF, "   sys/ /update-get-install");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Telecharger le release notes :");
			Mess_Aide += texte(CRLF, "   SYS/ /update-news");
			Mess_Aide += texte(CRLF, "  Defiler ligne par ligne avec la touche ESPACE et ECHAP");
			Mess_Aide += texte(CRLF, "   SYS/ /update-news \\#pause");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Pour utiliser la branche 'Hot-release' ajouter 'HR' a la fin de la commande");
			Mess_Aide += texte(CRLF, "   sys/ /update hr");
			Mess_Aide += texte(CRLF, "   sys/ /update-get hr");
			Mess_Aide += texte(CRLF, "   sys/ /update-get-install hr");
			Mess_Aide += texte(CRLF, "  !! Attention ces version sont en phase de developpement donc pas terminees.");
			Mess_Aide += texte(CRLF, "  !! vous etes reponsable de votre machine.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Changer votre Cpcdos network ID (Vous pouvez mettre 'anonymous'):");
			Mess_Aide += texte(CRLF, "   sys/ /netid = MonPseudo");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Arreter le noyau :");
			Mess_Aide += texte(CRLF, "   SYS/ /STOPK");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Arreter le systeme :");
			Mess_Aide += texte(CRLF, "   SYS/ /ARRETER");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Redemarrer le systeme :");
			Mess_Aide += texte(CRLF, "   SYS/ /REDEMARRER");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Mettre en veille :");
			Mess_Aide += texte(CRLF, "   SYS/ /VEILLE");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : fix/ , ccp/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'SYStem'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to setup system, or display system informations.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Display free memory / used (bytes, Kb, Mb, Gb)");
			Mess_Aide += texte(CRLF, "     Display free memory in bytes");
			Mess_Aide += texte(CRLF, "      sys/ /mem");
			Mess_Aide += texte(CRLF, "     Display used memory in bytes");
			Mess_Aide += texte(CRLF, "      sys/ /memu");
			Mess_Aide += texte(CRLF, "     Display free memory in Mb");
			Mess_Aide += texte(CRLF, "      sys/ /mem mb");
			Mess_Aide += texte(CRLF, "     Display used memory in Mb");
			Mess_Aide += texte(CRLF, "      sys/ /memu mb");
			Mess_Aide += texte(CRLF, "     ... also with Gb Giga Bytes, To for Tera Bytes.");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Change font");
			Mess_Aide += texte(CRLF, "     Sys/ /font /load_ttf");
			Mess_Aide += texte(CRLF, "     sys/ /Font /load_char");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Enable/disable font manager");
			Mess_Aide += texte(CRLF, "     Sys/ /font /Enable");
			Mess_Aide += texte(CRLF, "     Sys/ /font /Disable");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    Debug kernel. (Display all kernel activities)");
			Mess_Aide += texte(CRLF, "      SYS/ /DEBUG {/CPINTICORE} {/SERVER:NoPort} = { 0, 1, 2, 3 }");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "      Exemples :");
			Mess_Aide += texte(CRLF, "       Display all detailled kernel activities");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 1");
			Mess_Aide += texte(CRLF, "       Write all detailled kernel activities on DEBUG.LOG file");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 2");
			Mess_Aide += texte(CRLF, "       Display and Write all detailled kernel activities on DEBUG.LOG file");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 3");
			Mess_Aide += texte(CRLF, "       Stop this");
			Mess_Aide += texte(CRLF, "        sys/ /debug = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "       Display CPinti Core activities");
			Mess_Aide += texte(CRLF, "        sys/ /debug /CPintiCore = 1");
			Mess_Aide += texte(CRLF, "       Stop this");
			Mess_Aide += texte(CRLF, "        sys/ /debug /CPintiCore = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "       Enable COM1 debogger with by default (9600,N,8,1)");
			Mess_Aide += texte(CRLF, "        sys/ /debug /COM1 = 1");
			Mess_Aide += texte(CRLF, "       IDEM but more precise infos 9600 bauds, No parity, 8 data bits, 1 stop bit");
			Mess_Aide += texte(CRLF, "        sys/ /debug /COM1:9600,N,8,1");
			Mess_Aide += texte(CRLF, "       Disable debugger by COM1");
			Mess_Aide += texte(CRLF, "        sys/ /debug /COM1 = 0");
			Mess_Aide += texte(CRLF, "    --> You can use COM1, COM2, COM3, COM4");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "       Display server informations (eg:23)");
			Mess_Aide += texte(CRLF, "        sys/ /debug /Server:23 = 1");
			Mess_Aide += texte(CRLF, "       Stop this");
			Mess_Aide += texte(CRLF, "        sys/ /debug /Server:23 = 0");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Display actually screen resolution CONSOLE or GRAPHIC");
			Mess_Aide += texte(CRLF, "    SYS/ /SCREEN");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Change screen resolution");
			Mess_Aide += texte(CRLF, "    You can change in console OR graphic resolution");
			Mess_Aide += texte(CRLF, "    CONSOLE: SYS/ /SCREEN Number");
			Mess_Aide += texte(CRLF, "     Number:");
			Mess_Aide += texte(CRLF, "      - 1  : 320x200 (CGA)");
			Mess_Aide += texte(CRLF, "      - 2  : 640x200 (CGA)");
			Mess_Aide += texte(CRLF, "      - 7  : 320x200 (EGA)");
			Mess_Aide += texte(CRLF, "      - 8  : 640x200 (EGA)");
			Mess_Aide += texte(CRLF, "      - 9  : 640x350 (EGA)");
			Mess_Aide += texte(CRLF, "      - 11 : 640x480 (VGA)");
			Mess_Aide += texte(CRLF, "      - 12 : 640x480 (VGA)");
			Mess_Aide += texte(CRLF, "      - 13 : 320x200 (MCGA)");
			Mess_Aide += texte(CRLF, "      - 14 : 320x240 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 15 : 400x300 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 16 : 512x384 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 17 : 640x400 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 18 : 640x480 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 19 : 800x600 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 20 : 1024x768 (SVGA)");
			Mess_Aide += texte(CRLF, "      - 21 : 1280x1024 (SVGA)");
			Mess_Aide += texte(CRLF, "    GRAPHIC:");
			Mess_Aide += texte(CRLF, "      Example: SYS/ /SCREEN 800x600");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Display compatible list screen resolution");
			Mess_Aide += texte(CRLF, "    This command must contain bit resolution number. 16, 24, 32 bits");
			Mess_Aide += texte(CRLF, "     Examples :");
			Mess_Aide += texte(CRLF, "      Display list screen resolution for 16 bits of colors");
			Mess_Aide += texte(CRLF, "       SYS/ /SCREEN /LIST 16");
			Mess_Aide += texte(CRLF, "      For 24 bits");
			Mess_Aide += texte(CRLF, "       SYS/ /SCREEN /LIST 24");
			Mess_Aide += texte(CRLF, "      And for 32 bits");
			Mess_Aide += texte(CRLF, "       SYS/ /SCREEN /LIST 32");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "      Display for Listbox format");
			Mess_Aide += texte(CRLF, "       sys/ /screen /listb 32");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Getting video screen pointer");
			Mess_Aide += texte(CRLF, "    Sys/ /screen /ptr");
			Mess_Aide += texte(CRLF, "   or in hexadecimal");
			Mess_Aide += texte(CRLF, "    Sys/ /screen /hexaptr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Display Task manager");
			Mess_Aide += texte(CRLF, "    sys/ /taskmgr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Using wrapper function (Experimental)");
			Mess_Aide += texte(CRLF, "    This is reserved to Cpcdos SDK devlopper");
			Mess_Aide += texte(CRLF, "    You must have your FunctionID!");
			Mess_Aide += texte(CRLF, "    Examples :");
			Mess_Aide += texte(CRLF, "\t  For FunctionID '1234' :");
			Mess_Aide += texte(CRLF, "      SYS/ /WRP 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Get bitmap ARGB array ptr from handle number");
			Mess_Aide += texte(CRLF, "     sys/ /bitmap /get /ptrbyhandle 123");
			Mess_Aide += texte(CRLF, "   Getting bitmap ID from handle number");
			Mess_Aide += texte(CRLF, "     sys/ /bitmap /get /idbyhandle 123");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Update OS list from OS.LST");
			Mess_Aide += texte(CRLF, "     sys/ /os /update");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Display OS list avaiable");
			Mess_Aide += texte(CRLF, "     sys/ /os /list");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Display number of OS");
			Mess_Aide += texte(CRLF, "     sys/ /os /nb");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Update file format list");
			Mess_Aide += texte(CRLF, "     sys/ /fileformat-update");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Update personalized file format list");
			Mess_Aide += texte(CRLF, "     sys/ /fileformat-update /yourpath/yourconfig.ini");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Load GUI icon list");
			Mess_Aide += texte(CRLF, "    sys/ /fileformat-gui-load");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   List variables in memory with visibility level");
			Mess_Aide += texte(CRLF, "     sys/ /listvar 4");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Charger/recharger les proprietes du curseur graphique");
			Mess_Aide += texte(CRLF, "     sys/ /load-cursor-properties");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Charger/recharger les icones des curseurs graphiques");
			Mess_Aide += texte(CRLF, "     sys/ /load-cursor-gui");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Create a new process");
			Mess_Aide += texte(CRLF, "   This will able to host your threads, code in another");
			Mess_Aide += texte(CRLF, "   process that you have created");
			Mess_Aide += texte(CRLF, "    sys/ /process NameOfYourProcess");
			Mess_Aide += texte(CRLF, "     --> This command return the new PID number");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Check new kernel update:");
			Mess_Aide += texte(CRLF, "   SYS/ /update");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Download new last version");
			Mess_Aide += texte(CRLF, "   sys/ /update-get");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Install downloaded version");
			Mess_Aide += texte(CRLF, "   sys/ /update-install");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Download AND install the la avaiable version");
			Mess_Aide += texte(CRLF, "   sys/ /update-get-install");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Download releases notes :");
			Mess_Aide += texte(CRLF, "   SYS/ /update-news");
			Mess_Aide += texte(CRLF, "  Display line per line ESPACE et ECHAP");
			Mess_Aide += texte(CRLF, "   SYS/ /update-news \\#pause");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " For use 'Hot-release' version, add 'HR' at the end line.");
			Mess_Aide += texte(CRLF, "   sys/ /update hr");
			Mess_Aide += texte(CRLF, "   sys/ /update-get hr");
			Mess_Aide += texte(CRLF, "   sys/ /update-get-install hr");
			Mess_Aide += texte(CRLF, "  !! Warning, version in test & developpment,");
			Mess_Aide += texte(CRLF, "  !! Vous are responsible of your machine.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Change your cpcdos network ID (You can put 'anonymous'):");
			Mess_Aide += texte(CRLF, "   sys/ /netid = MyName");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Stopping kernel :");
			Mess_Aide += texte(CRLF, "   SYS/ /STOPK");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Shutdown system :");
			Mess_Aide += texte(CRLF, "   SYS/ /SHUTDOWN");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Restart system :");
			Mess_Aide += texte(CRLF, "   SYS/ /RESTART    or   SYS/ /REBOOT");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Put in stand-by mode :");
			Mess_Aide += texte(CRLF, "   SYS/ /STANDBY");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : fix/ , ccp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		if (Param.majuscules().cherche("/LISTVAR") > 0)
		{
			Chaine Chaine_;

			if (Param.majuscules().cherche("1") > 0)
			{
				journal("[KERNEL SHELL] For kernel developpers. Listing raw variables level 1 in memory...", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				const char* Nom_VAR = nullptr;
				int32_t b = 0;
				int32_t Taille_VAR = ccpc_k_nth(1, 0, &Nom_VAR);
				while (Taille_VAR >= 0)
				{
					Chaine_ = texte("[Index:", b, "] level 1 : '", Nom_VAR, "' Data size:", Taille_VAR, ".");
					journal(Chaine_, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					b++;
					Taille_VAR = ccpc_k_nth(1, b, &Nom_VAR);
				}
				journal("[KERNEL SHELL] End", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			if (Param.majuscules().cherche("2") > 0)
			{
				journal("[KERNEL SHELL] For kernel developpers. Listing raw variables level 2 in memory...", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				const char* Nom_VAR = nullptr;
				int32_t b = 0;
				int32_t Taille_VAR = ccpc_k_nth(2, 0, &Nom_VAR);
				while (Taille_VAR >= 0)
				{
					Chaine_ = texte("[Index:", b, "] level 2 : '", Nom_VAR, "' Data size:", Taille_VAR, ".");
					journal(Chaine_, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					b++;
					Taille_VAR = ccpc_k_nth(2, b, &Nom_VAR);
				}
				journal("[KERNEL SHELL] End", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			if (Param.majuscules().cherche("3") > 0)
			{
				journal("[KERNEL SHELL] For kernel developpers. Listing raw variables level 3 in memory...", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				const char* Nom_VAR = nullptr;
				int32_t b = 0;
				int32_t Taille_VAR = ccpc_k_nth(3, 0, &Nom_VAR);
				while (Taille_VAR >= 0)
				{
					Chaine_ = texte("[Index:", b, "] level 3 : '", Nom_VAR, "' Data size:", Taille_VAR, ".");
					journal(Chaine_, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					b++;
					Taille_VAR = ccpc_k_nth(3, b, &Nom_VAR);
				}
				journal("[KERNEL SHELL] End", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			if (Param.majuscules().cherche("4") > 0)
			{
				journal("[KERNEL SHELL] For kernel developpers. Listing raw variables level 4 in memory...", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				const char* Nom_VAR = nullptr;
				int32_t b = 0;
				int32_t Taille_VAR = ccpc_k_nth(4, 0, &Nom_VAR);
				while (Taille_VAR >= 0)
				{
					Chaine_ = texte("[Index:", b, "] level 4 : '", Nom_VAR, "' Data size:", Taille_VAR, ".");
					journal(Chaine_, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					b++;
					Taille_VAR = ccpc_k_nth(4, b, &Nom_VAR);
				}
				journal("[KERNEL SHELL] End", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			if (Param.majuscules().cherche("5") > 0)
			{
				journal("[KERNEL SHELL] For kernel developpers. Listing raw variables level 5 in memory...", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				const char* Nom_VAR = nullptr;
				int32_t b = 0;
				int32_t Taille_VAR = ccpc_k_nth(5, 0, &Nom_VAR);
				while (Taille_VAR >= 0)
				{
					Chaine_ = texte("[Index:", b, "] level 5 : '", Nom_VAR, "' Data size:", Taille_VAR, ".");
					journal(Chaine_, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					b++;
					Taille_VAR = ccpc_k_nth(5, b, &Nom_VAR);
				}
				journal("[KERNEL SHELL] End", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

		// Charger les proprietes du curseur graphique
		if (Param.majuscules().cherche("/LOAD-CURSOR-PROPERTIES") > 0)
		{
			sci().charger_Curseurs_properties();
			return;
		}

		// Charger les icones du curseur graphique
		if (Param.majuscules().cherche("/LOAD-CURSOR-GUI") > 0)
		{
			sci().charger_Curseurs(static_cast<int32_t>(Auth_OS + 1024));
			return;
		}

		if (Param.majuscules().cherche("/DEBUG") > 0)
		{
			int32_t aDBG_DEBUG_SRVTCP = 0;

			if (Param.majuscules().cherche("/SERVER") > 0 || Param.majuscules().cherche("/SERVEUR") > 0)
			{
				aDBG_DEBUG_SRVTCP = -1;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=1") > 0)
					aDBG_DEBUG_SRVTCP = 1;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=0") > 0)
					aDBG_DEBUG_SRVTCP = 0;
				// ** Idee : Donner possibilite de preciser le No de port ***
				if (Param.majuscules().cherche(":TCP") > 0)
				{
					// Affichage des activites du serveur TCP
					if (aDBG_DEBUG_SRVTCP == -1)
						journal(texte(noyau().RESEAU_INSTANCE.DBG_DEBUG_SRVTCP[1]), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					else
					{
						for (int32_t& Affichage_TCP : noyau().RESEAU_INSTANCE.DBG_DEBUG_SRVTCP)
							Affichage_TCP = aDBG_DEBUG_SRVTCP;
					}
					return;
				}
				else if (Param.majuscules().cherche(":FTP") > 0)
				{
					// Affichage des activites du serveur FTP
					journal("Serveur FTP non disponible sur cette version / FTP Server not avaiable on this version", Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
				else if (Param.majuscules().cherche(":HTTP") > 0)
				{
					// Affichage des activites du serveur FTP
					journal("Serveur HTTP non disponible sur cette version / HTTP Server not avaiable on this version", Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
				Message_erreur = ERRAVT("ERR_007", 0);
				journal(en_francais()
					? texte("CpcdosC+ : Erreur ERR_007 ", Message_erreur, ". Specifier un protocole.")
					: texte("CpcdosC+ : Error ERR_007", Message_erreur, ". Protocol name is missing."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// ---------------------------------------------- Test_ecran_console --------------------------------------
			if (Param.majuscules().cherche("/COM") > 0)
			{
				Chaine NomPort;
				int32_t IndexCom = 0;

				// Initialiser la config des ports en memoire
				if (Param.majuscules().cherche("/INIT") > 0)
				{
					if (debogage())
						journal(selon_langue("[SERIE/RS232] Initilisation de la configuration des ports COM... ", "[SERIE/RS232] Initialization COM port configuration... "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().NoCRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					// Incrire en memoire la configuration
					for (int32_t Boucle = 1; Boucle <= 4; Boucle++)
					{
						systeme().COM_INSTANCE[Boucle].Port_COM_Connecte = false;
						systeme().COM_INSTANCE[Boucle].Port_COM = texte("COM", Boucle);
						systeme().COM_INSTANCE[Boucle].Port_COM_baud = arrondi(ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.BAUD[", Boucle, "]"), 5, _CLE_).valeur());
						systeme().COM_INSTANCE[Boucle].Port_COM_parity = ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.PARITY[", Boucle, "]"), 5, _CLE_).majuscules();
						systeme().COM_INSTANCE[Boucle].Port_COM_bit_data = arrondi(ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.BIT_DATA[", Boucle, "]"), 5, _CLE_).valeur());
						systeme().COM_INSTANCE[Boucle].Port_COM_bit_stop = arrondi(ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.BIT_STOP[", Boucle, "]"), 5, _CLE_).valeur());
						systeme().COM_INSTANCE[Boucle].Port_COM_KeyID = 0;
						systeme().COM_INSTANCE[Boucle].Port_COM_IRQ = ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.IRQ[", Boucle, "]"), 5, _CLE_).majuscules();
						systeme().COM_INSTANCE[Boucle].Port_COM_IO = ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.IO[", Boucle, "]"), 5, _CLE_);
						systeme().COM_INSTANCE[Boucle].Port_COM_TAG = ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.TAG[", Boucle, "]"), 5, _CLE_).majuscules();
					}

					if (debogage())
						journal("[OK]", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				}

				if (Param.majuscules().cherche("/COM1") > 0)
				{
					NomPort = "COM1";
					IndexCom = 1;
				}
				if (Param.majuscules().cherche("/COM2") > 0)
				{
					NomPort = "COM2";
					IndexCom = 2;
				}
				if (Param.majuscules().cherche("/COM3") > 0)
				{
					NomPort = "COM3";
					IndexCom = 3;
				}
				if (Param.majuscules().cherche("/COM4") > 0)
				{
					NomPort = "COM4";
					IndexCom = 4;
				}

				if (NomPort.vide())
				{
					// Checker la liste des port COM
					for (int32_t Boucle = 1; Boucle <= 8; Boucle++)
					{
						if (!systeme().COM_INSTANCE[Boucle].Port_COM_IRQ.vide())
						{
							Chaine Est_Ouvert("closed");

							// Si c'est connecte
							if (systeme().COM_INSTANCE[Boucle].Port_COM_Connecte)
								Est_Ouvert = texte("Opened by KeyID ", systeme().COM_INSTANCE[Boucle].Port_COM_KeyID);

							// Afficher la liste des ports COM
							journal(texte(Boucle, " : ", systeme().COM_INSTANCE[Boucle].Port_COM, " Baud:", systeme().COM_INSTANCE[Boucle].Port_COM_baud, " data:", systeme().COM_INSTANCE[Boucle].Port_COM_bit_data, " stop:", systeme().COM_INSTANCE[Boucle].Port_COM_bit_stop, " parity:", systeme().COM_INSTANCE[Boucle].Port_COM_parity, " IO:", systeme().COM_INSTANCE[Boucle].Port_COM_IO, " IRQ:", systeme().COM_INSTANCE[Boucle].Port_COM_IRQ, " ", Est_Ouvert, " '", systeme().COM_INSTANCE[Boucle].Port_COM_TAG, "'"), Journal{ Affichage, dbg().Log, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						}
					}
					return;
				}
				else
				{
					// Fermer un port com
					if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=0") > 0)
					{

						if (debogage())
							journal(en_francais()
								? texte("[SERIE/RS232] Fermeture du port '", NomPort, "' ...")
								: texte("[SERIE/RS232] Closing port '", NomPort, "' ... "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().NoCRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Verifier si le port est ouvert
						if (systeme().COM_INSTANCE[IndexCom].Port_COM_Connecte)
						{

							// Si le port est ouvert, alors on reset le tout
							systeme().COM_INSTANCE[IndexCom].Port_COM_Connecte = false;
							systeme().COM_INSTANCE[IndexCom].Port_COM_baud = 0;
							systeme().COM_INSTANCE[IndexCom].Port_COM_parity.vider();
							systeme().COM_INSTANCE[IndexCom].Port_COM_bit_data = 0;
							systeme().COM_INSTANCE[IndexCom].Port_COM_bit_stop = 0;
							systeme().COM_INSTANCE[IndexCom].Port_COM_KeyID = 0;

							// Et on ferme le port
							com_fermer(IndexCom);

							if (debogage())
								journal(en_francais()
									? texte("[OK] Port '", NomPort, "' ferme !")
									: texte("[OK] Port '", NomPort, "' closed !"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						}
						else
						{
							// Avertissement, port deja ferme
							Message_erreur = ERRAVT("AVT_075", 0);
							journal(en_francais()
								? texte("[ERREUR] : ", Message_erreur, ".")
								: texte("[ERROR] : ", Message_erreur, "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						}
					}
					else if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=1") > 0 || noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=2") > 0)
					{
						// Ouvrir le port avec les parametres par defauts

						if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=1") > 0)
						{
							if (debogage())
								journal(en_francais()
									? texte("[SERIE/RS232] Ouverture du port '", NomPort, "' en mode lecture ... ")
									: texte("[SERIE/RS232] Opening port '", NomPort, "' in reading mode... "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().NoCRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
							systeme().COM_INSTANCE[IndexCom].Port_COM_Ecriture = false;
						}
						else
						{
							if (debogage())
								journal(en_francais()
									? texte("[SERIE/RS232] Ouverture du port '", NomPort, "' in reading and writing mode... ")
									: texte("[SERIE/RS232] Opening port '", NomPort, "' in reading and writing mode... "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().NoCRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
							systeme().COM_INSTANCE[IndexCom].Port_COM_Ecriture = true;
						}

						if (!systeme().COM_INSTANCE[IndexCom].Port_COM_Connecte)
						{
							int32_t Resultat = 0;
							int32_t com_BAUD = arrondi(ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.BAUD[", IndexCom, "]"), 5, _CLE_).valeur());
							int32_t com_BIT_DATA = arrondi(ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.BIT_DATA[", IndexCom, "]"), 5, _CLE_).valeur());
							int32_t com_BIT_STOP = arrondi(ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.BIT_STOP[", IndexCom, "]"), 5, _CLE_).valeur());
							double com_KEYID = 1;	// _CLE_ 1:DEBOGGEUR
							Chaine com_TAG = ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.TAG[", IndexCom, "]"), 5, _CLE_).majuscules();
							Chaine com_PARITY = ccp().CCP_Lire_Variable(texte("CPC_SYS.COM.PARITY[", IndexCom, "]"), 5, _CLE_).majuscules();

							// Si le port est ferme alors on reconfigure le tout
							systeme().COM_INSTANCE[IndexCom].Port_COM_Connecte = true;
							systeme().COM_INSTANCE[IndexCom].Port_COM_baud = com_BAUD;
							systeme().COM_INSTANCE[IndexCom].Port_COM_parity = com_PARITY;
							systeme().COM_INSTANCE[IndexCom].Port_COM_bit_data = com_BIT_DATA;
							systeme().COM_INSTANCE[IndexCom].Port_COM_bit_stop = com_BIT_STOP;
							systeme().COM_INSTANCE[IndexCom].Port_COM_KeyID = com_KEYID;

							// Ouverture du port COM
							Resultat = com_ouvrir(IndexCom, texte(NomPort, ":", com_BAUD, ",", com_PARITY, ",", com_BIT_DATA, ",", com_BIT_STOP)) ? 0 : 1;

							// Ouverture impossible
							if (Resultat == 0)
							{
								if (debogage())
									journal("[OK]", Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
							}
							else
							{
								Message_erreur = ERRAVT("AVT_076", 0);
								journal(en_francais()
									? texte("[ERREUR] : ", Message_erreur, ". Numero d'erreur : ", Resultat, ".")
									: texte("[ERROR] : ", Message_erreur, ". Error number  ", Resultat, "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
								systeme().COM_INSTANCE[IndexCom].Port_COM_Connecte = false;
							}
						}
						else
						{
							// Avertissment port deja ouvert
							Message_erreur = ERRAVT("AVT_074", 0);
							journal(en_francais()
								? texte("[ERREUR] : ", Message_erreur, ".")
								: texte("[ERROR] : ", Message_erreur, "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						}
					}
					// COM1, COM2, COM3, COM4
				}
				// /COM
			}

			if (Param.majuscules().cherche("/MENU") > 0)
			{
				bool aCPinti_MENU = noyau().CONSOLE_INSTANCE.CPinti_MENU;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=1") > 0)
					noyau().CONSOLE_INSTANCE.CPinti_MENU = true;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=0") > 0)
					noyau().CONSOLE_INSTANCE.CPinti_MENU = false;
				if (noyau().CONSOLE_INSTANCE.CPinti_DebugMode == -1)	// Si on met rien alors on affiche la valeur en cours
				{
					noyau().CONSOLE_INSTANCE.CPinti_MENU = aCPinti_MENU;
					journal(texte(noyau().CONSOLE_INSTANCE.CPinti_MENU), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				return;
			}
			if (Param.majuscules().cherche("/CPINTICORE") > 0)
			{
				int32_t aCPinti_DebugMode = noyau().CONSOLE_INSTANCE.CPinti_DebugMode;
				noyau().CONSOLE_INSTANCE.CPinti_DebugMode = -1;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=2") > 0)	// : Screen 0
					noyau().CONSOLE_INSTANCE.CPinti_DebugMode = 2;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=1") > 0)	// : Screen 0
					noyau().CONSOLE_INSTANCE.CPinti_DebugMode = 1;
				if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=0") > 0)	// : Test_ecran_console(1)
					noyau().CONSOLE_INSTANCE.CPinti_DebugMode = 0;
				if (noyau().CONSOLE_INSTANCE.CPinti_DebugMode == -1)
				{
					noyau().CONSOLE_INSTANCE.CPinti_DebugMode = aCPinti_DebugMode;
					journal(texte(noyau().CONSOLE_INSTANCE.CPinti_DebugMode), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
				{
					if (noyau().CONSOLE_INSTANCE.CPinti_DebugMode == 2)	// Mode CPinti Core sans avoir le debug!
					{
						noyau().CONSOLE_INSTANCE.CPinti_DebugMode = 2;
						systeme().set_CPINTI_DEBUG(0);
					}
					else
						systeme().set_CPINTI_DEBUG(1);
				}
				if (noyau().CONSOLE_INSTANCE.CPinti_DebugMode == 1)
				{
					systeme().set_CPINTI_DEBUG(1);
					journal(selon_langue(" --> Mode debogeur 'CPinti Core' active", " --> 'CPinti core' debogger mode enabled"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else if (noyau().CONSOLE_INSTANCE.CPinti_DebugMode == 0)
				{
					// CPCDOS_INSTANCE.NOGUI = FALSE
					systeme().set_CPINTI_DEBUG(0);
					journal(selon_langue(" --> Mode debogeur 'CPinti Core' desactive", " --> 'CPinti core' debogger mode disable"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				return;
			}

			int32_t aDebugMode = systeme().get_DBG_DEBUG();
			systeme().set_DBG_DEBUG(-1);
			if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=0") > 0)
				systeme().set_DBG_DEBUG(0);
			if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=1") > 0)
				systeme().set_DBG_DEBUG(1);
			if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=2") > 0)
				systeme().set_DBG_DEBUG(2);
			if (noyau().remplacer_Caractere(Chaine(Param), " ", "").majuscules().cherche("=3") > 0)
				systeme().set_DBG_DEBUG(3);
			if (systeme().get_DBG_DEBUG() == -1)
			{
				systeme().set_DBG_DEBUG(aDebugMode);
				journal(texte(systeme().get_DBG_DEBUG()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			return;
		}

		if (Param.majuscules().cherche("/BITMAP") > 0)
		{

			if (Param.majuscules().cherche("/GC") > 0 || Param.majuscules().cherche("/GARBAGECOLLECTOR") > 0)
			{

				// Rechercher les bitmaps non references en memoire
				Chaine Resultat = systeme().Memoire_MAP.GarbageCollector();

				if (!Resultat.vide())
					journal(texte("[OK] -> ", Resultat), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				else
					journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else if (Param.majuscules().cherche("/RECHARGER") > 0 || Param.majuscules().cherche("/RELOAD") > 0)
			{

				// Recharger les bitmap depuis les flags "FILE"
				if (systeme().Memoire_MAP.Auto_Reload_FILE())
					journal("OK", Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				else
					journal("ERROR", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else if (Param.majuscules().cherche("/LIST") > 0 || Param.majuscules().cherche("/LISTE") > 0)
			{

				// Lister les bitmap en memoire (id, handle, nom, offset...)
				journal(systeme().Memoire_MAP.Recuperer_BITMAP_Liste(), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else if (Param.majuscules().cherche("/TAILLE") > 0 || Param.majuscules().cherche("/SIZE") > 0)
			{

				// Recuperer la taille total de la memoire BITMAP
				journal(texte(systeme().Memoire_MAP.Recuperer_BITMAP_Taille()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else if (Param.majuscules().cherche("/OBTENIR") > 0 || Param.majuscules().cherche("/GET") > 0)
			{
				if (Param.majuscules().cherche("/PTRBYHANDLE") > 0)
				{
					int32_t NumeroHandle = arrondi(Param.milieu(Param.majuscules().cherche("/PTRBYHANDLE") + 13).valeur());
					journal(texte("0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_ptr_by_Handle(NumeroHandle)), 8)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else if (Param.majuscules().cherche("/IDBYHANDLE") > 0)
				{
					int32_t NumeroHandle = arrondi(Param.milieu(Param.majuscules().cherche("/IDBYHANDLE") + 12).valeur());
					journal(texte(systeme().Memoire_MAP.Recuperer_BITMAP_id_by_Handle(NumeroHandle)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
			else
			{
				// Autrement, simplement afficher le nombre de bitmap en memoire
				journal(texte(systeme().Memoire_MAP.Recuperer_BITMAP_Nombre(), " bitmap(s)"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

		// Changer la police d'ecriture du systeme
		if (Param.majuscules().cherche("/FONT") > 0)
		{

			if (Param.majuscules().cherche("/WRITE") > 0)
			{
				Chaine write_font(systeme().font_manager.general_font);

				if (write_font.longueur() == 0)
				{
					if (systeme().font_manager.fonts_number >= 0)
						write_font = systeme().font_manager.font_name[0];
				}

				if (write_font.longueur() > 0)
				{
					systeme().Memoire_MAP.Ecrire_ecran_font(0, texte("[FONT TEST] ", write_font), 8, write_font, 10, 10, 255, 255, 255);
					systeme().Memoire_MAP.Ecrire_ecran_font(0, "The quick brown fox 1234567890", 8, write_font, 10, 30, 255, 255, 255);
				}
				else
					journal("sys/ /font /write : no loaded font available (load_cfg/load_map).", dbg().Couleur_ERREUR, OBLIGATOIRE, RetourVAR.texte());
			}

			// Convertir les fichiers TTF en PNG
			if (Param.majuscules().cherche("/LOAD_TTF") > 0)
			{
				if (systeme().Convert_TTF_to_PNG())
				{
				}
				else
				{
				}
			}

			// Charger les bitmap
			if (Param.majuscules().cherche("/LOAD_CFG") > 0)
				systeme().Load_TTF_config();

			if (Param.majuscules().cherche("/LOAD_MAP") > 0)
			{
				systeme().Load_TTF_Map();
				systeme().font_manager.is_loaded = true;
			}

			// Activer la police d'ecriture
			if (Param.majuscules().cherche("/ENABLE") > 0)
			{
				systeme().font_manager.enable = true;

				if (Param.majuscules().cherche("/ALL:") > 0)
				{
					Chaine police = Param.milieu(Param.majuscules().cherche("/ALL:") + 5);

					// Check if font exist
					for (int32_t verif = 0; verif <= systeme().font_manager.fonts_number; verif++)
					{

						if (systeme().font_manager.font_name[verif].majuscules() == police.majuscules())
						{

							// If exist, put this font
							systeme().font_manager.general_font = systeme().font_manager.font_name[verif].majuscules();
						}
					}
				}
			}

			// Desactiver la police d'ecriture
			if (Param.majuscules().cherche("/DISABLE") > 0)
				systeme().font_manager.enable = false;
		}

		if (Param.majuscules().cherche("/MEM") > 0)
		{
			// Afficher la memoire RAM
			int32_t Memoire_DISPO = -1;
			int32_t MemAPrendre = 0;

			MemAPrendre = 0;
			// Afficher la memoire utilise
			if (Param.majuscules().cherche("/MEMU") > 0)
				MemAPrendre = 1;
			if (Param.majuscules().cherche("KB") > 0 || Param.majuscules().cherche("KO") > 0)
			{
				if (MemAPrendre == 0)
					Memoire_DISPO = arrondi(static_cast<double>(_Memoire_actuel) / 1024);	// Kilo-octets
				else
					Memoire_DISPO = arrondi(static_cast<double>(_Memoire__krnl_occupe) / 1024);	// Kilo-octets
			}
			if (Param.majuscules().cherche("MB") > 0 || Param.majuscules().cherche("MO") > 0)
			{
				if (MemAPrendre == 0)
					Memoire_DISPO = arrondi(_Memoire_actuel / pow(1024, 2));	// Mega-octets
				else
					Memoire_DISPO = arrondi(_Memoire__krnl_occupe / pow(1024, 2));	// Mega-octets
			}
			if (Param.majuscules().cherche("GB") > 0 || Param.majuscules().cherche("GO") > 0)
			{
				if (MemAPrendre == 0)
					Memoire_DISPO = arrondi(_Memoire_actuel / pow(1024, 3));	// Giga-octets
				else
					Memoire_DISPO = arrondi(_Memoire__krnl_occupe / pow(1024, 3));	// Mega-octets
			}
			if (Param.majuscules().cherche("TB") > 0 || Param.majuscules().cherche("TO") > 0)	// Non mais t'as trop cru!
			{
				if (MemAPrendre == 0)
					Memoire_DISPO = arrondi(_Memoire_actuel / pow(1024, 4));	// Tera-octets
				else
					Memoire_DISPO = arrondi(_Memoire__krnl_occupe / pow(1024, 4));	// Mega-octets
			}
			if (Memoire_DISPO == -1)
			{
				if (MemAPrendre == 0)
					Memoire_DISPO = static_cast<int32_t>(_Memoire_actuel);	// Octets
				else
					Memoire_DISPO = static_cast<int32_t>(_Memoire__krnl_occupe);	// Octets
			}

			if (Memoire_DISPO > -1)
			{
				if (Memoire_DISPO < 1)
					journal("1<", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				else
					journal(texte(Memoire_DISPO), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
			{
				Message_erreur = ERRAVT("ERR_011", 0);	// erreur fatale
				journal(en_francais()
					? texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ". Impossible de lire la memoire RAM, veuillez redemarrer votre machine!!.")
					: texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ". Problem to access in RAM memory, you must restart your machine!!."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

		// Executer une FunctionID wrapped
		if (Param.majuscules().cherche("/WRP") > 0)
		{
			int32_t FunctionID_INT = 0;
			int32_t FunctionID_RET = 0;
			int32_t FunctionID_POS = 0;
			Chaine FunctionID_STR;

			FunctionID_POS = Param.majuscules().cherche("/WRP");
			FunctionID_STR = Param.milieu(FunctionID_POS + 5);
			FunctionID_INT = arrondi(FunctionID_STR.valeur());
			if (FunctionID_INT < 1)
			{
				Message_erreur = ERRAVT("AVT_062", 0);	// Vous devez specifier un numero ID superieur a 0
				journal(en_francais()
					? texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ".")
					: texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ". "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			else
			{
				// Pas oublier le doevents!
				Chaine ARG_1 = ccp().CCP_Lire_Variable(texte("SYS.WRP(", FunctionID_INT, ").1"), 3, _CLE_);
				int32_t ARG_2 = arrondi(ccp().CCP_Lire_Variable(texte("SYS.WRP(", FunctionID_INT, ").2"), 3, _CLE_).valeur());

				Chaine str_arg3 = ccp().CCP_Lire_Variable(texte("SYS.WRP(", FunctionID_INT, ").3"), 3, _CLE_);
				Chaine str_arg4 = ccp().CCP_Lire_Variable(texte("SYS.WRP(", FunctionID_INT, ").4"), 3, _CLE_);
				Chaine str_arg5 = ccp().CCP_Lire_Variable(texte("SYS.WRP(", FunctionID_INT, ").5"), 3, _CLE_);

				void* ARG_3 = str_arg3.donnees;
				void* ARG_4 = str_arg4.donnees;
				void* ARG_5 = str_arg5.donnees;

				FunctionID_RET = Exec_WRAPPER(FunctionID_INT, _CLE_, ARG_1, ARG_2, ARG_3, ARG_4, ARG_5);

				if (FunctionID_RET == -1)
				{
					Message_erreur = ERRAVT("AVT_063", 0);	// FunctionID non disponible
					journal(en_francais()
						? texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ".")
						: texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" ". "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
		}

		// Executer le gestionnaire de taches
		if (Param.majuscules().cherche("/TASKMGR") > 0)
		{
			journal(selon_langue("[CpcdosC+] Execution du gestionnaire de taches.", "[CpcdosC+] Launching task manager."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CPCDOS, "" });
			ccp().CpcdosCP_SHELL("/F:display_taskmgr()", _CLE_, 3, Param_1, Chaine(Param_2));
		}

		// ------------------------------- ECRAN --------------------------------
		// Gerer l'ecran
		if (Param.majuscules().cherche("/ECRAN") > 0 || Param.majuscules().cherche("/SCREEN") > 0)
		{
			if (Param.majuscules().cherche("/PTR") > 0)
			{
				journal(texte(reinterpret_cast<uint32_t>(systeme().get_EcranPTR())), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			else if (Param.majuscules().cherche("/HEXAPTR") > 0)
			{
				journal(texte("0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			// Lister les resolutions compatibles
			if (Param.majuscules().cherche("/LISTE ") > 0 || Param.majuscules().cherche("/LIST ") > 0)
			{
				if (Param.majuscules().cherche(" 16") > 0)
					journal(systeme().liste_Resolution(16), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				if (Param.majuscules().cherche(" 24") > 0)
					journal(systeme().liste_Resolution(24), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				if (Param.majuscules().cherche(" 32") > 0)
					journal(systeme().liste_Resolution(32), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
			// Lister les resolutions compatibles pour listbox (avec ; comme separateur)
			if (Param.majuscules().cherche("/LISTB ") > 0)
			{
				if (Param.majuscules().cherche(" 16") > 0)
					journal(noyau().remplacer_Caractere(systeme().liste_Resolution(16), " ", ";"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				if (Param.majuscules().cherche(" 24") > 0)
					journal(noyau().remplacer_Caractere(systeme().liste_Resolution(24), " ", ";"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				if (Param.majuscules().cherche(" 32") > 0)
					journal(noyau().remplacer_Caractere(systeme().liste_Resolution(32), " ", ";"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Tester une resolution + couleur
			if (Param.majuscules().cherche("/TEST ") > 0)
			{
				int32_t PosTestres = Param.majuscules().cherche("/TEST ");
				int32_t CouleurPos = Param.majuscules().cherche_fin("X");
				Chaine Couleur = Param.milieu(CouleurPos + 1);
				Chaine Resolution = Param.milieu(PosTestres + 6, CouleurPos - (PosTestres + 6));

				// Couleur mal specifie
				if (Couleur.valeur() > 32 || Couleur.valeur() < 16)
				{
					Message_erreur = ERRAVT("AVT_058", 0);
					journal(en_francais()
						? texte("[CpcdosC+] ", Message_erreur, ". Exemple: SYS/ /ECRAN /TEST 1024x768x16. " "\"", Commande, "\"" ".")
						: texte("[CpcdosC+] ", Message_erreur, ". Example: SYS/ /SCREEN /TEST 1024x768x16. " "\"", Commande, "\"" ". "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				journal(texte(systeme().test_Resolution(Chaine(Resolution), arrondi(Couleur.valeur()))), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			if (Param.majuscules().cherche("/ECRAN") > 0)
				Param = Param.milieu(Param.majuscules().cherche("/ECRAN") + 6);
			if (Param.majuscules().cherche("/SCREEN") > 0)
				Param = Param.milieu(Param.majuscules().cherche("/SCREEN") + 7);

			Param = Param.sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();

			// CHANGER ou AFFICHER une resolution
			if (Param.vide())
			{
				// Afficher la resolution actuelle
				if (!sci().GUI_Mode)
				{
					// En console
					journal(texte(systeme().get_ResolutionMode()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
				{
					// En graphique
					journal(systeme().get_Resolution_XY(), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
			else
			{
				// Changer la resolution

				// Mode graphique
				if (Param.majuscules().cherche("X") > 0)
				{

					int32_t var_SCR_BIT = arrondi(ccp().CCP_Lire_Variable("SCR_BIT", 4, _CLE_).valeur());

					sci().Initialiser_ECRAN(Param, var_SCR_BIT);
				}
				else if (Param.valeur() != 0 || Param == "0")
				{
					// Mode console
					systeme().set_Resolution(arrondi(Param.valeur()));
				}
				else
				{
					// Afficher tout de meme la resolution actuelle
					journal(systeme().get_Resolution_XY(), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
		}

		// Afficher ou configurer les parametres de l'OS

		if (Param.majuscules().cherche("/WITHOUTOS") > 0 || Param.majuscules().cherche("/SANSOS") > 0)
		{
			int32_t NumeroOS = noyau()._MAX_NOMBRE_OS;

			journal(en_francais()
				? texte("[CpcdosC+] Switch vers un without OS [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
				: texte("[CpcdosC+] Switching to without OS [OS:", NumeroOS, " Parent ID 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Retour_CMD = "SWITCH:OS_ID=#WITHOUT-SANSOS#";

			return;
		}

		if (Param.majuscules().cherche("/OS") > 0)
		{
			bool UtiliseParametre = false;

			// Mettre a jout la liste des OS present dans le fichier OS.LST
			if (Param.majuscules().cherche("/UPDATE") > 0)
			{
				noyau().update_OS_LISTE();
				UtiliseParametre = true;
			}

			// Lister les OS presents
			if (Param.majuscules().cherche("/LIST") > 0 || Param.majuscules().cherche(" /LISTE") > 0)
			{
				journal(noyau().get_OSPresent(), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				UtiliseParametre = true;
			}

			// Compter le nombre d'OS presents
			if (Param.majuscules().cherche("/NB") > 0)
			{
				journal(texte(noyau().get_NombreOSPresent()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				UtiliseParametre = true;
			}

			// Switcher l'OS id
			if (!UtiliseParametre)
			{
				if (!Param.milieu(Param.majuscules().cherche("/OS") + 4).vide())
				{
					Chaine tmpNomOS = Param.milieu(Param.majuscules().cherche("/OS") + 4).sans_espaces_droite().sans_espaces_gauche().majuscules();
					journal(en_francais()
						? texte("[CpcdosC+] Switch de l'OS id vers ", tmpNomOS, ".")
						: texte("[CpcdosC+] OS id switch to ", tmpNomOS, "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					Retour_CMD = texte("SWITCH:OS_ID=", tmpNomOS);
					UtiliseParametre = true;
				}
			}

			if (!UtiliseParametre)
			{

				Chaine NomOSPresent = noyau().get_OSPresent(sci().get_OSid());

				if (NomOSPresent.vide() || NomOSPresent == "<null>")
					journal(selon_langue("Aucun OS charge", "Nothing OS loaded"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				else
					journal(texte(NomOSPresent, " OSID:", sci().get_OSid()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			return;
		}

		if (Param.majuscules().cherche("/STOPK") > 0)
		{
			uint32_t NombreProcessus = cpinti::gestionnaire_tache::cpinti_get_nombre_processus();
			uint32_t NombreThread = cpinti::gestionnaire_tache::cpinti_get_nombre_threads();

			// CpcdosCP_SHELL("SYS/ /DEBUG = 1", _CLE_, NIVEAU_CCP, Param_1, Param_2)
			ccp().CpcdosCP_SHELL("SYS/ /DEBUG /CPINTICORE = 1", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
			ccp().CpcdosCP_SHELL("SYS/ /ECRAN 0", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
			ceder(10000);

			journal(selon_langue("[CPCDOSC+] Arret du noyau en cours ...", "[CPCDOSC+] Stopping kernel in progress..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			ceder(500000);

			journal(en_francais()
				? texte("[CPCDOSC+] Fermeture de tous les processus (", NombreProcessus, ") et thread(s) (", NombreThread, ")")
				: texte("[CPCDOSC+] Closing all process (", NombreProcessus, ") and thread(s) (", NombreThread, ")"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			for (uint32_t Boucle = 0; Boucle <= NombreProcessus - 1; Boucle++)
			{
				journal(en_francais()
					? texte("[SHELL] Fermeture ", Boucle, "/", NombreProcessus)
					: texte("[SHELL] Closing ", Boucle, "/", NombreProcessus), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				ccp().CpcdosCP_SHELL(texte("FERMER/ /PID:", NombreProcessus - Boucle), _CLE_, 5, Param_1, Chaine(Param_2));
			}

			if (en_francais())
			{
				journal("[CPCDOSC+] Tous les signaux d'arret ont ete envoyes a tous les processus & threads !", Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				journal("[CPCDOSC+] Attente de la fin de fermeture (2 secondes)", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
			{
				journal("[CPCDOSC+] All stopping signal has been sent to all process and thread !", Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				journal("[CPCDOSC+] Waiting ending closing (2 seconds)", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			ceder(3000000);	// 3 Secondes d'attente
		}

		if (Param.majuscules().cherche("/VERSION") > 0)
			journal(_VER_NET_BUILD, Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

		if (Param.majuscules().cherche("/NETID") > 0)
		{
			// Modifier le Net ID
			Chaine NetID = Param.milieu(Param.majuscules().cherche("/NETID") + Chaine("/NETID ").longueur());

			if (NetID.vide())
			{
				Chaine NetID_ID = ccp().CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_);
				Chaine Final_NetID = texte(NetID_ID, "_", noyau().UNIQUE.milieu(1, noyau().UNIQUE.longueur() - (noyau().UNIQUE.longueur() >= 3 ? 3 : 0)));
				journal(texte("--> CURRENT SERVER NET ID : '", Final_NetID, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// 12 Caracteres MAX !
			NetID = NetID.milieu(1, 12);

			// Filtrer pour eviter les erreur HTTP
			NetID = NetID.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "[", "");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "]", "");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), " ", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), ":", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "/", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "\\", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "#", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "&", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), ";", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), ",", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "!", "_");
			NetID = noyau().remplacer_Caractere(Chaine(NetID), "=", "_");

			if (NetID.vide())
			{
				Chaine Net_ID = ccp().CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_);
				Chaine Final_NetID = texte(Net_ID, "_", noyau().UNIQUE.milieu(1, noyau().UNIQUE.longueur() - (noyau().UNIQUE.longueur() >= 3 ? 3 : 0)));
				journal(texte("--> CURRENT SERVER NET ID : '", Final_NetID, "' saved!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Redefinir la variable
			ccp().CpcdosCP_SHELL(texte("SET/ CPC_SYS.NET.ID = [", NetID, "]"), _CLE_, 5, Param_1, Chaine(Param_2));

			// Ecrire dans le fichier config
			noyau().Ecrire_fichier_complet("KRNL\\CONFIG\\ENV_NET\\NET_ID.CPC", texte("CCP/ /SET.LEVEL = 5", CRLF, "SET/ CPC_SYS.NET.ID = [", NetID, "]", CRLF, CRLF), 0);

			// On relit tout
			Chaine Username = ccp().CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_);
			Chaine Final_NetID = texte(Username, "_", noyau().UNIQUE.milieu(1, noyau().UNIQUE.longueur() - (noyau().UNIQUE.longueur() >= 3 ? 3 : 0)));

			// Et on affiche le resultat
			journal(texte("--> NEW SERVER NET ID : '", Final_NetID, "' saved!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Mettre a jour la liste des extensions de fichiers
		if (Param.majuscules().cherche("/FILEFORMAT-UPDATE") > 0)
		{
			Param = Param.milieu(Param.cherche("/FILEFORMAT-UPDATE") + Chaine("/FILEFORMAT-UPDATE").longueur() + 2);
			if (Param.longueur() < 5)
			{
				// Si pas de parametres on load le fichier par defaut
				noyau().Load_list_format(texte(ccp().Recherche_Fonction_Var("CPC.REP.KRNL", _CLE_), "\\CONFIG\\FORMATS.INI"));
			}
			else
				noyau().Load_list_format(Param);
			return;
		}

		if (Param.majuscules().cherche("/FILEFORMAT-GUI-LOAD") > 0)
		{
			// Charger les icones
			sci().FILE_FORMAT_load_icons();

			return;
		}

		// Mettre a jour le noyau
		if (Param.majuscules().cherche("/UPDATE") > 0)
		{
			bool telecharger_HotRelease = false;

			if (Param.majuscules().cherche("HR") > 0)
				telecharger_HotRelease = true;

			bool Download_flag = false;
			bool Install_flag = false;
			bool Download_Releases_news = false;
			bool Download_AND_Install = false;
			bool Versions_Identiques = false;
			Chaine Old_RetourVAR(RetourVAR);
			Chaine URL_ZIP;
			Chaine Texte_ReleaseNote;

			if (Param.majuscules().cherche("/UPDATE-NEWS") > 0)
			{
				Download_Releases_news = true;
				RetourVAR.vider();
			}
			if (Param.majuscules().cherche("/UPDATE-GET") > 0)
				Download_flag = true;
			if (Param.majuscules().cherche("/UPDATE-INSTALL") > 0)
				Install_flag = true;
			if (Param.majuscules().cherche("/UPDATE-GET-INSTALL") > 0)
				Download_AND_Install = true;

			journal(texte("[UPDATE] Current LOCAL version  '", _VER_NET_BUILD, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Chaine Serveur_depot = ccp().CCP_Lire_Variable("CPC_SYS.NET.UPDATE.SERVER", 3, _CLE_);
			Chaine TEMP_NET = ccp().CCP_Lire_Variable("CPC_TEMP.NET", 3, _CLE_);

			if (Serveur_depot.longueur() < 2)
			{
				Serveur_depot = "deposit.cpcdos.net";
				journal(selon_langue("[CPCDOSC+] Variable %CPC_SYS.NET.UPDATE.SERVER% niveau 3 non definit. Utilisation du serveur par defaut.", "[CPCDOSC+] Variable %CPC_SYS.NET.UPDATE.SERVER% level 3 not defined. Using defaut server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}

			if (Download_Releases_news)
			{
				// telecharger et afficher la release notes de la derniere version
				ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
				ccp().CpcdosCP_SHELL("colorb/ 1", _CLE_, 2, 0, Chaine(RetourVAR));
				if (telecharger_HotRelease)
					journal(en_francais()
						? texte("[UPDATE] Telechargement de la release notes de la derniere version hot-release du noyau depuis le serveur '", Serveur_depot, "'...")
						: texte("[UPDATE] Checking last release note of hot-release kernel updates from '", Serveur_depot, "' server ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				else
					journal(en_francais()
						? texte("[UPDATE] Telechargement de la release notes de la derniere version du noyau depuis le serveur '", Serveur_depot, "'...")
						: texte("[UPDATE] Checking last release note of hot-release kernel updates from '", Serveur_depot, "' server ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

				ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
				ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

				// SUPPRIMER LE FICHIER
				noyau().Supprimer_Fichier(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php"), false, 0);

				ceder(10000);

				Chaine pseudo_ID = ccp().CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_);
				Chaine Final_NetID = texte(pseudo_ID, "_", noyau().UNIQUE.milieu(1, noyau().UNIQUE.longueur() - (noyau().UNIQUE.longueur() >= 3 ? 3 : 0)));

				// Chercher une mise a jour disponible
				if (telecharger_HotRelease)	// & "&id=" & CPCDOS_INSTANCE.UNIQUE
					ccp().CpcdosCP_SHELL(texte("download/ http://", Serveur_depot, "/update.php?command=hotnews&id=", Final_NetID), _CLE_, 2, 0, Chaine(RetourVAR));
				else
					ccp().CpcdosCP_SHELL(texte("download/ http://", Serveur_depot, "/update.php?command=news&id=", Final_NetID), _CLE_, 2, 0, Chaine(RetourVAR));

				ceder(1000000);

				// Recuperer l'URL du ZIP
				Texte_ReleaseNote = noyau().Lire_fichier_complet(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php"));

				if (Texte_ReleaseNote.longueur() < 100)
				{
					journal(selon_langue("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", "[UPDATE] Error, unable to check server info."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				RetourVAR = Old_RetourVAR;
				journal(Texte_ReleaseNote, Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

				return;
			}

			// Recherche ET / OU telechargement du ZIP. Install_flag uniquement si le ZIP est dans le dossier
			if (!Install_flag || Download_AND_Install)
			{
				ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
				ccp().CpcdosCP_SHELL("colorb/ 1", _CLE_, 2, 0, Chaine(RetourVAR));

				if (telecharger_HotRelease)
					journal(en_francais()
						? texte("[UPDATE] Recherche d'une mise a jour hot-release du noyau depuis le serveur '", Serveur_depot, "'...")
						: texte("[UPDATE] Checking hot-release kernel updates from '", Serveur_depot, "' server ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				else
					journal(en_francais()
						? texte("[UPDATE] Recherche d'une mise a jour publique du noyau depuis le serveur '", Serveur_depot, "'...")
						: texte("[UPDATE] Checking public kernel updates from '", Serveur_depot, "' server ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

				ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
				ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

				// SUPPRIMER LE FICHIER
				noyau().Supprimer_Fichier(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php"), false, 0);

				ceder(10000);

				Chaine pseudo_ID = ccp().CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_);
				Chaine Final_NetID = texte(pseudo_ID, "_", noyau().UNIQUE.milieu(1, noyau().UNIQUE.longueur() - (noyau().UNIQUE.longueur() >= 3 ? 3 : 0)));

				// Chercher une mise a jour disponible
				if (telecharger_HotRelease)	// & "&id=" & CPCDOS_INSTANCE.UNIQUE
					ccp().CpcdosCP_SHELL(texte("download/ http://", Serveur_depot, "/update.php?command=hotupdate&older=", _VER_NET_BUILD, "&id=", Final_NetID), _CLE_, 2, 0, Chaine(RetourVAR));
				else
					ccp().CpcdosCP_SHELL(texte("download/ http://", Serveur_depot, "/update.php?command=update&older=", _VER_NET_BUILD, "&id=", Final_NetID), _CLE_, 2, 0, Chaine(RetourVAR));

				ceder(1000000);

				if (!noyau().Fichier_Existe(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php")))
				{
					journal(selon_langue("[UPDATE] Erreur, le fichier de reponse du serveur est introuvable.", "[UPDATE] Error, server response file is missing."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				// Recuperer l'URL du ZIP
				URL_ZIP = noyau().Lire_fichier_complet(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php"));

				// Filtrer les parasites!
				URL_ZIP = URL_ZIP.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

				if (URL_ZIP.longueur() < 6)
				{
					journal(selon_langue("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", "[UPDATE] Error, unable to check server info."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				if (URL_ZIP.majuscules().cherche("HTTP://") > 0 && URL_ZIP.cherche(".ZIP") != 0)
				{

					Chaine NomFichierZIP = URL_ZIP.milieu(URL_ZIP.cherche_fin("/") + 1).majuscules();

					Chaine NouvelleUpdate = NomFichierZIP.milieu(1, NomFichierZIP.cherche_fin(".ZIP") - 1);

					journal(texte("[UPDATE] Current SERVER version '", NouvelleUpdate, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

					if (Chaine(_VER_NET_BUILD).milieu(1, Chaine(_VER_NET_BUILD).cherche("_") - 1) < NouvelleUpdate.milieu(1, NouvelleUpdate.cherche("_") - 1))
					{
						journal(selon_langue("[UPDATE] Une nouvelle mise a jour est disponible!", "[UPDATE] New update is avaiable!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						if (telecharger_HotRelease)
							journal(selon_langue("[UPDATE] Avertissement, il s'agit d'une version 'hot-release', une version de test non terminee. Vous resterez responsable en cas de problemes.", "[UPDATE] Warning, this is a 'hot-release' version, an unfinished test version. You will remain responsible in the event of a problem."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						Versions_Identiques = false;
					}
					else if (NouvelleUpdate.milieu(1, NouvelleUpdate.cherche("_") - 1) == Chaine(_VER_NET_BUILD).milieu(1, Chaine(_VER_NET_BUILD).cherche("_") - 1))
					{
						Versions_Identiques = true;
						journal(selon_langue("[UPDATE] Vous avez la derniere version du noyau.", "[UPDATE] You have the last kernel version."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					}
					else if (NouvelleUpdate.milieu(1, NouvelleUpdate.cherche("_") - 1) < Chaine(_VER_NET_BUILD).milieu(1, Chaine(_VER_NET_BUILD).cherche("_") - 1))
					{
						Versions_Identiques = true;
						journal(selon_langue("[UPDATE] Vous avez une version plus recente du noyau que celle du serveur.", "[UPDATE] You have a more recent version of the kernel than that of the server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					}
					else
						journal(en_francais()
							? texte("[UPDATE] Nous n'avons pas pu comparer la version du noyau avec celle du serveur.", CRLF, "Il est possible qu'il s'agisse d'une version Cpcdos non-officielle.")
							: texte("[UPDATE] We could not compare the kernel version with server.", CRLF, "It is possible that this is an unofficial Cpcdos version."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
				{

					journal(selon_langue("[UPDATE] Erreur impossible d'obtenir les informations de mise a jour.", "[UPDATE] Error, unable to check update info."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				// Si on veut telecharger ET installer
				if (Download_AND_Install)
				{
					Download_flag = true;
					Install_flag = true;
				}

				// Install_flag  false
			}

			// Telecharger l'update ZIP
			if (Download_flag)
			{

				if (!noyau().Fichier_Existe(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php")))
				{
					journal(selon_langue("[UPDATE] Erreur, le fichier de reponse du serveur est introuvable.", "[UPDATE] Error, server response file is missing."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				// Recuperer l'URL du ZIP
				URL_ZIP = noyau().Lire_fichier_complet(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php"));

				// Filtrer les parasites!
				URL_ZIP = URL_ZIP.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

				if (URL_ZIP.longueur() < 6)
				{
					journal(selon_langue("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", "[UPDATE] Error, unable to check server info."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				if (URL_ZIP.majuscules().cherche("HTTP://") > 0 && URL_ZIP.cherche(".ZIP") != 0)
				{

					ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("colorb/ 1", _CLE_, 2, 0, Chaine(RetourVAR));

					Chaine NomFichierZIP = URL_ZIP.milieu(URL_ZIP.cherche_fin("/") + 1);
					Chaine PathZIP = texte(Serveur_depot, "\\", URL_ZIP.milieu(URL_ZIP.cherche(Serveur_depot) + Serveur_depot.longueur() + 1));
					Chaine DossierZIP = PathZIP.milieu(1, PathZIP.cherche_fin("/") - 1);

					journal(en_francais()
						? texte("[UPDATE] Telechargement en cours [", URL_ZIP, "]")
						: texte("[UPDATE] Downloading in progress [", URL_ZIP, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

					ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

					int32_t var_progression = 0;
					int32_t var_size = 0;
					int32_t var_speed = 0;
					int32_t var_socket = 0;
					int32_t progression_precedente = -1;
					int32_t attente_sans_progression = 0;

					// Creer les variables niveau 2
					ccp().CpcdosCP_SHELL("set/ VAR_Progress = 0", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("set/ VAR_Speed = 0", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("set/ VAR_Bytes = 0", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("set/ VAR_Socket = 0", _CLE_, 2, 0, Chaine(RetourVAR));

					// Telecharger le ZIP
					ccp().CpcdosCP_SHELL(texte("download/ ", URL_ZIP, " /Progression:VAR_Progress /BytesBySec:VAR_Speed /Bytes:VAR_Bytes /socket:VAR_Socket"), _CLE_, 2, 0, Chaine(RetourVAR));

					journal("[UPDATE] 'C' --> STOP", Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

					Chaine Touche_inkey;
					// Attendre 1 ms
					// doevents(1000)

					// Attendre jusqu'a 100%
					while (var_progression < 100)
					{

						Touche_inkey = lire_clavier();

						if (Touche_inkey.majuscules() == "C")
						{
							ccp().CpcdosCP_SHELL(texte("client/ /send:", var_socket, " #STOP"), _CLE_, 2, 0, Chaine(RetourVAR));

							journal("", Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							journal(selon_langue("[UPDATE] Telechargement annule", "[UPDATE] Downloading stopped"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							// Attendre 10 ms
							ceder(100000);

							return;
						}
						// Recuperer les statistiques
						var_progression = arrondi(ccp().CCP_Lire_Variable("VAR_Progress", 2, _CLE_).valeur());
						var_size = arrondi(ccp().CCP_Lire_Variable("VAR_Bytes", 2, _CLE_).valeur());
						var_speed = arrondi(ccp().CCP_Lire_Variable("VAR_Speed", 2, _CLE_).valeur());
						var_socket = arrondi(ccp().CCP_Lire_Variable("VAR_Socket", 2, _CLE_).valeur());

						if (var_progression == progression_precedente)
							attente_sans_progression++;
						else
						{
							progression_precedente = var_progression;
							attente_sans_progression = 0;
						}

						if (attente_sans_progression > 120)
						{
							journal(selon_langue("[UPDATE] Telechargement bloque ou trop long, annulation.", "[UPDATE] Download stalled or too long, cancelling."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							if (var_socket > 0)
								ccp().CpcdosCP_SHELL(texte("client/ /send:", var_socket, " #STOP"), _CLE_, 2, 0, Chaine(RetourVAR));

							return;
						}

						ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
						ccp().CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, Chaine(RetourVAR));

						journal(texte("[UPDATE] ", NomFichierZIP, " --> ", var_progression, "% "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						if (var_speed < noyau()._KILO_OCTETS)
							journal(texte("(", var_speed, " bytes/sec)"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						else if (var_speed < noyau()._MEGA_OCTETS)
							journal(texte("(", arrondi(var_speed / noyau()._KILO_OCTETS), " kb/sec)"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						else if (var_speed < noyau()._GIGA_OCTETS)
							journal(texte("(", arrondi(var_speed / noyau()._MEGA_OCTETS), " mb/sec)"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						if (var_size < noyau()._KILO_OCTETS)
							journal(texte(" - ", var_size, " bytes downloaded.     "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						else if (var_size < noyau()._MEGA_OCTETS)
							journal(texte(" - ", arrondi(var_size / noyau()._KILO_OCTETS), " kb downloaded.     "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						else if (var_size < noyau()._GIGA_OCTETS)
							journal(texte(" - ", arrondi(var_size / noyau()._MEGA_OCTETS), " mb downloaded.     "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
						ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

						placer_curseur(curseur_ligne(), 1);

						// Attendre 1 sec
						ceder(500000);
					}

					journal("", Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

					if (!noyau().Fichier_Existe(texte(TEMP_NET, "\\", PathZIP)))
					{
						journal(selon_langue("[UPDATE] Erreur, le package telecharge est introuvable.", "[UPDATE] Error, downloaded package is missing."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}

					// Tester la taille du fichier
					if (noyau().Taille_Fichier(texte(TEMP_NET, "\\", PathZIP)) < 1024)
					{
						Chaine Contenufichier = noyau().Lire_fichier_complet(texte(TEMP_NET, "\\", PathZIP));

						if (Contenufichier.cherche("301") > 0 || Contenufichier.cherche("302") > 0)
						{
							journal(selon_langue("[UPDATE] ERREUR 301/302 : Redirection non supporte.", "[UPDATE] 301/302 ERROR : Redirection not supported."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							return;
						}

						if (Contenufichier.cherche("400") > 0)
						{
							journal(selon_langue("[UPDATE] ERREUR 400 : Syntaxe de la requette est erronee.", "[UPDATE] 400 ERROR : Wrong request syntax."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							return;
						}

						if (Contenufichier.cherche("401") > 0 || Contenufichier.cherche("403") > 0)
						{
							journal(selon_langue("[UPDATE] ERREUR 403 : Acces refuse !", "[UPDATE] 403 ERROR : Access denied !"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							return;
						}

						if (Contenufichier.cherche("404") > 0)
						{
							journal(selon_langue("[UPDATE] ERREUR 404 : Fichier introuvable sur le serveur.", "[UPDATE] 404 ERROR : File is missing."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							return;
						}

						if (Contenufichier.cherche("500") > 0 || Contenufichier.cherche("503") > 0)
						{
							journal(selon_langue("[UPDATE] ERREUR 500/503 : Erreur serveur", "[UPDATE] 500/503 ERROR : Server error."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

							return;
						}

						journal(en_francais()
							? texte("[UPDATE] ERREUR : Impossible de telecharger", CRLF, Contenufichier)
							: texte("[UPDATE] ERROR : Unable to update ", CRLF, Contenufichier), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						return;
					}

					ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, Chaine(RetourVAR));
					journal(selon_langue("[UPDATE] Telechargement termine !", "[UPDATE] Downloading ok !"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

					ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
					ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

					journal(texte("[UPDATE] Package '", TEMP_NET, "\\", PathZIP, "' [OK]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
				{

					journal(selon_langue("[UPDATE] Erreur impossible d'obtenir les informations de mise a jour.", "[UPDATE] Error, unable to check update info."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
			else if (!Install_flag && !Versions_Identiques)
			{
				// Si la commande n'installe pas et que la recheche dit que la version est differente, proposer la commande pour l'installer

				journal(selon_langue("[UPDATE] Utilisez '/update-get' pour telecharger la mise a jour.", "[UPDATE] Please use '/update-get' to download update."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Installer le ZIP
			if (Install_flag)
			{

				if (!noyau().Fichier_Existe(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php")))
				{
					journal(selon_langue("[UPDATE] Erreur, le fichier de reponse du serveur est introuvable.", "[UPDATE] Error, server response file is missing."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				// Recuperer l'URL du ZIP
				URL_ZIP = noyau().Lire_fichier_complet(texte(TEMP_NET, "\\", Serveur_depot, "\\update.php"));

				// Filtrer les parasites!
				URL_ZIP = URL_ZIP.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

				if (URL_ZIP.longueur() < 6)
				{
					journal(selon_langue("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", "[UPDATE] Error, unable to check server info."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}

				if (URL_ZIP.majuscules().cherche("HTTP://") > 0 && URL_ZIP.cherche(".ZIP") != 0)
				{

					Chaine NomFichierZIP = URL_ZIP.milieu(URL_ZIP.cherche_fin("/") + 1);
					Chaine PathZIP = texte(Serveur_depot, "\\", URL_ZIP.milieu(URL_ZIP.cherche(Serveur_depot) + Serveur_depot.longueur() + 1));
					Chaine DossierZIP = PathZIP.milieu(1, PathZIP.cherche_fin("/") - 1);

					bool Fichier_Existant = noyau().Fichier_Existe(texte(TEMP_NET, "\\", PathZIP));

					if (Fichier_Existant)
					{

						ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
						ccp().CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, Chaine(RetourVAR));

						journal(en_francais()
							? texte("[UPDATE] Extraction du package en cours [", TEMP_NET, "\\", PathZIP, "]")
							: texte("[UPDATE] Extracting package in progress [", TEMP_NET, "\\", PathZIP, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
						ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

						// Attendre 1 sec
						ceder(1000000);

						ccp().CpcdosCP_SHELL(texte("decompress/ ", TEMP_NET, "\\", PathZIP, " ."), _CLE_, 2, 0, Chaine(RetourVAR));

						ccp().CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, Chaine(RetourVAR));
						ccp().CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, Chaine(RetourVAR));

						journal(selon_langue("[UPDATE] Installation terminee !", "[UPDATE] Installation OK !"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						ccp().CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, Chaine(RetourVAR));
						ccp().CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, Chaine(RetourVAR));

						// Remettre le Pseudo ID
						ccp().CpcdosCP_SHELL(texte("SYS/ /NETID ", ccp().CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_)), _CLE_, 5, Param_1, Chaine(Param_2));

						journal(selon_langue("[UPDATE] Veuillez redemarrer votre PC", "[UPDATE] Please to restart your PC"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					}
					else
					{
						journal(selon_langue("[UPDATE] Erreur, package ZIP non trouve. Veuillez relancer le telechargement", "[UPDATE] Error, ZIP package not found Please re-launch downloading"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
				}
			}
			else if (!Versions_Identiques)
			{
				journal(selon_langue("[UPDATE] Utilisez /update-install pour installer la mise a jour.", "[UPDATE] Please use /update-install to install update."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
		}

		if (Param.majuscules().cherche("/ARRETER") > 0 || Param.majuscules().cherche("/SHUTDOWN") > 0)
		{

			journal(selon_langue("[CPCDOSC+] Demande d'arret du systeme ...", "[CPCDOSC+] Asking for shutdown system ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			cpinti::gestionnaire_tache::_exit();

			CX_APM_MODE = systeme().InterfaceAPM.CX_Shutdown;
			ccp().CpcdosCP_SHELL("SYS/ /STOPK", _CLE_, 5, Param_1, Chaine(Param_2));
		}
		else if (Param.majuscules().cherche("/STANDBY") > 0 || Param.majuscules().cherche("/VEILLE") > 0)
		{
			journal(selon_langue("[CPCDOSC+] Demande de mise en veille du systeme ...", "[CPCDOSC+] Asking for standby mode the system ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			systeme().InterfaceAPM.signal_systeme(systeme().InterfaceAPM.CX_StandbyMode);
		}
		else if ((Param.majuscules().cherche("/REBOOT") > 0 || Param.majuscules().cherche("/RESTART") > 0) || Param.majuscules().cherche("/REDEMARRER") > 0)
		{
			journal(selon_langue("[CPCDOSC+] Demande de redemarrage du systeme ...", "[CPCDOSC+] Asking for restarting the system ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			cpinti::gestionnaire_tache::_exit();

			CX_APM_MODE = systeme().InterfaceAPM.Restart;
			ccp().CpcdosCP_SHELL("SYS/ /STOPK", _CLE_, 5, Param_1, Chaine(Param_2));
		}

		// Creer un nouveau processus

		if (Param.majuscules().cherche("/PROCESS") > 0 || Param.majuscules().cherche("/PROCESSUS") > 0)
		{
			Chaine NomProcessus;
			int32_t NumeroPID = 0;

			// Lister la liste des processus & threads
			if (Param.majuscules().cherche("/LIST") > 0)
			{
				if (Param.majuscules().cherche("/ARRAY") > 0)
				{
					Chaine NomVariable = Param.milieu(Param.majuscules().cherche("/ARRAY") + 7);
					Chaine ListeProcessus;

					if (Param.majuscules().cherche("/INDEX") > 0)
						ListeProcessus = noyau().get_List_PID(4);
					else
						ListeProcessus = noyau().get_List_Processus(4);

					for (int32_t index = 0; index <= systeme()._MAX_PROCESSUS; index++)
					{
						if (ListeProcessus.cherche(";") > 0)
						{
							// Recuperer l'item
							Chaine item = ListeProcessus.milieu(1, ListeProcessus.cherche(";") - 1);

							// Cuter apres le ;
							ListeProcessus = ListeProcessus.milieu(ListeProcessus.cherche(";") + 1);

							// Creer le tableau (avec [index] pour compatibilite acces dynamique %var[idx]%)
							ccp().CpcdosCP_SHELL(texte("SET/ ", NomVariable, "[", index, "] = ", item), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
						}
						else
						{
							Chaine item(ListeProcessus);

							ccp().CpcdosCP_SHELL(texte("SET/ ", NomVariable, "[", index, "] = ", item), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));

							break;
						}
					}
				}
				else if (Param.majuscules().cherche("/LISTB") > 0)
				{
					// ListBox mode
					if (Param.majuscules().cherche("/ICON") > 0)
					{
						// Get icon path
						journal(noyau().get_List_Processus_icon(4), dbg().Couleur_OK, OBLIGATOIRE, RetourVAR.texte());
					}
					else if (Param.majuscules().cherche("/NAMEONLY") > 0)
						journal(noyau().get_List_Processus(4), dbg().Couleur_OK, OBLIGATOIRE, RetourVAR.texte());
					else
						journal(noyau().get_List_Processus(6), dbg().Couleur_OK, OBLIGATOIRE, RetourVAR.texte());
				}
				else
				{
					// Liste en CRLF
					if (Param.majuscules().cherche("/NAMEONLY") > 0)
						journal(noyau().get_List_Processus(0), dbg().Couleur_OK, OBLIGATOIRE, RetourVAR.texte());
					else
						journal(noyau().get_List_Processus(2), dbg().Couleur_OK, OBLIGATOIRE, RetourVAR.texte());
				}
			}
			else
			{

				if (Param.majuscules().cherche("/PROCESSUS") > 0)
					NomProcessus = Param.milieu(Param.majuscules().cherche("/PROCESSUS") + 11);
				else if (Param.majuscules().cherche("/PROCESS") > 0)
					NomProcessus = Param.milieu(Param.majuscules().cherche("/PROCESS") + 9);

				// Reformater le nom du processus
				NomProcessus = systeme().check_NomAutorise(NomProcessus.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false).milieu(1, 16);

				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Demande creation d'un nouveau processus '", NomProcessus, "' (KernelID:", Auth_Kernel, " OSID:", Auth_OS, " UserID:", Auth_Utilisateur, ") ...")
						: texte("[CpcdosC+] Asking creation new process  '", NomProcessus, "' (KernelID:", Auth_Kernel, " OSID:", Auth_OS, " UserID:", Auth_Utilisateur, ") ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// Verifier s'il existe deja
				int32_t test_existing_pid = noyau().get_pid_by_name_process(NomProcessus);

				if (test_existing_pid > 0)
				{
					if (debogage())
						journal(texte("[CpcdosC+] Le processus existe deja (", test_existing_pid, ")"), dbg().Couleur_AVERTISSEMENT, DATE, RetourVAR.texte());

					NumeroPID = test_existing_pid;
				}
				else
				{

					Local<_STRUCT_PROCESSUS_Cpcdos_OSx__> INSTANCE_STRUCT_PROCES;

					// Remplir la structure
					INSTANCE_STRUCT_PROCES.Nom = NomProcessus;	// Nom du processus
					INSTANCE_STRUCT_PROCES.PROC_ID_PARENT = Auth_PID;	// PID du processus parent (qui l'a cree)
					INSTANCE_STRUCT_PROCES.THREAD_ID_PARENT = Auth_TID;	// TID du thread parent (qui l'a cree)
					INSTANCE_STRUCT_PROCES.OS_ID = Auth_OS;	// ID de l'OS
					INSTANCE_STRUCT_PROCES.USER_ID = Auth_Utilisateur;	// ID de l'user

					// Creer le processus
					NumeroPID = static_cast<int32_t>(noyau().Creer_processus(INSTANCE_STRUCT_PROCES));

					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Le nouveau processus '", NomProcessus, "' est en execution avec 0 threads (KernelID:", Auth_Kernel, " OSID:", Auth_OS, " UserID:", Auth_Utilisateur, " PID:", NumeroPID, ")")
							: texte("[CpcdosC+] New process '", NomProcessus, "' is in execution with 0 threads (KernelID:", Auth_Kernel, " OSID:", Auth_OS, " UserID:", Auth_Utilisateur, " PID:", NumeroPID, ")"), dbg().Couleur_OK, DATE, RetourVAR.texte());
				}

				// Retourner le nouveau numero de PID
				journal(texte(NumeroPID), dbg().Couleur_OK, OBLIGATOIRE, RetourVAR.texte());
			}
		}

	}
}

// DEMARRER/  START/
// Commande pour demarrer un OS

void _CCP_CMD__::Cmd_Demarrer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" demarrer/                  Demarrer le ou les systeme(s) d'exploitation installe(s)");
		Chaine tmp2(" start/                     Starting installed operating system(s)");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'DEMARRER'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'entamer la premiere etape de demarrage d'un OS.");
			Mess_Aide += texte(CRLF, "   Les procedures de demarrage se different entre les OS.");
			Mess_Aide += texte(CRLF, "   Le loader execute en premier est le fichier 'OS/OS.CPC'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Il est possible de preciser le nom de l'OS si il y a plus d'un installe.");
			Mess_Aide += texte(CRLF, "   Si le nom est pas precise, Cpcdos demarrera le premier de la liste 'OS.LST'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Demarrer/");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Demarrer/ MonOS");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'START'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to launch the fist step for starting OS.");
			Mess_Aide += texte(CRLF, "   Starting process are different beetween OS.");
			Mess_Aide += texte(CRLF, "   The loader launch in first the file 'OS/OS.CPC'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   It's possible to define OS name to start if there are more that 1 installed.");
			Mess_Aide += texte(CRLF, "   If the name is not defined, Cpcdos will start the first of the list 'OS.LST'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Start/");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Start/ MyOS");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Tester la presence d'au moins 1 OS !
		if (noyau().get_NombreOSPresent() <= 0)
			journal(selon_langue("[CpcdosC+] Aucun systeme d'exploitation present.", "[CpcdosC+] Operating system not found."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		else
		{
			// Il y a au moins 1 OS present, on demarre le premier

			int32_t NumeroOS = 0;
			Chaine Retour;
			Chaine NomOS;
			Chaine PathOS;

			Param = Param.sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\t').sans_espaces_gauche('\t');

			// Tester la presence de L'OS
			if (Param.longueur() > 0)
			{
				// Il y a un nom d'OS precise
				NumeroOS = noyau().test_OSPresent(Chaine(Param));
			}
			else
			{
				// Si aucun nom precise, alors on recupere le PREMIER OS
				NumeroOS = 0;
			}

			// Si l'OS indique est non present
			if (NumeroOS < 0)
			{
				journal(en_francais()
					? texte("[CpcdosC+] Systeme d'exploitation '", Param, "' non present.")
					: texte("[CpcdosC+] Operating system '", Param, "' not found."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Recuperer les informations de l'OS
			Retour = noyau().get_OSPresent(NumeroOS);

			// Recuperer le nom de l'OS
			NomOS = Retour.milieu(1, Retour.cherche("PATH:") - 2);

			// Et son Path
			PathOS = Retour.milieu(Retour.cherche("PATH:") + 5);

			{
				sci().set_NombreOSenCours(sci().get_NombreOSenCours() + 1);

				ceder(_PAUSE_CRT + 200);	// Pause CRT CPinticore

				// On genere une nouvelle cle mais avec NumeroOS ce  va permettre par la
				// suite de separer les espaces memoires par OS
				_CLE_ = noyau().Generer_cle(Auth_Kernel, static_cast<uint32_t>(NumeroOS), Auth_Utilisateur, Auth_PID, Auth_TID);

				sci().set_OSid(NumeroOS);

				journal(en_francais()
					? texte("[CpcdosC+] Demarrage du systeme d'exploitation '", NomOS, "' [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
					: texte("[CpcdosC+] Starting operating system '", NomOS, "' [OS:", NumeroOS, " Parent ID 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

				Retour_CMD = texte("SWITCH:OS_ID=", NomOS);

				ccp().CpcdosCP_SHELL(texte("exe/ ", PathOS, "\\OS.CPC"), _CLE_, 5, 330, Chaine(RetourVAR));

				journal(en_francais()
					? texte("[CpcdosC+] Le systeme d'exploitation '", NomOS, "' finit de demarrer ! [ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
					: texte("[CpcdosC+] Operating system '", NomOS, "' finished loading ! [Parent ID 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

	}
}

// LOGIN/
// Commande pour se loger, creer, parametrer les comptes

void _CCP_CMD__::Cmd_Login()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" Login/                     Ouvrir, creer, modifier un compte utilisateur");
		Chaine tmp2(" Login/                     Open, create, modify an user account");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de gerer les compte utilisateurs de Cpcdos");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   * Les droits administrateur vous permet d'acces total du systeme, des commande et des autres comptes");
			Mess_Aide += texte(CRLF, "   * Les droits standard vous permet l'acces assez etendu sur le systeme a l'exception de certains");
			Mess_Aide += texte(CRLF, "     parametres..");
			Mess_Aide += texte(CRLF, "   * Les droits limites ne permet que d'executer les application et parametres, imposes par l'administrateur");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Si une action requiert les droits Administrateur, vous serez invite a entrer le mot de passe Admin");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples :");
			Mess_Aide += texte(CRLF, "   Se connecter tant que 'admin' (Sans mot de passe)");
			Mess_Aide += texte(CRLF, "    Login/ admin");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Se connecter tant que 'admin' (Avec mot de passe)");
			Mess_Aide += texte(CRLF, "    Login/ admin MonMotDePasse123");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Se deconnecter d'un compte ouvert");
			Mess_Aide += texte(CRLF, "    Login/ /fermer   ou   Login/ /deconnexion");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Verrouiller la session ouverte");
			Mess_Aide += texte(CRLF, "    Login/ /Verrouiller");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   (Previleges administrateur necessaire pour tout ce qui est en dessous)");
			Mess_Aide += texte(CRLF, "   Creer un compte utilisateur standard et sans mot de passe");
			Mess_Aide += texte(CRLF, "    Login/ /creer Florian    ou    Login/ /creer /std Florian");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Creer un compte utilisateur standard et avec mot de passe");
			Mess_Aide += texte(CRLF, "    Login/ /creer Florian MotDePasse123    ou    Login/ /creer /std Florian MotDePasse123");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Creer un compte utilisateur administrateur");
			Mess_Aide += texte(CRLF, "    Login/ /creer /admin Thomas");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Creer un compte utilisateur limite");
			Mess_Aide += texte(CRLF, "    Login/ /creer /lim Thomas");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to manage user accounts");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   * Administrator privileges allow you to access in system without restrictions.");
			Mess_Aide += texte(CRLF, "   * Standard privileges allow you to access in system with some restrictions.");
			Mess_Aide += texte(CRLF, "   * Limited privileges allow you to access in imposed application by Administrator");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   If an action want more privilege, you will be invited to type Admin password");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Examples :");
			Mess_Aide += texte(CRLF, "   Login as admin' (Without password)");
			Mess_Aide += texte(CRLF, "    Login/ admin");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Login as 'admin' (With password)");
			Mess_Aide += texte(CRLF, "    Login/ admin MyPassword123");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Login as 'toto' (With password)");
			Mess_Aide += texte(CRLF, "    Login/ toto MyPassword123");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Logout");
			Mess_Aide += texte(CRLF, "    Login/ /close   or   Login/ /logout");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Lock opened session");
			Mess_Aide += texte(CRLF, "    Login/ /lock");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   (Administrator privileges is expected for this commands)");
			Mess_Aide += texte(CRLF, "   Creer un compte utilisateur standard et sans mot de passe");
			Mess_Aide += texte(CRLF, "    Login/ /create Florian    ou    Login/ /create /std Florian");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Create a standard accound (With password)");
			Mess_Aide += texte(CRLF, "    Login/ /create Florian MyPassword123    ou    Login/ /create /std Florian MyPassword123");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Create a admin account");
			Mess_Aide += texte(CRLF, "    Login/ /creer /admin Thomas");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Create a limited account");
			Mess_Aide += texte(CRLF, "    Login/ /creer /lim Thomas");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		journal(" La commande LOGIN/ n'est pas disponible, je sais que c'est pressant autant quand t-on a envie d'aller pisser, mais .. patience mon p'tit Cpcdosien! ;-)", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

	}
}

// CMD/
// Commande pour executer une commande avec ou sans Parametres

void _CCP_CMD__::Cmd_Cmd()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" cmd/                       Executer une commande CpcdosC+ avec ou sans Parametres");
		Chaine tmp2(" cmd/                       Launch CpcdosC+ command with or without Parameters");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'executer une commande CpcdosC+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Elle est capable d'executer une commande dans un autre thread independant");
			Mess_Aide += texte(CRLF, "   ou un processus");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Parametres disponibles :");
			Mess_Aide += texte(CRLF, "   /thread       : Execute la commande dans un nouveau thread independant");
			Mess_Aide += texte(CRLF, "   /thread[MAX]  : Idem, mais avec une priorite MAXimale");
			Mess_Aide += texte(CRLF, "   /thread[ST+]  : Idem, mais avec une priorite superieur au STanDard");
			Mess_Aide += texte(CRLF, "   /thread[STD]  : Idem, mais avec une priorite STanDard (Meme effet que /thread)");
			Mess_Aide += texte(CRLF, "   /thread[MI+]  : Idem, mais avec une priorite superieur au MINimale");
			Mess_Aide += texte(CRLF, "   /thread[MIN]  : Idem, mais avec une priorite MINimale");
			Mess_Aide += texte(CRLF, "   /pid:123\t\t : Execute l'instruction dans le PID numero '123'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   cmd/ txt/ coucou!");
			Mess_Aide += texte(CRLF, "   cmd/ exe/ MonProgramme");
			Mess_Aide += texte(CRLF, "   cmd/ ping/ www.google.fr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Meme exemple un autre thread :");
			Mess_Aide += texte(CRLF, "   cmd/ /thread txt/ coucou!");
			Mess_Aide += texte(CRLF, "   cmd/ /thread exe/ MonProgramme");
			Mess_Aide += texte(CRLF, "   cmd/ /thread Ping/ www.google.fr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Meme exemple mais avec une priorite :");
			Mess_Aide += texte(CRLF, "   cmd/ /thread[MIN] txt/ coucou!");
			Mess_Aide += texte(CRLF, "   cmd/ /thread[STD] exe/ MonProgramme");
			Mess_Aide += texte(CRLF, "   cmd/ /thread[MAX] Ping/ www.google.fr");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Executer le thread du serveur dans un autre processus");
			Mess_Aide += texte(CRLF, "   existant (Exemple avec 123)");
			Mess_Aide += texte(CRLF, "   cmd/ /pid:123 serveur/ /tcp:2316");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Executer l'armorceur de l'OS dans un autre processus");
			Mess_Aide += texte(CRLF, "   cmd/ /pid:123 DEMARRER/");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Executer un fichier executable dans un autre processus");
			Mess_Aide += texte(CRLF, "   cmd/ /pid:123 exe/ MonFichier.cpc");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : exe/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to launch a CpcdosC+ command");
			Mess_Aide += texte(CRLF, "   This is able to launch in another threads or process");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Parametres disponibles :");
			Mess_Aide += texte(CRLF, "   /thread       : Launch command in another thread");
			Mess_Aide += texte(CRLF, "   /thread[MAX]  : Idem, but with MAXimal priority");
			Mess_Aide += texte(CRLF, "   /thread[ST+]  : Idem, but with more that STanDard priority");
			Mess_Aide += texte(CRLF, "   /thread[STD]  : Idem, but with STanDard priority (Same effect that /thread)");
			Mess_Aide += texte(CRLF, "   /thread[MI+]  : Idem, but with more that MINimal priority");
			Mess_Aide += texte(CRLF, "   /thread[MIN]  : Idem, but with MINimal priority");
			Mess_Aide += texte(CRLF, "   /pid:123\t\t : Execute instructions from the '123' process");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += texte(CRLF, "   cmd/ txt/ Hello!");
			Mess_Aide += texte(CRLF, "   cmd/ exe/ MyProgramme");
			Mess_Aide += texte(CRLF, "   cmd/ ping/ www.google.com");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Same example in another thread :");
			Mess_Aide += texte(CRLF, "   cmd/ /thread txt/ Hello!");
			Mess_Aide += texte(CRLF, "   cmd/ /thread exe/ MyProgramme");
			Mess_Aide += texte(CRLF, "   cmd/ /thread Ping/ www.google.com");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Same example but with priority :");
			Mess_Aide += texte(CRLF, "   cmd/ /thread[MIN] txt/ Hello!");
			Mess_Aide += texte(CRLF, "   cmd/ /thread[STD] exe/ MyProgramme");
			Mess_Aide += texte(CRLF, "   cmd/ /thread[MAX] Ping/ www.google.com");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Execute server thread in another existing process (Example with 123)");
			Mess_Aide += texte(CRLF, "   cmd/ /pid:123 server/ /tcp:2316");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Execute OS loader from another process");
			Mess_Aide += texte(CRLF, "   cmd/ /pid:123 Start/");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Execute executable file from another process");
			Mess_Aide += texte(CRLF, "   cmd/ /pid:123 exe/ MyFile.cpc");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : exe/ ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		int32_t PosParam1 = 0;
		int32_t PosParam2 = 0;
		int32_t PosParam3 = 0;
		int32_t PosParam4 = 0;
		int32_t PosParam5 = 0;
		int32_t PosParam6 = 0;
		int32_t Thread_MaxStdMin = 0;

		double KEY_ByPrevioudPID = 0;

		int32_t NumeroPID_cmd = 0;
		Chaine NomProcessus_cmd;
		if (Param.majuscules().cherche("/PID") > 0)
		{
			NumeroPID_cmd = arrondi(Param.milieu(Param.majuscules().cherche("/PID") + 5).valeur());
			Param = texte(Param.milieu(1, Param.majuscules().cherche("/PID") - 1), Param.milieu(Param.cherche(" ", Param.majuscules().cherche("/PID")) + 1));

			KEY_ByPrevioudPID = _CLE_;
			// Redonner et regenerer les nouvelle infos du nouveau processus
			Auth_PID = static_cast<uint32_t>(NumeroPID_cmd);
			_CLE_ = noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
		}

		if (NumeroPID_cmd > 0)
		{
			NomProcessus_cmd = noyau().get_Nom_Processus(static_cast<uint32_t>(NumeroPID_cmd));
			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Definition du processus cible sur '", NomProcessus_cmd, "' PID:", NumeroPID_cmd)
					: texte("[CpcdosC+] Definition host process on '", NomProcessus_cmd, "' PID:", NumeroPID_cmd), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

		PosParam1 = Param.majuscules().cherche("/THREAD ");	// 0
		PosParam2 = Param.majuscules().cherche("/THREAD[MIN] ");	// 1
		PosParam3 = Param.majuscules().cherche("/THREAD[MI+] ");	// 1
		PosParam4 = Param.majuscules().cherche("/THREAD[STD] ");	// 2
		PosParam5 = Param.majuscules().cherche("/THREAD[ST+] ");	// 2
		PosParam6 = Param.majuscules().cherche("/THREAD[MAX] ");	// 3

		if (PosParam1 > 0)
		{
			Param = Param.milieu(PosParam1 + 8);
			Thread_MaxStdMin = 2;	// Standard
		}
		else if (PosParam2 > 0)
		{
			Param = Param.milieu(PosParam2 + 13);
			Thread_MaxStdMin = 1;	// Minimum
		}
		else if (PosParam3 > 0)
		{
			Param = Param.milieu(PosParam3 + 13);
			Thread_MaxStdMin = 2;	// Minimum +
		}
		else if (PosParam4 > 0)
		{
			Param = Param.milieu(PosParam4 + 13);
			Thread_MaxStdMin = 3;	// Standard
		}
		else if (PosParam5 > 0)
		{
			Param = Param.milieu(PosParam4 + 13);
			Thread_MaxStdMin = 4;	// Standard+
		}
		else if (PosParam6 > 0)
		{
			Param = Param.milieu(PosParam4 + 13);
			Thread_MaxStdMin = 5;	// Maximum
		}
		else
			Thread_MaxStdMin = 0;	// pas de thread

		// Verifier s'il y a une execution interactive d'une fonction
		// Car si elle est executee dans un autre thread il ne trouvera jamais la fonction
		// Du coup il faut re-preciser le fichier source
		if (Param.majuscules().cherche("/F:") > 0 && Param.majuscules().cherche("(") > Param.majuscules().cherche("/F:") && Param.majuscules().cherche(")") > Param.majuscules().cherche("("))
		{
			Chaine NomFichier_correction;

			if (KEY_ByPrevioudPID > 0)
			{
				// Si on a utilise /PID /THREAD
				NomFichier_correction = ccp().CCP_Lire_Variable("_EXE_PATH_", 2, KEY_ByPrevioudPID).majuscules();
			}
			else
			{
				// Si on a utilise uniquement /THREAD
				NomFichier_correction = ccp().CCP_Lire_Variable("_EXE_PATH_", 2, _CLE_).majuscules();
			}

			Param = texte("EXE/ ", NomFichier_correction, " /FN:", Param.milieu(Param.cherche("/F:") + 3), ") ->");
			Param = texte(Param.milieu(1, Param.cherche(") ->") - 1), "->", _CLE_);

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Fonction detectee! Correction des arguments d'entres : ", Param)
					: texte("[CpcdosC+] Function detected! Entry arguments correction : ", Param), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

		if (Thread_MaxStdMin == 0)	// Execution normal, sur le meme thread
		{
			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] DEBUT Execution interactive de la commande ", Param)
					: "[CpcdosC+] BEGIN Interactive command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			// Execution de la commande
			ccp().CpcdosCP_SHELL(Chaine(Param), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] FIN de l'execution interactive de la commande ", Param)
					: "[CpcdosC+] END interactive command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			return;
		}
		if (Thread_MaxStdMin > 0)
		{
			if (debogage())
				journal(selon_langue("Kernel > Creation d'un processus d'execution asynchrome CCP...", "Kernel > Creating asynchrome execution CCP process..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			// Si > 0 Alors c'est qu'on doit creer un nouveau thread
			{
				uint32_t TidRetour = 0;
				// Creer une instance de _STRUCT_THREAD_Cpcdos_OSx__, remplir le donnees
				Local<_STRUCT_THREAD_Cpcdos_OSx__> INSTANCE_STRUCT_THREAD;
				INSTANCE_STRUCT_THREAD.Nom = texte("_CPCDOSCP_ASYNC_", _CLE_, "~", noyau().get_id_PID(_CLE_));
				INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(Shell_THREAD);	// PTR
				INSTANCE_STRUCT_THREAD.PROC_ID = Auth_PID;	// PID uint
				INSTANCE_STRUCT_THREAD.OS_ID = Auth_OS;	// ID de l'OS
				INSTANCE_STRUCT_THREAD.USER_ID = Auth_Utilisateur;	// ID de l'user
				INSTANCE_STRUCT_THREAD.KERNEL_ID = Auth_Kernel;	// ID du kernel

				INSTANCE_STRUCT_THREAD.ARG_1 = argument(Param);
				INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;	// CLE
				INSTANCE_STRUCT_THREAD.ARG_3 = reinterpret_cast<void*>(NIVEAU_CCP);
				INSTANCE_STRUCT_THREAD.ARG_4 = reinterpret_cast<void*>(Param_1);
				INSTANCE_STRUCT_THREAD.ARG_5 = argument(Param_2);

				// ' 25-01-2017 A FAIRE : Gerer les priorites
				if (Thread_MaxStdMin == 1)	// Execution dans un thread de priorite minimale
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] DEBUT Execution multi-thread de priorite minimale de la commande ", Param)
							: "[CpcdosC+] BEGIN Minimal priority multi-thread command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_TRES_FAIBLE;

					// on cree le nouveau thread
					TidRetour = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}
				else if (Thread_MaxStdMin == 2)	// Execution dans un thread de priorite minimale+
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] DEBUT Execution multi-thread de priorite normale de la commande ", Param)
							: "[CpcdosC+] BEGIN Normal priority multi-thread command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_FAIBLE;

					// on cree le nouveau thread
					TidRetour = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}
				else if (Thread_MaxStdMin == 3)	// Execution dans un thread de priorite normale
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] DEBUT Execution multi-thread de priorite normale de la commande ", Param)
							: "[CpcdosC+] BEGIN Normal priority multi-thread command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_MOYENNE;

					// on cree le nouveau thread
					TidRetour = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}
				else if (Thread_MaxStdMin == 4)	// Execution dans un thread de priorite normale
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] DEBUT Execution multi-thread de priorite normale de la commande ", Param)
							: "[CpcdosC+] BEGIN Normal priority multi-thread command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_MOYENNE;

					// on cree le nouveau thread
					TidRetour = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}
				else if (Thread_MaxStdMin == 5)	// Execution dans un thread de priorite normale+
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] DEBUT Execution multi-thread de haute priorite de la commande ", Param)
							: "[CpcdosC+] BEGIN Hight priority multi-thread command execution ", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_ASSEZ_HAUTE;

					TidRetour = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}

				if (TidRetour != 0)
				{
					// on cree le nouveau thread

					journal(texte(TidRetour), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
				else
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] ERREUR TID nulle, le thread '", INSTANCE_STRUCT_THREAD.Nom, "' n'a pas pu etre cree")
							: texte("[CpcdosC+] ERROR TID is null, thread '", INSTANCE_STRUCT_THREAD.Nom, "' can't be created "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				}
			}
		}

	}
}

// DOS/
// Commande pour executer une application DOS

void _CCP_CMD__::Cmd_Dos()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" dos/                       Lancer un fichier/une commande DOS");
		Chaine tmp2(" dos/                       Launch a DOS file/Command");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'executer un fichier ou une commande DOS");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   DOS/ EDIT.COM");
			Mess_Aide += texte(CRLF, "   DOS/ Echo Coucou");
			Mess_Aide += texte(CRLF, "   DOS/ MonProg.bat");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to launch a DOS command or file.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Simple example:");
			Mess_Aide += texte(CRLF, "   DOS/ EDIT.COM");
			Mess_Aide += texte(CRLF, "   DOS/ Echo Coucou");
			Mess_Aide += texte(CRLF, "   DOS/ MonProg.bat");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		ccp().CpcdosCP_SHELL("/F:Before_DOS()", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
		commande_dos(Param);
		ccp().CpcdosCP_SHELL("/F:After_DOS()", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));

	}
}
