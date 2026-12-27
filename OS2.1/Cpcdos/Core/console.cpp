#include "noyau.h"

// Contient les declarations, structures et variables concernant
// la console Cpcdos/Cpinticore

// Par Sebastien FAVIER
// Reecriture le 13/10/2016
// Mise a jour le 16/10/2018

// 16-10-2018	: Adaptation 2.1 beta 1.1
// 22-01-2018	: AJOUT de GetTouche() /Reecriture pour adaptation du FIX/ /Q et /ATOUCHE
// 14-14-2017	: AJOUT du support multi-OS
// 30-03-2017	: Ajout des statistiques de la carte reseau (Activite %, envoie, recu)
// 22-02-2017	: Adaptation de la console TELNET (Touche ENTRE) OK
// 20-02-2017	: Support console TELNET OK
// 14-02-2017	: Adaptation de la console pour le reseau + historique et completions

int32_t THREAD__MAIN_Console(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	return noyau().CONSOLE_INSTANCE.MAIN_Console(thread_struct);
}

int32_t _CONSOLE_Cpcdos_OSx__::MAIN_Console(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	// Cette procedure a executer dans un nouveau thread permet d'interpreter les commandes via une console " > "

	// **** Recuperer les informations du thread / processus ****
	uint32_t _PID = thread_struct.PROC_ID;
	uint32_t _TID = thread_struct.THREAD_ID;
	uint32_t _OSID = thread_struct.OS_ID;

	// **** Recuperer les arguments d'entre ****

	uint32_t _ARG_2 = reinterpret_cast<uint32_t>(thread_struct.ARG_2);	// ID buffer
	int32_t _ARG_3 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_3));	// Type d'entre (question, touche)
	int32_t _ARG_4 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_4));	// Type admin (ADMIN / TELNET)
	int32_t _ARG_5 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_5));

	bool EN_VIE = true;
	bool Donnees_COM = false;
	bool TexteBox_Focus = false;

	int32_t NumeroOS = static_cast<int32_t>(_OSID);

	int32_t NB_Affiche_HautConsole = 0;

	uint32_t Etat_Thread = 0;

	double CLE = noyau().Generer_cle(noyau().get_id_kernel(), static_cast<uint32_t>(NumeroOS), noyau().get_id_Utilisateur(), _PID, _TID);
	Chaine Retour_CCP;
	Chaine Touche_inkey;

	Chaine Donnees;
	Chaine RetourCCP;
	uint32_t tmp1 = noyau()._TAILLE_MAX_BUFFER_UNIVERSEL;
	char* PTR_DONNEES = systeme().AllouerString_0(tmp1);

	double _CLE_ = 0;

	// Que ca ne soit pas une question ou attente d'une touche

	// Une demande d'adminsitration a distance
	if (_ARG_4 == noyau()._SRV_TCP_CCP || _ARG_4 == noyau()._SRV_TCP_TELNET)
	{
		noyau().RESEAU_INSTANCE.Serveur_TCP_CPCDOS_PORT[0] = 0;
		noyau().RESEAU_INSTANCE.Serveur_TCP_CPCDOS_MODE[0] = 0;
	}
	else
	{
		int32_t SCR_MODE = 0;

		RetourCCP.vider();	// Retour debug normal

		ceder(500000);

		// Generer une cle
		_CLE_ = noyau().Generer_cle(noyau().get_id_kernel(), static_cast<uint32_t>(NumeroOS), noyau().get_id_Utilisateur(), _PID, _TID);

		// IF NOT CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_ResolutionMode() = -1 Then
		SCR_MODE = arrondi(ccp().CCP_Lire_Variable("SCR_MODE", 4, _CLE_).valeur());

		ceder(1000);

		// Resolution en mode console
		systeme().set_Resolution(SCR_MODE);
	}

	while (EN_VIE)
	{

		// Recuperer les touches en mode graphique

		// Liberer le CPU
		ceder(10000);	// 10 ms

		// Si un textebox est FOCUS, toute les entrees INKEY vont dedans
		if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBox)
		{
			if (!sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].PROP_TYPE.Reduit)
				TexteBox_Focus = true;
			else
				TexteBox_Focus = false;
		}
		else
			TexteBox_Focus = false;

		// Mettre a jour le cycle CPU
		// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_update_cycle_cpu()

		// Verifier l'etat du thread declare dans CPinti Core
		Etat_Thread = cpinti::gestionnaire_tache::cpinti_etat_thread(1, thread_struct.PROC_ID, thread_struct.THREAD_ID);
		if (Etat_Thread == noyau().__EN_ARRET)	// Arreter le thread
			EN_VIE = false;
		if (Etat_Thread == noyau().__EN_PAUSE)	// Mettre en pause/Sauter le code
			continue;
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
			continue;
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{
			{
				// ********* DEBUT CODE DU THREAD EN COURS D'EXECUTION *********

				// Pour le moment, utiliser Inkey et apres utiliser l'irq 1

				if (_ARG_3 == 2 || _ARG_3 == 1)	// 2 Question 1 touche
				{

					if (!FIXQuestion.vide() && FIXQuestion_TOCK == 0)
					{
						// Prevenir que cette instance de question a ete prise par cette instance de thread de la console
						// ca evite que 2 instances de console s'interferent entre eux lors de la question
						FIXQuestion_TOCK = _TID;

						// Positionner le curseur Y, X
						placer_curseur(_ARG_5, _ARG_4);
					}
				}

				Donnees_COM = false;
				// Verifier s'il y a des donnees dans le port COM
				for (int32_t Boucle_COM = 1; Boucle_COM <= 4; Boucle_COM++)
				{
					if (systeme().COM_INSTANCE[Boucle_COM].Port_COM_KeyID == 1)
					{

						// On recupere les donnees
						Touche_inkey = com_lire(Boucle_COM);

						if (!Touche_inkey.vide())
							Donnees_COM = true;

						break;
					}
				}

				// Verifier si on est en console normal ou en console a distance
				if (_ARG_4 != noyau()._SRV_TCP_CCP)
				{
					if (_ARG_4 != noyau()._SRV_TCP_TELNET)
					{

						if (!sci().GUI_Exec || !sci().GUI_Mode)
						{
							// Graphique N'EST pas en cours d'execution

							if (!Donnees_COM && !HOOK_Console)
							{
								if (!TexteBox_Focus)
									Touche_inkey = Lire_Touche();
							}

							if (noyau().CONSOLE_INSTANCE.CPinti_MENU)
							{
								// Reduire le nombre de visites pour optimiser ;)
								NB_Affiche_HautConsole++;
								if (NB_Affiche_HautConsole > 16)
								{
									Haut_Console();
									NB_Affiche_HautConsole = 0;
								}
							}
						}
						else
						{

							// Si en mode graphique, on recupere rien

							// DEBUG("  P1.1 ", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")

							// Touche F10 (console)
							if (!Donnees_COM)
							{
								if (!TexteBox_Focus)
									Touche_inkey = Lire_Touche();
							}

							// Touche CTRL + PrintScreen - Capture d'ecran
							if (Touche_inkey == "\020")
							{
								if (sci().GUI_Exec && sci().GUI_Mode)
									noyau().Screenshot(_CLE_);
							}

							// ALT + F4 - Fermer une fenetre
							if (Touche_inkey == "\377" "k")
							{

								int32_t index_fenetre = sci().Fenetre_FOCUS(0);
								Chaine Nom_fenetre(sci().INST_INIT_GUI.GUI__FENETRE[index_fenetre].Identification_Objet.Nom);
								int32_t Handle_fenetre = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__FENETRE[index_fenetre].Identification_Objet.Handle);

								if (sci().INST_INIT_GUI.GUI__FENETRE[index_fenetre].PROP_TYPE.Fermable)
								{
									journal(en_francais()
										? texte("[SHELL] Fermeture fenetre (", index_fenetre, ") '", Nom_fenetre, "' handle:", Handle_fenetre, " depuis ALT+F4")
										: texte("[SHELL] Closing window (", index_fenetre, ") '", Nom_fenetre, "' handle:", Handle_fenetre, " from ALT+F4 user key"), dbg().Couleur_Action, DATE | OBLIGATOIRE);

									ccp().CpcdosCP_SHELL(texte("close/ /handle ", Handle_fenetre), _CLE_, 3, 0, "");
								}
								else
									journal(en_francais()
										? texte("[SHELL] Fermeture fenetre INTERDITE (", index_fenetre, ") '", Nom_fenetre, "' handle:", Handle_fenetre, " depuis ALT+F4")
										: texte("[SHELL] FORBIDDEN closing window (", index_fenetre, ") '", Nom_fenetre, "' handle:", Handle_fenetre, " from ALT+F4 user key"), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
							}

							// Gestionnaire de taches
							if (Touche_inkey == "\377" "\243")
							{
								journal("[SHELL] Opening task manager from user input", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);

								ccp().CpcdosCP_SHELL("cmd/ /F:display_taskmgr()", CLE, 2, 0, "");
							}

							// F9 (Temporaire !)
							if (Touche_inkey == "\377" "C")
							{
								// Si le mode graphique est execute

								uint32_t Auth_Kernel = noyau().get_id_kernel(_CLE_);
								uint32_t Auth_Utilisateur = noyau().get_id_Utilisateur(_CLE_);
								uint32_t Auth_PID = noyau().get_id_PID(_CLE_);
								uint32_t Auth_TID = noyau().get_id_TID(_CLE_);

								double _CLE_krnl_ = noyau().Generer_cle(Auth_Kernel, static_cast<uint32_t>(NumeroOS), Auth_Utilisateur, Auth_PID, Auth_TID);

								ccp().CpcdosCP_SHELL(texte("exe/ ", ccp().CCP_Lire_Variable("CPC_GUI.CONSOLE", 4, _CLE_krnl_)), _CLE_krnl_, 4, 0, "");
							}

							// F10
							if (Touche_inkey == "\377" "D")
							{
								// Si le mode graphique est execute

								int32_t SCR_MODE = arrondi(ccp().CCP_Lire_Variable("SCR_MODE", 4, _CLE_).valeur());

								// Resolution en mode console
								systeme().set_Resolution(SCR_MODE);
								// Else
								// if TexteBox_Focus = false Then CPCDOS_INSTANCE.SYSTEME_INSTANCE.Touche_Inkey = Touche_Inkey
							}

							Touche_inkey.vider();
						}
					}
					else
					{

						// Si le mode telnet est active alors on cumule les touches presses
						cpinti::cpinti_GEST_BUFF_c(_ARG_2, noyau()._STACK_EXTRACT_POUR_CPCDOS, PTR_DONNEES);

						Touche_inkey.vider();

						if (Chaine(PTR_DONNEES) != "#DECO")
						{
							Touche_inkey = PTR_DONNEES;

							// Remplir le buffer de 0
							if (Touche_inkey.longueur() > 0)
								strcpy(PTR_DONNEES, repeter(noyau()._TAILLE_MAX_BUFFER_UNIVERSEL, '\000').texte());

							if (Touche_inkey.longueur() > 5)
							{
								// Configurer le retour de debug
								RetourCCP = texte("#ROOT__CCP:", _ARG_2, ">", Touche_inkey.milieu(1, Touche_inkey.cherche("=") - 1));

								Touche_inkey = Touche_inkey.milieu(Touche_inkey.cherche("=") + 1);	// Recuperer seulement la touche
							}
						}
					}

					if (!Touche_inkey.vide())
						Entre_ligne(Touche_inkey, RetourCCP);
				}
				else
				{
					// *** CONSOLE A DISTANCE ***

					// Recuperer le contenu du buffer
					cpinti::cpinti_GEST_BUFF_c(_ARG_2, noyau()._STACK_EXTRACT_POUR_CPCDOS, PTR_DONNEES);

					Donnees.vider();
					Donnees = PTR_DONNEES;

					// Remplir le buffer de 0
					strcpy(PTR_DONNEES, repeter(noyau()._TAILLE_MAX_BUFFER_UNIVERSEL, '\000').texte());

					// Corriger probleme que les caracteres en dessosu de 3 s'nevoie
					// ou les txt/ %toto% afafafa s'envoie pas non plus

					if (Donnees.longueur() > 5)
					{

						// Configurer le retour de debug
						RetourCCP = texte("#ROOT__CCP:", _ARG_2, ">", Donnees.milieu(1, Donnees.cherche("]:")));

						// Recuperer la commande CpcdosC+
						Buffer_commande = Donnees.milieu(Donnees.cherche("]:") + 2);

						// Simuler la touche entre
						Entrer_exec_cmd = true;
					}
				}

				if (Modifie && !HOOK_Console && Mode_Texte())
				{

					// Rappeler une commande de l'historique
					if (Navig_historique)
					{
						Navig_historique = false;
						Buffer_commande = Historique[Historique_navig];
						Curseur_Pos = Buffer_commande.longueur();
					}

					// La ligne et son curseur, sauf si la commande est validee
					if (!Entrer_exec_cmd)
						Afficher_Saisie(" > ", 1);

					// On remet a l'etat non modifie
					Modifie = false;
				}

				// Clignotement, uniquement pour la console locale
				if (!HOOK_Console && _ARG_4 != noyau()._SRV_TCP_CCP && _ARG_4 != noyau()._SRV_TCP_TELNET)
					Clignoter_Curseur();

				entrer_section_critique();

				// Si l'utilisateur presse la touche ENTRE
				if (Entrer_exec_cmd && !HOOK_Console)
				{

					// On le redesactive bien sinon ca tourne en boucle..
					Entrer_exec_cmd = false;

					// Verifier qu'il y a minimum 3 caracteres
					if (Buffer_commande.longueur() > 2)
					{

						sortir_section_critique();

						// Pas de curseur pendant l'execution
						Cacher_Curseur();

						// La touche entre a ete presse, on execute la commande
						Retour_CCP = ccp().CpcdosCP_SHELL(Chaine(Buffer_commande), CLE, Niveau, 330, Chaine(RetourCCP));

						entrer_section_critique();

						// Si on valide la commande, on vide le buffer
						Buffer_commande.vider();
						Curseur_Pos = 0;

						// **** Gerer les retours du moteurs ****

						// Changer le niveau si le moteur en a fait la demande
						if (Retour_CCP == "FIX_NIVEAU1")
							Niveau = 1;
						if (Retour_CCP == "FIX_NIVEAU2")
							Niveau = 2;
						if (Retour_CCP == "FIX_NIVEAU3")
							Niveau = 3;
						if (Retour_CCP == "FIX_NIVEAU4")
							Niveau = 4;
						if (Retour_CCP == "FIX_NIVEAU5")
							Niveau = 5;

						// Les conditions
						if (Retour_CCP == "SI:FAUX" || Retour_CCP == "SI:SINON")
						{
							if (en_francais())
								journal("FAUX", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourCCP.texte());
							else
								journal("FALSE", dbg().Couleur_VALIDATION, OBLIGATOIRE, RetourCCP.texte());
						}

						// Les fonctions
						if (Retour_CCP == "FONCTION:" || Retour_CCP == "FONCTION-RETOUR:")
						{
							Chaine Affichage = Retour_CCP.milieu(Retour_CCP.cherche(":") + 1);
							if (Affichage.longueur() > 0)
								journal(Affichage, dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourCCP.texte());

							// if CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							// DEBUG("Cette version ne peut interpreter les fonctions. Pour le moment ;-)", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Avertissement, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
							// else
							// DEBUG("This version can't interpret functions. For the moment ;-)", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Validation, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
							// End if
						}

						// L'interface graphique
						if (Retour_CCP == "IUG:")
						{
							if (en_francais())
								journal("Cette version ne peut interpreter les proprietes graphiques. Pour le moment ;-)", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourCCP.texte());
							else
								journal("This version can't interpret graphic properties. For the moment ;-)", dbg().Couleur_VALIDATION, OBLIGATOIRE, RetourCCP.texte());
						}

						if (Retour_CCP.cherche("SWITCH:OS_ID=") > 0)
						{
							Chaine tmpNomOS = Retour_CCP.milieu(Retour_CCP.cherche("SWITCH:OS_ID=") + 13).sans_espaces_droite().sans_espaces_gauche();
							int32_t NumeroOS_tmp = noyau().test_OSPresent(Chaine(tmpNomOS));
							Chaine Ancien_OS = noyau().get_OSPresent(NumeroOS);

							if (Ancien_OS.vide())
								Ancien_OS = "<null>";

							if (NumeroOS_tmp > -1)
							{

								journal(en_francais()
									? texte("[SHELL] Switch de '", Ancien_OS, "' (OSID:", NumeroOS, ") a '", tmpNomOS, "' (OSID:", NumeroOS_tmp, ")")
									: texte("[SHELL] Switching from ", Ancien_OS, " (OSID:", NumeroOS, ") OSID:", NumeroOS, " to '", tmpNomOS, "' (OSID:", NumeroOS_tmp, ")"), dbg().Couleur_Action, OBLIGATOIRE, RetourCCP.texte());

								NumeroOS = NumeroOS_tmp;
								_OSID = static_cast<uint32_t>(NumeroOS_tmp);
								_CLE_ = noyau().Generer_cle(noyau().get_id_kernel(), static_cast<uint32_t>(NumeroOS), noyau().get_id_Utilisateur(), _PID, _TID);
								CLE = _CLE_;

								// Et definit le OS id sans le SCI
								sci().set_OSid(NumeroOS);

								journal(en_francais()
									? texte("[SHELL] Nouvelle CleID:", _CLE_, " [0x", Chaine::hexa(_CLE_, 8), "]")
									: texte("[SHELL] New KeyID:", _CLE_, " [0x", Chaine::hexa(_CLE_, 8), "]"), dbg().Couleur_VALIDATION, OBLIGATOIRE, RetourCCP.texte());
							}
							else
								journal(en_francais()
									? texte("[CpcdosC+] Systeme d'exploitation '", tmpNomOS, "' non present.")
									: texte("[CpcdosC+] Operating system '", tmpNomOS, "' not found."), dbg().Couleur_ERREUR, OBLIGATOIRE, RetourCCP.texte());
						}

						if (_ARG_4 == noyau()._SRV_TCP_TELNET)
							journal(" CPCDOS: admin > ", Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_TELNET, RetourCCP.texte() });
					}
					else
					{
						// Rien a executer
						Buffer_commande.vider();
						Curseur_Pos = 0;
					}

					// Afficher une nouvelle invite, sous le resultat de la commande
					if (_ARG_4 != noyau()._SRV_TCP_CCP && _ARG_4 != noyau()._SRV_TCP_TELNET)
					{
						if (Mode_Texte())
						{
							if (curseur_colonne() > 1)
								journal("", Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CONS, "" });
						}
						Saisie_Taille = 0;
						Modifie = true;
					}
				}

				if (Tab_commandes && !HOOK_Console)
				{
					// La touche TAB a ete pressee

					int32_t Saut_crlf = -1;
					int32_t Nombre_CMD = 0;
					int32_t Taille_caracteres_user = Buffer_commande.longueur();
					Chaine Liste_CMD;

					Tab_commandes = false;

					// Recuperer la liste des commandes commencant par ce que l'utilisateur a tape
					for (int32_t Boucle = 1; Boucle <= ccp()._MAX_CMD_CCP; Boucle++)
					{

						if (en_francais())	// Syntaxe francaise
						{
							if (!ccp().Liste_CMD_FR[Boucle].vide())
							{
								// Si les premiers caracteres correspond a une commande, on l'ajoute dans la liste!
								if (ccp().Liste_CMD_FR[Boucle].milieu(1, Taille_caracteres_user).majuscules() == Buffer_commande.milieu(1, Taille_caracteres_user).majuscules())
								{
									Saut_crlf++;
									Nombre_CMD++;

									// Au bout de la 6eme commande, on revient a la ligne
									if (Saut_crlf >= 4)
									{
										Liste_CMD += CRLF;
										Saut_crlf = 0;
									}

									// Accumuler la liste des commandes
									if (ccp().Liste_CMD_FR[Boucle].longueur() > 7)
										Liste_CMD += texte(ccp().Liste_CMD_FR[Boucle], TOUCHE_TAB);
									else
										Liste_CMD += texte(ccp().Liste_CMD_FR[Boucle], TOUCHE_TAB, TOUCHE_TAB);
								}
							}
						}
						else	// Syntaxe Anglaise
						{

							if (!ccp().Liste_CMD_EN[Boucle].vide())
							{
								// Si les premiers caracteres correspond a une commande, on l'ajoute dans la liste!
								if (ccp().Liste_CMD_EN[Boucle].milieu(1, Taille_caracteres_user).majuscules() == Buffer_commande.milieu(1, Taille_caracteres_user).majuscules())
								{
									Saut_crlf++;
									Nombre_CMD++;

									// Au bout de la 6eme commande, on revient a la ligne
									if (Saut_crlf >= 4)
									{
										Liste_CMD += CRLF;
										Saut_crlf = 0;
									}

									// Accumuler la liste des commandes
									if (ccp().Liste_CMD_FR[Boucle].longueur() > 7)
										Liste_CMD += texte(ccp().Liste_CMD_EN[Boucle], TOUCHE_TAB);
									else
										Liste_CMD += texte(ccp().Liste_CMD_EN[Boucle], TOUCHE_TAB, TOUCHE_TAB);
								}
							}
						}
					}

					// S'il y a que 1 commande trouvee, alors on la complete sur la ligne
					if (Nombre_CMD == 1)
					{
						Buffer_commande = texte(Liste_CMD.sans_espaces_droite('\t'), " ");
						Curseur_Pos = Buffer_commande.longueur();
					}
					else if (Nombre_CMD > 1)
					{
						// Autrement on affiche les possibilites

						// Recuperer les anciennes positions
						int32_t PosY = curseur_ligne();

						placer_curseur(PosY, 1);
						journal(texte(repeter(Buffer_commande.longueur(), ' '), "     "), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CONS, "" });

						if (en_francais())	// Syntaxe francaise
						{
							// Afficher la liste sur l'ecran
							journal(texte(" ** Syntaxes FR disponibles ** ", CRLF, Liste_CMD), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CONS, "" });
						}
						else
						{
							// Afficher la liste sur l'ecran
							journal(texte(" ** Avaiable EN syntax ** ", CRLF, Liste_CMD), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CONS, "" });
						}
					}

					// Remettre la cmd sur l'ecran
					Modifie = true;
				}

				sortir_section_critique();
				// ********* F I N  *********

			}
		}
	}

	return noyau().__THREAD_OK;
}

void _CONSOLE_Cpcdos_OSx__::Entre_ligne(const Chaine& Saisie, const Chaine& RetourCCP)
{
	// Cette procedure recurentielle permet de stocker temporairement
	// les caracteres que l'utilisateur tape dans la console LC

	Chaine Touche(Saisie);

	if (Touche.milieu(1, 1).code() == 91)
	{
		// FLeche du haut COM
		if (Touche.milieu(2).code() == 65)
			Touche = "\377" "H";

		// Fleche du bas COM
		if (Touche.milieu(2).code() == 66)
			Touche = "\377" "P";

		// Fleches droite, gauche, debut et fin COM
		if (Touche.milieu(2).code() == 67)
			Touche = systeme().KEY_RIGHT;
		if (Touche.milieu(2).code() == 68)
			Touche = systeme().KEY_LEFT;
	}

	// Le buffer a pu etre remplace entre deux touches
	if (Curseur_Pos > Buffer_commande.longueur())
		Curseur_Pos = Buffer_commande.longueur();
	if (Curseur_Pos < 0)
		Curseur_Pos = 0;

	// Touche entre COM
	if (Touche.milieu(1, 1).code() == 255 && Touche.milieu(2).code() == 0)
		Touche = CRLF;

	if (Touche.milieu(1, 1).code() == 255)	// Touche speciaux TAB,F1..F12 Haut,Bas,PageNext,Prev...
	{

		// Deplacer le curseur dans la ligne, ou supprimer le caractere qu'il designe
		int32_t Pos_Avant = Curseur_Pos;

		if (Touche == systeme().KEY_LEFT && Curseur_Pos > 0)
			Curseur_Pos--;
		if (Touche == systeme().KEY_RIGHT && Curseur_Pos < Buffer_commande.longueur())
			Curseur_Pos++;
		if (Touche == systeme().KEY_BEGIN)
			Curseur_Pos = 0;
		if (Touche == systeme().KEY_END)
			Curseur_Pos = Buffer_commande.longueur();
		if (Touche == systeme().KEY_DEL && Curseur_Pos < Buffer_commande.longueur())
		{
			Buffer_commande = texte(Buffer_commande.gauche(Curseur_Pos), Buffer_commande.milieu(Curseur_Pos + 2));
			Modifie = true;
		}
		if (Curseur_Pos != Pos_Avant)
			Modifie = true;

		// Pas d'historique pendant une question
		if (HOOK_Console)
			return;

		// Touche BAS "{255}P"
		if (Touche.milieu(2).code() == 80)
		{
			// Naviguer dans l'historique des commandes

			Historique_navig++;
			if (Historique_navig >= _MAX_Historique)
				Historique_navig = 0;

			if (!Historique[Historique_navig].vide())	// Si c'est pas vide
			{
				// On efface toute la commande
				Buffer_commande = repeter(Buffer_commande.longueur(), ' ');

				Navig_historique = true;
				Modifie = true;
			}
			else
			{
				// Si c'est vide, on revient sur la precedente
				Historique_navig--;
				if (Historique_navig <= 0)
					Historique_navig = _MAX_Historique;
			}
			return;
		}
		else if (Touche.milieu(2).code() == 72)
		{
			// Touche HAUT "{255}H"
			// Naviguer dans l'historique des commandes

			Historique_navig--;
			if (Historique_navig <= 0)
				Historique_navig = _MAX_Historique;

			if (!Historique[Historique_navig].vide())	// Si c'est pas vide
			{
				// On efface toute la commande
				Buffer_commande = repeter(Buffer_commande.longueur(), ' ');

				Navig_historique = true;
				Modifie = true;
			}
			else
			{
				// Si c'est vide on reviens sur la precedente
				Historique_navig++;
				if (Historique_navig >= _MAX_Historique)
					Historique_navig = 0;
			}
			return;
		}

		return;
	}
	else if (Touche.code() == 27)
	{
		// Touche ECHAP
		// Effacer la ligne
		Buffer_commande.vider();
		Curseur_Pos = 0;
		Modifie = true;

		return;
	}
	else if (((((Touche.code() == 13 || Touche.code() == 10) || Touche.milieu(Touche.longueur() - 1) == CRLF) || Touche.milieu(Touche.longueur(), 1).code() == 13) || Touche.milieu(Touche.longueur(), 1).code() == 10) || Touche.code() == 255)
	{
		// Touche ENTREE Stype TELNET/Mac/Unix Windows NT

		// S'il y a plus de 1 caractere alors on cumule dabord et on valide!
		if (Touche.longueur() > 1)
		{
			// Enlever d'eventuels retour chariot en fin de ligne
			Touche = Touche.sans_espaces_droite('\n');
			Touche = Touche.sans_espaces_droite('\r');

			// S'il y avait bien autre chose que la touche entre
			if (Touche.longueur() > 1)
			{
				Modifie = true;
				Buffer_commande += Touche;
			}
		}

		journal("", Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_CONS, RetourCCP.texte() });
		Entrer_exec_cmd = true;

		if (Buffer_commande.longueur() > 2)
		{
			// Incremente le nombre d'elements
			Historique_index++;
			if (Historique_index >= _MAX_Historique)
				Historique_index = 0;

			// On le stock
			Historique[Historique_index] = Buffer_commande;

			Historique_navig = Historique_index + 1;

			Modifie = true;
		}

		return;
	}
	else if (Touche.code() == 8 || Touche.code() == 127)
	{
		// Touche BLACKSPACE (127 pour le COM)

		// Si on appuie sur la touche backspace
		Modifie = true;

		// Supprimer le caractere place avant le curseur
		if (Curseur_Pos > 0)
		{
			Buffer_commande = texte(Buffer_commande.gauche(Curseur_Pos - 1), Buffer_commande.milieu(Curseur_Pos + 1));
			Curseur_Pos--;
		}

		return;
	}
	else if (Touche.code() == 9)
	{
		// Touche tabulation
		// Si on presse TAB, cela affiche la liste des commandes commencant par les caracteres que l'utilisateur a tape
		// ( Fonctionne uniquement avec les commandes CpcdosC+ )

		// Verifier que la commande est deja complete/trouvee donc ca sera un TAB normal
		if (Buffer_commande.cherche("/") <= 0)
		{
			// Autrement ca sera un TAB d'aide
			Tab_commandes = true;
			return;
		}
	}

	// Inserer a l'emplacement du curseur
	Modifie = true;
	Buffer_commande = texte(Buffer_commande.gauche(Curseur_Pos), Touche, Buffer_commande.milieu(Curseur_Pos + 1));
	Curseur_Pos += Touche.longueur();
}

Chaine _CONSOLE_Cpcdos_OSx__::Lire_Touche()
{
	// Sans les doublons : gfxlib empilait deux fois les touches etendues du clavier
	// (fleches, debut, fin, suppr...), une seule fois celles du pave numerique

	Chaine Touche(Touche_Attente);
	Touche_Attente.vider();

	if (Touche.vide())
		Touche = lire_clavier();

	if (Touche.longueur() == 2 && Touche.code() == 255)
	{
		Touche_Attente = lire_clavier();
		if (Touche_Attente == Touche)
			Touche_Attente.vider();
	}

	return Chaine(Touche);
}

bool _CONSOLE_Cpcdos_OSx__::Mode_Texte()
{
	// La console est-elle a l'ecran ? Sinon c'est l'interface graphique ou l'ecran de demarrage

	if (sci().GUI_Exec && sci().GUI_Mode)
		return false;
	if (noyau().Thread_BootScreen != 0)
		return false;

	return true;
}

void _CONSOLE_Cpcdos_OSx__::Afficher_Saisie(const Chaine& Invite, int32_t Colonne)
{
	// Affiche la ligne en cours de saisie, puis place le curseur.
	// Si elle depasse la largeur de l'ecran, elle defile avec le curseur

	int32_t Largeur = taille_console() & 0xFFFF;
	int32_t Place = Largeur - Colonne - Invite.longueur();	// La derniere colonne reste libre
	if (Place < 1)
		Place = 1;

	if (Curseur_Pos > Buffer_commande.longueur())
		Curseur_Pos = Buffer_commande.longueur();
	if (Curseur_Pos < 0)
		Curseur_Pos = 0;

	if (Saisie_Debut > Curseur_Pos)
		Saisie_Debut = Curseur_Pos;
	if (Saisie_Debut < Curseur_Pos - Place)
		Saisie_Debut = Curseur_Pos - Place;
	if (Buffer_commande.longueur() <= Place)
		Saisie_Debut = 0;

	Chaine Texte = texte(Invite, Buffer_commande.milieu(Saisie_Debut + 1, Place));
	int32_t Taille = Texte.longueur();

	// Effacer ce qui reste de l'affichage precedent
	if (Saisie_Taille > Taille)
		Texte += repeter(Saisie_Taille - Taille, ' ');
	Texte = Texte.gauche(Largeur - Colonne);
	Saisie_Taille = Taille;

	Cacher_Curseur();

	placer_curseur(curseur_ligne(), Colonne);
	journal(Texte, Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().NoCRLF, dbg().SansDate, dbg().SIGN_CONS, "" });
	placer_curseur(curseur_ligne(), Colonne + Invite.longueur() + Curseur_Pos - Saisie_Debut);

	Montrer_Curseur();
}

void _CONSOLE_Cpcdos_OSx__::Inverser_Curseur()
{
	// La console est un ecran graphique, sans curseur materiel.
	// Un trait inverse le bas du caractere ; l'inverser encore une fois l'efface

	const InfosEcran infos = ecran_infos();

	ecran_verrouiller();
	uint8_t* Ecran = static_cast<uint8_t*>(ecran_pixels());
	if (Ecran != nullptr && Curseur_Y + 2 <= infos.hauteur && Curseur_X + Curseur_Largeur <= infos.largeur)
	{
		// Palette : 15 echange le noir et le blanc. En RVB, tous les bits
		uint8_t Masque = static_cast<uint8_t>(infos.octets_pixel == 1 ? 0xF : 0xFF);

		for (int32_t Ligne = Curseur_Y; Ligne <= Curseur_Y + 1; Ligne++)
		{
			const int32_t fin1 = (Curseur_X + Curseur_Largeur) * infos.octets_pixel - 1;
			for (int32_t Octet = Curseur_X * infos.octets_pixel; Octet <= fin1; Octet++)
				Ecran[Ligne * infos.pas + Octet] = static_cast<uint8_t>(Ecran[Ligne * infos.pas + Octet] ^ Masque);
		}
	}
	ecran_deverrouiller(Curseur_Y, Curseur_Y + 1);
}

void _CONSOLE_Cpcdos_OSx__::Montrer_Curseur()
{
	Curseur_Temps = chrono();
	if (Curseur_Affiche || !Mode_Texte())
		return;

	const InfosEcran infos = ecran_infos();

	if (ecran_pixels() == nullptr)
	{
		// Vrai mode texte : le curseur de la carte graphique suffit
		curseur_visible(true);
		return;
	}

	int32_t Hauteur = infos.hauteur / ((taille_console() >> 16) & 0xFFFF);

	Curseur_Largeur = infos.largeur / (taille_console() & 0xFFFF);
	Curseur_X = (curseur_colonne() - 1) * Curseur_Largeur;
	Curseur_Y = curseur_ligne() * Hauteur - 2;

	Inverser_Curseur();
	Curseur_Affiche = true;
}

void _CONSOLE_Cpcdos_OSx__::Cacher_Curseur()
{
	// Appele aussi par DEBUG() avant chaque ecriture : l'ecran peut defiler et emporter le trait

	if (!Curseur_Affiche)
		return;
	Curseur_Affiche = false;

	if (Mode_Texte())
		Inverser_Curseur();
}

void _CONSOLE_Cpcdos_OSx__::Clignoter_Curseur()
{
	// Change d'etat toutes les 500 ms

	if (fabs(chrono() - Curseur_Temps) < 0.5)
		return;

	entrer_section_critique();
	if (Curseur_Affiche)
	{
		Cacher_Curseur();
		Curseur_Temps = chrono();
	}
	else
		Montrer_Curseur();
	sortir_section_critique();
}

void _CONSOLE_Cpcdos_OSx__::Haut_Console()
{
	// Cette fonction permet d'afficher le haut de la console :)

	entrer_section_critique();

	ecran_verrouiller();
	Chaine Titre = texte("** Cpcdos OS", _VERSION_MAJEUR, " ", _VERSION_MINEUR, " ", _VERSION_ETAT, "**");
	// Dim BUILD_				as String = "(BUILD:" & _VERSION_BUILD & ")"
	Chaine HeureDate = texte(noyau().get_Heure(noyau().get_Time_format()), " ", noyau().get_Date(noyau().get_Date_format()));

	// L'ancienne position du curseur
	int32_t A_PosX = curseur_colonne();
	int32_t A_PosY = curseur_ligne();

	// Pour ne pas ecrire en haut ;)
	if (A_PosY < 4)
		A_PosY = 4;

	// L'ancienne couleur
	int32_t A_Couleur_CARACTERE = couleurs_texte() & 0xFFFF;
	int32_t A_Couleur_FOND = (couleurs_texte() >> 16) & 0xFFFF;

	// Recuperer les informations systeme
	int32_t CPU_Pourcent_1 = static_cast<int32_t>(systeme().get_cpu_pourcent());
	int32_t CPU_Pourcent_2 = -1;	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_pourcent_cpu(2)
	int32_t MEM_Utilise = arrondi(floor(_Memoire__krnl_occupe / pow(1024, 2)));	// Mo
	int32_t MEM_Total = arrondi(floor(_Memoire_Libre_Depart / pow(1024, 2)));	// Mo
	int32_t MEM_UtilisePourcent = static_cast<int32_t>(_Memoire_UTIL_Pourcent);

	// Statistiques des threads
	int32_t NB_Threads = static_cast<int32_t>(cpinti::gestionnaire_tache::cpinti_get_nombre_threads());
	int32_t NB_Processus = static_cast<int32_t>(cpinti::gestionnaire_tache::cpinti_get_nombre_processus());

	// Taille de l'ecran
	int32_t TailleX = systeme().get_Cons_X();
	int32_t TailleY = systeme().get_Cons_Y();

	int32_t Fond = 1;
	int32_t Norm = 15;
	int32_t Resu = 10;
	int32_t Erro = 12;
	int32_t MemT = 11;

	// Les statistiques de la carte reseau
	uint32_t NET_Activite = 0;	// '''abs(CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_activite())
	uint32_t NET_Envoye = 0;	// '''abs(CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_envoye())
	uint32_t NET_Recu = 0;	// '''abs(CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_recu())

	Chaine NET_str = texte("net:", NET_Activite, "% up:", NET_Envoye, " dw:", NET_Recu);

	// Tout afficher
	bornes_texte(0, 0);

	couleurs_texte(Norm, Fond);

	placer_curseur(1, 1);
	afficher(repeter(arrondi(floor(static_cast<double>(TailleX) / 2 - static_cast<double>(Titre.longueur()) / 2) + 1), ' '));
	placer_curseur(1, arrondi(floor(static_cast<double>(TailleX) / 2 - static_cast<double>(Titre.longueur()) / 2 + Titre.longueur())));
	afficher(repeter(arrondi(floor(static_cast<double>(TailleX) / 2) - static_cast<double>(Titre.longueur()) / 2 + 2), ' '));

	placer_curseur(1, arrondi(floor(static_cast<double>(TailleX) / 2 - static_cast<double>(Titre.longueur()) / 2)));
	afficher(Titre);	// Placer le titre au centre

	placer_curseur(2, 1);
	afficher(repeter(TailleX, ' '));

	if (TailleX > 80)	// Si la largeur le permet, on affiche l'heure
	{
		placer_curseur(1, TailleX - HeureDate.longueur());
		afficher(texte(HeureDate, "  "));	// Placer l'heure et date a droite

		placer_curseur(2, TailleX - (NET_str.longueur() + 1));
		afficher(texte(NET_str, "  "));	// Placer l'activite de la carte reseau
	}

	// Locate 2, 1 : Print String(TailleX, " ")
	placer_curseur(2, 1);
	afficher(" Cpu(1):", true);
	// Color Resu, Fond : Print CPU_Pourcent_1 & "% " & CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_cycle_cpu() & "/" & CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_max_cycle_cpu();
	couleurs_texte(Resu, Fond);
	afficher(texte(CPU_Pourcent_1, "% "), true);
	couleurs_texte(Norm, Fond);
	afficher(" Cpu(2):", true);
	couleurs_texte(Erro, Fond);
	afficher(texte(CPU_Pourcent_2, "%"), true);
	// Color Erro, Fond : Print cpinti.gestionnaire_tache.get_cycle_cpu() & "/" & cpinti.gestionnaire_tache.get_cycle_MAX_cpu();
	couleurs_texte(Norm, Fond);
	afficher(" | Ram:", true);
	couleurs_texte(Resu, Fond);
	afficher(texte(MEM_Utilise), true);
	couleurs_texte(Norm, Fond);
	afficher("/", true);
	couleurs_texte(MemT, Fond);
	afficher(nombre_affiche(MEM_Total), true);
	if (en_francais())
	{
		couleurs_texte(Norm, Fond);
		afficher(" Mo (", true);
	}
	else
	{
		couleurs_texte(Norm, Fond);
		afficher(" Mb (", true);
	}
	couleurs_texte(Resu, Fond);
	afficher(nombre_affiche(MEM_UtilisePourcent), true);
	couleurs_texte(Norm, Fond);
	afficher("%) |", true);
	couleurs_texte(Resu, Fond);
	afficher(nombre_affiche(NB_Processus), true);
	if (en_francais())
	{
		couleurs_texte(Norm, Fond);
		afficher(" process", true);
	}
	else
	{
		couleurs_texte(Norm, Fond);
		afficher(" process", true);
	}
	couleurs_texte(Resu, Fond);
	afficher(nombre_affiche(NB_Threads), true);
	couleurs_texte(Norm, Fond);
	afficher(" threads ");
	placer_curseur(3, 1);
	afficher(repeter(TailleX, '_'));

	// Restaurer la position
	bornes_texte(4, TailleY);

	couleurs_texte(A_Couleur_CARACTERE, A_Couleur_FOND);
	placer_curseur(A_PosY, A_PosX);

	ecran_deverrouiller();
	sortir_section_critique();
}

int32_t THREAD__GetTouche(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	return noyau().CONSOLE_INSTANCE.GET_Touche(thread_struct);
}

int32_t _CONSOLE_Cpcdos_OSx__::GET_Touche(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	// Cette procedure a executer dans un nouveau thread permet d'interpreter la fonction Fix/ /Q et /ATOUCHE

	// **** Recuperer les informations du thread / processus ****
	uint32_t _OSID = thread_struct.OS_ID;

	// **** Recuperer les arguments d'entre ****
	int32_t _ARG_1 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_1));

	int32_t _ARG_2 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_2));
	int32_t _ARG_3 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_3));

	// **** Reactiver les interruptions et autres fonctionnalites du noyau ****

	bool EN_VIE = true;

	bool ValidationEntree = false;

	bool Donnees_COM = false;

	int32_t NumeroOS = static_cast<int32_t>(_OSID);

	uint32_t Etat_Thread = 0;

	Chaine Retour_CCP;
	Chaine Touche_inkey;

	Chaine Donnees;
	Chaine RetourCCP;
	// **** Reactiver les interruptions et autres fonctionnalites du noyau ****
	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_fin_section_critique()

	while (EN_VIE)
	{
		// Liberer le CPU
		ceder(10000);	// 10 ms

		HOOK_Console = true;

		// Mettre a jour le cycle CPU
		// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_update_cycle_cpu()

		// Verifier l'etat du thread declare dans CPinti Core
		Etat_Thread = cpinti::gestionnaire_tache::cpinti_etat_thread(1, thread_struct.PROC_ID, thread_struct.THREAD_ID);

		if (Etat_Thread == noyau().__ARRETE)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_ARRET)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_PAUSE)	// Mettre en pause/Sauter le code
			continue;
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
			continue;
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{
			// Executer le thread normalement

			if (noyau().get_id_OS() == static_cast<uint32_t>(NumeroOS))
			{
				{
					// ********* DEBUT CODE DU THREAD EN COURS D'EXECUTION *********

					Donnees_COM = false;
					// Verifier s'il y a des donnees dans le port COM
					for (int32_t Boucle_COM = 1; Boucle_COM <= 4; Boucle_COM++)
					{
						if (systeme().COM_INSTANCE[Boucle_COM].Port_COM_KeyID == 1)
						{

							// On recupere les donnees
							Touche_inkey = com_lire(Boucle_COM);

							if (!Touche_inkey.vide())
								Donnees_COM = true;
							break;
						}
					}

					// Recuperer le buffer clavier
					if (!Donnees_COM)
						Touche_inkey = Lire_Touche();

					// S'il contient un caractere
					if (!Touche_inkey.vide())
					{

						// Filter les entres
						Entre_ligne(Touche_inkey, RetourCCP);

						// Si le thread attend juste UNE touche
						if (_ARG_1 == 1)
							ValidationEntree = true;
						else
						{
							if (!Entrer_exec_cmd)
							{
								if (_ARG_1 == 2)	// Si c'est une question utilisateur
								{
									placer_curseur(_ARG_3, _ARG_2);
									Afficher_Saisie("", _ARG_2);
								}
							}
						}
					}

					Clignoter_Curseur();

					if (Entrer_exec_cmd)
					{
						Entrer_exec_cmd = false;
						ValidationEntree = true;
					}

					if (ValidationEntree)
					{

						// Fabriquer la commande CpcdosC+
						Chaine Commande_CCP = texte("SET/ ", FIXQuestion, " = ", Buffer_commande);

						ValidationEntree = false;

						// L'executer
						Retour_CCP = ccp().CpcdosCP_SHELL(Chaine(Commande_CCP), FIXQuestion_CLE_, FIXQuestion_NIVEAU_CCP, FIXQuestion_Param_1, Chaine(FIXQuestion_Param_2));

						// Repositionner le curseur
						placer_curseur(curseur_ligne(), curseur_colonne() + Buffer_commande.longueur());

						noyau().CONSOLE_INSTANCE.FIXQuestion.vider();

						Buffer_commande.vider();
						Curseur_Pos = 0;
						Saisie_Taille = 0;

						Commande_CCP.vider();

						// Et on nettoie
						FIXQuestion.vider();
						FIXQuestion_CLE_ = 0;
						FIXQuestion_NIVEAU_CCP = 0;
						FIXQuestion_Param_1 = 0;
						FIXQuestion_Param_2.vider();

						EN_VIE = false;
					}
					// ********* F I N  *********
				}
				// Get OS ID
			}
			// __EN_EXECUTION
		}
	}

	HOOK_Console = false;
	return noyau().__THREAD_OK;
}
