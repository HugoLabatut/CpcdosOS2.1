#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_Bouton(int32_t _index_, int32_t _INDEX_PID_)
{
	int32_t resultat = 0;
	Chaine Message_erreur;

	journal(texte("[SCI] Creer_Bouton() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Nom, "' --> window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{

		if (debogage())
			journal(selon_langue("[SCI] Creer_Bouton() Creation du bouton en cours ...", "[SCI] Creer_Bouton() Graphic bouton creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__BOUTON[_index_].Initialisation_OK)
		{

			// Premiere initialisation
			INST_INIT_GUI.GUI__BOUTON[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Incrementer le nombre d'objets present dans la fenetre parent
			INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

			// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
			// pour la restitution graphique des objets dans l'ordre de la creation
			for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			{
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
				{
					INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("BOUTON:", _index_);
					break;
				}
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (debogage())
			journal(en_francais()
				? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
				: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
		int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE
		int32_t Siz_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].SIZ_X;
		int32_t Siz_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].SIZ_Y;

		Chaine Texte = noyau().remplacer_Variable_DYN(Chaine(INST_INIT_GUI.GUI__BOUTON[_index_].TEXTE), _CLE_, Chaine(RetourVAR));

		int32_t Pos_X = INST_INIT_GUI.GUI__BOUTON[_index_].POS_X + Pos_Fenetre_X;

		int32_t Pos_Y = INST_INIT_GUI.GUI__BOUTON[_index_].POS_Y + Pos_Fenetre_Y;

		int32_t Siz_X = INST_INIT_GUI.GUI__BOUTON[_index_].SIZ_X;
		int32_t Siz_Y = INST_INIT_GUI.GUI__BOUTON[_index_].SIZ_Y;

		bool Pression = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Pression;

		int32_t AutoSizeIMG = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.AutoSizeIMG;

		int32_t Couleur_R = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Couleur_CTN_R;
		int32_t Couleur_V = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Couleur_CTN_V;
		int32_t Couleur_B = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Couleur_CTN_B;

		int32_t Couleur_FNT_R = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Couleur_FNT_R;
		int32_t Couleur_FNT_V = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Couleur_FNT_V;
		int32_t Couleur_FNT_B = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Couleur_FNT_B;

		int32_t Couleur_ALPHA = 0;

		Chaine Image(INST_INIT_GUI.GUI__BOUTON[_index_].IMAGE);
		Chaine Image_Ancien(INST_INIT_GUI.GUI__BOUTON[_index_].IMAGE_ANCIEN);

		Chaine Image_Survole(INST_INIT_GUI.GUI__BOUTON[_index_].IMAGE_SURVOLE);

		int32_t Bordure = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Bordure;

		// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
		sci().generer_ContextMenu_properties(sci().GUI_TYPE.Bouton, _index_, INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.OBJ_context_menu);

		// TYPE_OBJ
		// 0 : Bouton normal
		// 1 : Flat style

		if (Image.longueur() > 0)
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Image source : ", Image, " Position:", Pos_X, "x", Pos_Y, " Taille objet:", Siz_X, "x", Siz_Y, ". Mode:", AutoSizeIMG, ".")
					: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Source image : ", Image, " Position:", Pos_X, "x", Pos_Y, " Object size:", Siz_X, "x", Siz_Y, ". Mode:", AutoSizeIMG, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		// Si l'image precedente ne correspond pas a l'image actuel, c'est que l'image a change
		// C'est aussi probable que si on change d'adresse, cela ne fait rien
		if (!Image_Ancien.vide())
		{
			if (Image_Ancien != Image)
			{
				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Le fichier image source '", Image_Ancien, "' a change --> '", Image, "'.")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Source picture file '", Image_Ancien, "' has change --> '", Image, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// Supprimer les anciennes images!
				systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID);
				INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID = 0;
				systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID);
				INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID = 0;
				systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID);
				INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID = 0;
				systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID);
				INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID = 0;
			}
		}

		// DANS TOUS LES CAS :
		// S'il y a une image, et que le pointeur = NULL, alors on la charge en memoire et
		// on recupere son adresse memoire qu'on le stocke dans un pointeur.
		if (!Image.vide())
		{
			if (INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID < 1)
			{
				// Obtenir la ,nouvelle adresse memoire de l'image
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
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap definit depuis l'adresse [0x", adresse(IMG_ORIGINE), "] depuis l'index d'instance numero ", _index_, ".")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap defined from address [0x", adresse(IMG_ORIGINE), "] from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

					INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_PTR(texte("Bouton(", _index_, ")_DYN_PTR"), IMG_ORIGINE, static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle));
				}
				else
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Chargement de l'image de fond de ", Image)
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Loading background image from ", Image), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// Save le path de l'image de cote
					INST_INIT_GUI.GUI__BOUTON[_index_].IMAGE_ANCIEN = Image;

					// Charger l'image et recuperer son ID
					INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image), static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle));

					INST_INIT_GUI.GUI__BOUTON[_index_].DejaSize = false;
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] ORIGINALE(", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, ") depuis l'index d'instance numero ", _index_, ".")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] ORIGINAL(", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, ") from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}

				// Creer ce nouveau buffer uniquement en autosize 0 ou 1 car le 2 recreer un nouveau dans tous les cas
				if (AutoSizeIMG == 0 || AutoSizeIMG == 1)
				{
					// Creer le buffeur memoire
					INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("Bouton(", _index_, ")"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle));

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					{
						if (en_francais())
						{
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] (P1) Buffer du conteneur --> bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, " PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] cree!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Couleur de fond RVB ", Couleur_R, ", ", Couleur_V, ", ", Couleur_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}
						else
						{
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] (P1) Contener buffer --> bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, " PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] created!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Background color RGB ", Couleur_R, ", ", Couleur_V, ", ", Couleur_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}
					}

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Copie du bitmap ORIGINAL id:", reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] --> Vers le nouveau bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "] ...")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Copy original bitmap id:", reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] --> to the new bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "] ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// Copier le bitmap originale vers le bitmap courant
					systeme().Memoire_MAP.Copier_BITMAP(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID);

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap orignal copie!")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Orignal bitmap copied!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}
			}
		}

		// === S U R V O L E ===

		if (!Image_Survole.vide())
		{
			if (INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID < 1)
			{
				// Obtenir la ,nouvelle adresse memoire de l'image
				// Lire la ,nouvelle adresse memoire de l'image,
				// dans le cas ou le developpeur indique deja un pointeur, alors on recupere ce dernier
				if (Image_Survole.cherche("@") == 1)
				{
					void* IMG_ORIGINE = nullptr;
					if (Image_Survole.majuscules().cherche("0X") > 0)
					{
						// Sous forme d'une adresse hexadecimale
						IMG_ORIGINE = reinterpret_cast<void*>(arrondi(texte("&h", Image_Survole.milieu(4)).valeur()));
					}
					else
					{
						// Sous forme d'une adresse unsigned integer
						IMG_ORIGINE = reinterpret_cast<void*>(arrondi(Image_Survole.milieu(2).valeur()));
					}

					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap definit depuis l'adresse [0x", adresse(IMG_ORIGINE), "] depuis l'index d'instance numero ", _index_, ".")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap defined from address [0x", adresse(IMG_ORIGINE), "] from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

					INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_PTR(texte("Bouton(", _index_, ")_DYN_PTR"), IMG_ORIGINE, static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle));
				}
				else
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Chargement de l'image de survole ", Image_Survole)
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Loading overflown image from ", Image_Survole), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// Save le path de l'image de cote
					INST_INIT_GUI.GUI__BOUTON[_index_].IMAGE_SURVOLE_ANCIEN = Image_Survole;

					// Charger l'image et recuperer son ID
					INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image_Survole), static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle));

					INST_INIT_GUI.GUI__BOUTON[_index_].DejaSize = false;
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] ", Image_Survole, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] ORIGINALE(", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, ") depuis l'index d'instance numero ", _index_, ".")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] ", Image_Survole, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] ORIGINAL(", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, ") from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}

				// Creer ce nouveau buffer uniquement en autosize 0 ou 1 car le 2 recreer un nouveau dans tous les cas
				if (AutoSizeIMG == 0 || AutoSizeIMG == 1)
				{
					// Creer le buffeur memoire
					INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("Bouton(", _index_, ")"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle));

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					{
						if (en_francais())
						{
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] (P1) Buffer du conteneur --> bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] cree!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Couleur de fond RVB ", Couleur_R, ", ", Couleur_V, ", ", Couleur_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}
						else
						{
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] (P1) Contener buffer --> bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] created!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
							journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Background color RGB ", Couleur_R, ", ", Couleur_V, ", ", Couleur_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}
					}

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Copie du bitmap survole ORIGINAL id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] --> Vers le nouveau bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "] ...")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Copy original overflown bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] --> to the new bitmap id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "] ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// Copier le bitmap originale vers le bitmap courant
					systeme().Memoire_MAP.Copier_BITMAP(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID);

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap orignal copie!")
							: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Orignal bitmap copied!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}
			}
		}

		if (AutoSizeIMG == 0)
		{
			// AutoSizeIMG = 0 : Normal l'image est coupe si plus grand que le bouton
			// + bordure de la couleur du bouton si plus petite
			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Aucune modification de la taille du bouton(", Siz_X, "x", Siz_Y, ")")
					: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] No modifications about size of bouton(", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}
		else if (AutoSizeIMG == 1)
		{
			// Dimentions du bouton = dimentions de l'image

			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:1 --> Ajustation du bouton selon les dimentions de l'image source de ", Siz_X, "x", Siz_Y)
					: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:1 --> Button ajusting according source image dimensions ", Siz_X, "x", Siz_Y), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// On recupere les informations X et Y d'une image
			Siz_X = systeme().Memoire_MAP.Recuperer_BITMAP_x(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID);
			Siz_Y = systeme().Memoire_MAP.Recuperer_BITMAP_y(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID);

			// Et on les transmets aux objets en meme temps que le PUT d'en bas!
			INST_INIT_GUI.GUI__BOUTON[_index_].SIZ_X = Siz_X;
			INST_INIT_GUI.GUI__BOUTON[_index_].SIZ_Y = Siz_Y;
		}
		else if (AutoSizeIMG == 2)
		{
			// Dimentions de l'image = dimentions du bouton (Fonctions de redimentionnement)
			// /!\ Pour les prochaines version, utiliser la fonction IMG_Changer_taille_RAPIDE()
			// Et aussi eviter de RE-redimentionner si il a deja ete fait (Augmentation memoire!)

			if (!INST_INIT_GUI.GUI__BOUTON[_index_].DejaSize)
			{
				INST_INIT_GUI.GUI__BOUTON[_index_].DejaSize = true;

				// Et la il va subir sa modificaion mouahahahha!
				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> IMG_Changer_taille() source id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] --> ", Siz_X, "x", Siz_Y, " (Ecrasement de id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "])")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> IMG_Changer_taille() source id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID)), "] --> ", Siz_X, "x", Siz_Y, " (Writing on id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "])"), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// Redimentionner l'image aux dimensions du picturebox
				INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID = systeme().Memoire_MAP.ReSize_BITMAP_NewID(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ORG_ID, Siz_X, Siz_Y);

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> Nouvelle taille ", Siz_X, "x", Siz_Y, " concernant ", Image, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, " re-charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "] depuis l'index d'instance numero ", _index_, ".")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> New size ", Siz_X, "x", Siz_Y, " about ", Image, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, " re-loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "] from instance index number  ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// --------------- SURVOLE ---------------

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> IMG_Changer_taille() source id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] --> ", Siz_X, "x", Siz_Y, " (Ecrasement de id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "])")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> IMG_Changer_taille() source id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID)), "] --> ", Siz_X, "x", Siz_Y, " (Writing on id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "])"), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// Redimentionner l'image aux dimensions du picturebox
				INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID = systeme().Memoire_MAP.ReSize_BITMAP_NewID(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ORG_ID, Siz_X, Siz_Y);

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> Nouvelle taille ", Siz_X, "x", Siz_Y, " concernant ", Image_Survole, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, " re-charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "] depuis l'index d'instance numero ", _index_, ".")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> New size ", Siz_X, "x", Siz_Y, " about ", Image_Survole, " --> id:", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, " re-loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "] from instance index number  ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}
			else
			{
				// --------------- FIN SURVOLE ---------------

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Bitmap deja redimentionne (", Siz_X, "x", Siz_Y, ")")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Already redimentionned bitmap (", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}
		}

		// Le pointeur final !! :)
		// Pointeur_IMG = this.INST_INIT_GUI.GUI__BOUTON(_index_).IMG_PTR

		// Si la fenetre est en cours de deplacement alors on la rend transparente
		if (INST_INIT_GUI.DEPLACEMENT > 0)
		{
			if (INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Alpha < 150)
				Couleur_ALPHA = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Alpha;
			else
				Couleur_ALPHA = 150;
		}
		else
		{
			// Alpha programme
			Couleur_ALPHA = INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Alpha;
		}

		// Faire sorte que meme si le pointeur video qui s'update est pas dispo
		// qu'il puisse actualiser son contenu "NOIR" pour que le texte se s'ecrit pas par dessus
		if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID) != nullptr)
		{
			int32_t En_trop_X = 0;
			int32_t En_trop_Y = 0;
			// Verifier que l'image sorte pas de la fenetre
			if (Pos_X - Pos_Fenetre_X + Siz_X > Siz_Fenetre_X)
				En_trop_X = Pos_X - Pos_Fenetre_X + Siz_X - Siz_Fenetre_X;
			if (Pos_Y - Pos_Fenetre_Y + Siz_Y > Siz_Fenetre_Y)
				En_trop_Y = Pos_Y - Pos_Fenetre_Y + Siz_Y - Siz_Fenetre_Y;

			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X, ",", Pos_Y, "-", Siz_X, ",", Siz_Y, " : Buffer video [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID)), "]"), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// ''' GUILLAUME : Crash trouve 21-05-2019 22:40

			// appliquer du flou
			if (INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Blurry_Mode == 1)
				systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Blurry_Mode * 2);

			// Hop on dessine dans le buffer video
			systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, true, Couleur_ALPHA);

			if (INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Survole)
			{
				if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID) != nullptr)
				{

					if (INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Blurry_Mode == 1)
						systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, INST_INIT_GUI.GUI__BOUTON[_index_].PROP_TYPE.Blurry_Mode * 2);

					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, true, INST_INIT_GUI.GUI__BOUTON[_index_].IMAGE_SURVOLE_OPACITE);
				}
				else
				{
					Message_erreur = ERRAVT("AVT_082", 0);
					journal(en_francais()
						? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] ", Message_erreur, " lors du chargement du IMG_SURVOLE_ID (", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, "). Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X, ",", Pos_Y, "-", Siz_X - En_trop_X, ",", Siz_Y - En_trop_Y, " : Buffer barre de titre [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "] Alpha 128")
						: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] ", Message_erreur, " during loading IMG_SURVOLE_ID. (", INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID, "). Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X, ",", Pos_Y, "-", Siz_X - En_trop_X, ",", Siz_Y - En_trop_Y, " : Bar title buffer [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__BOUTON[_index_].IMG_SURVOLE_ID)), "] Alpha 128"), dbg().Couleur_ERREUR, DATE, RetourVAR.texte());
				}
			}

			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Siz_X, ",", Siz_Y, " : Contour bouton RVB 020, 020, 020")
					: texte("[SCI] Creer_Bouton() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Siz_X, ",", Siz_Y, " : Button border RGB 020, 020, 020", Couleur_FNT_R, ", ", Couleur_FNT_V, ", ", Couleur_FNT_B), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (Texte.longueur() > 0)
			{

				int32_t font_text_len = systeme().font_len(Texte, systeme().font_manager.general_font, 8);
				if (font_text_len < 0)
					font_text_len = Texte.longueur() * 8;
				int32_t Position_Texte_X = arrondi(static_cast<double>(Siz_X) / 2 - font_text_len / 2);
				int32_t Position_Texte_Y = arrondi(static_cast<double>(Siz_Y) / 2 - 8 / 2);

				if (Bordure == 0)
				{
					if (Pression)
					{
						Position_Texte_X++;
						Position_Texte_Y++;
					}
				}

				// Si des caracteres ASCII sont present on ecrit dans le bitmap
				if (Texte.longueur() > 0)
					systeme().Memoire_MAP.Ecrire_ecran(Chaine(Texte), 8, Pos_X + Position_Texte_X, Pos_Y + Position_Texte_Y, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
			}
			// Contour noirci
			tracer(nullptr, zone_de(Pos_X, Pos_Y, Siz_X, Siz_Y), rvb(20, 20, 20), CADRE);

			if (Bordure == 0)
			{
				if (Pression)
				{
					// *** Clic enfonce ***

					// Gauche
					tracer(nullptr, zone_de(Pos_X + 1, Pos_Y + 1, 0, Siz_Y - 2), rvb(100, 100, 100));

					// Haut
					tracer(nullptr, zone_de(Pos_X + 1, Pos_Y + 1, Siz_X - 2, 0), rvb(100, 100, 100));

					// Droite
					tracer(nullptr, zone_de(Pos_X - 1 + Siz_X, Pos_Y + 2, 0, Siz_Y - 4), rvb(200, 200, 200));

					// Bas
					tracer(nullptr, zone_de(Pos_X + 1, Pos_Y - 1 + Siz_Y, Siz_X - 2, 0), rvb(200, 200, 200));
				}
				else
				{
					// *** Clic non enfonce ***

					// Gauche
					tracer(nullptr, zone_de(Pos_X + 1, Pos_Y + 1, 0, Siz_Y - 2), rvb(200, 200, 200));

					// Haut
					tracer(nullptr, zone_de(Pos_X + 1, Pos_Y + 1, Siz_X - 2, 0), rvb(200, 200, 200));

					// Droite
					tracer(nullptr, zone_de(Pos_X - 1 + Siz_X, Pos_Y + 2, 0, Siz_Y - 4), rvb(100, 100, 100));

					// Bas
					tracer(nullptr, zone_de(Pos_X + 1, Pos_Y - 1 + Siz_Y, Siz_X - 2, 0), rvb(100, 100, 100));
				}
			}

			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(en_francais()
					? texte("[SCI] Creer_Bouton() Operations terminees. Retourne handle:", INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle)
					: texte("[SCI] Creer_Bouton() Finished operations. Return handle:", INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}
		else
		{
			// Gros probleme...
			resultat = -1;	// ERREUR
		}
	}

	resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__BOUTON[_index_].Identification_Objet.Handle);	// OK

	INST_INIT_GUI.GUI__BOUTON[_index_].BIT_ORG = systeme().get_BitsparPixels();
	return resultat;
}
