#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_PictureBox(int32_t _index_, int32_t _INDEX_PID_)
{
	journal(texte("[SCI] Creer_PictureBox() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Nom, "' --> window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[SCI] Creer_PictureBox() Creation du picturebox en cours ...", "[SCI] Creer_PictureBox() Graphic picturebox creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__PICTUREBOX[_index_].Initialisation_OK)
		{
			// Premiere initialisation
			INST_INIT_GUI.GUI__PICTUREBOX[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Incrementer le nombre d'objets present dans la fenetre parent
			INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

			// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
			// pour la restitution graphique des objets dans l'ordre de la creation
			for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			{
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
				{
					INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("PICTUREBOX:", _index_);
					break;
				}
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (debogage())
			journal(en_francais()
				? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
				: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		{
			int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
			int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE
			int32_t Siz_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].SIZ_X;
			int32_t Siz_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].SIZ_Y;

			Chaine Texte = noyau().remplacer_Variable_DYN(Chaine(INST_INIT_GUI.GUI__PICTUREBOX[_index_].TEXTE), _CLE_, Chaine(RetourVAR));

			int32_t Pos_X = INST_INIT_GUI.GUI__PICTUREBOX[_index_].POS_X + Pos_Fenetre_X;

			int32_t Pos_Y = INST_INIT_GUI.GUI__PICTUREBOX[_index_].POS_Y + Pos_Fenetre_Y;

			int32_t Siz_X = INST_INIT_GUI.GUI__PICTUREBOX[_index_].SIZ_X;
			int32_t Siz_Y = INST_INIT_GUI.GUI__PICTUREBOX[_index_].SIZ_Y;

			int32_t AutoSizeIMG = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.AutoSizeIMG;

			int32_t Couleur_R = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Couleur_CTN_R;
			int32_t Couleur_V = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Couleur_CTN_V;
			int32_t Couleur_B = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Couleur_CTN_B;

			int32_t Couleur_ALPHA = 0;

			bool AdresseMemoire = INST_INIT_GUI.GUI__PICTUREBOX[_index_].AdresseMemoire;
			Chaine Image(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMAGE);
			Chaine Image_Ancien(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMAGE_ANCIEN);
			// Dim Pointeur_IMG 	as any PTR

			// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
			sci().generer_ContextMenu_properties(sci().GUI_TYPE.PictureBox, _index_, INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.OBJ_context_menu);

			if (Image.longueur() > 0)
			{
				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Image source : ", Image, " Taille objet:", Siz_X, "x", Siz_Y, ". Mode:", AutoSizeIMG, ".")
						: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Source image : ", Image, " Object size:", Siz_X, "x", Siz_Y, ". Mode:", AutoSizeIMG, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}

			// Si ca a deja ete charge
			if (!Image_Ancien.vide())
			{
				// Et que l'ancienne image ne correspond plus a l'actuelle
				if (Image_Ancien != Image)
				{
					if (debogage())
						journal(en_francais()
							? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Le fichier image source '", Image_Ancien, "' a change --> '", Image, "'.")
							: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Source picture file '", Image_Ancien, "' has change --> '", Image, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// On evite de supprimer si c'est une adresse memoire
					if (!AdresseMemoire)
					{
						// Supprimer les anciennes images!
						systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID);
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID = 0;
						systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID);
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID = 0;
					}
				}
			}

			// Sauvegarder de cote le BPP
			INST_INIT_GUI.GUI__PICTUREBOX[_index_].BIT_ORG = systeme().get_BitsparPixels();

			// DANS TOUS LES CAS :
			// S'il y a une image, et que le pointeur = NULL, alors on la charge en memoire et
			// on recupere son adresse memoire qu'on le stocke dans un pointeur.
			if (!Image.vide())
			{
				if (INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID < 1)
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
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Bitmap definit depuis l'adresse [0x", adresse(IMG_ORIGINE), "] depuis l'index d'instance numero ", _index_, ".")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Bitmap defined from address [0x", adresse(IMG_ORIGINE), "] from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

						INST_INIT_GUI.GUI__PICTUREBOX[_index_].AdresseMemoire = true;
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_PTR(texte("PictureBox(", _index_, ")_DYN_PTR"), IMG_ORIGINE, static_cast<int32_t>(INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle), Siz_X, Siz_Y);
					}
					else if (Image.cherche("#") == 1)
					{
						int32_t ID_IMG_ORIGINE = arrondi(Image.milieu(2).valeur());

						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Bitmap definit depuis l'ID ", ID_IMG_ORIGINE, " depuis l'index d'instance numero ", _index_, ".")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Bitmap defined from ID ", ID_IMG_ORIGINE, " from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

						INST_INIT_GUI.GUI__PICTUREBOX[_index_].AdresseMemoire = true;
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID = ID_IMG_ORIGINE;
					}
					else
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Chargement de l'image de fond de ", Image)
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Loading background image from ", Image), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Save le path de l'image de cote
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMAGE_ANCIEN = Image;

						// Charger l'image et recuperer son ID
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image), static_cast<int32_t>(INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle));

						INST_INIT_GUI.GUI__PICTUREBOX[_index_].DejaSize = false;
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)), "] ORIGINALE(", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, ") depuis l'index d'instance numero ", _index_, ".")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)), "] ORIGINAL(", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, ") from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}

					// Creer ce nouveau buffer uniquement en autosize 0 ou 1 car le 2 recreer un nouveau dans tous les cas
					if (AutoSizeIMG == 0 || AutoSizeIMG == 1)
					{
						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Creation du buffer du conteneur --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Creating contener buffer --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Creer le buffeur memoire
						// this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ID = CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Creer_BITMAP("PictureBox(" & _index_ & ")", Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).Identification_Objet.Handle)

						// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 AND this.INST_INIT_GUI.DEPLACEMENT = 0 Then
						// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						// DEBUG("[SCI] Creer_PictureBox() [0x" & hex(this._CLE_) & "] (P1) Buffer du conteneur --> bitmap id:" & this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID & " PTR:[0x" & HEX(CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID)) & "] cree!", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
						// DEBUG("[SCI] Creer_PictureBox() [0x" & hex(this._CLE_) & "] Buffer_drawing(0x" & HEX(CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID)) & ") 0,0-" & Siz_X & "," & Siz_Y & " : Couleur de fond RVB " & Couleur_R & ", " & Couleur_V & ", " & Couleur_B, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
						// else
						// DEBUG("[SCI] Creer_PictureBox() [0x" & hex(this._CLE_) & "] (P1) Contener buffer --> bitmap id:" & this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID & " PTR:[0x" & HEX(CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID)) & "] created!", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
						// DEBUG("[SCI] Creer_PictureBox() [0x" & hex(this._CLE_) & "] Buffer_drawing(0x" & HEX(CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID)) & ") 0,0-" & Siz_X & "," & Siz_Y & " : Background color RGB " & Couleur_R & ", " & Couleur_V & ", " & Couleur_B, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
						// End if
						// end if

						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Copie du bitmap ORIGINAL id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)), "] --> Vers le nouveau bitmap id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "] ...")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Copy original bitmap id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)), "] --> to the new bitmap id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "] ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Copier le bitmap originale vers le bitmap courant
						// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Copier_BITMAP(this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ORG_ID, this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ID)

						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Bitmap orignal copie!")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Orignal bitmap copied!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
				// S'il y a PAS d'images ni rien, ca sera simplement un carre de couleurs :)
			}

			if (INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID < 1)
			{
				INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("PictureBox(", _index_, ") ORG"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle));
				INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("PictureBox(", _index_, ")"), Siz_X, Siz_Y, Couleur_R, Couleur_V, Couleur_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle));

				INST_INIT_GUI.GUI__PICTUREBOX[_index_].DejaSize = true;
			}
			else
			{
				// Nous avons l'image chargee!

				if (AutoSizeIMG == 0)
				{
					// AutoSizeIMG = 0 : Normal l'image est coupe si plus grand que le picturebox
					// + bordure de la couleur du picturebox si plus petite
					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:0 --> Aucune modification de la taille du Picturebox(", Siz_X, "x", Siz_Y, ")")
							: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:0 --> No modifications about size of Picturebox(", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());

					// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Supprimer_BITMAP(this.INST_INIT_GUI.GUI__PICTUREBOX(_index_).IMG_ID)
					INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID = INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID;

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Precedent BITMAP supprime. Copie de l'ID originale ", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)
							: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Previous BITMAP deleted. Copy original ID ", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}
				else if (AutoSizeIMG == 1)
				{
					// Dimentions du picturebox = dimentions de l'image

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:1 --> Ajustation du picturebox selon les dimentions de l'image source de ", Siz_X, "x", Siz_Y)
							: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:1 --> Picturebox ajusting according source image dimensions ", Siz_X, "x", Siz_Y), dbg().Couleur_Action, DATE, RetourVAR.texte());

					INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID = INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID;

					// On recupere les informations X et Y d'une image
					Siz_X = systeme().Memoire_MAP.Recuperer_BITMAP_x(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID);
					Siz_Y = systeme().Memoire_MAP.Recuperer_BITMAP_y(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID);

					// Et on les transmets aux objets en meme temps que le PUT d'en bas!
					INST_INIT_GUI.GUI__PICTUREBOX[_index_].SIZ_X = Siz_X;
					INST_INIT_GUI.GUI__PICTUREBOX[_index_].SIZ_Y = Siz_Y;
				}
				else if (AutoSizeIMG == 2)
				{
					// Dimentions de l'image = dimentions du picturebox (Fonctions de redimentionnement)
					// /!\ Pour les prochaines version, utiliser la fonction IMG_Changer_taille_RAPIDE()
					// Et aussi eviter de RE-redimentionner si il a deja ete fait (Augmentation memoire!)

					if (!INST_INIT_GUI.GUI__PICTUREBOX[_index_].DejaSize)
					{
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].DejaSize = true;

						// Et la il va subir sa modificaion mouahahahha!
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> IMG_Changer_taille() source id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)), "] --> ", Siz_X, "x", Siz_Y, " (Ecrasement de id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "])")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> IMG_Changer_taille() source id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID)), "] --> ", Siz_X, "x", Siz_Y, " (Writing on id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, " PTR [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "])"), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Redimentionner l'image aux dimensions du picturebox
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID = systeme().Memoire_MAP.ReSize_BITMAP_NewID(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ORG_ID, Siz_X, Siz_Y);

						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> Nouvelle taille ", Siz_X, "x", Siz_Y, " concernant ", Image, " --> id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, " re-charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "] depuis l'index d'instance numero ", _index_, ".")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] AutoSizeIMG:2 --> New size ", Siz_X, "x", Siz_Y, " about ", Image, " --> id:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, " re-loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "] from instance index number  ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
					else
					{
						// Autrement pas besoin de se retaper toute ces operations, le bitmap est deja redimentionnee
						if (debogage())
							journal(en_francais()
								? texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Bitmap deja redimentionne (", Siz_X, "x", Siz_Y, ")")
								: texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Already redimentionned bitmap (", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
					// AutoSizeIMG
				}
				// IMG_PTR_ORG
			}

			// Si la fenetre est en cours de deplacement alors on la rend transparente
			if (INST_INIT_GUI.DEPLACEMENT > 0)
			{
				if (INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Alpha < 150)
					Couleur_ALPHA = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Alpha;
				else
					Couleur_ALPHA = 150;
			}
			else
			{
				// Alpha programme
				Couleur_ALPHA = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Alpha;
			}

			// Faire sorte que meme si le pointeur video qui s'update est pas dispo
			// qu'il puisse actualiser son contenu "NOIR" pour que le texte se s'ecrit pas par dessus
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID) != nullptr)
			{
				int32_t En_trop_X = 0;
				int32_t En_trop_Y = 0;

				// Verifier que l'image sorte pas de la fenetre
				if (Pos_X - Pos_Fenetre_X + Siz_X > Siz_Fenetre_X)
					En_trop_X = Pos_X - Pos_Fenetre_X + Siz_X - Siz_Fenetre_X;
				if (Pos_Y - Pos_Fenetre_Y + Siz_Y > Siz_Fenetre_Y)
					En_trop_Y = Pos_Y - Pos_Fenetre_Y + Siz_Y - Siz_Fenetre_Y;

				// Si des caracteres ASCII sont present on ecrit dans le bitmap
				if (Texte.longueur() > 0)
					systeme().Memoire_MAP.Modifier_BITMAP_texte(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, Texte, 8, 1, 1, Couleur_R, Couleur_V, Couleur_B);

				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(texte("[SCI] Creer_PictureBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().get_EcranPTR()), ") ", Pos_X, ",", Pos_Y, "-", Siz_X, ",", Siz_Y, " : Buffer video [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID)), "]"), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// appliquer du flou
				if (INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Blurry_Mode > 0)
				{
					if (INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Blurry_Mode > 5)
					{
						INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_BackGround_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("PictureBox_BACKGROUND(", _index_, ")"), Siz_X, Siz_Y, 0, 0, 0, 0, static_cast<int32_t>(INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle));

						systeme().Memoire_MAP.Capture_ecran(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_BackGround_ID, Pos_X, Pos_Y, Siz_X, Siz_Y);

						// Flou avec le background flou aussi
						systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_BackGround_ID, INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Blurry_Mode / 2);

						// Placer le fond flou en premier
						systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_BackGround_ID, Pos_X, Pos_Y, 0, 0, Siz_X, Siz_Y, true);	// , Couleur_ALPHA)

						// Supprimer buffer
						systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_BackGround_ID);
					}
					else
					{
						// Juste flouter
						systeme().Memoire_MAP.apply_blurry(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Blurry_Mode);
					}
				}

				int32_t Surbrillance = 0;
				if (INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Survole || INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.EV_MouseEnter)
					Surbrillance = INST_INIT_GUI.GUI__PICTUREBOX[_index_].PROP_TYPE.Surbrillance;

				// Et... Hop! on dessine dans le buffer video
				if (Couleur_ALPHA == 0)
					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, false);
				else if (Couleur_ALPHA == 255)
					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, true);
				else
					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, true, Couleur_ALPHA);

				if (Surbrillance > 0)
					systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__PICTUREBOX[_index_].IMG_ID, Pos_X, Pos_Y, 0, 0, Siz_X - En_trop_X, Siz_Y - En_trop_Y, Surbrillance);

				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(en_francais()
						? texte("[SCI] Creer_PictureBox() Operations terminees. Retourne handle:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle)
						: texte("[SCI] Creer_PictureBox() Finished operations. Return handle:", INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}
			else
			{
				// Gros probleme...
			}
		}
	}

	return static_cast<int32_t>(INST_INIT_GUI.GUI__PICTUREBOX[_index_].Identification_Objet.Handle);	// OK
}
