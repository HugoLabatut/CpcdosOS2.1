#include "noyau.h"

// Reflechir qu'aussi en cas de changement d'image a chaud l'image ne vas pas changer puisse ce qu'il est deja en memoire
// il faudra(si changement) desallouer et recharger l'image

int32_t _SCI_Cpcdos_OSx__::Creer_CheckBox(int32_t _index_, int32_t _INDEX_PID_)
{
	journal(texte("[SCI] Creer_CheckBox() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Nom, "' --> window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[SCI] Creer_CheckBox() Creation de la checkbox en cours ...", "[SCI] Creer_CheckBox() Graphic checkbox creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__CHECKBOX[_index_].Initialisation_OK)
		{
			// Premiere initialisation
			INST_INIT_GUI.GUI__CHECKBOX[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Incrementer le nombre d'objets present dans la fenetre parent
			INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

			// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
			// pour la restitution graphique des objets dans l'ordre de la creation
			for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			{
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
				{
					INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("CHECKBOX:", _index_);
					break;
				}
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (debogage())
			journal(en_francais()
				? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
				: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		{
			int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
			int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE
			int32_t Siz_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].SIZ_X;
			int32_t Siz_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].SIZ_Y;

			Chaine Texte = noyau().remplacer_Variable_DYN(Chaine(INST_INIT_GUI.GUI__CHECKBOX[_index_].TEXTE), _CLE_, Chaine(RetourVAR));

			int32_t Valeur = INST_INIT_GUI.GUI__CHECKBOX[_index_].VALEUR;

			int32_t Pos_X = INST_INIT_GUI.GUI__CHECKBOX[_index_].POS_X + Pos_Fenetre_X;

			int32_t Pos_Y = INST_INIT_GUI.GUI__CHECKBOX[_index_].POS_Y + Pos_Fenetre_Y;

			int32_t Siz_X = INST_INIT_GUI.GUI__CHECKBOX[_index_].SIZ_X;
			int32_t Siz_Y = INST_INIT_GUI.GUI__CHECKBOX[_index_].SIZ_Y;

			int32_t IMG_Taille_X = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_TX;
			int32_t IMG_Taille_Y = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_TY;

			int32_t AutoSizeIMG = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.AutoSizeIMG;

			int32_t Couleur_R = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Couleur_CTN_R;
			int32_t Couleur_V = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Couleur_CTN_V;
			int32_t Couleur_B = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Couleur_CTN_B;

			int32_t Couleur_FNT_R = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Couleur_FNT_R;
			int32_t Couleur_FNT_V = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Couleur_FNT_V;
			int32_t Couleur_FNT_B = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Couleur_FNT_B;

			int32_t Couleur_ALPHA = 0;

			bool Fond_Couleur_bool = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Fond_Couleur;
			int32_t Fond_Couleur = 0;
			// Temporaire, Mettre la tolerance de fond
			if (Fond_Couleur_bool)
				Fond_Couleur = 255;
			else
				Fond_Couleur = 0;

			Chaine Image(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE);
			Chaine Image_Ancien(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE_ANCIEN);
			// Dim Pointeur_IMG_FOND 	as any PTR
			// Dim Pointeur_IMG 		as any PTR

			// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
			sci().generer_ContextMenu_properties(sci().GUI_TYPE.Checkbox, _index_, INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.OBJ_context_menu);

			// Choisir la bonne image selon le valeur
			if (Valeur == 1)
			{
				if (INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Survole)
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_CHECKED_SURVOLE;
				else
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_CHECKED;
			}
			else
			{
				if (INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Survole)
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_NCHECKED_SURVOLE;
				else
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_NCHECKED;
			}

			Image = INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE;

			if (Image.longueur() > 0)
			{
				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Image source : ", Image, " Position:", Pos_X, "x", Pos_Y, " Taille objet:", Siz_X, "x", Siz_Y, ". Mode:", AutoSizeIMG, ".")
						: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Source image : ", Image, " Position:", Pos_X, "x", Pos_Y, " Object size:", Siz_X, "x", Siz_Y, ". Mode:", AutoSizeIMG, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}

			if (!Image_Ancien.vide())
			{
				// Et que l'ancienne image ne correspond plus a l'actuelle
				if (Image_Ancien != Image)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Le fichier image source '", Image_Ancien, "' a change --> '", Image, "'.")
							: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Source picture file '", Image_Ancien, "' has change --> '", Image, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// Supprimer les anciennes images!
					systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID);
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID = 0;
					systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID);
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID = 0;
					systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID);
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID = 0;
				}
			}

			// Sauvegarder de cote le BPP
			INST_INIT_GUI.GUI__CHECKBOX[_index_].BIT_ORG = systeme().get_BitsparPixels();

			if (AutoSizeIMG == 0)
			{
				// AutoSizeIMG = 0 : Normal l'image est coupe si plus grand que la checkbox
				// + bordure de la couleur de la checkbox si plus petite
				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(en_francais()
						? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:0 --> Aucune modification de la taille image source (", Siz_X, "x", Siz_Y, ")")
						: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:0 --> No modifications about size of source image(", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());

				if (Siz_X == 0)
					Siz_X = IMG_Taille_X + 5;
				if (Siz_Y == 0)
					Siz_Y = IMG_Taille_Y + 5;

				// Et on les transmets aux objets en meme temps que le PUT d'en bas!
				INST_INIT_GUI.GUI__CHECKBOX[_index_].SIZ_X = Siz_X;
				INST_INIT_GUI.GUI__CHECKBOX[_index_].SIZ_Y = Siz_Y;
			}
			else if (AutoSizeIMG == 1)
			{
				// Dimentions de la checkbox = taille du texte

				Siz_X = Texte.longueur() * 8 + IMG_Taille_X + 5;
				Siz_Y = IMG_Taille_Y;

				// On recupere les informations X et Y d'une image

				// Et on les transmets aux objets en meme temps que le PUT d'en bas!
				INST_INIT_GUI.GUI__CHECKBOX[_index_].SIZ_X = Siz_X;
				INST_INIT_GUI.GUI__CHECKBOX[_index_].SIZ_Y = Siz_Y;

				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(en_francais()
						? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:1 --> Ajustation de la checkbox selon les dimentions de l'image source de ", Siz_X, "x", Siz_Y)
						: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:1 --> checkbox ajusting according source image dimensions ", Siz_X, "x", Siz_Y), dbg().Couleur_Action, DATE, RetourVAR.texte());
				// AutoSizeIMG
			}

			// DANS TOUS LES CAS :
			// S'il y a une image, et que le pointeur = NULL, alors on la charge en memoire et
			// on recupere son adresse memoire qu'on le stocke dans un pointeur.
			if (!Image.vide())
			{
				if (INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID == 0)
				{
					// Lire la ,nouvelle adresse memoire de l'image,
					// dans le cas ou le developpeur indique deja un pointeur, alors on recupere ce dernier
					if (Image.cherche("@") == 1)
					{
						void* IMG_ORIGINE = nullptr;
						if (Image.majuscules().cherche("0X") > 0)
						{
							// Sous forme d'une adresse hexadecimale
							IMG_ORIGINE = reinterpret_cast<void*>(arrondi(texte("&h", Image.milieu(4)).valeur()));
						}
						else
						{
							// Sous forme d'une adresse unsigned integer
							IMG_ORIGINE = reinterpret_cast<void*>(arrondi(Image.milieu(2).valeur()));
						}

						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_ProgressBar() [0x", Chaine::hexa(_CLE_), "] Bitmap definit depuis l'adresse [0x", adresse(IMG_ORIGINE), "] depuis l'index d'instance numero ", _index_, ".")
								: texte("[SCI] Creer_ProgressBar() [0x", Chaine::hexa(_CLE_), "] Bitmap defined from address [0x", adresse(IMG_ORIGINE), "] from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

						INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_PTR(texte("CheckBox(", _index_, ")_DYN_PTR"), IMG_ORIGINE, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));
					}
					else
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Chargement de l'image de fond de ", Image)
								: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Loading background image from ", Image), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Save le path de l'image de cote
						INST_INIT_GUI.GUI__CHECKBOX[_index_].IMAGE_ANCIEN = Image;

						// Charger l'image et recuperer son ID
						INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image), static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));

						INST_INIT_GUI.GUI__CHECKBOX[_index_].DejaSize = false;
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID)), "] ORIGINALE(", INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID, ") depuis l'index d'instance numero ", _index_, ".")
								: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID)), "] ORIGINAL(", INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID, ") from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}

					// Creer ce nouveau buffer uniquement en autosize 0 ou 1 car le 2 recreer un nouveau dans tous les cas
					if (AutoSizeIMG == 0 || AutoSizeIMG == 1)
					{
						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Creation du buffer du conteneur --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)")
								: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Creating contener buffer --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Creer le buffeur memoire ( VERIFIER S'iL YA A PAS DE FUITE bitmap ICI)
						INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("CheckBox(", _index_, ") ORG"), IMG_Taille_X, IMG_Taille_Y, Couleur_R, Couleur_V, Couleur_B, Fond_Couleur, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));
						INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("CheckBox(", _index_, ") ORG"), IMG_Taille_X, IMG_Taille_Y, Couleur_R, Couleur_V, Couleur_B, Fond_Couleur, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));

						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						{
							if (en_francais())
							{
								journal(texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] (P1) Buffer du conteneur --> bitmap PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID)), "] cree!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
								journal(texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Couleur de fond RVB ", Couleur_R, ", ", Couleur_V, ", ", Couleur_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
							}
							else
							{
								journal(texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] (P1) Contener buffer --> bitmap PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID)), "] created!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
								journal(texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Background color RGB ", Couleur_R, ", ", Couleur_V, ", ", Couleur_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
							}
						}

						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Copie du buffer ORIGINAL [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID)), "] --> Vers le nouveau buffer [0x", Chaine::hexa(static_cast<uint32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID), 8), "] ...")
								: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Copy original buffer to the address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID)), "] --> To the new buffer [0x", Chaine::hexa(static_cast<uint32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID), 8), "] ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Copier le bitmap originale vers le bitmap courant
						systeme().Memoire_MAP.Copier_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID, INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID);

						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Buffer orignal copie!")
								: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Orignal buffer copied!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}

				// S'il y a PAS d'images ni rien, ca sera simplement un carre de couleurs :)
			}

			if (INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID < 1)
			{
				INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("CheckBox(", _index_, ") ORG"), IMG_Taille_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));

				INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("CheckBox(", _index_, ")"), IMG_Taille_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));

				INST_INIT_GUI.GUI__CHECKBOX[_index_].DejaSize = true;
			}

			if (INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID == 0)
			{
				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(en_francais()
						? texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Creation du buffer du conteneur de fond --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " opacite:", Fond_Couleur, " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets) ")
						: texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Background contener buffer creating --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " opacite:", Fond_Couleur, " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

				if (Fond_Couleur == 0)
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("CheckBox(", _index_, ") ORG"), IMG_Taille_X - 1, IMG_Taille_Y - 1, Couleur_R, Couleur_V, Couleur_B, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));
				else
					INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("CheckBox(", _index_, ") ORG"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle));

				INST_INIT_GUI.GUI__CHECKBOX[_index_].DejaSize = true;
			}

			// Le pointeur final !! :)
			// appliquer du flou
			if (INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Blurry_Mode > 0)
			{
				systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID, INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Blurry_Mode * 2);
			}

			systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_ID, 0, 0, 0, 0, IMG_Taille_X, IMG_Taille_Y, INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID, true, false);
			// put CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__CHECKBOX(_index_).IMG_fond_ID), (0, 0), CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__CHECKBOX(_index_).IMG_ID), (0, 0)- step(IMG_Taille_X, IMG_Taille_Y), alpha, 255

			// Si la fenetre est en cours de deplacement alors on la rend transparente
			if (INST_INIT_GUI.DEPLACEMENT > 0)
			{
				if (INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Alpha < 150)
					Couleur_ALPHA = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Alpha;
				else
					Couleur_ALPHA = 150;
			}
			else
			{
				// Alpha programme
				Couleur_ALPHA = INST_INIT_GUI.GUI__CHECKBOX[_index_].PROP_TYPE.Alpha;
			}

			// Faire sorte que meme si le pointeur video qui s'update est pas dispo
			// qu'il puisse actualiser son contenu "NOIR" pour que le texte se s'ecrit pas par dessus
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID) != nullptr)
			{
				int32_t En_trop_X = 0;
				int32_t En_trop_Y = 0;

				// Verifier que l'image sorte pas de la fenetre
				if (Pos_X - Pos_Fenetre_X + Siz_X > Siz_Fenetre_X)
					En_trop_X = Pos_X - Pos_Fenetre_X + Siz_X - Siz_Fenetre_X;
				if (Pos_Y - Pos_Fenetre_Y + Siz_Y > Siz_Fenetre_Y)
					En_trop_Y = Pos_Y - Pos_Fenetre_Y + Siz_Y - Siz_Fenetre_Y;

				if (Fond_Couleur > 0)
				{
					// Si des caracteres ASCII sont present

					if (Texte.longueur() > 0)
						systeme().Memoire_MAP.Modifier_BITMAP_texte(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID, Texte, 12, IMG_Taille_X + 5, 4, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_CheckBox() Operations terminees. Retourne handle:", INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle)
							: texte("[SCI] Creer_CheckBox() Finished operations. Return handle:", INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}

				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(texte("[SCI] Creer_CheckBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X, ",", Pos_Y, "-", Siz_X, ",", Siz_Y, " : Buffer video [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID)), "]"), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// Et... Hop! on dessine dans le buffer video
				systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__CHECKBOX[_index_].IMG_fond_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, true, Couleur_ALPHA);
				// put (Pos_X, Pos_Y), CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__CHECKBOX(_index_).IMG_fond_ID), (0, 0)- step(Siz_X - En_trop_X, Siz_Y - En_trop_Y), ALPHA, Couleur_ALPHA

				if (Fond_Couleur == 0)
				{
					// Si des caracteres ASCII sont present
					if (Texte.longueur() > 0)
						systeme().Memoire_MAP.Ecrire_ecran(Chaine(Texte), 8, Pos_X + IMG_Taille_X + 5, Pos_Y + 4, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_CheckBox() Operations terminees. Retourne handle:", INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle)
							: texte("[SCI] Creer_CheckBox() Finished operations. Return handle:", INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}
			}
			else
			{
				// Gros probleme...
			}
		}
	}

	return static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_index_].Identification_Objet.Handle);	// OK
}
