#include "commande.h"

// Commandes CpcdosC+ : Objets graphiques
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// IUG/  GUI/
// Commande pour executer l'IUG

void _CCP_CMD__::Cmd_IUG()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" iug/                       Executer l'interface graphique de Cpcdos");
		Chaine tmp2(" gui/                       Launch cpcdos graphic user interface");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Interface Utilisateur Graphique'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'executer l'interface graphique de Cpcdos");
			Mess_Aide += texte(CRLF, "    et d'arreter l'animation du boot screen");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   iug/");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Afficher l'IUG d'un autre OS en execution. Exemple 'Toto'");
			Mess_Aide += texte(CRLF, "   iug/ /OS:Toto");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Afficher l'IUG sans OS (Sans OS, celle du noyau)");
			Mess_Aide += texte(CRLF, "   iug/ /SANSOS");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Reduire la GUI (Ouvrir la console)");
			Mess_Aide += texte(CRLF, "   iug/ /LC      ou      /CONSOLE");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Ouvrir la console graphique");
			Mess_Aide += texte(CRLF, "   iug/ /LC+     or      /CONSOLE+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Afficher la black liste des fonction d'evenements introuvables");
			Mess_Aide += texte(CRLF, "   iug/ /display-blacklist-events");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Remettre a zero la black liste des fonction d'evenements introuvables");
			Mess_Aide += texte(CRLF, "   iug/ /reset-blacklist-events");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Blitter le flux aussi pour les pictures box!");
			Mess_Aide += texte(CRLF, "    iug/ /MULTI-PICTUREBOX");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Graphic User Interface'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to launch graphic interface");
			Mess_Aide += texte(CRLF, "    And stop boot screen");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   gui/");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Display the GUI from another OS in execution. Example with 'Toto'");
			Mess_Aide += texte(CRLF, "   gui/ /OS:Toto");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Reduce GUI (Open console)");
			Mess_Aide += texte(CRLF, "   gui/ /LC     or    /CONSOLE");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Open GUI console");
			Mess_Aide += texte(CRLF, "   gui/ /LC+    or    /CONSOLE+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Display black list functions events not found");
			Mess_Aide += texte(CRLF, "   gui/ /display-blacklist-events");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Back to zero, black list functions events not found");
			Mess_Aide += texte(CRLF, "   gui/ /reset-blacklist-events");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Display the without OS GUI (the blank kernel gui)");
			Mess_Aide += texte(CRLF, "   gui/ /WITHOUTOS");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Blitting flux for all picturebox");
			Mess_Aide += texte(CRLF, "    gui/ /MULTI-PICTUREBOX");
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
		int32_t NumeroOS = static_cast<int32_t>(Auth_OS);

		if (noyau().Thread_BootScreen != 0)
		{
			noyau().Fermer_thread(systeme()._MAIN_PROCESSUS, noyau().Thread_BootScreen, false);
			noyau().Thread_BootScreen = 0;
			journal(selon_langue("[CpcdosC+] Fermeture du thread 'Thread_bootscreen' ...", "[CpcdosC+] Closing thread 'Thread_bootscreen' ..."), dbg().Couleur_AVERTISSEMENT);

			// Attendre fermeture thread
			ceder(500000);
		}

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Execution de l'interface graphique (OSid:", NumeroOS, ") ...")
				: texte("[CpcdosC+] Launching graphic interface (OSid:", NumeroOS, ") ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		if (Param.majuscules().cherche("/MULTI-PICTUREBOX") > 0)
			sci().MULTI_PICTUREBOX = true;
		else
			sci().MULTI_PICTUREBOX = false;

		// Sans OS
		if (Param.majuscules().cherche("/WITHOUTOS") > 0 || Param.majuscules().cherche("/SANSOS") > 0)
		{

			journal("Without OS !!!", Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			NumeroOS = noyau()._MAX_NOMBRE_OS;

			journal(en_francais()
				? texte("[CpcdosC+] Lancement de la GUI sans OS [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
				: texte("[CpcdosC+] Starting without OS GUI [OS:", NumeroOS, " Parent ID 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			_CLE_ = noyau().Generer_cle(Auth_Kernel, static_cast<uint32_t>(NumeroOS), Auth_Utilisateur, Auth_PID, Auth_TID);
		}

		// Line Commande / Ligne de Commandes
		if (Param.majuscules().cherche("/LC+") > 0 || Param.majuscules().cherche("/CONSOLE+") > 0)
		{
			Param.vider();
			journal(selon_langue("[CpcdosC+] Ouverture d'une console GUI", "[CpcdosC+] Opening GUI console"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			ccp().CpcdosCP_SHELL(texte("exe/ ", ccp().CCP_Lire_Variable("CPC_GUI.CONSOLE", 4, _CLE_)), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));

			return;
		}

		if (Param.majuscules().cherche("/LC") > 0 || Param.majuscules().cherche("/CONSOLE") > 0)
		{
			int32_t SCR_MODE = 0;

			journal(selon_langue("[CpcdosC+] Passage en mode Lignes de Commandes...", "[CpcdosC+] Going to Console mode..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			SCR_MODE = arrondi(ccp().CCP_Lire_Variable("SCR_MODE", 4, _CLE_).valeur());

			// Resolution en mode console
			systeme().set_Resolution(SCR_MODE);
			return;
		}

		if (Param.majuscules().cherche("/DISPLAY-BLACKLIST-EVENTS") > 0)
		{
			// Reset la black list des evenements not found

			journal(selon_langue("[CpcdosC+] Liste des fonction evenements graphiques introuvables :", "[CpcdosC+] List of not found graphic event functions :"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Chaine List_noire(sci().Event_Liste_Noire);
			Chaine fonction;
			for (int32_t b = 1; b <= 128; b++)
			{
				fonction = List_noire.milieu(1, List_noire.cherche(";") - 1);
				List_noire = List_noire.milieu(List_noire.cherche(";") + 1);
				journal(texte(" [", b, "] ", fonction), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				if (List_noire.longueur() < 5)
					break;
			}

			journal(selon_langue("[CpcdosC+] Fin de la liste", "[CpcdosC+] End of list"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			return;
		}

		if (Param.majuscules().cherche("/RESET-BLACKLIST-EVENTS") > 0)
		{
			// Reset la black list des evenements not found

			sci().Event_Liste_Noire.vider();

			journal(selon_langue("[CpcdosC+] Liste noire des evenements introuvables a ete videe", "[CpcdosC+] Events black list has been emptied."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			return;
		}

		if (Param.majuscules().cherche("/IMGUI") > 0)
			sci().IMGUI_mode = true;

		if (Param.majuscules().cherche("/OS") > 0)
		{
			Chaine NomOS = Param.majuscules().milieu(Param.majuscules().cherche("/OS") + 4);

			if (!NomOS.vide())
			{
				NomOS = NomOS.sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\t').sans_espaces_gauche('\t');
				NumeroOS = noyau().test_OSPresent(NomOS.majuscules());

				if (NumeroOS != -1)
				{

					_CLE_ = noyau().Generer_cle(Auth_Kernel, static_cast<uint32_t>(NumeroOS), Auth_Utilisateur, Auth_PID, Auth_TID);

					journal(en_francais()
						? texte("[CpcdosC+] Demarrage de la GUI de '", NomOS, "' [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
						: texte("[CpcdosC+] Starting '", NomOS, "' GUI [OS:", NumeroOS, " Parent ID 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
			else
			{
				Message_erreur = ERRAVT("ERR_049", 0);
				journal(en_francais()
					? texte("[CpcdosC+] ERR_049: ", Message_erreur, ". Nom d'OS non specifie depuis l'argument '/OS'")
					: texte("[CpcdosC+] ERR_049: ", Message_erreur, ". No OS name specified from '/OS' argument"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
		}
		else
		{

			NumeroOS = static_cast<int32_t>(Auth_OS);

			if (sci().get_NombreOSenCours() > 1)
			{
				// S'il y a plusieurs OS, et que le nom n'a pas ete specifie, alors on prend la cle courant

				journal(en_francais()
					? texte("[CpcdosC+] ", sci().get_NombreOSenCours(), " OS en cours, lancement de la GUI de l'OS courant [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
					: texte("[CpcdosC+] ", sci().get_NombreOSenCours(), " OS in execution, starting current OS GUI [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
			{
				_CLE_ = noyau().Generer_cle(Auth_Kernel, static_cast<uint32_t>(NumeroOS), Auth_Utilisateur, Auth_PID, Auth_TID);

				journal(en_francais()
					? texte("[CpcdosC+] Aucun OS en cours, lancement de la GUI vide [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]")
					: texte("[CpcdosC+] No OS in execution, starting empty OS GUI [OS:", NumeroOS, " Parent ID 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

		journal(texte("[CpcdosC+] [OS:", NumeroOS, " ID parent 0x", Chaine::hexa(_CLE_, 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		if (NumeroOS < 0)
		{
			Message_erreur = ERRAVT("ERR_049", 0);
			journal(en_francais()
				? texte("[CpcdosC+] ERR_049: ", Message_erreur, ". Nom d'OS non existant depuis l'argument '/OS'")
				: texte("[CpcdosC+] ERR_049: ", Message_erreur, ". No existing OS name specified from '/OS' argument"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
		{

			if (sci().IMGUI_mode)
			{
				if (sci().Initialiser_GUI__ImGUI(0, RetourVAR, _CLE_) == 1)
					journal(selon_langue("[CpcdosC+] Interface graphique ImGUI initialise!", "[CpcdosC+] ImGUI graphic interface initialised!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				else
				{

					Message_erreur = ERRAVT("ERR_049", 0);
					journal(en_francais()
						? texte("[CpcdosC+] ERR_049: ", Message_erreur, ". Erreur d'initialisation de ImGUI")
						: texte("[CpcdosC+] ERR_049: ", Message_erreur, ". Unable to initialise the ImGUI"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
			else
			{

				if (sci().Initialiser_GUI(0, RetourVAR, _CLE_) == 1)
					journal(selon_langue("[CpcdosC+] Interface graphique initialise!", "[CpcdosC+] Graphic interface initialised!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				else
				{
					Message_erreur = ERRAVT("ERR_049", 0);
					journal(en_francais()
						? texte("[CpcdosC+] ERR_049: ", Message_erreur, ". Erreur d'initialisation de l'IUG")
						: texte("[CpcdosC+] ERR_049: ", Message_erreur, ". Unable to initialise the GUI"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
			// Si numero OS < 0
		}

	}
}

// CREER/  CREATE/

void _CCP_CMD__::Cmd_Creer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> creer/             Creer une fenetre ou un objet initialise");
		Chaine tmp2("  GUI -> create/            Create initialised window or object");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'CREER/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement avant la fin de l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de creer votre fenetre ou votre objet.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Ne peut etre utilise apres un 'FIN/', elle doit imperativement etre utilisee");
			Mess_Aide += texte(CRLF, "   pendant l'initialisation des proprietes.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'CREATE/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to create");
			Mess_Aide += texte(CRLF, "    your initialised window or object.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Can't be used after 'END/'. Her must be used during properties initialization.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		if (Param.cherche("/#RENVOIDEBUG:") > 0)
			journal(Param.milieu(Param.cherche("/#RENVOIDEBUG:") + 14), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		else
			Retour_CMD = "IUG:CREER!";

	}
}

// FENETRE/  WINDOW/
// Commande pour creer une fenetre

void _CCP_CMD__::Cmd_Fenetre()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" fenetre/                   Cree ou gere une nouvelle instance d'une fenetre graphique");
		Chaine tmp2(" window/                    Create or manage new graphic");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Fenetre'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer une fenetre graphique sur l'IUG");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Agrandir la fenetre");
			Mess_Aide += texte(CRLF, "   fenetre/ /sizeup Ma_Fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Retrecir la fenetre");
			Mess_Aide += texte(CRLF, "   fenetre/ /sizedown Ma_Fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Reduire la fenetre");
			Mess_Aide += texte(CRLF, "   fenetre/ /reduct Ma_Fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Fenetre/ Ma_Fenetre");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Titre\t\t\t= " "\"" "Ma premiere fenetre" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "200" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "150" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres\t\t\t= " "\"" "1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFenetre\t= " "\"" "200,150,250" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTitre \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Icone\t\t\t= " "\"" "C:\\dossier\\icone.png" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.ImgTitre\t\t= " "\"" "C:\\dossier\\BarreDeTitre.png" "\"");
			Mess_Aide += texte(CRLF, "   \t\t Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : Textebloc/ , Bouton/ , Imagebox/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Window'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new window instance");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Size up window");
			Mess_Aide += texte(CRLF, "   window/ /sizeup My_window");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Sizedown window");
			Mess_Aide += texte(CRLF, "   window/ /sizedown My_window");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Reduct window");
			Mess_Aide += texte(CRLF, "   window/ /reduct My_window");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Window/ My_window");
			// Mess_Aide &= CRLF & "   		PID				= " & CHR(34) & "" & CHR(34)
			Mess_Aide += texte(CRLF, "   \t\t.Title\t\t\t= " "\"" "My first window!" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "200" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "150" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters\t\t\t= " "\"" "1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.WindowColor\t\t= " "\"" "200,150,250" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TitleColor \t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Icon\t\t\t= " "\"" "C:\\directory\\icon.png" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TitleImg\t\t= " "\"" "C:\\directory\\TitleIMG.png" "\"");
			Mess_Aide += texte(CRLF, "   \t\tCreate/");
			Mess_Aide += texte(CRLF, "   End/ Window");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : Button/ , Picturebox/ , Textblock/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomFenetre = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		// Agrandir la fenetre
		if (NomFenetre.majuscules().cherche("/SIZEUP") > 0)
		{
			NomFenetre = NomFenetre.milieu(NomFenetre.majuscules().cherche("/SIZEUP") + 8).majuscules();

			for (int32_t INDEX_FENETRE = 0; INDEX_FENETRE <= noyau()._MAX_GUI_FENETRE; INDEX_FENETRE++)
			{

				if (sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom.majuscules() == NomFenetre)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{
						sci().Sizing_window_button(true, INDEX_FENETRE);

						break;
					}
				}
			}
		}
		else if (NomFenetre.majuscules().cherche("/SIZEDOWN") > 0)
		{
			NomFenetre = NomFenetre.milieu(NomFenetre.majuscules().cherche("/SIZEDOWN") + 10).majuscules();

			for (int32_t INDEX_FENETRE = 0; INDEX_FENETRE <= noyau()._MAX_GUI_FENETRE; INDEX_FENETRE++)
			{

				if (sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom.majuscules() == NomFenetre)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{
						sci().Sizing_window_button(false, INDEX_FENETRE);

						break;
					}
				}
			}
		}
		else if (NomFenetre.majuscules().cherche("/RESTAURE") > 0)
		{
			NomFenetre = NomFenetre.milieu(NomFenetre.majuscules().cherche("/RESTAURE") + 10).majuscules();

			for (int32_t INDEX_FENETRE = 0; INDEX_FENETRE <= noyau()._MAX_GUI_FENETRE; INDEX_FENETRE++)
			{

				if (sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom.majuscules() == NomFenetre)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{

						journal(en_francais()
							? texte("[SCI] Restauration de la fenetre (", INDEX_FENETRE, ") ", sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom)
							: texte("[SCI] Window restauration (", INDEX_FENETRE, ") ", sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

						sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.Reduit = true;
						sci().ActualiserGUI(0, 0);
					}
				}
			}
		}
		else if (NomFenetre.majuscules().cherche("/REDUCT") > 0)
		{

			NomFenetre = NomFenetre.milieu(NomFenetre.majuscules().cherche("/REDUCT") + 8).majuscules();

			for (int32_t INDEX_FENETRE = 0; INDEX_FENETRE <= noyau()._MAX_GUI_FENETRE; INDEX_FENETRE++)
			{

				if (sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom.majuscules() == NomFenetre)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{

						journal(en_francais()
							? texte("[SCI] Reduction de la fenetre (", INDEX_FENETRE, ") ", sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom)
							: texte("[SCI] Window minimization (", INDEX_FENETRE, ") ", sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

						sci().INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.Reduit = false;
						sci().ActualiserGUI(0, 0);
					}
				}
			}
		}
		else if (NomFenetre.majuscules().cherche("/MODIF") > 0)
		{
			NomFenetre = texte(NomFenetre.milieu(NomFenetre.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'une fenetre '", NomFenetre, "' ...")
				: texte("[CpcdosC+] Window edition mode '", NomFenetre, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			Retour_CMD = texte("IUG:FENETRE_NOM=", NomFenetre);
		}
		else
		{
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'une fenetre '", NomFenetre, "' ...")
				: texte("[CpcdosC+] Creating window '", NomFenetre, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			Retour_CMD = texte("IUG:FENETRE_NOM=", NomFenetre);
		}

	}
}

// IMAGEBOX/  PICTUREBOX/
// Commande pour creer une picturebox

void _CCP_CMD__::Cmd_Imagebox()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" image/                     Cree une nouvelle instance d'une picturebox");
		Chaine tmp2(" picturebox/                Create new picturebox instance");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'ImageBox'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer une imagebox dans un No de handle d'une fenetre existante");
			Mess_Aide += texte(CRLF, "    exemple avec 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   A savoir qu'en general, le numero de handle (Numero d'objet) d'une fenetre est genere pendant");
			Mess_Aide += texte(CRLF, "    l'execution de la commande 'creer/'. Si vous utilisez le numero d'un PID d'une fenetre, votre");
			Mess_Aide += texte(CRLF, "    objet graphique sera heberge a l'interieur, et l'emplacement X et Y sera relatif au");
			Mess_Aide += texte(CRLF, "     conteneur de la fenetre.");
			Mess_Aide += texte(CRLF, "   Si vous utilisez le PID d'un processus qui n'a pas de fenetre (Un processus non GUI) votre objet sera");
			Mess_Aide += texte(CRLF, "    quand meme cree, et fonctionnel, mais graphiquement parlant, il ne sera pas visible.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   ImageBox/ Mon_Picture_box");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "200" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "150" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres \t\t\t\t= " "\"" "1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\dossier\\chien.png" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ ImageBox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Parametre .Parametres :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Defaut) affichage normale");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Permet de definir la taille X, Y du picturebox selon la taille de l'image source");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Permet de re-dimentionner la taille d'une image selon les dimentions X, Y du picturebox");
			Mess_Aide += CRLF;

			Mess_Aide += texte(CRLF, "  Voir aussi : Fenetre/ , Bouton/ , Textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'PictureBox'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new picturebox instance in existing window handle (eg:123456789)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Picturebox/ My_picture_box");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "040,150,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\directory\\dog.png" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ Picturebox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " .Parameters :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Default) normal displaying");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Allow to define X, Y size with source image");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : Window/ , Button/ , Textblock/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomImageBox = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomImageBox.majuscules().cherche("/MODIF") > 0)
		{
			NomImageBox = texte(NomImageBox.milieu(NomImageBox.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'une picturebox '", NomImageBox, "' ...")
				: texte("[CpcdosC+] Picturebox edition mode '", NomImageBox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'une picturebox '", NomImageBox, "' ...")
				: texte("[CpcdosC+] Creating picturebox '", NomImageBox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:PICTUREBOX_NOM=", NomImageBox);

	}
}

// BOUTON/  BUTTON/
// Commande pour creer un bouton

void _CCP_CMD__::Cmd_Bouton()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" bouton/                    Creer une nouvelle instance d'un bouton.");
		Chaine tmp2(" button/                    Create new button instance.");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Bouton'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer un bouton graphique dans un No de handle d'une fenetre existante");
			Mess_Aide += texte(CRLF, "    exemple avec 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Bouton/ Mon_Bouton");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Clique moi" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres\t\t\t= " "\"" "IMGAUTO:2" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "20" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "60" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\dossier\\image_bouton.png" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ Bouton");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Parametre .Parametres :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Defaut) affichage normale");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Permet de definir la taille X, Y du bouton selon la taille de l'image source");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Permet de re-dimentionner la taille d'une image selon les dimentions X, Y du bouton");
			Mess_Aide += CRLF;
			// Mess_Aide &= CRLF & "  "

			Mess_Aide += texte(CRLF, "  Voir aussi : Imagebox/ , fenetre/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Button'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new button instance in existing window handle (eg:12345)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Button/ My_picture_box");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.text\t\t\t\t= " "\"" "Click me!" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "20" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "60" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "IMGAUTO:2" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\directory\\button_image.png" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ Button");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " .Parameters :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Default) normal displaying");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Allow to define X, Y size with source image");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , window/ , textblock/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomBouton = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomBouton.majuscules().cherche("/MODIF") > 0)
		{
			NomBouton = texte(NomBouton.milieu(NomBouton.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'un bouton '", NomBouton, "' ...")
				: texte("[CpcdosC+] Button edition mode '", NomBouton, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'un bouton '", NomBouton, "' ...")
				: texte("[CpcdosC+] Creating button '", NomBouton, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:BOUTON_NOM=", NomBouton);

	}
}

// TEXTEBLOC/  TEXTBLOCK/
// Commande pour creer un textebloc

void _CCP_CMD__::Cmd_Textebloc()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" textebloc/                 Creer une nouvelle instance d'un bloc de texte.");
		Chaine tmp2(" textblock/                 Create new textblock instance.");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'TexteBloc'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer graphiquement un bloc de texte pour les applications");
			Mess_Aide += texte(CRLF, "    exemple avec un pid de 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   TexteBloc/ Mon_Texte");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Bonjour, voici mon texte%CPC.CRLF%Et hop un retour a la ligne!" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres\t\t\t= " "\"" "IMGAUTO:1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "0" "\"" "  --> Taille X geree par IMGAUTO:1");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "0" "\"" "  --> Taille Y geree par IMGAUTO:1");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ TexteBloc");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Parametre .Parametres :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Defaut) affichage normale, et coupe le texte si plus grand que TX et TY");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Permet de definir la taille X, Y du Textebloc selon la taille de l'image source");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Permet de re-dimentionner 'non-vectoriellement' la taille du texte selon les dimentions X, Y du textebloc");
			Mess_Aide += texte(CRLF, "  BORD:0\t = (Par defaut) affiche pas de bordure autour");
			Mess_Aide += texte(CRLF, "  BORD:1\t = Affiche une bordure noire");
			Mess_Aide += texte(CRLF, "  BORD:2\t = Affiche le textebloc avec un effet 3D");
			Mess_Aide += CRLF;

			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , bouton/ , fenetre/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Textblock'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new textblock instance in existing window handle (eg:12345)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Textblock/ My_Text");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Bonjour, voici mon texte%CPC.CRLF%Et hop un retour a la ligne!" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "20" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "0" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "0" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "IMGAUTO:1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ Textblock");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " .Parameters :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Default) normal displaying");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Allow to define X, Y size with source image");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size.");
			Mess_Aide += texte(CRLF, "  BORD:0\t = (Default) no border");
			Mess_Aide += texte(CRLF, "  BORD:1\t = Display black border");
			Mess_Aide += texte(CRLF, "  BORD:2\t = Display textblock with 3D effect");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , bouton/ , window/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomTextebloc = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomTextebloc.majuscules().cherche("/MODIF") > 0)
		{
			NomTextebloc = texte(NomTextebloc.milieu(NomTextebloc.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'un TexteBloc '", NomTextebloc, "' ...")
				: texte("[CpcdosC+] TextBlock edition mode '", NomTextebloc, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'un TexteBloc '", NomTextebloc, "' ...")
				: texte("[CpcdosC+] Creating TextBlock '", NomTextebloc, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:TEXTEBLOC_NOM=", NomTextebloc);

	}
}

// TEXTEBOX/  TEXTBOX/
// Commande pour creer un textebox

void _CCP_CMD__::Cmd_Textebox()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" textebox/                  Creer une nouvelle instance d'un bloc de texte editable.");
		Chaine tmp2(" textbox/                   Create new editable text box instance.");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'TexteBloc'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer graphiquement un bloc de texte pour les applications");
			Mess_Aide += texte(CRLF, "    exemple avec un handle de 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Obtenir le texte du textebox");
			Mess_Aide += texte(CRLF, "   Textbox/ /text My_Textbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Focus le textbox");
			Mess_Aide += texte(CRLF, "   Textbox/ /focus My_Textbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   TexteBox/ Mon_TexteBox");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Je suis une zone de texte editable" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "0" "\"" "  --> Taille X geree par IMGAUTO:1");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "0" "\"" "  --> Taille Y geree par IMGAUTO:1");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ Textebox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Parametre .Parametres :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Defaut) affichage normale, et coupe le texte si plus grand que TX et TY");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Permet de definir la taille X, Y du Textebloc selon la taille de l'image source");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Permet de re-dimentionner 'non-vectoriellement' la taille du texte selon les dimentions X, Y du textebloc");
			Mess_Aide += texte(CRLF, "  BORD:0\t = Affiche pas de bordure autour");
			Mess_Aide += texte(CRLF, "  BORD:1\t = Affiche une bordure noire");
			Mess_Aide += texte(CRLF, "  BORD:2\t = (Par defaut) Affiche le textebloc avec un effet 3D");
			Mess_Aide += CRLF;

			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , bouton/ , fenetre/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Textblock'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new editable text area in existing window handle (eg:12345)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Getting textbox text");
			Mess_Aide += texte(CRLF, "   Textbox/ /text My_Textbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Textbox focus");
			Mess_Aide += texte(CRLF, "   Textbox/ /focus My_Textbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += texte(CRLF, "   Textbox/ My_Textbox");
			Mess_Aide += texte(CRLF, "   \t\t.Handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "My editable text area" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "20" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "0" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "0" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "IMGAUTO:1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ Textbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " .Parameters :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Default) normal displaying");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Allow to define X, Y size with source image");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size.");
			Mess_Aide += texte(CRLF, "  BORD:0\t = No border");
			Mess_Aide += texte(CRLF, "  BORD:1\t = Display black border");
			Mess_Aide += texte(CRLF, "  BORD:2\t = (Default) Display textblock with 3D effect");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , bouton/ , window/ textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomTextebox = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		// Afficher le texte du textbox
		if (NomTextebox.majuscules().cherche("/FOCUS") > 0)
		{
			NomTextebox = NomTextebox.milieu(NomTextebox.majuscules().cherche("/FOCUS") + 7).majuscules();

			for (int32_t INDEX_Textbox = 0; INDEX_Textbox <= noyau()._MAX_GUI_TEXTBOX; INDEX_Textbox++)
			{

				if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom.majuscules() == NomTextebox)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{
						// Display !

						journal(texte("[CpcdosC+] FOCUS Textbox(", INDEX_Textbox, ") '", sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom, " KeyID ", _cle_win_Auth_Kernel), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

						int32_t _INDEX_FENETRE_ = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Index_FNT_PARENT;

						// On indique qu'on FOCUS un Textbox
						sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.TextBox;

						// Avec son index
						sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = INDEX_Textbox;

						// Derniere position
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.longueur());

						break;
					}
				}
			}
		}
		else if (NomTextebox.majuscules().cherche("/TEXT") > 0)
		{
			// Afficher le texte du textbox
			NomTextebox = NomTextebox.milieu(NomTextebox.majuscules().cherche("/TEXT") + 6).majuscules();

			for (int32_t INDEX_Textbox = 0; INDEX_Textbox <= noyau()._MAX_GUI_TEXTBOX; INDEX_Textbox++)
			{

				if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom.majuscules() == NomTextebox)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{
						// Display !
						journal(sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

						break;
					}
				}
			}
		}
		else if (NomTextebox.majuscules().cherche("/MODIF") > 0)
		{
			NomTextebox = texte(NomTextebox.milieu(NomTextebox.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'un TexteBox '", NomTextebox, "' ...")
				: texte("[CpcdosC+] TextBox edition mode '", NomTextebox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			Retour_CMD = texte("IUG:TEXTEBOX_NOM=", NomTextebox);
		}
		else
		{
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'un TexteBox '", NomTextebox, "' ...")
				: texte("[CpcdosC+] Creating TextBox '", NomTextebox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			Retour_CMD = texte("IUG:TEXTEBOX_NOM=", NomTextebox);
		}

	}
}

// BARREPROGRESSION/  PROGRESSBAR/
// Commande pour creer une barre de progression

void _CCP_CMD__::Cmd_Barreprogression()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" BarreProgresson/           Cree une nouvelle instance d'une barre de progression");
		Chaine tmp2(" ProgressBar/               Create new progress bar instance");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'BarreProgression'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer une barre de progression dans un No de handle d'une fenetre existante");
			Mess_Aide += texte(CRLF, "    exemple avec 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   A savoir qu'en general, le numero de handle (Numero d'objet) d'une fenetre est genere pendant");
			Mess_Aide += texte(CRLF, "    l'execution de la commande 'creer/'. Si vous utilisez le numero d'un handle d'une fenetre, votre");
			Mess_Aide += texte(CRLF, "    objet graphique sera heberge a l'interieur, et l'emplacement X et Y sera relatif au");
			Mess_Aide += texte(CRLF, "     conteneur de la fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   BarreProgression/ MaBarreDeProgression");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "400" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres\t\t\t= " "\"" "IMGAUTO:2" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "imagebar.png" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Valeur\t\t\t\t= " "\"" "40" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Progression a 40%" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ MaBarreDeProgression");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Parametre .Parametres :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = aucun etirement durant la progression (Il faut que l'image soit deja grande)");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Permet de definir la taille X, Y de la barre selon la taille de l'image source");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = (Defaut) permet d'etirer l'image de la barre selon la progression");
			Mess_Aide += CRLF;

			Mess_Aide += texte(CRLF, "  Voir aussi : Fenetre/ , Bouton/ , Textebloc/ , textebox/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'ProgressBar'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new progress bar instance in existing window handle (eg:123456789)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   ProgressBar/ MyProgressBar");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "400" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "30" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "IMGAUTO:2" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "040,150,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Value\t\t\t\t= " "\"" "40" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Text\t\t\t\t= " "\"" "Progression 40%" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "barimage.png" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ ProgressBar");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " .Parameters :");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = (Default) No stretching during progression");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Allow to define X, Y object size with source image");
			Mess_Aide += texte(CRLF, "  IMGAUTO:2  = Allow to stretching source image during progression");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : Window/ , Button/ , Textblock/ , textbox/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomProgressBar = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomProgressBar.majuscules().cherche("/MODIF") > 0)
		{
			NomProgressBar = texte(NomProgressBar.milieu(NomProgressBar.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'une barre de progression '", NomProgressBar, "' ...")
				: texte("[CpcdosC+] Progress bar edition mode '", NomProgressBar, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'une barre de progression '", NomProgressBar, "' ...")
				: texte("[CpcdosC+] Creating progress bar '", NomProgressBar, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:PROGRESSBAR_NOM=", NomProgressBar);

	}
}

// CHECKBOX/
// Commande pour creer un checkbox

void _CCP_CMD__::Cmd_Checkbox()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" checkbox/                  Cree une nouvelle instance d'une boite cochable");
		Chaine tmp2(" checkbox/                  Create new check box instance");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'CheckBox'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer une boite cochable dans un No de handle d'une fenetre existante");
			Mess_Aide += texte(CRLF, "    exemple avec 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   A savoir qu'en general, le numero de handle (Numero d'objet) d'une fenetre est genere pendant");
			Mess_Aide += texte(CRLF, "    l'execution de la commande 'creer/'. Si vous utilisez le numero d'un handle d'une fenetre, votre");
			Mess_Aide += texte(CRLF, "    objet graphique sera heberge a l'interieur, et l'emplacement X et Y sera relatif au");
			Mess_Aide += texte(CRLF, "     conteneur de la fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   CheckBox/ MonCheckbox");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres \t\t= " "\"" "COL:0 IMGAUTO:1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "0" "\"" "    gere via 'IMGAUTO:1'");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "0" "\"" "    gere via 'IMGAUTO:1'");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Valeur\t\t\t\t= " "\"" "0" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Cochez-moi !" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ CheckBox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Parametre .Parametres :");
			Mess_Aide += texte(CRLF, "  COL:0     = (Par defaut) Ne dessine pas la couleur de fond");
			Mess_Aide += texte(CRLF, "  COL:1     = Dessine pas la couleur de fond depuis la propriete '.CouleurFond'");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0 = Dimentions gere par .TX et .TY");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1 = (By default) Dimentions gere par la taille du texte '.Texte'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : Fenetre/ , Bouton/ , Textebloc/ , textebox/ , BarreProgression/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'ProgressBar'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new check box instance in existing window handle (eg:123456789)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   CheckBox/ MyCheckbox");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "COL:0 IMGAUTO:1" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "0" "\"" "    -> managed by 'IMGAUTO:1'");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "0" "\"" "    -> managed by 'IMGAUTO:1'");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "040,150,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Value\t\t\t\t= " "\"" "0" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Text\t\t\t\t= " "\"" "Check me!" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ CheckBox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " .Parameters :");
			Mess_Aide += texte(CRLF, "  COL:0     = (By default) No drawing back color");
			Mess_Aide += texte(CRLF, "  COL:1     = Draw the back color from '.BackColor' property");
			Mess_Aide += texte(CRLF, "  IMGAUTO:0  = Use TX and TY dimentions");
			Mess_Aide += texte(CRLF, "  IMGAUTO:1  = Use the text length");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : Window/ , Button/ , Textblock/ , textbox/ , ProgressBar/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomCheckBox = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomCheckBox.majuscules().cherche("/MODIF") > 0)
		{
			NomCheckBox = texte(NomCheckBox.milieu(NomCheckBox.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'un checkbox '", NomCheckBox, "' ...")
				: texte("[CpcdosC+] Checkbox edition mode '", NomCheckBox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'une checkbox '", NomCheckBox, "' ...")
				: texte("[CpcdosC+] Creating checkbox '", NomCheckBox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:CHECKBOX_NOM=", NomCheckBox);

	}
}

// EXPLORER/
// Commande pour creer un explorateur de fichiers

void _CCP_CMD__::Cmd_Explorer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" explorer/                  Creer une nouvelle instance d'un explorateur");
		Chaine tmp2(" explorer/                  Create new explorer instance.");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Explorer'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer un explorateur de fichiers dans un No de handle d'une fenetre existante");
			Mess_Aide += texte(CRLF, "    exemple avec 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Explorer/ my_explorer");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "C:\\dossier" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres\t\t\t= " "\"" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "80" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "255,255,255" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\dossier\\background.png" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ explorer");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : Imagebox/ , fenetre/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Explorer'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create new file explorer instance in existing window handle (eg:12345)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Explorer/ my_explorer");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.text\t\t\t\t= " "\"" "c:\\folder" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "80" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\folder\\background.png" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ Explorer");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , window/ , textblock/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomExplorer = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomExplorer.majuscules().cherche("/MODIF") > 0)
		{
			NomExplorer = texte(NomExplorer.milieu(NomExplorer.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'un explorer '", NomExplorer, "' ...")
				: texte("[CpcdosC+] Explorer edition mode '", NomExplorer, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'un explorer '", NomExplorer, "' ...")
				: texte("[CpcdosC+] Creating explorer '", NomExplorer, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:EXPLORER_NOM=", NomExplorer);

	}
}

// LISTBOX/
// Commande pour creer un explorateur de fichiers

void _CCP_CMD__::Cmd_Listbox()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" listbox/                  Creer une nouvelle instance d'une listbox");
		Chaine tmp2(" listbox/                  Create new listbox instance.");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Listbox'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer un listbox dans un No de handle d'une fenetre existante");
			Mess_Aide += texte(CRLF, "    exemple avec 12345");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Obtenir le nom de l'item selectionne");
			Mess_Aide += texte(CRLF, "   listbox/ /selected_name my_listbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Obtenir l'index de l'item selectionne");
			Mess_Aide += texte(CRLF, "   listbox/ /selected_index my_listbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   listbox/ my_listbox");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Texte\t\t\t\t= " "\"" "Item1;Item2" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parametres\t\t\t= " "\"" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TY \t\t\t\t= " "\"" "80" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurTexte\t \t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.CouleurFond\t\t= " "\"" "255,255,255" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\dossier\\background.png" "\"");
			Mess_Aide += texte(CRLF, "        Creer/");
			Mess_Aide += texte(CRLF, "   Fin/ listbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : Imagebox/ , fenetre/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Listbox'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create listbox instance in existing window handle (eg:12345)");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Getting selected item name");
			Mess_Aide += texte(CRLF, "   listbox/ /selected_name My_listbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Getting selected item index");
			Mess_Aide += texte(CRLF, "   listbox/ /selected_index My_listbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   listbox/ my_listbox");
			Mess_Aide += texte(CRLF, "   \t\t.handle\t\t\t\t= " "\"" "12345" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.text\t\t\t\t= " "\"" "item 1;item2" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PX \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.PY \t\t\t\t= " "\"" "10" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SX \t\t\t\t= " "\"" "100" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.SY \t\t\t\t= " "\"" "80" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Parameters \t\t= " "\"" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.TextColor \t\t\t= " "\"" "000,000,000" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.BackColor\t\t\t= " "\"" "220,220,220" "\"");
			Mess_Aide += texte(CRLF, "   \t\t.Image\t\t\t\t= " "\"" "C:\\folder\\background.png" "\"");
			Mess_Aide += texte(CRLF, "        Create/");
			Mess_Aide += texte(CRLF, "   End/ listbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , window/ , textblock/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Enlever les espaces et mettre tout en majuscules
		Chaine NomListbox = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (NomListbox.majuscules().cherche("/SELECTED_INDEX") > 0)
		{
			NomListbox = NomListbox.milieu(NomListbox.majuscules().cherche("/SELECTED_INDEX") + 16).majuscules();

			for (int32_t INDEX_listbox = 0; INDEX_listbox <= noyau()._MAX_GUI_LISTBOX; INDEX_listbox++)
			{

				if (sci().INST_INIT_GUI.GUI__LISTBOX[INDEX_listbox].Identification_Objet.Nom.majuscules() == NomListbox)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_listbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_listbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_listbox].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{

						// Afficher l'index de l'item
						journal(texte(sci().INST_INIT_GUI.GUI__LISTBOX[INDEX_listbox].SELECTIONNE_index - 1), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						break;
					}
				}
			}
		}
		else if (NomListbox.majuscules().cherche("/SELECTED_NAME") > 0)
		{
			NomListbox = NomListbox.milieu(NomListbox.majuscules().cherche("/SELECTED_NAME") + 15).majuscules();

			for (int32_t INDEX_listbox = 0; INDEX_listbox <= noyau()._MAX_GUI_LISTBOX; INDEX_listbox++)
			{

				if (sci().INST_INIT_GUI.GUI__LISTBOX[INDEX_listbox].Identification_Objet.Nom.majuscules() == NomListbox)
				{

					uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_listbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_listbox].Identification_Objet._CLE_);
					uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_listbox].Identification_Objet._CLE_);

					if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
					{

						// Afficher le nom de l'item
						journal(sci().INST_INIT_GUI.GUI__LISTBOX[INDEX_listbox].SELECTIONNE_str, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						break;
					}
				}
			}
		}
		else if (NomListbox.majuscules().cherche("/MODIF") > 0)
		{
			NomListbox = texte(NomListbox.milieu(NomListbox.majuscules().cherche("/MODIF") + 7), "~MODIF#");

			journal(en_francais()
				? texte("[CpcdosC+] Mode edition d'un listbox '", NomListbox, "' ...")
				: texte("[CpcdosC+] Listbox edition mode '", NomListbox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			journal(en_francais()
				? texte("[CpcdosC+] Creation d'un listbox '", NomListbox, "' ...")
				: texte("[CpcdosC+] Creating listbox '", NomListbox, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

		Retour_CMD = texte("IUG:LISTBOX_NOM=", NomListbox);

	}
}

// ACTUALISER/  REFRESH/
// Commande pour rafraichir un objet ou une fenetre

void _CCP_CMD__::Cmd_Actualiser()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" actualiser/                Actualise un objet, une fenetre graphique ou l'arriere plan");
		Chaine tmp2(" refresh/                   Refresh an GUI object, window or background");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Actualiser'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'actualiser graphiquement un objet contenu dans une fenetre");
			Mess_Aide += texte(CRLF, "    ou bien la fenetre elle meme avec tous ses objets, ou l'arriere plan de l'interface.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Cette commande est utile dans le cas d'une modification mineure sur un objet");
			Mess_Aide += texte(CRLF, "    ou l'arriere plan graphique. Ou bien pour combler d'eventuels problemes.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser une fenetre via son nom de propriete");
			Mess_Aide += texte(CRLF, "     actualiser/ ma_fenetre");
			Mess_Aide += texte(CRLF, "   ou via son numero de handle");
			Mess_Aide += texte(CRLF, "'    actualiser/ /handle 01234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser un objet graphique via son nom.");
			Mess_Aide += texte(CRLF, "     /!\\ Seulement si la commande se trouve dans le meme TID/PID");
			Mess_Aide += texte(CRLF, "     actualiser/ Mon_textebox");
			Mess_Aide += texte(CRLF, "   Sinon, il faut actualiser l'objet depuis son numero d'handle");
			Mess_Aide += texte(CRLF, "     actualiser/ /handle 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser TOUTES les fenetres");
			Mess_Aide += texte(CRLF, "     actualiser/ /fenetre");
			Mess_Aide += texte(CRLF, "   ou");
			Mess_Aide += texte(CRLF, "     actualiser/ /fenetres");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser uniquement les fenetres NON FOCUS (En arriere plan)");
			Mess_Aide += texte(CRLF, "     actualiser/ /fenetre /nonfocus ");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser uniquement la fenetre FOCUS (Au premier plan)");
			Mess_Aide += texte(CRLF, "     actualiser/ /fenetre /focus");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser l'image de fond");
			Mess_Aide += texte(CRLF, "     actualiser/ /image");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Actualiser absolument tout!");
			Mess_Aide += texte(CRLF, "     actualiser/ /tout");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : fermer/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Refresh'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to refresh graphically an object in a window, or window, or");
			Mess_Aide += texte(CRLF, "    background interface");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   This command is useful in the case monor modification on gui object");
			Mess_Aide += texte(CRLF, "    or graphic background. Or .. patch eventual problem.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh window from property name");
			Mess_Aide += texte(CRLF, "     refresh/ my_window");
			Mess_Aide += texte(CRLF, "   or from his handle number");
			Mess_Aide += texte(CRLF, "'    refresh/ /handle 01234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh graphic object from his name");
			Mess_Aide += texte(CRLF, "     /!\\ Seulement si la commande se trouve dans le meme TID/PID");
			Mess_Aide += texte(CRLF, "     refresh/ My_Textbox");
			Mess_Aide += texte(CRLF, "   Otherwise, you must to use his handle number.");
			Mess_Aide += texte(CRLF, "     refresh/ /handle 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh ALL windows");
			Mess_Aide += texte(CRLF, "     refresh/ /window");
			Mess_Aide += texte(CRLF, "   or");
			Mess_Aide += texte(CRLF, "     refresh/ /windows");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh only NO FOCUS windows (in the background)");
			Mess_Aide += texte(CRLF, "     refresh/ /window /nofocus ");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh only FOCUS windows (in foreground)");
			Mess_Aide += texte(CRLF, "     refresh/ /window /focus");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh background image (wallpaper)");
			Mess_Aide += texte(CRLF, "     refresh/ /image");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Refresh ALL !");
			Mess_Aide += texte(CRLF, "     refresh/ /all");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : close/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Chaine TypeOjetNOM;
		int32_t Numero_INDEX = 0;
		int32_t TypeObjet = 0;
		int32_t Numero_Handle = 0;

		int32_t PosNUMhandle = Param.majuscules().cherche("/HANDLE");	// Handle
		int32_t PosFenetre = Param.majuscules().cherche("/FENETRE");	// Fenetres
		int32_t PosWindow = Param.majuscules().cherche("/WINDOW");	// Fenetres
		int32_t PosFocus = Param.majuscules().cherche("/FOCUS");	// Fenetre focus
		int32_t PosNonFocus = Param.majuscules().cherche("/NONFOCUS");	// Fenetres non focus
		int32_t PosNoFocus = Param.majuscules().cherche("/NOFOCUS");	// Fenetres non focus
		int32_t PosImage = Param.majuscules().cherche("/IMAGE");	// Wallpaper
		int32_t PosTOUT = Param.majuscules().cherche("/TOUT");	// TOUT
		int32_t PosALL = Param.majuscules().cherche("/ALL");	// TOUT

		if (PosFenetre > 0 || PosWindow > 0)
		{
			if (PosFocus > 0)	// Actualiser uniquement la fenetre focus
			{
				// Recuperer l'index de la fenetre focus actuel
				Numero_INDEX = sci().Fenetre_FOCUS(0);
				TypeObjet = sci().GUI_TYPE.Fenetre;
			}
			else if (PosNonFocus > 0 || PosNoFocus != 0)
			{
				// Actualiser tout sauf celui focus
				Numero_INDEX = sci().Fenetre_FOCUS(0);
				TypeObjet = sci().GUI_TYPE.TOUT;
			}
			else
			{
				// Actualiser toutes les fenetres

				Numero_INDEX = 99999;
				TypeObjet = sci().GUI_TYPE.Fenetre;
			}
		}
		else if (PosImage > 0)
		{
			// Actualiser l'arriere plan

			Numero_INDEX = 99999;
			TypeObjet = sci().GUI_TYPE.Wallpaper;
		}
		else if (PosTOUT > 0 || PosALL > 0)
		{
			// Actualiser absolument Tout

			Numero_INDEX = 99999;
			TypeObjet = sci().GUI_TYPE.TOUT;
		}
		else if (PosNUMhandle > 0)	// Numero de handle
		{
			// ===== Numero Handle =====
			if (Param.majuscules().cherche("0X") > 0)
			{
				// Nombre hexadecimal
				Numero_Handle = arrondi(texte("&h", Param.milieu(PosNUMhandle + 8)).valeur());
			}
			else
			{
				// Nombre decimal
				Numero_Handle = arrondi(Param.milieu(PosNUMhandle + 8).valeur());
			}
		}

		if (Numero_Handle > 0)
		{
			// Supprimer l'objet correspondant au handle

			TypeObjet = 0;

			// Chercher les fenetres
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Fenetre;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			if (TypeObjet == 0)
			{

				// Chercher les boutons
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Bouton;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les picturebox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.PictureBox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les textbloc
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBLOCK; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.TextBlock;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les TextBox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.TextBox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les checkbox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Checkbox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les Progressbar
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.ProgressBar;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{

				// Chercher les Explorer
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Explorer;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{

				// Chercher les listbox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Listbox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}
		}
		else
		{

			if (!Param.vide())
			{
				bool Trouve = false;

				// Si les parametres ont quelque chose on cherche par le nom

				// Nettoyer
				Param = Param.sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite().majuscules();

				// Chercher les fenetres
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Nom == Param)
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Fenetre;

						// Et son numero d'index
						Numero_INDEX = boucle;

						Trouve = true;

						break;
					}
				}

				if (!Trouve)
				{
					// Chercher les boutons
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Bouton;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les picturebox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.PictureBox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les textbloc
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBLOCK; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.TextBlock;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les TextBox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.TextBox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les checkbox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Checkbox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les Progressbar
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.ProgressBar;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les explorer
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Explorer;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (!Trouve)
				{
					// Chercher les listbox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Listbox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}
			}
			else
			{

				// L'utilisateur n'a rien indique
				Message_erreur = ERRAVT("AVT_078", 0);
				journal(en_francais()
					? texte("[CpcdosC+] AVT_078 : ", Message_erreur, ". Veuillez indiquer un nom ou un parametre.")
					: texte("[CpcdosC+] AVT_078 : ", Message_erreur, ". Please put name or parameter."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				return;
			}
		}

		// Si on a trouve quelque chose
		if (Numero_INDEX > 0)
		{

			if (sci().GUI_Mode)
			{

				if (TypeObjet == sci().GUI_TYPE.TOUT)
				{
					// Si l'interface graphique est executee

					if (Numero_INDEX == 99999)
					{
						// Actualiser absolument TOUT !
						ecran_basculer(3, 2);	// + Ajouter desktop background si possible

						sci().ActualiserGUI(0, 0);
					}
					else
					{
						// Actualiser TOUT SAUF UNE fenetre
						sci().ActualiserGUI(2, Numero_INDEX);
					}
				}
				else if (TypeObjet == sci().GUI_TYPE.Wallpaper)
				{
					// Actualiser l'arriere plan
					sci().ActualiserGUI(3, 0);
				}
				else if (TypeObjet == sci().GUI_TYPE.Fenetre)
				{
					// Si l'interface graphique est executee
					if (sci().GUI_Mode)
					{

						if (Numero_INDEX == 99999)
						{
							// Actualiser TOUTES les fenetres

							if (debogage())
								journal(selon_langue("[CpcdosC+] Actualisation graphique de toutes les fenetres ...", "[CpcdosC+] Refreshing all graphic window ...'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

							sci().ActualiserGUI(0, Numero_INDEX);
						}
						else
						{
							if (debogage())
								journal(en_francais()
									? texte("[CpcdosC+] Actualisation graphique de la fenetre '", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
									: texte("[CpcdosC+] Refreshing window graphic '", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__FENETRE[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

							// Actualiser une fenetre
							sci().ActualiserGUI(0, Numero_INDEX);
						}
					}
				}
				else if (TypeObjet == sci().GUI_TYPE.Bouton)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique du bouton '", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing button graphic '", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_Bouton(Numero_INDEX, sci().INST_INIT_GUI.GUI__BOUTON[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.PictureBox)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique de l'imagebox '", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing picturebox graphic '", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_PictureBox(Numero_INDEX, sci().INST_INIT_GUI.GUI__PICTUREBOX[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.TextBlock)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique du textbloc '", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing textbloc graphic '", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_TextBlock(Numero_INDEX, sci().INST_INIT_GUI.GUI__TEXTBLOCK[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.TextBox)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique du textebox '", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing textbox graphic '", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_TextBox(Numero_INDEX, sci().INST_INIT_GUI.GUI__TEXTBOX[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.ProgressBar)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique de la barre de progression '", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing progressbar graphic '", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_ProgressBar(Numero_INDEX, sci().INST_INIT_GUI.GUI__PROGRESSBAR[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.Checkbox)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique du checkbox '", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing checkbox graphic '", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_CheckBox(Numero_INDEX, sci().INST_INIT_GUI.GUI__CHECKBOX[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.Explorer)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique du explorer '", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing explorer graphic '", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_Explorer(Numero_INDEX, sci().INST_INIT_GUI.GUI__EXPLORER[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
				else if (TypeObjet == sci().GUI_TYPE.Listbox)
				{
					if (debogage())
						journal(en_francais()
							? texte("[CpcdosC+] Actualisation graphique du listbox '", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]")
							: texte("[CpcdosC+] Refreshing listbox graphic '", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Nom, "' [OSID:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.OS_id, " PID:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.PID_PARENT, " '", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Proc_PARENT, "' TID:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.TID_PARENT, " '", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Thread_PARENT, " HANDLE:", sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Handle, " INDEX:", Numero_INDEX, "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					// Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
					sci().Creer_ListBox(Numero_INDEX, sci().INST_INIT_GUI.GUI__LISTBOX[Numero_INDEX].Identification_Objet.Index_FNT_PARENT);
				}
			}
		}
		else
		{
			// Si on n'a pas trouve quelque chose
			Message_erreur = ERRAVT("AVT_077", 0);
			journal(en_francais()
				? texte("[CpcdosC+] AVT_077 : ", Message_erreur, ".")
				: texte("[CpcdosC+] AVT_077 : ", Message_erreur, ". "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

	}
}

// FERMER/  CLOSE/
// Commande de fermeture d'un processus

void _CCP_CMD__::Cmd_Fermer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" fermer/                    Fermer un processus thread ou un objet");
		Chaine tmp2(" close/                     Kill a process, thread or an object");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de fermer un ou plusieurs processuss specifies par son nom ou par son PID");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Fermeture basique. Ferme tous les processus ayant le meme nom");
			Mess_Aide += texte(CRLF, "    Fermer/ MA_FENETRE");
			Mess_Aide += texte(CRLF, "    Fermer/ APP1");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Fermeture du processus par numero PID");
			Mess_Aide += texte(CRLF, "    Fermer/ /PID 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Femeture par le handlee");
			Mess_Aide += texte(CRLF, "    Fermer/ /handle 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Fermeture du processus/handle par CleID");
			Mess_Aide += texte(CRLF, "    FERMER/ /CleID 123456789");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : exe/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to kill one or many process specified by his name or by his PID");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Simple killing. Close all processus with the same name");
			Mess_Aide += texte(CRLF, "    Close/ MY_WINDOW");
			Mess_Aide += texte(CRLF, "    Close/ APP1");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Killing process by PID number");
			Mess_Aide += texte(CRLF, "    Close/ /PID 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Killing by handle number");
			Mess_Aide += texte(CRLF, "    Close/ /handle 1234");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Killing process/handle by KeyID");
			Mess_Aide += texte(CRLF, "    Close/ /KeyID 123456789");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : exe/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Chaine TypeOjetNOM;
		int32_t Numero_INDEX = 0;
		int32_t TypeObjet = 0;
		double Numero_KeyID = 0;
		int32_t Numero_PID = 0;
		int32_t Numero_TID = 0;
		int32_t Numero_Handle = 0;

		int32_t PosNUMcle = Param.majuscules().cherche("/CLEID");	// CleID (Decimal ou 0x hexa)
		int32_t PosNUMCleB = Param.majuscules().cherche("/CLEIDB");	// CleID (Binaire)
		int32_t PosNUMKeyB = Param.majuscules().cherche("/KEYIDB");	// CleID (Binaire)

		int32_t PosNUMPid = Param.majuscules().cherche("/PID");	// Procesus (Decimal ou 0x hexa)

		int32_t PosNumTID = Param.majuscules().cherche("/TID");	// Thread (Decimal ou 0x hexa)

		int32_t PosNUMhandle = Param.majuscules().cherche("/HANDLE");	// Handle

		// ===== Numero CleID =====
		if (PosNUMcle > 0)	// Numero de CleID
			Numero_KeyID = Param.milieu(PosNUMcle + 6).valeur();
		else if (PosNUMcle > 0)	// Numero de KeyID
			Numero_KeyID = Param.milieu(PosNUMcle + 6).valeur();
		else if (PosNUMCleB > 0)	// Numero de CleID binaire
			Numero_KeyID = Param.milieu(PosNUMCleB + 7).valeur();
		else if (PosNUMKeyB > 0)	// Numero de KeyID binaire
			Numero_KeyID = Param.milieu(PosNUMKeyB + 7).valeur();

		// ===== Numero Processus  =====
		if (PosNUMPid > 0)	// Numero de Processus
		{
			if (Param.majuscules().cherche("0X") > 0)
			{
				// Nombre hexadecimal
				Numero_PID = arrondi(texte("&h", Param.milieu(PosNUMPid + 5)).valeur());
			}
			else
			{
				// Nombre decimal
				Numero_PID = arrondi(Param.milieu(PosNUMPid + 5).valeur());
			}
		}

		// ===== Numero Thread =====
		if (PosNumTID > 0)	// Numero de Thread
		{
			if (Param.majuscules().cherche("0X") > 0)
			{
				// Nombre hexadecimal
				Numero_TID = arrondi(texte("&h", Param.milieu(PosNumTID + 5)).valeur());
			}
			else
			{
				// Nombre decimal
				Numero_TID = arrondi(Param.milieu(PosNumTID + 5).valeur());
			}
		}

		// ===== Numero Handle =====
		if (PosNUMhandle > 0)	// Numero de handle
		{
			if (Param.majuscules().cherche("0X") > 0)
			{
				// Nombre hexadecimal
				Numero_Handle = arrondi(texte("&h", Param.milieu(PosNUMhandle + 8)).valeur());
			}
			else
			{
				// Nombre decimal
				Numero_Handle = arrondi(Param.milieu(PosNUMhandle + 8).valeur());
			}
		}

		// === On recupere le numero d'index et le type d'objet/instance ===
		if (Numero_KeyID > 0)
		{

			// Chercher les fenetres
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Fenetre;

					// Si cest un desktop
					if (sci().DESKTOPMODE_Index_Fenetre == boucle)
						sci().DESKTOPMODE_Index_Fenetre = 0;

					// Si c'est une taskbar
					if (sci().TaskBar_List_win == boucle)
						sci().TaskBar_List_win = 0;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les boutons
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Bouton;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les picturebox
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.PictureBox;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les textbloc
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBLOCK; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.TextBlock;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les TextBox
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.TextBox;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les checkbox
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Checkbox;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les Progressbar
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.ProgressBar;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les explorer
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Explorer;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			// Chercher les listbox
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet._CLE_ == Numero_KeyID)
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Listbox;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}
		}
		else if (Numero_PID > 0)
		{
			// Supprimer un processus (Et tout ses threads)

			Chaine NomPID = noyau().get_Nom_Processus(static_cast<uint32_t>(Numero_PID));

			// Detecter la presence d'objets graphiques

			if (debogage())
				journal(selon_langue("[CpcdosC+] Recherche et suppression des objets graphiques (si present) ...", "[CpcdosC+] Search and deleting graphic objects (If present) ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			{
				int32_t NombreObjetSuppreime = 0;
				// Chercher les fenetres
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE - 1; boucle++)	// correction : Ajout du "-1" le 08/03/2019
				{
					if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))	// UN BUG ICI
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Fenetre;

						// Si cest un desktop
						if (sci().DESKTOPMODE_Index_Fenetre == boucle)
							sci().DESKTOPMODE_Index_Fenetre = 0;

						// Si c'est une taskbar
						if (sci().TaskBar_List_win == boucle)
							sci().TaskBar_List_win = 0;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}
				}

				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI___OBJS - 1; boucle++)	// correction : Ajout du "-1" le 08/03/2019
				{
					if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Bouton;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.PictureBox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.TextBlock;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.TextBox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Checkbox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.ProgressBar;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Explorer;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}

					if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.PID_PARENT != 0 && sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.PID_PARENT == static_cast<uint32_t>(Numero_PID))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Listbox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						NombreObjetSuppreime++;

						// Supprimer l'objet concerne
						sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);
					}
				}

				if (debogage())
				{
					if (NombreObjetSuppreime > 0)
						journal(en_francais()
							? texte("[CpcdosC+] Suppression de ", NombreObjetSuppreime, "  terminee")
							: texte("[CpcdosC+] Deleting ", NombreObjetSuppreime, " terminated"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					else
						journal(selon_langue("[CpcdosC+] Aucun objets graphiques associes", "[CpcdosC+] No graphic object associed"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				}

				if (NombreObjetSuppreime > 0)
				{
					// Si l'interface graphique est executee
					if (sci().GUI_Mode)
					{
						if (debogage())
							journal(selon_langue("[CpcdosC+] Actualisation graphique", "[CpcdosC+] Graphic actualisation"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						// Et actualiser l'interface graphique
						sci().ActualiserGUI(0, 0);
					}
				}

			}

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Demande d'arret du processus ", NomPID, " (PID:", Numero_PID, ") et de ses threads associes ...")
					: texte("[CpcdosC+] Asking killing process ", NomPID, " (PID:", Numero_PID, ") and his associed threads ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			noyau().Fermer_processus(static_cast<uint32_t>(Numero_PID));

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Arret du processus ", NomPID, " (PID:", Numero_PID, ") Envoye !")
					: texte("[CpcdosC+] Killing process ", NomPID, " (PID:", Numero_PID, ") Sent!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			return;
		}
		else if (Numero_TID > 0)
		{
			// supprimer un thread

			Chaine NomTID = noyau().get_Nom_Thread(static_cast<uint32_t>(Numero_TID));

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Demande d'arret du thread '", NomTID, "' (PID:", Auth_PID, " TID:", Numero_TID, ") et de ses threads associes ...")
					: texte("[CpcdosC+] Asking killing thread '", NomTID, "' (PID:", Auth_PID, "TID:", Numero_TID, ") and his associed threads) ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			// On ne pourra supprimer le thread UNIQUEMENT du processus
			// l'appelant ahah (Petite securite)
			noyau().Fermer_thread(Auth_PID, static_cast<uint32_t>(Numero_TID), false);

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Demande d'arret du thread ", NomTID, " (PID:", Auth_PID, " TID:", Numero_TID, ") et de ses threads associes Envoye !")
					: texte("[CpcdosC+] Asking killing thread ", NomTID, " (PID:", Auth_PID, " TID:", Numero_TID, ") and his associed threads) Sent!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			return;
		}
		else if (Numero_Handle > 0)
		{
			// Supprimer l'objet correspondant au handle

			TypeObjet = 0;

			// Chercher les fenetres
			for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
				{

					// Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = sci().GUI_TYPE.Fenetre;

					// Si c'est une fenetre desktop, on delete!
					if (sci().DESKTOPMODE_Index_Fenetre == boucle)
						sci().DESKTOPMODE_Index_Fenetre = 0;

					// Si c'est une taskbar
					if (sci().TaskBar_List_win == boucle)
						sci().TaskBar_List_win = 0;

					// Et son numero d'index
					Numero_INDEX = boucle;

					break;
				}
			}

			if (TypeObjet == 0)
			{

				// Chercher les boutons
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Bouton;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les picturebox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.PictureBox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les textbloc
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBLOCK; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.TextBlock;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les TextBox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.TextBox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les checkbox
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Checkbox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{
				// Chercher les Progressbar
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.ProgressBar;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{

				// Chercher les boutons
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Explorer;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}

			if (TypeObjet == 0)
			{

				// Chercher les boutons
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Listbox;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}
			}
		}
		else
		{
			if (!Param.vide())
			{

				TypeObjet = 0;
				// Si les parametres ont quelque chose on cherche par le nom

				// Nettoyer
				Param = Param.sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite().majuscules();

				// Chercher les fenetres
				for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
				{
					if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Nom == Param)
					{

						// Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = sci().GUI_TYPE.Fenetre;

						// Si c'est une fenetre desktop, on delete!
						if (sci().DESKTOPMODE_Index_Fenetre == boucle)
							sci().DESKTOPMODE_Index_Fenetre = 0;

						// Si c'est une taskbar
						if (sci().TaskBar_List_win == boucle)
							sci().TaskBar_List_win = 0;

						// Et son numero d'index
						Numero_INDEX = boucle;

						break;
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les boutons
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Bouton;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les picturebox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.PictureBox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les textbloc
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBLOCK; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.TextBlock;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les TextBox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.TextBox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les checkbox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Checkbox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les Progressbar
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.ProgressBar;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les explorer
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Explorer;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}

				if (TypeObjet == 0)
				{
					// Chercher les listbox
					for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX; boucle++)
					{
						if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.Nom == Param)
						{

							// Indiquer que c'est une fenetre qu'on veut supprimer
							TypeObjet = sci().GUI_TYPE.Listbox;

							// Et son numero d'index
							Numero_INDEX = boucle;

							break;
						}
					}
				}
			}
			else
			{

				// L'utilisateur n'a rien indique
				Message_erreur = ERRAVT("AVT_078", 0);
				journal(en_francais()
					? texte("[CpcdosC+] AVT_078 : ", Message_erreur, ". Veuillez indiquer un nom ou un parametre.")
					: texte("[CpcdosC+] AVT_078 : ", Message_erreur, ". Please put name or parameter."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				return;
			}
		}

		// Si on a trouve quelque chose
		if (Numero_INDEX > 0)
		{

			if (debogage())
				journal(selon_langue("[CpcdosC+] Suppression ...", "[CpcdosC+] Deleting  ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			// Supprimer l'objet concerne
			sci().CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX);

			// Si l'interface graphique est executee
			if (sci().GUI_Mode)
			{
				if (debogage())
					journal(selon_langue("[CpcdosC+] Actualisation graphique ", "[CpcdosC+] Graphic actualisation"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				// Et actualiser l'interface graphique
				sci().ActualiserGUI(0, 0);
			}
		}
		else
		{
			// Si on n'a pas trouve quelque chose
			Message_erreur = ERRAVT("AVT_077", 0);
			journal(en_francais()
				? texte("[CpcdosC+] AVT_077 : ", Message_erreur, ".")
				: texte("[CpcdosC+] AVT_077 : ", Message_erreur, ". "), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		// --------------------------- Fermer_Processus_par_PID(NumPID_2) --------------------------------------------

	}
}
