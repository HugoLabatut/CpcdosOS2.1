#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_Explorer(int32_t _index_, int32_t _INDEX_PID_)
{
	int32_t resultat = 0;
	Chaine Message_erreur;

	journal(texte("[SCI] Creer_Explorer() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__EXPLORER[_index_].Identification_Objet.Nom, "' --> window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[SCI] Creer_Explorer() Creation de l'explorateur en cours ...", "[SCI] Creer_Explorer() Graphic explorer creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__EXPLORER[_index_].Initialisation_OK)
		{
			// Premiere initialisation
			INST_INIT_GUI.GUI__EXPLORER[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Incrementer le nombre d'objets present dans la fenetre parent
			INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

			// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
			// pour la restitution graphique des objets dans l'ordre de la creation
			for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			{
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
				{
					INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("EXPLORER:", _index_);
					break;
				}
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Press)
		{
			if (cpc_mouse_state(0) == 0)
				INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Press = false;
		}

		// Si la fenetre est focus ou qu'il s'agit celui du desktop
		// if CPCDOS_INSTANCE.SCI_INSTANCE.Fenetre_FOCUS(0) = _INDEX_PID_ OR CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = _INDEX_PID_ Then
		// if CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = _INDEX_PID_ Then
		if (true)
		{
			bool Reload = true;
			while (Reload)
			{
				Reload = false;

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
						: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

				int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
				int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE

				Chaine Texte(INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE);

				int32_t Pos_X = INST_INIT_GUI.GUI__EXPLORER[_index_].POS_X + Pos_Fenetre_X;

				int32_t Pos_Y = INST_INIT_GUI.GUI__EXPLORER[_index_].POS_Y + Pos_Fenetre_Y;

				// Correction
				if (INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y < 1)
					INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y = 1;
				int32_t SCROLLING_Y = INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y;

				int32_t Siz_X = INST_INIT_GUI.GUI__EXPLORER[_index_].SIZ_X;
				int32_t Siz_Y = INST_INIT_GUI.GUI__EXPLORER[_index_].SIZ_Y;

				int32_t IMG_BUFFER_ID = INST_INIT_GUI.GUI__EXPLORER[_index_].IMG_BUFFER_ID;

				// Mode bureau
				bool DESKTOPMODE = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.DESKTOPMODE;

				int32_t Couleur_R = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Couleur_CTN_R;
				int32_t Couleur_V = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Couleur_CTN_V;
				int32_t Couleur_B = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Couleur_CTN_B;

				int32_t Couleur_FNT_R = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Couleur_FNT_R;
				int32_t Couleur_FNT_V = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Couleur_FNT_V;
				int32_t Couleur_FNT_B = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Couleur_FNT_B;

				int32_t Couleur_ALPHA = 0;

				bool DisplayDrives = false;

				int32_t Mode_Affichage = INST_INIT_GUI.GUI__EXPLORER[_index_].Mode_Affichage;

				// Position des colonnes
				int32_t POS_Col_Icone = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.ICON_COL_PX", 3, _CLE_).valeur());
				int32_t POS_Col_Nom = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.NAME_COL_PX", 3, _CLE_).valeur());
				int32_t POS_Col_Taille = arrondi(static_cast<double>(Siz_X) / 2 - static_cast<double>(Siz_X) / 8);	// 200
				int32_t POS_Col_Description = arrondi(static_cast<double>(Siz_X) / 2);	// 260
				int32_t POS_Col_Attribut = arrondi(static_cast<double>(Siz_X) / 2 + static_cast<double>(Siz_X) / 3);	// 520

				int32_t Pos_Col_X_STEP = 100;
				int32_t Pos_Col_Y_STEP = 80;

				// Taille de la BAR
				int32_t Scrol_Bar_SX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SCROLLBAR_SIZE_X", 3, _CLE_).valeur());
				int32_t Scrol_Bar_SY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SCROLLBAR_SIZE_Y", 3, _CLE_).valeur());

				// Position de la BAR (selon sa taille)
				int32_t Scrol_Bar_PX = Siz_X - Scrol_Bar_SX;
				int32_t Scrol_Bar_PY = SCROLLING_Y;

				// Marge 'anti-clic'
				int32_t Marge_Secu = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.NO_CLICABLE_ZONE", 3, _CLE_).valeur());

				// Recuperer la position du curseur RELATIF a la position du picturebox
				int32_t Position_clic_X = cpc_mouse_state(1) - Pos_X;
				int32_t Position_clic_Y = cpc_mouse_state(2) - Pos_Y;

				Chaine Lines_array[129];
				int32_t ZoneClic = 16;
				int32_t Espacement = 16;

				int32_t Size_ICON_Text_MAX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.ICON_MODE.NAME_SIZE_MAX", 3, _CLE_).valeur());
				int32_t Espacement_POS_X_icon = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.ICON_MODE.SPACING", 3, _CLE_).valeur());
				ListeFichiers instance_FICHER_DOSSIER_;

				Chaine Path_explorer_program = ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.PROGRAM", 3, _CLE_).majuscules();

				// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
				sci().generer_ContextMenu_properties(sci().GUI_TYPE.Explorer, _index_, INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.OBJ_context_menu);

				if (INST_INIT_GUI.DEPLACEMENT > 0)
				{
					if (INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Alpha < 150)
						Couleur_ALPHA = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Alpha;
					else
						Couleur_ALPHA = 150;
				}
				else
				{
					// Alpha programme
					Couleur_ALPHA = INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Alpha;
				}

				Chaine CPY_Source;

				// Supprimer le buffer si la taille a changee
				if (IMG_BUFFER_ID > 0)
				{
					if (systeme().Memoire_MAP.Recuperer_BITMAP_x(IMG_BUFFER_ID) != Siz_X)
					{
						systeme().Memoire_MAP.Supprimer_BITMAP(IMG_BUFFER_ID);
						IMG_BUFFER_ID = 0;
					}
					else if (systeme().Memoire_MAP.Recuperer_BITMAP_y(IMG_BUFFER_ID) != Siz_Y)
					{
						systeme().Memoire_MAP.Supprimer_BITMAP(IMG_BUFFER_ID);
						IMG_BUFFER_ID = 0;
					}

					// Afficher que la taille a changee
					if (debogage())
					{
						if (IMG_BUFFER_ID == 0)
							journal(en_francais()
								? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] La taille a changee, rechargement du buffer en ", Siz_X, "x", Siz_Y)
								: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Size has changed, reloading buffer to ", Siz_X, "x", Siz_Y), dbg().Couleur_Normal, DATE, RetourVAR.texte());
					}
				}

				if (IMG_BUFFER_ID == 0)
				{
					if (!DESKTOPMODE)
					{
						journal(texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Background image buffer"), dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());
						INST_INIT_GUI.GUI__EXPLORER[_index_].IMG_BUFFER_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("Explorer(", _index_, ")"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, Couleur_ALPHA, static_cast<int32_t>(INST_INIT_GUI.GUI__EXPLORER[_index_].Identification_Objet.Handle));
					}
					else
					{
						journal(texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Desktop mode buffer"), dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());
						// this.INST_INIT_GUI.GUI__EXPLORER(_index_).IMG_BUFFER_ID = CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Creer_BITMAP("Explorer_Desktop(" & _index_ & ")", Siz_X, Siz_Y, 255, 0, 255, 0, this.INST_INIT_GUI.GUI__EXPLORER(_index_).Identification_Objet.Handle)
						INST_INIT_GUI.GUI__EXPLORER[_index_].IMG_BUFFER_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.DESKTOP.BACKGROUND", 3, _CLE_), static_cast<int32_t>(INST_INIT_GUI.GUI__EXPLORER[_index_].Identification_Objet.Handle));
						systeme().Memoire_MAP.ReSize_BITMAP(INST_INIT_GUI.GUI__EXPLORER[_index_].IMG_BUFFER_ID, Siz_X, Siz_Y);
					}

					IMG_BUFFER_ID = INST_INIT_GUI.GUI__EXPLORER[_index_].IMG_BUFFER_ID;
				}

				journal(texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Explorer(", _index_, ") --> Buffer ID ", IMG_BUFFER_ID, " Buffer size ", Siz_X, "x", Siz_Y), dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());

				if (sci().EXP_BACKGROUND_ID == 0)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Premier chargement du background")
							: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] First background loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					sci().EXP_BACKGROUND_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.BACKGROUND", 3, _CLE_), sci().icon_ID);
				}

				// Charger ler scroll bar si pas charge
				if (sci().EXP_SCROLL_ID == 0)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Premier chargement du scroll bar")
							: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] First scroll bar loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					sci().EXP_SCROLL_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SCROLLBAR", 3, _CLE_), sci().icon_ID);
				}

				if (Mode_Affichage == 0 || Mode_Affichage == 1)
				{
					// Charger ler survole si pas charge
					if (sci().EXP_Survole_ID == 0)
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Premier chargement du SURVOL bar")
								: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] First SURVOL bar loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						sci().EXP_Survole_LEFT_BORDER_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE_LEFT_BORDER", 3, _CLE_), sci().icon_ID);

						sci().EXP_Survole_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE", 3, _CLE_), sci().icon_ID);

						systeme().Memoire_MAP.ReSize_BITMAP(sci().EXP_Survole_ID, Scrol_Bar_PX - Marge_Secu, arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE_SIZE_Y", 3, _CLE_).valeur()));

						sci().EXP_Survole_RIGHT_BORDER_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE_RIGHT_BORDER", 3, _CLE_), sci().icon_ID);
					}
				}
				else
				{
					if (sci().EXP_Survole_ICO_ID == 0)
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Premier chargement du SURVOL bar")
								: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] First SURVOL bar loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						sci().EXP_Survole_ICO_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE", 3, _CLE_), sci().icon_ID);

						// Mode icone
						systeme().Memoire_MAP.ReSize_BITMAP(sci().EXP_Survole_ICO_ID, Pos_Col_X_STEP, arrondi(static_cast<double>(Pos_Col_Y_STEP) / 2 + 20));
					}
				}

				// Push l'image background sur le buffer
				if (!DESKTOPMODE)
					systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().EXP_BACKGROUND_ID, IMG_BUFFER_ID, 0, 0);
				else if (sci().BACKGROUND_IMAGE > 0)
				{
					// Mode bureau : rafraichir le buffer depuis le fond d'ecran propre chaque frame
					systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().BACKGROUND_IMAGE, IMG_BUFFER_ID, 0, 0);
				}

				{
					Texte = Texte.sans_espaces_droite();

					Chaine Source;

					Chaine SourceRecherche;
					Chaine Source_exe_path;

					Source = Texte.sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
					CPY_Source = systeme().check_NomAutorise(Chaine(Source), true, true, false);

					// if len(Texte) > 0 Then
					// if NOT Instr(Texte, "\") = Len(Texte) Then
					// Texte = "\"
					// End if
					// End if

					// No path ! We displaying drives :-)
					if (CPY_Source.vide())
						DisplayDrives = true;
					if (Source.vide())
						DisplayDrives = true;

					if (!DisplayDrives)
					{
						if (CPY_Source.cherche("\\") > 0)
						{
							// Ex: REP/ Dossier\    ou   REP/ Dossier\*.*
							// --> REP/ Dossier\*.*
							SourceRecherche = Source.milieu(CPY_Source.cherche_fin("\\") + 1);

							if (SourceRecherche.vide())
								SourceRecherche = "\\*.*";

							if (systeme().check_NomAutorise(Chaine(SourceRecherche), true, true, false).cherche("_") <= 0)
								SourceRecherche = "\\*.*";
							else
							{
								Source = Source.milieu(1, CPY_Source.cherche_fin("\\") - 1);
								if (SourceRecherche.cherche("\\") <= 0)
									SourceRecherche = texte("\\", SourceRecherche);
							}
						}
						else
						{
							// Ex: REP/ .
							// --> REP/ .\*.*
							if (CPY_Source.longueur() == 1)
							{
								if (CPY_Source == ".")
								{
									SourceRecherche = ".\\*.*";
									Source.vider();
								}
								else
								{
									SourceRecherche = ".\\*.*";
									Source.vider();
								}
							}
							else
							{
								// EX: REP/
								// --> REP/ *.*
								SourceRecherche = "\\*.*";
								// Source = ""
							}
						}
					}

					// S'il y a par erreur un \ avant le lecteur, on delete!
					if (CPY_Source.cherche("\\") == 1 && CPY_Source.cherche(":") > 1)
						CPY_Source = CPY_Source.milieu(2);

					if (Source.cherche("\\") == 1 && Source.cherche(":") > 1)
						Source = Source.milieu(2);

					if (!DisplayDrives)
					{
						// Si rien n'a ete precise
						if (Source.vide())
						{
							// Si on ne precise rien, alors c'est le dossier courant dans l'executable
							Source_exe_path = ccp().CCP_Lire_Variable("_EXE_PATH_F_", 2, _CLE_).majuscules();

							// Verifier si la variable existe
							if (Source_exe_path == Chaine(noyau()._CONTENU_IMPROPABLE).majuscules())
								Source_exe_path.vider();

							// Optimisation
							if (!Source_exe_path.vide())
							{
								Source = Source_exe_path;
								Source = systeme().check_NomAutorise(Chaine(Source_exe_path), true, true, false);

								if (debogage())
									journal(en_francais()
										? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Recuperation du contenu du repertoire '", Source, "' avec les filtres '", SourceRecherche, "' ...")
										: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Getting '", Source, "' directory content with '", SourceRecherche, "' filters ..."), dbg().Couleur_Normal, DATE, RetourVAR.texte());
							}
							else
							{
								Source = ".";
								if (debogage())
									journal(en_francais()
										? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Recuperation du contenu du repertoire CPCDOS avec les filtres '", SourceRecherche, "' ...")
										: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Getting CPCDOS directory content with '", SourceRecherche, "' filters ..."), dbg().Couleur_Normal, DATE, RetourVAR.texte());
							}
						}
						else
						{
							if (debogage())
								journal(en_francais()
									? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Recuperation du contenu du repertoire '", Source, "' avec les filtres '", SourceRecherche, "' ...")
									: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Getting '", Source, "' directory content with '", SourceRecherche, "' filters ..."), dbg().Couleur_Normal, DATE, RetourVAR.texte());
						}
					}
					// Afficher le path
					// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, CPY_Source, 32 , 1, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B)

					{
						if (!DisplayDrives)
						{
							// Getting files and dirs

							if (Mode_Affichage == 0 || Mode_Affichage == 1)
								systeme().lister_Repertoire(Source, SourceRecherche, instance_FICHER_DOSSIER_, arrondi(static_cast<double>(INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y) / 8));
							else
								systeme().lister_Repertoire(Source, SourceRecherche, instance_FICHER_DOSSIER_, arrondi(static_cast<double>(INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y) / 8));	// + abs((Siz_X / Pos_Col_X_STEP) - 1))
						}
						else
						{
							journal(en_francais()
								? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "]  Recuperations de la liste des lecteurs")
								: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "]  Getting drive list"), dbg().Couleur_Action, DATE | OBLIGATOIRE, RetourVAR.texte());

							// Getting drives
							systeme().Drive_list_to_dir_instance(instance_FICHER_DOSSIER_);
						}

						if (!instance_FICHER_DOSSIER_.Est_OK)
						{
							// ERREUR
							journal("0", dbg().Couleur_ERREUR, OBLIGATOIRE, RetourVAR.texte());

							Message_erreur = ERRAVT("ERR_064", 0);
							journal(texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] ", Message_erreur, ". '", Source, "'"), dbg().Couleur_ERREUR, DATE, RetourVAR.texte());
						}
						else
						{
							uint32_t TailleFichier = 0;
							uint32_t TailleFinal = 0;
							Chaine TexteTaille;
							Chaine octets;
							Chaine kilo;
							Chaine mega;
							Chaine giga;
							Chaine tera;
							Chaine Resultat_chaine;

							Chaine TexteTaille_FINAL;

							// Afficher la bonne taille (Octets, Kilos, Mega, Giga)
							if (en_francais())
							{
								octets = "o";
								kilo = "ko";
								mega = "mo";
								giga = "go";
								tera = "to";
							}
							else
							{
								octets = "b";
								kilo = "kb";
								mega = "mb";
								giga = "gb";
								tera = "tb";
							}

							int32_t Increment_X_icones = 0;
							int32_t Increment_Y_icones = 0;

							int32_t Pos_lst_X = 0;
							int32_t Pos_lst_Y = Increment_Y_icones * Pos_Col_Y_STEP + 1;

							for (int32_t b = 1; b <= instance_FICHER_DOSSIER_.nb_elements; b++)
							{
								if (Mode_Affichage == 0 || Mode_Affichage == 1)
								{
									// Mode Petite liste et moyenne liste
									Pos_lst_Y = b * (8 + Espacement);
								}
								else
								{
									// Mode icone

									// Incrementer 1 par 1 position X des icones
									Increment_X_icones++;

									// Calculer en pixels
									Pos_lst_X = arrondi(Increment_X_icones * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

									// Si on arrive au rebord de l'explorer
									if (Pos_lst_X + Pos_Col_X_STEP >= Siz_X)
									{
										// On remet X a 1
										Increment_X_icones = 0;

										// Re-calculer en pixels
										Pos_lst_X = arrondi(Increment_X_icones * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

										// et on decend d'un etage Y
										Increment_Y_icones++;

										// Calculer en pixels
										Pos_lst_Y = Increment_Y_icones * Pos_Col_Y_STEP + 1;
									}
								}

								if (instance_FICHER_DOSSIER_.attributs_Elements[b].EstUnDossier)
								{
									TexteTaille.vider();

									// Dossier en cours
									Lines_array[b] = texte("D:", instance_FICHER_DOSSIER_.liste_Elements[b]);

									if (Mode_Affichage == 0 || Mode_Affichage == 1)
									{
										// Icone MIN
										systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, instance_FICHER_DOSSIER_.liste_Elements[b], 8, POS_Col_Nom, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
										if (DisplayDrives)
											systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MIN_ID[noyau().FORMAT_INDEX_UNKNOW], IMG_BUFFER_ID, POS_Col_Icone, 0 + Pos_lst_Y);
										else
											systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MIN_ID[noyau().FORMAT_INDEX_DIR], IMG_BUFFER_ID, POS_Col_Icone, 0 + Pos_lst_Y);
									}
									else
									{
										// Icone MAX
										Chaine Nom_element(instance_FICHER_DOSSIER_.liste_Elements[b]);

										int32_t Pos_X_icon_item = arrondi(Pos_lst_X - static_cast<double>(Espacement_POS_X_icon) / 2);
										int32_t Pos_X_name_item = Pos_lst_X - systeme().font_len(Nom_element, systeme().font_manager.general_font, 8) / 2;

										systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, Nom_element, 8, Pos_X_name_item, 0 + Pos_lst_Y + 45, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);

										if (DisplayDrives)
											systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MAX_ID[noyau().FORMAT_INDEX_UNKNOW], IMG_BUFFER_ID, Pos_X_icon_item, 0 + Pos_lst_Y);
										else
											systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MAX_ID[noyau().FORMAT_INDEX_DIR], IMG_BUFFER_ID, Pos_X_icon_item, 0 + Pos_lst_Y);
									}
								}
								else
								{
									// Recuperer la taille du fichier et le convertir en KiloOctets
									TailleFichier = instance_FICHER_DOSSIER_.attributs_Elements[b].Taille;

									// Incrmenter la taille total
									TailleFinal += TailleFichier;

									{
										// Attribuer l'unite correspondante a la taille
										if (TailleFichier < 1)
										{
											// Fichier VIDE
											TexteTaille = texte("0 ", octets);
										}
										else
										{
											if (TailleFichier / noyau()._TERA_OCTETS < 1)	// Tera
											{
												if (TailleFichier / noyau()._GIGA_OCTETS < 1)	// Giga
												{
													if (TailleFichier / noyau()._MEGA_OCTETS < 1)	// Mega
													{
														if (TailleFichier / noyau()._KILO_OCTETS < 1)	// Kilo
															TexteTaille = texte(TailleFichier, " ", octets);	// OCTETS
														else
															TexteTaille = texte(texte(static_cast<double>(TailleFichier) / 1024).gauche(texte(static_cast<double>(TailleFichier) / 1024).cherche(".") + 1), " ", kilo);	// KILOS
													}
													else
														TexteTaille = texte(texte(TailleFichier / pow(1024, 2)).gauche(texte(TailleFichier / pow(1024, 2)).cherche(".") + 1), " ", mega);	// MEGA
												}
												else
													TexteTaille = texte(texte(TailleFichier / pow(1024, 3)).gauche(texte(TailleFichier / pow(1024, 3)).cherche(".") + 1), " ", giga);	// GIGA
											}
											else
												TexteTaille = texte(texte(TailleFichier / pow(1024, 4)).gauche(texte(TailleFichier / pow(1024, 4)).cherche(".") + 1), " ", tera);	// TERA
										}
									}

									// Fichier en cours - CRASH A REVOIR 10-JAN-2021
									Lines_array[b] = texte("F:", instance_FICHER_DOSSIER_.liste_Elements[b]);

									if (Mode_Affichage == 0 || Mode_Affichage == 1)
									{
										// Mode petite liste et mode moyenne liste

										if (instance_FICHER_DOSSIER_.liste_Elements[b].longueur() > 16)
										{
											// Si le nom est trop grand pour etre affiche
											systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, texte(instance_FICHER_DOSSIER_.liste_Elements[b].milieu(1, 14), "..."), 8, POS_Col_Nom, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
										}
										else
										{
											// Sinon on l'affiche normalement
											systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, instance_FICHER_DOSSIER_.liste_Elements[b], 8, POS_Col_Nom, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
										}
										systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, TexteTaille, 8, POS_Col_Taille, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
									}
									else
									{
										// Mode icones

										Chaine Nom_Element(instance_FICHER_DOSSIER_.liste_Elements[b]);

										if (Nom_Element.longueur() > Size_ICON_Text_MAX)
										{
											// Si le nom est trop grand pour etre affiche
											Nom_Element = texte(Nom_Element.milieu(1, 8), "...");
										}

										// Le positionner au centre de l'item
										int32_t Pos_X_name_item = Pos_lst_X - systeme().font_len(Nom_Element, systeme().font_manager.general_font, 8) / 2;

										// Et le dessier dans le buffer
										systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, Nom_Element, 8, Pos_X_name_item, 0 + Pos_lst_Y + 45, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
									}

									Chaine Extension;
									// Index de l'extension fichier
									int32_t Index_extension = sci().FORMAT_MAX;

									for (int32_t boucle = 1; boucle <= sci().FORMAT_MAX; boucle++)
									{
										if (!noyau().FORMAT_Extention[boucle].vide())
										{
											Extension = instance_FICHER_DOSSIER_.liste_Elements[b].milieu(instance_FICHER_DOSSIER_.liste_Elements[b].cherche_fin(".") + 1).majuscules();

											// Si extension correspond
											if (Extension == noyau().FORMAT_Extention[boucle])
											{
												Index_extension = boucle;
												break;
											}
										}
									}

									if (debogage())
										journal(en_francais()
											? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Extension : ", Extension, " associe avec l'icone (", Index_extension, ") '", noyau().FORMAT_Icones_min[Index_extension], "'")
											: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Extension : ", Extension, " associed with icon (", Index_extension, ") '", noyau().FORMAT_Icones_min[Index_extension], "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

									if (Mode_Affichage == 0 || Mode_Affichage == 1)
									{
										// Mode Petite icone et Moyenne icone

										// Si pas d'icone, on met l'icone inconnu
										if (noyau().FORMAT_Icones_min[Index_extension] == "NULL")
											Index_extension = noyau().FORMAT_INDEX_UNKNOW;

										// Icone fichier
										systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MIN_ID[Index_extension], IMG_BUFFER_ID, POS_Col_Icone, 0 + Pos_lst_Y);

										// Afficher la description
										if (noyau().FORMAT_Description[Index_extension].longueur() > 32)
										{
											// Si trop grand
											systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, texte(noyau().FORMAT_Description[Index_extension].milieu(1, 29), "..."), 8, POS_Col_Description, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
										}
										else
										{
											// Sinon on display normal
											systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, noyau().FORMAT_Description[Index_extension].milieu(1, 32), 8, POS_Col_Description, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
										}
									}
									else
									{
										// Mode Icone

										int32_t Pos_X_icon_item = arrondi(Pos_lst_X - static_cast<double>(Espacement_POS_X_icon) / 2);

										// Si pas d'icone, on met l'icone inconnu
										if (noyau().FORMAT_Icones_max[Index_extension] == "NULL")
											Index_extension = noyau().FORMAT_INDEX_UNKNOW;

										// Icone fichier
										systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MAX_ID[Index_extension], IMG_BUFFER_ID, Pos_X_icon_item, Pos_lst_Y);
									}
								}

								// ** Ajouter les autres attributs **
								Chaine Attribut_str;
								// Lecture Seule
								if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_ReadOnly)
									Attribut_str += "read only ";

								// Cache
								if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Hidden)
									Attribut_str += "hidden ";

								// Systeme
								if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_System)
									Attribut_str += "system ";

								// Archive
								if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Archive)
									Attribut_str += "";

								// Normal
								if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Normal)
									Attribut_str += "";

								if (Mode_Affichage == 0 || Mode_Affichage == 1)
								{
									// Afficher l'attribut de fichier
									systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, Attribut_str, 8, POS_Col_Attribut, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
								}
							}
						}
					}

					if (sci().EXP_SCROLL_ID > 0)
					{
						// Dessiner le scroll bar
						if (!DESKTOPMODE)
							systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().EXP_SCROLL_ID, IMG_BUFFER_ID, Scrol_Bar_PX, Scrol_Bar_PY);
					}
					else
						journal(en_francais()
							? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Impossible de dessiner le scroll bar")
							: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Unable to draw scroll bar"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
				}

				// Checker le clic !
				// Clic GAUCHE
				if (!INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Press)
				{
					if (cpc_mouse_state(0) == 1)
					{
						INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Press = true;

						// Clic AVANT le scrool bar
						if (Position_clic_X < Scrol_Bar_PX - Marge_Secu)	// 80 : marge anti-fausse manoeuvre
						{
							bool Clic_FICHIER = false;
							bool Clic_DOSSIER = false;
							Chaine Element;
							int32_t boucle = 0;

							if (Mode_Affichage == 0 || Mode_Affichage == 1)
							{
								// Mode Petite liste et Moyenne liste

								for (boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER_ELEMENTS; boucle++)
								{
									int32_t Pos_lst_Y = 1 + boucle * (8 + Espacement);

									if (Position_clic_Y >= Pos_lst_Y - static_cast<double>(ZoneClic) / 3)
									{
										if (Position_clic_Y <= Pos_lst_Y + ZoneClic)	// Si clic dans la zone
										{
											Element = Lines_array[boucle].milieu(3);

											if (Lines_array[boucle].milieu(1, 2) == "F:")
											{
												// FICHIER

												Clic_FICHIER = true;
												break;
											}
											else if (Lines_array[boucle].milieu(1, 2) == "D:")
											{
												// DOSSIER

												Clic_DOSSIER = true;
												break;
											}
										}
									}
								}
							}
							else
							{
								// Mode icone

								int32_t Pos_lst_X = 0;
								int32_t Pos_lst_Y = 0;

								int32_t boucle_X = 0;
								int32_t boucle_Y = 0;

								for (boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER_ELEMENTS; boucle++)
								{
									// Incrementer 1 par 1 position X des icones
									boucle_X++;

									// Calculer en pixels
									Pos_lst_X = arrondi(boucle_X * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

									// Si on arrive au rebord de l'explorer
									if (Pos_lst_X + Pos_Col_X_STEP >= Siz_X)
									{
										// On remet X a 1
										boucle_X = 0;

										// Re-calculer en pixels
										Pos_lst_X = arrondi(boucle_X * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

										// et on decend d'un etage Y
										boucle_Y++;

										// Calculer en pixels
										Pos_lst_Y = boucle_Y * Pos_Col_Y_STEP + 1;
									}

									// Checker la position du clic en X
									if (Position_clic_X > Pos_lst_X - static_cast<double>(Size_ICON_Text_MAX * 8) / 2 && Position_clic_X < Pos_lst_X + static_cast<double>(Size_ICON_Text_MAX * 8) / 2)
									{
										// Checker la position du clic en Y
										if (Position_clic_Y > Pos_lst_Y && Position_clic_Y < Pos_lst_Y + Pos_Col_Y_STEP)
										{
											// Retrouver l'element sur le quel l'utilisateur a clique
											Element = Lines_array[boucle].milieu(3);

											// Determiner si c'est un fichier ou dossier
											if (Lines_array[boucle].milieu(1, 2) == "F:")
											{
												// FICHIER

												Clic_FICHIER = true;
												break;
											}
											else if (Lines_array[boucle].milieu(1, 2) == "D:")
											{
												// DOSSIER

												Clic_DOSSIER = true;
												break;
											}
										}
									}
								}
								// Mode affichage
							}

							if (Clic_FICHIER)
							{
								// ==== C ' E S T   U N   F I C H I E R ====

								Chaine path_fichier;

								// FICHIER
								if (CPY_Source.milieu(CPY_Source.longueur()) == "\\")	// Y'a deja un '\' a la fin, on le delete
									path_fichier = texte(CPY_Source, Element);
								else
									path_fichier = texte(CPY_Source, "\\", Element);

								// On execute le fichier
								ccp().CpcdosCP_SHELL(Chaine(path_fichier), _CLE_, 3, 0, "");
							}
							else if (Clic_DOSSIER)
							{
								// ==== C ' E S T    U N    D O S S I E R ====

								if (Element == ".." || Element == "..\\")
								{
									// Recuperer le dernier

									Chaine txt_avant(INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE);

									if (CPY_Source.milieu(CPY_Source.longueur()) == "\\")	// Y'a deja un '\' a la fin, on le delete
										CPY_Source = CPY_Source.milieu(1, CPY_Source.longueur() - 1);

									// Chercher le dernier
									CPY_Source = CPY_Source.milieu(1, CPY_Source.cherche_fin("\\"));

									INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE = CPY_Source;

									if (DESKTOPMODE)
									{
										// Ouvrir un explorer
										ccp().CpcdosCP_SHELL(texte("/F:GUI.EXPLORER(", INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE, ")"), _CLE_, 3, 0, "");

										INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE = txt_avant;	// ne rien modifier ;)
									}
								}
								else
								{
									Chaine txt_avant(INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE);

									if (CPY_Source.milieu(CPY_Source.longueur()) == "\\")	// Y'a deja un '\' a la fin
										INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE = texte(CPY_Source, Element, "\\");
									else
									{
										if (!DisplayDrives)
											INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE = texte(CPY_Source, "\\", Element, "\\");
										else
											INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE = texte(CPY_Source, Element);
									}

									if (DESKTOPMODE)
									{
										// Ouvrir un explorer
										ccp().CpcdosCP_SHELL(texte("/F:GUI.EXPLORER(", INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE, ")"), _CLE_, 3, 0, "");

										INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE = txt_avant;	// ne rien modifier ;)
									}
								}

								// Put scrolling at 0 when it change directory
								INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y = 0;
								Reload = true;	// Recharger l'objet

								if (debogage())
									journal(en_francais()
										? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Changement de repertoire --> '", INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE, "'")
										: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Changing directory --> '", INST_INIT_GUI.GUI__EXPLORER[_index_].TEXTE, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

								// Clic Fichier/Dossier
							}

							// Marge securite
						}

						// Mouse state
					}

					// Press = false
				}

				// Si l'utilisateur a clique (mais pas dans les fichiers)
				if (cpc_mouse_state(0) == 1 && !Reload)
				{
					// Clic SUR le scroll bar

					// Recuperer la position du curseur RELATIF a la position du picturebox

					if (Position_clic_X > Scrol_Bar_PX && Position_clic_X < Scrol_Bar_PX + Scrol_Bar_SX)
					{
						// Put la position du curseur sur la barre

						INST_INIT_GUI.GUI__EXPLORER[_index_].SCROLLING_Y = arrondi(Position_clic_Y - static_cast<double>(Scrol_Bar_SY) / 2);
					}

					// reload = true
				}

				if (!DESKTOPMODE)
				{
					// Surligne uniquement s'il suvole
					if (Mode_Affichage == 0 || Mode_Affichage == 1)
					{
						// Mode petite et moyenne liste

						if (INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Survole)
						{
							if (Position_clic_X > 0 && Position_clic_X < Scrol_Bar_PX - Marge_Secu)	// 80 : marge securite
							{
								if (sci().EXP_Survole_ID > 0 && sci().EXP_Survole_LEFT_BORDER_ID > 0 && sci().EXP_Survole_RIGHT_BORDER_ID > 0)
								{
									int32_t Position_Y = arrondi(1 + static_cast<double>(Position_clic_Y) / Espacement * Espacement - static_cast<double>(Espacement) / 2);

									int32_t alpha_ = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE_OPACITY", 3, _CLE_).valeur());
									if (alpha_ < 1)
										alpha_ = 1;

									// Dessiner le scroll bar
									// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Modifier_BITMAP_CP(CPCDOS_INSTANCE.SCI_INSTANCE.EXP_Survole_LEFT_BORDER_ID, IMG_BUFFER_ID, 0, Position_Y, alpha_)
									systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().EXP_Survole_ID, IMG_BUFFER_ID, 0, Position_Y, alpha_);
								}
								else
								{
									// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Modifier_BITMAP_CP(CPCDOS_INSTANCE.SCI_INSTANCE.EXP_Survole_RIGHT_BORDER_ID, IMG_BUFFER_ID, Scrol_Bar_PX - 80, Position_Y, alpha_)
									journal(en_francais()
										? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Impossible de dessiner le scroll bar")
										: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Unable to drax scroll bar"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
								}
							}
						}
					}
					else
					{
						// Mode icone
						if (INST_INIT_GUI.GUI__EXPLORER[_index_].PROP_TYPE.Survole)
						{
							if (Position_clic_X > 0 && Position_clic_X < Scrol_Bar_PX - Marge_Secu)	// 80 : marge securite
							{
								if (sci().EXP_Survole_ICO_ID > 0)
								{
									int32_t Pos_lst_X = 0;
									int32_t Pos_lst_Y = 0;

									int32_t boucle_X = 0;
									int32_t boucle_Y = 0;

									for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER_ELEMENTS; boucle++)
									{
										// Incrementer 1 par 1 position X des icones
										boucle_X++;

										// Calculer en pixels
										Pos_lst_X = arrondi(boucle_X * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

										// Si on arrive au rebord de l'explorer
										if (Pos_lst_X + Pos_Col_X_STEP >= Siz_X)
										{
											// On remet X a 1
											boucle_X = 0;

											// Re-calculer en pixels
											Pos_lst_X = arrondi(boucle_X * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

											// et on decend d'un etage Y
											boucle_Y++;

											// Calculer en pixels
											Pos_lst_Y = boucle_Y * Pos_Col_Y_STEP + 1;
										}

										// Checker la position en X
										if (Position_clic_X > Pos_lst_X - static_cast<double>(Size_ICON_Text_MAX * 8) / 2 && Position_clic_X < Pos_lst_X + static_cast<double>(Size_ICON_Text_MAX * 8) / 2)
										{
											// Checker la position en Y
											if (Position_clic_Y > Pos_lst_Y && Position_clic_Y < Pos_lst_Y + static_cast<double>(Pos_Col_Y_STEP) / 2 + 20)
											{
												int32_t alpha_ = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.EXPLORER.SURVOLE_OPACITY", 3, _CLE_).valeur());
												if (alpha_ < 1)
													alpha_ = 1;

												// Dessiner le scroll bar
												systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().EXP_Survole_ICO_ID, IMG_BUFFER_ID, arrondi(Pos_lst_X - static_cast<double>(Size_ICON_Text_MAX * 8) / 2), Pos_lst_Y, alpha_);
											}
										}
									}
								}
								else
									journal(en_francais()
										? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Impossible de dessiner le scroll bar")
										: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Unable to drax scroll bar"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
							}
						}
					}
					// Desktop mode
				}

				// Rechargement de l'objet
				if (Reload)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Demande de rechargement graphique de l'objet. Changement de repertoire --> ", CPY_Source)
							: texte("[SCI] Creer_Explorer() [0x", Chaine::hexa(_CLE_), "] Asking to reload graphic object. Changing directory --> ", CPY_Source), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}
				else
				{
					if (!DESKTOPMODE)
					{
						// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Dessiner_ecran(CPCDOS_INSTANCE.SCI_INSTANCE.BACKGROUND_IMAGE, 0, 0, 0, 0, Siz_X , Siz_Y, true, Couleur_ALPHA)
						systeme().Memoire_MAP.Dessiner_ecran(IMG_BUFFER_ID, Pos_X, Pos_Y, 0, 0, Siz_X, Siz_Y, true, Couleur_ALPHA);
					}
					else
					{
						// Copier le buffer dans une page video avec le fond d'ecran neutre
						entrer_section_critique();

						ecran_pages(noyau()._PAGE_VIDEO_FOND_IMG, noyau()._PAGE_VIDEO_WORK);
						// Copier le fond d'ecran
						// Flip 3, 4

						systeme().Memoire_MAP.Dessiner_ecran(IMG_BUFFER_ID, Pos_X, Pos_Y, 0, 0, Siz_X, Siz_Y, true, Couleur_ALPHA);

						sortir_section_critique();
						ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
					}
				}

				// reload
			}
			// IF fenetre_focus
		}
	}

	resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__EXPLORER[_index_].Identification_Objet.Handle);	// OK

	INST_INIT_GUI.GUI__EXPLORER[_index_].BIT_ORG = systeme().get_BitsparPixels();
	return resultat;
}
