#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_Fenetre(int32_t _index_)
{
	int32_t resultat = 0;
	Chaine Message_erreur;

	journal(texte("[SCI] Creer_Window() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] Window '", INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Nom, "' title '", INST_INIT_GUI.GUI__FENETRE[_index_].TITRE, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[SCI] Creer_Window() Creation de la fenetre graphique en cours ...", "[SCI] Creer_Window() Graphic window creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__FENETRE[_index_].Initialisation_OK)
		{
			// Premiere initialisation
			INST_INIT_GUI.GUI__FENETRE[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (debogage())
			journal(en_francais()
				? texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
				: texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		// return this.INST_INIT_GUI.GUI__FENETRE(_index_).Identification_Objet.Handle

		// Mode bureau
		bool DESKTOPMODE = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.DESKTOPMODE;

		if (DESKTOPMODE)
		{
			journal(en_francais()
				? texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] mode desktop (index ", _index_, ").")
				: texte("[SCI] Creer_Window() [0x", Chaine::hexa(_CLE_), "] Desktop mode (index ", _index_, ")."), dbg().Couleur_SURBRILLE, DATE | OBLIGATOIRE, RetourVAR.texte());
			sci().DESKTOPMODE_Index_Fenetre = _index_;
		}
		else
		{
			{
				int32_t TYPE_OBJ = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.TYPE_OBJ;

				int32_t Pos_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_X;
				int32_t Pos_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_Y;

				int32_t POS_Titre_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_TITRE_X;
				int32_t POS_Titre_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_TITRE_Y;

				int32_t Siz_Titre = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_TITRE;

				bool CONTENEUR_COMPLET = INST_INIT_GUI.GUI__FENETRE[_index_].CONTENEUR_COMPLET;
				if (CONTENEUR_COMPLET)	// Le conteneur vraiment au complet
					Siz_Titre = 0;

				int32_t Taille_X_ecran = systeme().get_Resolution_X();
				int32_t Taille_Y_ecran = systeme().get_Resolution_Y();

				int32_t Siz_X = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_X;
				int32_t Siz_Y = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_Y;

				// Pas necessaire car deja fait en amont
				if (sci().INST_INIT_GUI.DEPLACEMENT > 0)
				{
					// Faire des corrections a la source
					sci().Collision_correction(_index_);
				}

				if (!CONTENEUR_COMPLET)
				{
					Pos_Y = Pos_Y - Siz_Titre;
					Siz_Y = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_Y + Siz_Titre + 4;
				}
				else
				{
					Pos_Y = Pos_Y + 2;
					Siz_Y = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_Y + 1;
				}

				Chaine Titre(INST_INIT_GUI.GUI__FENETRE[_index_].TITRE);

				Chaine IMG_TITRE(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_TITRE);

				// Icone application
				Chaine ICONE_CHEMIN(INST_INIT_GUI.GUI__FENETRE[_index_].ICONE);
				Chaine ICONE_ANCIEN(INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_ANCIEN);
				int32_t POS_ICONE_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_ICONE_X;
				int32_t POS_ICONE_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_ICONE_Y;
				int32_t POS_ICONE_POS = INST_INIT_GUI.GUI__FENETRE[_index_].POS_ICONE_POS;
				int32_t SIZ_ICONE_X = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_ICONE_X;

				// Icone bouton fermeture
				Chaine BT_CLOSE_CHEMIN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_CLOSE);
				Chaine BT_CLOSE_ANCIEN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_CLOSE_ANCIEN);

				int32_t POS_BT_CLOSE_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_CLOSE_X;
				int32_t POS_BT_CLOSE_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_CLOSE_Y;
				int32_t POS_BT_CLOSE_POS = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_CLOSE_POS;
				int32_t SIZ_BT_CLOSE_X = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_BT_CLOSE_X;

				// Icone bouton agrandissement
				Chaine BT_SIZEUP_CHEMIN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_SIZEUP);
				Chaine BT_SIZEUP_ANCIEN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_SIZEUP_ANCIEN);

				int32_t POS_BT_SIZEUP_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_SIZEUP_X;
				int32_t POS_BT_SIZEUP_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_SIZEUP_Y;
				int32_t POS_BT_SIZEUP_POS = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_SIZEUP_POS;

				// Icone bouton resize
				Chaine BT_SIZEDOWN_CHEMIN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_SIZEDOWN);
				Chaine BT_SIZEDOWN_ANCIEN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_SIZEDOWN_ANCIEN);

				int32_t POS_BT_SIZEDOWN_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_SIZEDOWN_X;
				int32_t POS_BT_SIZEDOWN_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_SIZEDOWN_Y;
				int32_t POS_BT_SIZEDOWN_POS = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_SIZEDOWN_POS;

				// Icone reduction
				Chaine BT_REDUCT_CHEMIN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_REDUCT);
				Chaine BT_REDUCT_ANCIEN(INST_INIT_GUI.GUI__FENETRE[_index_].BT_REDUCT_ANCIEN);

				int32_t POS_BT_REDUCT_X = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_REDUCT_X;
				int32_t POS_BT_REDUCT_Y = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_REDUCT_Y;
				int32_t POS_BT_REDUCT_POS = INST_INIT_GUI.GUI__FENETRE[_index_].POS_BT_REDUCT_POS;
				int32_t SIZ_BT_REDUCT_X = INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_BT_REDUCT_X;

				int32_t SizeUP = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.SizeUP ? -1 : 0;
				int32_t Sizeable = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Sizeable ? -1 : 0;
				int32_t Reductable = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Reductable ? -1 : 0;

				int32_t Fermable = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Fermable ? -1 : 0;

				int32_t Ombre = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Ombre;

				int32_t Ombre_PX = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Ombre_PX;
				int32_t Ombre_PY = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Ombre_PY;

				if (INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.IsPriority)
					journal(selon_langue("[SCI] Creer_Window() Est une fenetre prioritaire!", "[SCI] Creer_Window() Window is in priority !"), dbg().Couleur_VALIDATION, DATE);

				// Checker si la fenetre est prioritaire ou non
				if (sci().priority_window == 0)
				{
					if (INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.IsPriority)
						sci().priority_window = _index_;
				}

				int32_t Couleur_ALPHA = 0;

				// Si la fenetre est en cours de deplacement alors on la rend transparente
				if (INST_INIT_GUI.DEPLACEMENT > 0)
				{
					// Si la fenetre est deja bien transparente
					if (INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Alpha < 150)
						Couleur_ALPHA = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Alpha;
					else
						Couleur_ALPHA = 150;
				}
				else
					Couleur_ALPHA = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Alpha;

				int32_t Couleur_FOND_R = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Couleur_CTN_R;
				int32_t Couleur_FOND_V = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Couleur_CTN_V;
				int32_t Couleur_FOND_B = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Couleur_CTN_B;

				int32_t Couleur_TITRE_R = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Couleur_TITRE_R;
				int32_t Couleur_TITRE_V = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Couleur_TITRE_B;
				int32_t Couleur_TITRE_B = INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Couleur_TITRE_B;

				// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
				sci().generer_ContextMenu_properties(sci().GUI_TYPE.Fenetre, _index_, INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.OBJ_context_menu);

				if (INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID <= 0)
				{
					if (debogage())
						journal(selon_langue("[SCI] Creer_Window() Pas de buffer! (BUFFER_WINDOW_IMG_ID)", "[SCI] Creer_Window() No buffer! (BUFFER_WINDOW_IMG_ID)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

					INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("Window_buffer(", _index_, ")"), Siz_X, Siz_Y, 255, 0, 255, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Window() Buffer cree ! (", INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, ")")
							: texte("[SCI] Creer_Window() Created ! (", INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, ")"), dbg().Couleur_OK, DATE, RetourVAR.texte());
				}

				// Type 0 : Fenetre normale
				// Type 1 : Fenetre normale mais conteneur transparent
				// Type 2 : Fenetre normale sans bitmap de titre
				// Type 3 : Fenetre normale sans bitmap de titre + conteneur transparent
				// Type 4 : Fenetre sans barre de titre
				// Type 5 : Fenetre sans barre de titre + conteneur transparent

				if (TYPE_OBJ == 0)
					journal(en_francais()
						? texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Fenetre normale")
						: texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Normal Window"), dbg().Couleur_OK, DATE, RetourVAR.texte());
				else if (TYPE_OBJ == 1)
					journal(en_francais()
						? texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Fenetre normale, mais conteneur transparent")
						: texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Normal Window, but transparent contener"), dbg().Couleur_OK, DATE, RetourVAR.texte());
				else if (TYPE_OBJ == 2)
					journal(en_francais()
						? texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Fenetre normale sans bitmap de titre")
						: texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Normal Window without title bitmap"), dbg().Couleur_OK, DATE, RetourVAR.texte());
				else if (TYPE_OBJ == 3)
					journal(en_francais()
						? texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Fenetre normale sans bitmap de titre + conteneur transparent")
						: texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Normal Window without title bitmap + transparent contener"), dbg().Couleur_OK, DATE, RetourVAR.texte());
				else if (TYPE_OBJ == 4)
				{
					journal(en_francais()
						? texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Fenetre sans barre de titre")
						: texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Window without title bar"), dbg().Couleur_OK, DATE, RetourVAR.texte());

					// No title bar pagging
					INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_TITRE = 0;
				}
				else if (TYPE_OBJ == 5)
				{
					journal(en_francais()
						? texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Fenetre sans barre de titre + conteneur transparent")
						: texte("[SCI] Creer_Window() [", TYPE_OBJ, "] Window without title bar + transparent contener"), dbg().Couleur_OK, DATE, RetourVAR.texte());

					// No title bar pagging
					INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_TITRE = 0;
				}

				if (TYPE_OBJ < 5)
				{
					if (((TYPE_OBJ == 0 || TYPE_OBJ == 1) || TYPE_OBJ == 2) || TYPE_OBJ == 3)
					{
						if (sci().INST_INIT_GUI.REDIMENTIONNEMENT == 0)
						{
							// Charger le de reduction si non charge
							if (sci().BT_REDUCT_IMG_ID < 1)
								sci().BT_REDUCT_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(BT_REDUCT_CHEMIN), static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

							// Charger le de retrecissement si non charge
							if (sci().BT_SIZEDOWN_IMG_ID < 1)
								sci().BT_SIZEDOWN_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(BT_SIZEDOWN_CHEMIN), static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

							// Charger le d'agrandissement si non charge
							if (sci().BT_SIZEUP_IMG_ID < 1)
								sci().BT_SIZEUP_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(BT_SIZEUP_CHEMIN), static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

							// Charger le de fermeture si non charge
							if (sci().BT_CLOSE_IMG_ID < 1)
								sci().BT_CLOSE_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(BT_CLOSE_CHEMIN), static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

							if (INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_IMG_ID < 1)
								INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(ICONE_CHEMIN), static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

							if (!INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_LOADED)
							{
								int32_t NombreBitmapDeleted = 0;
								journal(selon_langue("[SCI] Creer_Window() Recherche d'eventuels bitmap non liberes de la memoire", "[SCI] Creer_Window() Search for possible bitmaps not freed from memory "), dbg().Couleur_Action, DATE, RetourVAR.texte());

								for (int32_t index = 0; index <= array_design_MAX; index++)
								{
									// Transferer les proprietes du design dans la fenetre
									if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index] > 0)
									{
										systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index]);
										systeme().Memoire_MAP.Supprimer_BITMAP(design_Image_ID_org[index]);

										NombreBitmapDeleted++;
									}
								}

								if (NombreBitmapDeleted > 0)
									journal(en_francais()
										? texte("[SCI] Creer_Window() ", NombreBitmapDeleted, " bitmaps supprimes")
										: texte("[SCI] Creer_Window() ", NombreBitmapDeleted, " deleted bitmaps"), dbg().Couleur_OK, DATE, RetourVAR.texte());

								if (debogage())
									journal(selon_langue("[SCI] Creer_Window() Recuperation des proprietes graphiques", "[SCI] Creer_Window() Getting design property"), dbg().Couleur_Action, DATE, RetourVAR.texte());
								// Recuperer les donnees (win_dgn.cpc)
								for (int32_t index = 0; index <= array_design_MAX; index++)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Creer_Window() Lecture index ", index)
											: texte("[SCI] Creer_Window() Reading index ", index), dbg().Couleur_Action, DATE, RetourVAR.texte());

									Chaine Retour;
									// Path image
									Retour = ccp().CCP_Lire_Variable(texte("design_image[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_image[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image[index] = Retour;
										else
											continue;
									}

									// Position relative
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_pos_relative[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_pos_relative[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_pos_relative[index] = arrondi(Retour.valeur());
									}

									// Position X
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_px[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_px[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_px[index] = arrondi(Retour.valeur());
									}

									// Position y
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_py[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_py[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_py[index] = arrondi(Retour.valeur());
									}

									// Size X
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_sx[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_sx[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_sx[index] = arrondi(Retour.valeur());
									}

									// Size Y
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_sy[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_sy[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_sy[index] = arrondi(Retour.valeur());
									}

									// Parameters
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_param[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_param[", index, "] --> '", Retour, "'"), dbg().Couleur_VALIDATION, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_param[index] = Retour;
									}

									// Alpha opacite
									Retour = ccp().CCP_Lire_Variable(texte("design_Image_alpha[", index, "]"), 4, _CLE_);
									journal(texte("[SCI] design_Image_alpha[", index, "] --> '", Retour, "'"), dbg().Couleur_Action, SIMPLE, RetourVAR.texte());
									if (Retour.longueur() > 0)
									{
										if (Retour.cherche(noyau()._CONTENU_IMPROPABLE) <= 0)
											design_Image_alpha[index] = arrondi(Retour.valeur());
									}
								}

								if (debogage())
								{
									if (en_francais())
									{
										journal("[SCI] Creer_Window() Lecture des proprietes termine", dbg().Couleur_OK, DATE, RetourVAR.texte());
										journal("[SCI] Creer_Window() Initialisation des elements graphiques", dbg().Couleur_Action, DATE, RetourVAR.texte());
									}
									else
									{
										journal("[SCI] Creer_Window() Reading properties terminated", dbg().Couleur_OK, DATE, RetourVAR.texte());
										journal("[SCI] Creer_Window() Initializing graphic properties", dbg().Couleur_Action, DATE, RetourVAR.texte());
									}
								}

								for (int32_t index = 0; index <= array_design_MAX; index++)
								{
									// Transferer les proprietes du design dans la fenetre
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image[index] = design_Image[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index] = design_Image_ID[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index] = design_Image_param[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_pos_relative[index] = design_Image_pos_relative[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index] = design_Image_px[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_py[index] = design_Image_py[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index] = design_Image_sx[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index] = design_Image_sy[index];
									INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_alpha[index] = design_Image_alpha[index];
								}

								// Initialiser la structure graphique de la fenetre
								for (int32_t index = 0; index <= array_design_MAX; index++)
								{
									bool Must_resized = false;

									if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image[index].longueur() > 3)
									{
										// if design_Image_ID_org(index) <= 0 Then
										design_Image_ID_org[index] = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(design_Image[index]), static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

										INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index] = design_Image_ID_org[index];

										if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].longueur() > 0)
										{
											INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index] = design_Image_param[index].majuscules();

											if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("RESIZE(TRUE)") > 0)
											{
												// S'il doit etre resized
												Must_resized = true;
											}

											if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SX(WIN)") > 0)
											{
												// Recupere SX de la fenetre
												INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index] = Siz_X;
											}

											if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SY(WIN)") > 0)
											{
												// Recupere SY de la fenetre
												INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index] = Siz_Y;
											}

											if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SY(TITLE)") > 0)
											{
												// Recupere SY de la barre des taches
												INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index] = Siz_Titre;
											}

											if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SXCALC(") > 0)
											{
												// Recupere SX de la fenetre
												Chaine org_design_Image_param;
												org_design_Image_param = INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].milieu(INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SXCALC(") + 7);
												org_design_Image_param = org_design_Image_param.milieu(1, org_design_Image_param.cherche(")") - 1);

												int32_t chiffre = arrondi(org_design_Image_param.valeur());

												// Faire le calcul
												INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index] = INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index] + chiffre;
											}

											if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SYCALC(") > 0)
											{
												// Recupere SY de la fenetre
												Chaine org_design_Image_param;
												org_design_Image_param = INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].milieu(INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_param[index].cherche("SYCALC(") + 7);
												org_design_Image_param = org_design_Image_param.milieu(1, org_design_Image_param.cherche(")") - 1);

												int32_t chiffre = arrondi(org_design_Image_param.valeur());

												// Faire le calcul
												INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index] = INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index] + chiffre;
											}
										}

										if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_pos_relative[index] == 1)
											INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index] = Siz_X - INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index] - INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index];

										if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_pos_relative[index] == 2)
											INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_py[index] = Siz_Y - INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index];

										if (design_Image_pos_relative[index] == 3)
										{
											INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index] = Siz_X - INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index] - INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index];
											INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_py[index] = Siz_Y - INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index];
										}

										// Une fois les proprietes configures

										if (Must_resized)
										{
											// On modifie la taille
											INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index] = systeme().Memoire_MAP.ReSize_BITMAP_NewID(design_Image_ID_org[index], INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index], INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index]);
											journal(texte("[SCI] Creer_Window() Resizing. Source ID:", design_Image_ID_org[index], " Destination ID:", INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index]), dbg().Couleur_Action, DATE, RetourVAR.texte());
										}
									}
								}

								INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_LOADED = true;

								// If deja loaded
							}

							// Display les elements
							for (int32_t index = 0; index <= array_design_MAX; index++)
							{
								if (INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index] > 0)
								{
									if (debogage())
										journal(texte("[SCI] Creer_Window() Writting design. Source ID:", INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index], " PosX:", 0 + INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index], " PosY:", 0 + INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_py[index], " SizX:", 0 + INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index], " SizY:", 0 + INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index], " Opacity:", INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_alpha[index]), dbg().Couleur_Action, DATE, RetourVAR.texte());
									// Dessiner sur l'ecran
									systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_ID[index], 0 + INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_px[index], 0 + INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_py[index], 0, 0, INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sx[index], INST_INIT_GUI.GUI__FENETRE[_index_].design_Image_sy[index], INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, true, false);	// Bthis.INST_INIT_GUI.GUI__FENETRE(_index_).design_Image_alpha(index))
								}
							}
							// Si n'est pas en cours de redimentionnement
						}

						if (debogage())
							journal("[SCI] Creer_Window() Writting icons", dbg().Couleur_Action, DATE, RetourVAR.texte());
						// ===== Icones =====
						if (POS_ICONE_POS == 0 || POS_ICONE_POS == 1)
						{
						}
						else if (POS_ICONE_POS == 2)
						{
							// Gauche (Aucune modification)
							// Centre
							POS_ICONE_X = arrondi(static_cast<double>(Siz_X) / 2 - SIZ_ICONE_X);
						}
						else if (POS_ICONE_POS == 3)
						{
							// Droite
							POS_ICONE_X = Siz_X + POS_ICONE_X - SIZ_ICONE_X;
						}

						int32_t ico_size_x = 0;
						int32_t ico_size_y = 0;

						if (INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_ORG_IMG_ID == 0)
						{
							// Resize icon
							int32_t Retour = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_S", 3, _CLE_).valeur());

							if (Retour > 0)
							{
								ico_size_x = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_SX", 3, _CLE_).valeur());
								ico_size_y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_SY", 3, _CLE_).valeur());
								INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_ORG_IMG_ID = INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_IMG_ID;

								INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_IMG_ID = systeme().Memoire_MAP.ReSize_BITMAP_NewID(INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_ORG_IMG_ID, ico_size_x, ico_size_y);
							}
						}

						// Placer l'icone de l'application
						systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].ICONE_IMG_ID, 0 + POS_ICONE_X, 0 + POS_ICONE_Y, 0, 0, Siz_X, Siz_Titre, INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, true, false);	// 255)

						if (Fermable == -1)	// Affiche le bouton de fermeture
						{
							// ====== BOUTON CLOSE ======
							if (POS_BT_CLOSE_POS == 0 || POS_BT_CLOSE_POS == 1)
							{
							}
							else if (POS_BT_CLOSE_POS == 2)
							{
								// Gauche (Aucune modification)
								// Centre
								POS_BT_CLOSE_X = arrondi(static_cast<double>(Siz_X) / 2 - static_cast<double>(SIZ_BT_CLOSE_X) / 2 + POS_BT_CLOSE_X);
							}
							else if (POS_BT_CLOSE_POS == 3)
							{
								// Droite
								POS_BT_CLOSE_X = Siz_X - POS_BT_CLOSE_X - SIZ_BT_CLOSE_X;
							}

							// Placer l'icone de fermeture dans le buffer de la barre de titre
							systeme().Memoire_MAP.Dessiner_ecran(sci().BT_CLOSE_IMG_ID, 0 + POS_BT_CLOSE_X, 0 + POS_BT_CLOSE_Y, 0, 0, Siz_X, Siz_Titre, INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, true, false);	// 255)
						}

						if (SizeUP == 0 || Sizeable == -1)	// Fenetre retrecie, on affiche l'idone d'agrandissement
						{
							// ====== BOUTON RESIZE UP ======
							if (POS_BT_SIZEUP_POS == 0 || POS_BT_SIZEUP_POS == 1)
							{
							}
							else if (POS_BT_SIZEUP_POS == 2)
							{
								// Gauche (Aucune modification)
								// Centre
								POS_BT_SIZEUP_X = arrondi(static_cast<double>(Siz_X) / 2 - static_cast<double>(SIZ_BT_REDUCT_X) / 2 + POS_BT_SIZEUP_X);
							}
							else if (POS_BT_SIZEUP_POS == 3)
							{
								// Droite
								POS_BT_SIZEUP_X = Siz_X - POS_BT_SIZEUP_X - SIZ_BT_REDUCT_X;
							}

							// Placer l'icone de agrandissement de la fenetre dans le buffer de la barre de titre
							systeme().Memoire_MAP.Dessiner_ecran(sci().BT_SIZEUP_IMG_ID, 0 + POS_BT_SIZEUP_X, 0 + POS_BT_SIZEUP_Y, 0, 0, Siz_X, Siz_Titre, INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, true, false);	// 255)
						}
						else	// Fenetre Deja AGRANDIE, donc on affiche l'icone de retrecissement
						{
							// ====== BOUTON RESIZE DOWN ======
							if (POS_BT_SIZEDOWN_POS == 0 || POS_BT_SIZEDOWN_POS == 1)
							{
							}
							else if (POS_BT_SIZEDOWN_POS == 2)
							{
								// Gauche (Aucune modification)
								// Centre
								POS_BT_SIZEDOWN_X = arrondi(static_cast<double>(Siz_X) / 2 - static_cast<double>(SIZ_BT_REDUCT_X) / 2 + POS_BT_SIZEDOWN_X);
							}
							else if (POS_BT_SIZEDOWN_POS == 3)
							{
								// Droite
								POS_BT_SIZEDOWN_X = Siz_X - POS_BT_SIZEDOWN_X - SIZ_BT_REDUCT_X;
							}

							// Placer l'icone de agrandissement de la fenetre dans le buffer de la barre de titre
							systeme().Memoire_MAP.Dessiner_ecran(sci().BT_SIZEDOWN_IMG_ID, 0 + POS_BT_SIZEDOWN_X, 0 + POS_BT_SIZEDOWN_Y, 0, 0, Siz_X, Siz_Titre, INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, true, false);	// 255)
						}

						if (Reductable == -1)	// Afficher le bouton de reduction
						{
							// ====== BOUTON REDUCTION DOWN ======
							if (POS_BT_REDUCT_POS == 0 || POS_BT_REDUCT_POS == 1)
							{
							}
							else if (POS_BT_REDUCT_POS == 2)
							{
								// Gauche (Aucune modification)
								// Centre
								POS_BT_REDUCT_X = arrondi(static_cast<double>(Siz_X) / 2 - static_cast<double>(SIZ_BT_REDUCT_X) / 2 + POS_BT_REDUCT_X);	// a revoir les positions comme ya plus de relatif
							}
							else if (POS_BT_REDUCT_POS == 3)
							{
								// Droite
								POS_BT_REDUCT_X = Siz_X - POS_BT_REDUCT_X - SIZ_BT_REDUCT_X;	// A revoir les positions
							}

							// Placer l'icone de agrandissement de la fenetre dans le buffer de la barre de titre
							systeme().Memoire_MAP.Dessiner_ecran(sci().BT_REDUCT_IMG_ID, 0 + POS_BT_REDUCT_X, 0 + POS_BT_REDUCT_Y, 0, 0, Siz_X, Siz_Titre, INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, true, false);	// 255)
						}

						// Ecrire titre dans le buffer
						systeme().Memoire_MAP.Modifier_BITMAP_texte(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, Titre, 12, 0 + POS_Titre_X, 0 + POS_Titre_Y, Couleur_TITRE_R, Couleur_TITRE_V, Couleur_TITRE_B);
						// Draw string CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__FENETRE(_index_).BUFFER_WINDOW_IMG_ID), (0 + POS_TITRE_X, 0 + POS_TITRE_Y), Titre, RGB(Couleur_TITRE_R, Couleur_TITRE_V,Couleur_TITRE_B)
					}

					// Conteneur
					if ((TYPE_OBJ == 0 || TYPE_OBJ == 2) || TYPE_OBJ == 4)
					{
						if (debogage())
							journal(texte("[SCI] Creer_Window() Writting rectangle. PosX:", 0, " PosY:", Pos_Y + Siz_Titre, " SizX:", Siz_X - 1, " SizY:", Siz_Y - Siz_Titre - 7, " RGB:", Couleur_FOND_R, ",", Couleur_FOND_V, ",", Couleur_FOND_B), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Dessiner la couleur de fond de base
						if (TYPE_OBJ == 4)
							tracer(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID), zone_de(0, 0, Siz_X - 1, Siz_Y - 7), rvb(Couleur_FOND_R, Couleur_FOND_V, Couleur_FOND_B), PLEIN);
						else
							tracer(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID), zone_de(0, 0 + Siz_Titre, Siz_X - 1, Siz_Y - Siz_Titre - 7), rvb(Couleur_FOND_R, Couleur_FOND_V, Couleur_FOND_B), PLEIN);
					}

					if (Couleur_ALPHA < 255)
					{
						// Dessiner l'ombre
						Ombre = Ombre - (255 - Couleur_ALPHA);
						if (Ombre < 0)
							Ombre = 0;
					}

					// Dessiner l'ombre
					if (Ombre > 0)
					{
						// si le buffer n'existe pas
						if (INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_OMBRE_WIN_IMG_ID <= 0)
						{
							// Creer le buffer
							INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_OMBRE_WIN_IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("Window_shadow_buffer(", _index_, ")"), Siz_X, Siz_Y, 255, 0, 255, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

							// Repliquer et transformer le buffer de la fenetre
							systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, 0, 0, 0, 0, Siz_X, Siz_Y, INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_OMBRE_WIN_IMG_ID, EFFET_SHADOW_EFFECT, 0, false);
						}

						// Dessiner dans la video avec de la transparence
						if (INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_OMBRE_WIN_IMG_ID > 0)
							systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_OMBRE_WIN_IMG_ID, Pos_X + Ombre_PX, Pos_Y + Ombre_PY, 0, 0, Siz_X, Siz_Y, EFFET_ALPHA_VALUE, Ombre, false);
					}

					// Temporaire !
					INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Blurry_Mode = 6;

					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Window() Floutage arriere plan. (", INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Blurry_Mode, ")")
							: texte("[SCI] Creer_Window() Blurring background. (", INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Blurry_Mode, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// Creer buffer s'il existe pas
					if (INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID <= 0)
					{
						if (debogage())
							journal(selon_langue("[SCI] Creer_Window() Pas de buffer! (IMG_BackGround_ID)", "[SCI] Creer_Window() No buffer! (IMG_BackGround_ID)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						if (INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.IsPriority)
							INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("window_background(", _index_, ")"), Taille_X_ecran, Taille_Y_ecran, 0, 0, 0, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));
						else
							INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("window_background(", _index_, ")"), Siz_X, Siz_Y, 0, 0, 0, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_Window() Buffer cree ! (", INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, ")")
								: texte("[SCI] Creer_Window() Created ! (", INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, ")"), dbg().Couleur_OK, DATE, RetourVAR.texte());
					}

					// si le buffer est different (taille, bit)
					if (systeme().Memoire_MAP.Recuperer_BITMAP_xybit(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID) != systeme().Memoire_MAP.Recuperer_BITMAP_xybit(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID))
					{
						journal(selon_langue("[SCI] Creer_Window() Est different ! (IMG_BackGround_ID)", "[SCI] Creer_Window() Is different! (IMG_BackGround_ID)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Supprimer l'ancien buffer
						systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID);

						if (INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.IsPriority)
						{
							// Creer un nouveau buffer
							INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("window_background(", _index_, ")"), Taille_X_ecran, Taille_Y_ecran, 0, 0, 0, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));
						}
						else
							INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("window_background(", _index_, ")"), Siz_X, Siz_Y, 0, 0, 0, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle));

						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_Window() Nouveau buffer cree ! (", INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, ")")
								: texte("[SCI] Creer_Window() New buffer created ! (", INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, ")"), dbg().Couleur_OK, DATE, RetourVAR.texte());
					}

					// Repliquer et transformer le buffer de la fenetre
					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, 0, 0, 0, 0, Siz_X, Siz_Y, INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, EFFET_SHADOW_EFFECT, 0, false);

					// Si la fenetre est prioritaire, alors on floute l'arriere plan
					if (INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.IsPriority)
					{
						// Faire l'effet degrade progressif avec le flou

						// Capturer tout l'ecran
						systeme().Memoire_MAP.Capture_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, 1, 1, Taille_X_ecran - 1, Taille_Y_ecran - 1);

						// Flouter
						systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, 4);

						// Placer le fond flou en premier
						systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, 1, 1, 0, 0, Taille_X_ecran - 1, Taille_Y_ecran - 1, true);	// , Couleur_ALPHA)
					}
					else
					{
						// Capturer
						systeme().Memoire_MAP.Capture_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, Pos_X, Pos_Y, Siz_X, Siz_Y - 5);

						// Flou avec le background flou aussi
						systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, arrondi(static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Blurry_Mode) / 2));

						// Placer le fond flou en premier
						systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].IMG_BackGround_ID, Pos_X, Pos_Y, 0, 0, Siz_X, Siz_Y, true);	// , Couleur_ALPHA)
					}

					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID, Pos_X, Pos_Y, 0, 0, Siz_X, Siz_Y, true, Couleur_ALPHA);

					// if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.REDIMENTIONNEMENT > 0 Then

					// Detruire le buffer
					systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID);
					INST_INIT_GUI.GUI__FENETRE[_index_].BUFFER_WINDOW_IMG_ID = 0;

					// Type_obj < 5
				}
			}

			// No desktop mode
		}

		// GUI Mode
	}

	resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle);	// OK

	if (debogage())
		journal(en_francais()
			? texte("[SCI] Creer_Window() Operations terminee. Retour handle:", INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle)
			: texte("[SCI] Creer_Window() Finished operations. Return handle:", INST_INIT_GUI.GUI__FENETRE[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
	return resultat;
}
