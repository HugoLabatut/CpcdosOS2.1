#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_ListBox(int32_t _index_, int32_t _INDEX_PID_)
{
	int32_t resultat = 0;
	Chaine Message_erreur;

	journal(texte("[SCI] Creer_ListBox() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__LISTBOX[_index_].Identification_Objet.Nom, "' --> window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[SCI] Creer_ListBox() Creation du Listbox en cours ...", "[SCI] Creer_ListBox() Graphic ListBox creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__LISTBOX[_index_].Initialisation_OK)
		{
			// Premiere initialisation
			INST_INIT_GUI.GUI__LISTBOX[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Incrementer le nombre d'objets present dans la fenetre parent
			INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

			// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
			// pour la restitution graphique des objets dans l'ordre de la creation
			for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			{
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
				{
					INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("LISTBOX:", _index_);
					break;
				}
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Press)
		{
			if (cpc_mouse_state(0) == 0)
				INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Press = false;
		}

		if (true)
		{
			bool Reload = true;
			while (Reload)
			{
				Reload = false;

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
						: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

				int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
				int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE

				Chaine Texte(INST_INIT_GUI.GUI__LISTBOX[_index_].TEXTE);

				int32_t Pos_X = INST_INIT_GUI.GUI__LISTBOX[_index_].POS_X + Pos_Fenetre_X;

				int32_t Pos_Y = INST_INIT_GUI.GUI__LISTBOX[_index_].POS_Y + Pos_Fenetre_Y;

				// Correction
				if (INST_INIT_GUI.GUI__LISTBOX[_index_].SCROLLING_Y < 1)
					INST_INIT_GUI.GUI__LISTBOX[_index_].SCROLLING_Y = 1;
				int32_t SCROLLING_Y = INST_INIT_GUI.GUI__LISTBOX[_index_].SCROLLING_Y;

				int32_t Siz_X = INST_INIT_GUI.GUI__LISTBOX[_index_].SIZ_X;
				int32_t Siz_Y = INST_INIT_GUI.GUI__LISTBOX[_index_].SIZ_Y;

				int32_t IMG_BUFFER_ID = INST_INIT_GUI.GUI__LISTBOX[_index_].IMG_BUFFER_ID;

				// Mode bureau
				bool DESKTOPMODE = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.DESKTOPMODE;

				int32_t Couleur_R = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Couleur_CTN_R;
				int32_t Couleur_V = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Couleur_CTN_V;
				int32_t Couleur_B = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Couleur_CTN_B;

				int32_t Couleur_Select_R = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SELECTED_COLOR_R", 3, _CLE_).valeur());
				int32_t Couleur_Select_G = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SELECTED_COLOR_G", 3, _CLE_).valeur());
				int32_t Couleur_Select_B = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SELECTED_COLOR_B", 3, _CLE_).valeur());

				int32_t Couleur_FNT_R = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Couleur_FNT_R;
				int32_t Couleur_FNT_V = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Couleur_FNT_V;
				int32_t Couleur_FNT_B = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Couleur_FNT_B;

				Chaine Image(INST_INIT_GUI.GUI__LISTBOX[_index_].IMAGE);

				int32_t Couleur_ALPHA = 0;

				bool DisplayDrives = false;

				int32_t Mode_Affichage = INST_INIT_GUI.GUI__LISTBOX[_index_].Mode_Affichage;

				// Position des colonnes
				int32_t POS_Col_Icone = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.ICON_COL_PX", 3, _CLE_).valeur());
				int32_t POS_Col_Nom = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.NAME_COL_PX", 3, _CLE_).valeur());

				int32_t Pos_Col_X_STEP = 100;
				int32_t Pos_Col_Y_STEP = 80;

				// Taille de la BAR
				int32_t Scrol_Bar_SX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SCROLLBAR_SIZE_X", 3, _CLE_).valeur());
				int32_t Scrol_Bar_SY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SCROLLBAR_SIZE_Y", 3, _CLE_).valeur());

				// Position de la BAR (selon sa taille)
				int32_t Scrol_Bar_PX = Siz_X - Scrol_Bar_SX;
				int32_t Scrol_Bar_PY = SCROLLING_Y;

				// Marge 'anti-clic'
				int32_t Marge_Secu = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.NO_CLICABLE_ZONE", 3, _CLE_).valeur());

				// Recuperer la position du curseur RELATIF a la position du picturebox
				int32_t Position_clic_X = cpc_mouse_state(1) - Pos_X;
				int32_t Position_clic_Y = cpc_mouse_state(2) - Pos_Y;

				Chaine Lines_array[129];
				int32_t ZoneClic = 16;
				int32_t Espacement = 16;

				int32_t Size_ICON_Text_MAX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.ICON_MODE.NAME_SIZE_MAX", 3, _CLE_).valeur());
				int32_t Espacement_POS_X_icon = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.ICON_MODE.SPACING", 3, _CLE_).valeur());
				ListeFichiers instance_FICHER_DOSSIER_;

				// ---- LISTE DES ELEMENTS ----
				Chaine Text_work(Texte);
				instance_FICHER_DOSSIER_.nb_elements = 0;
				for (int32_t boucle = 1; boucle <= instance_FICHER_DOSSIER_.nb_MAX_elements; boucle++)
				{
					// S'il y a plusieurs elements
					if (Text_work.cherche(";") > 0)
					{
						// Recuperer l'item
						Chaine item = Text_work.milieu(1, Text_work.cherche(";") - 1);

						// Cuter apres le ;
						Text_work = Text_work.milieu(Text_work.cherche(";") + 1);

						instance_FICHER_DOSSIER_.nb_elements++;
						instance_FICHER_DOSSIER_.liste_Elements[boucle] = item;
					}
					else
					{
						// S'il y a/reste 1 seul element
						instance_FICHER_DOSSIER_.nb_elements++;
						instance_FICHER_DOSSIER_.liste_Elements[boucle] = Text_work;

						break;
					}
				}

				// ---- LISTE DES ICONES ----
				Chaine image_work(Image);
				instance_FICHER_DOSSIER_.nb_elements = 0;
				for (int32_t boucle = 1; boucle <= instance_FICHER_DOSSIER_.nb_MAX_elements; boucle++)
				{
					// S'il y a plusieurs elements
					if (image_work.cherche(";") > 0)
					{
						// Recuperer l'item
						Chaine item = image_work.milieu(1, image_work.cherche(";") - 1);

						// Cuter apres le ;
						image_work = image_work.milieu(image_work.cherche(";") + 1);

						instance_FICHER_DOSSIER_.nb_elements++;
						instance_FICHER_DOSSIER_.liste_icons[boucle] = arrondi(item.valeur());
					}
					else
					{
						// S'il y a/reste 1 seul element
						instance_FICHER_DOSSIER_.nb_elements++;
						instance_FICHER_DOSSIER_.liste_icons[boucle] = arrondi(image_work.valeur());

						break;
					}
				}

				Chaine Path_ListBox_program = ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.PROGRAM", 3, _CLE_).majuscules();

				// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
				sci().generer_ContextMenu_properties(sci().GUI_TYPE.Listbox, _index_, INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.OBJ_context_menu);

				if (INST_INIT_GUI.DEPLACEMENT > 0)
				{
					if (INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Alpha < 150)
						Couleur_ALPHA = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Alpha;
					else
						Couleur_ALPHA = 150;
				}
				else
				{
					// Alpha programme
					Couleur_ALPHA = INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Alpha;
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
								? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] La taille a changee, rechargement du buffer en ", Siz_X, "x", Siz_Y)
								: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Size has changed, reloading buffer to ", Siz_X, "x", Siz_Y), dbg().Couleur_Normal, DATE, RetourVAR.texte());
					}
				}

				if (IMG_BUFFER_ID == 0)
				{
					if (!DESKTOPMODE)
					{
						journal(texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Background image buffer"), dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());
						INST_INIT_GUI.GUI__LISTBOX[_index_].IMG_BUFFER_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("ListBox(", _index_, ")"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, Couleur_ALPHA, static_cast<int32_t>(INST_INIT_GUI.GUI__LISTBOX[_index_].Identification_Objet.Handle));
					}
					else
					{
						journal(texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Desktop mode buffer"), dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());
						// this.INST_INIT_GUI.GUI__ListBox(_index_).IMG_BUFFER_ID = CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Creer_BITMAP("ListBox_Desktop(" & _index_ & ")", Siz_X, Siz_Y, 255, 0, 255, 0, this.INST_INIT_GUI.GUI__ListBox(_index_).Identification_Objet.Handle)
						INST_INIT_GUI.GUI__LISTBOX[_index_].IMG_BUFFER_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.DESKTOP.BACKGROUND", 3, _CLE_), static_cast<int32_t>(INST_INIT_GUI.GUI__LISTBOX[_index_].Identification_Objet.Handle));
						systeme().Memoire_MAP.ReSize_BITMAP(INST_INIT_GUI.GUI__LISTBOX[_index_].IMG_BUFFER_ID, Siz_X, Siz_Y);
					}

					IMG_BUFFER_ID = INST_INIT_GUI.GUI__LISTBOX[_index_].IMG_BUFFER_ID;
				}

				journal(texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] ListBox(", _index_, ") --> Buffer ID ", IMG_BUFFER_ID, " Buffer size ", Siz_X, "x", Siz_Y), dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());

				if (sci().LST_BACKGROUND_ID == 0)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Premier chargement du background")
							: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] First background loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					sci().LST_BACKGROUND_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.BACKGROUND", 3, _CLE_), sci().icon_ID);
				}

				// Charger ler scroll bar si pas charge
				if (sci().EXP_SCROLL_ID == 0)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Premier chargement du scroll bar")
							: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] First scroll bar loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					sci().EXP_SCROLL_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SCROLLBAR", 3, _CLE_), sci().icon_ID);
				}

				if (Mode_Affichage == 0 || Mode_Affichage == 1)
				{
					// Charger ler survole si pas charge
					if (sci().EXP_Survole_ID == 0)
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Premier chargement du SURVOL bar")
								: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] First SURVOL bar loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						sci().EXP_Survole_LEFT_BORDER_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE_LEFT_BORDER", 3, _CLE_), sci().icon_ID);

						sci().EXP_Survole_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE", 3, _CLE_), sci().icon_ID);

						systeme().Memoire_MAP.ReSize_BITMAP(sci().EXP_Survole_ID, Scrol_Bar_PX - Marge_Secu, arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE_SIZE_Y", 3, _CLE_).valeur()));

						sci().EXP_Survole_RIGHT_BORDER_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE_RIGHT_BORDER", 3, _CLE_), sci().icon_ID);
					}
				}
				else
				{
					if (sci().EXP_Survole_ICO_ID == 0)
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Premier chargement du SURVOL bar")
								: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] First SURVOL bar loading"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						sci().EXP_Survole_ICO_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE", 3, _CLE_), sci().icon_ID);

						// Mode icone
						systeme().Memoire_MAP.ReSize_BITMAP(sci().EXP_Survole_ICO_ID, Pos_Col_X_STEP, arrondi(static_cast<double>(Pos_Col_Y_STEP) / 2 + 20));
					}
				}

				// Effacer le buffer avec la couleur de fond avant chaque frame (evite les artefacts visuels)
				if (!DESKTOPMODE)
				{
					void* _lb_ptr_ = systeme().Memoire_MAP.Recuperer_BITMAP_PTR(IMG_BUFFER_ID);
					if (_lb_ptr_ != nullptr)
						tracer(_lb_ptr_, Zone{ 0, 0, Siz_X - 1, Siz_Y - 1 }, rvba(Couleur_R, Couleur_V, Couleur_B, 255), PLEIN);
				}
				// Push l'image background sur le buffer
				if (!DESKTOPMODE)
					systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().LST_BACKGROUND_ID, IMG_BUFFER_ID, 0, 0);

				{
					{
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

								// Si on arrive au rebord de l'ListBox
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

							// Dossier en cours
							Lines_array[b] = instance_FICHER_DOSSIER_.liste_Elements[b];

							if (Mode_Affichage == 0 || Mode_Affichage == 1)
							{
								// Icone MIN

								if (INST_INIT_GUI.GUI__LISTBOX[_index_].SELECTIONNE_index == b)
								{
									// Couleur du selectionne
									systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, instance_FICHER_DOSSIER_.liste_Elements[b], 12, POS_Col_Nom, 0 + Pos_lst_Y + 9, Couleur_Select_R, Couleur_Select_G, Couleur_Select_B);
								}
								else
								{
									// Couleur du NON selectionne
									systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, instance_FICHER_DOSSIER_.liste_Elements[b], 12, POS_Col_Nom, 0 + Pos_lst_Y + 9, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
								}

								systeme().Memoire_MAP.Modifier_BITMAP_CP(instance_FICHER_DOSSIER_.liste_icons[b], IMG_BUFFER_ID, POS_Col_Icone, 0 + Pos_lst_Y);
							}
							else
							{
								// Icone MAX
								Chaine Nom_element(instance_FICHER_DOSSIER_.liste_Elements[b]);

								int32_t Pos_X_icon_item = arrondi(Pos_lst_X - static_cast<double>(Espacement_POS_X_icon) / 2);
								int32_t Pos_X_name_item = Pos_lst_X - systeme().font_len(Nom_element, systeme().font_manager.general_font, 12) / 2;

								if (INST_INIT_GUI.GUI__LISTBOX[_index_].SELECTIONNE_index == b)
									systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, Nom_element, 12, Pos_X_name_item, 0 + Pos_lst_Y + 45, Couleur_Select_R, Couleur_Select_G, Couleur_Select_B);
								else
									systeme().Memoire_MAP.Modifier_BITMAP_texte(IMG_BUFFER_ID, Nom_element, 12, Pos_X_name_item, 0 + Pos_lst_Y + 45, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
								if (DisplayDrives)
									systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MAX_ID[noyau().FORMAT_INDEX_UNKNOW], IMG_BUFFER_ID, Pos_X_icon_item, 0 + Pos_lst_Y);
								else
									systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().FORMAT_file_icon_MAX_ID[noyau().FORMAT_INDEX_DIR], IMG_BUFFER_ID, Pos_X_icon_item, 0 + Pos_lst_Y);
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
							? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Impossible de dessiner le scroll bar")
							: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Unable to drax scroll bar"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
				}

				// Checker le clic !
				// Clic GAUCHE
				if (!INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Press)
				{
					if (cpc_mouse_state(0) == 1)
					{
						INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Press = true;

						// Clic AVANT le scrool bar
						if (Position_clic_X < Scrol_Bar_PX - Marge_Secu)	// 80 : marge anti-fausse manoeuvre
						{
							bool Clic_DOSSIER = false;
							Chaine Element;
							int32_t boucle = 0;

							if (Mode_Affichage == 0 || Mode_Affichage == 1)
							{
								// Mode Petite liste et Moyenne liste

								for (boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX_ELEMENTS; boucle++)
								{
									int32_t Pos_lst_Y = 1 + boucle * (8 + Espacement);

									if (Position_clic_Y >= Pos_lst_Y - static_cast<double>(ZoneClic) / 3)
									{
										if (Position_clic_Y <= Pos_lst_Y + ZoneClic)	// Si clic dans la zone
										{
											Element = Lines_array[boucle];

											// Memoriser le texte selectionne
											INST_INIT_GUI.GUI__LISTBOX[_index_].SELECTIONNE_index = boucle;
											INST_INIT_GUI.GUI__LISTBOX[_index_].SELECTIONNE_str = Element;

											Clic_DOSSIER = true;
											break;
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

								for (boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX_ELEMENTS; boucle++)
								{
									// Incrementer 1 par 1 position X des icones
									boucle_X++;

									// Calculer en pixels
									Pos_lst_X = arrondi(boucle_X * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

									// Si on arrive au rebord de l'ListBox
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
											Element = Lines_array[boucle];

											Clic_DOSSIER = true;
											break;
										}
									}
								}
								// Mode affichage
							}

							if (Clic_DOSSIER)
							{
								if (debogage())
									journal(texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] SELECTION --> '", Element, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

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

						INST_INIT_GUI.GUI__LISTBOX[_index_].SCROLLING_Y = arrondi(Position_clic_Y - static_cast<double>(Scrol_Bar_SY) / 2);
					}

					// reload = true
				}

				if (!DESKTOPMODE)
				{
					// Surligne uniquement s'il suvole
					if (Mode_Affichage == 0 || Mode_Affichage == 1)
					{
						// Mode petite et moyenne liste

						if (INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Survole)
						{
							if (Position_clic_X > 0 && Position_clic_X < Scrol_Bar_PX - Marge_Secu)	// 80 : marge securite
							{
								if (sci().EXP_Survole_ID > 0 && sci().EXP_Survole_LEFT_BORDER_ID > 0 && sci().EXP_Survole_RIGHT_BORDER_ID > 0)
								{
									int32_t Position_Y = arrondi(1 + static_cast<double>(Position_clic_Y) / Espacement * Espacement - static_cast<double>(Espacement) / 2);

									int32_t alpha_ = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE_OPACITY", 3, _CLE_).valeur());
									if (alpha_ < 1)
										alpha_ = 1;

									// Dessiner le scroll bar
									systeme().Memoire_MAP.Modifier_BITMAP_CP(sci().EXP_Survole_ID, IMG_BUFFER_ID, 0, Position_Y, alpha_);
								}
								else
									journal(en_francais()
										? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Impossible de dessiner le scroll bar")
										: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Unable to drax scroll bar"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
							}
						}
					}
					else
					{
						// Mode icone
						if (INST_INIT_GUI.GUI__LISTBOX[_index_].PROP_TYPE.Survole)
						{
							if (Position_clic_X > 0 && Position_clic_X < Scrol_Bar_PX - Marge_Secu)	// 80 : marge securite
							{
								if (sci().EXP_Survole_ICO_ID > 0)
								{
									int32_t Pos_lst_X = 0;
									int32_t Pos_lst_Y = 0;

									int32_t boucle_X = 0;
									int32_t boucle_Y = 0;

									for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX_ELEMENTS; boucle++)
									{
										// Incrementer 1 par 1 position X des icones
										boucle_X++;

										// Calculer en pixels
										Pos_lst_X = arrondi(boucle_X * Pos_Col_X_STEP + 1 - static_cast<double>(Pos_Col_X_STEP) / 2);

										// Si on arrive au rebord de l'ListBox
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
												int32_t alpha_ = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LISTBOX.SURVOLE_OPACITY", 3, _CLE_).valeur());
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
										? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Impossible de dessiner le scroll bar")
										: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Unable to drax scroll bar"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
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
							? texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Demande de rechargement graphique de l'objet. Changement de repertoire --> ", CPY_Source)
							: texte("[SCI] Creer_ListBox() [0x", Chaine::hexa(_CLE_), "] Asking to reload graphic object. Changing directory --> ", CPY_Source), dbg().Couleur_Action, DATE, RetourVAR.texte());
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

	resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__LISTBOX[_index_].Identification_Objet.Handle);	// OK

	INST_INIT_GUI.GUI__LISTBOX[_index_].BIT_ORG = systeme().get_BitsparPixels();
	return resultat;
}
