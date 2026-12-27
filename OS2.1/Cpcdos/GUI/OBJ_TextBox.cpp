#include <memory>

#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_TextBox(int32_t _index_, int32_t _INDEX_PID_)
{
	journal(texte("[SCI] Creer_TextBox() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Nom, "' --> window(", _INDEX_PID_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (INST_INIT_GUI.DEPLACEMENT == 0)
		{
			if (debogage())
				journal(selon_langue("[SCI] Creer_TextBox() Creation du textebox en cours ...", "[SCI] Creer_TextBox() Graphic textbox creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (!INST_INIT_GUI.GUI__TEXTBOX[_index_].Initialisation_OK)
			{
				// Premiere initialisation
				INST_INIT_GUI.GUI__TEXTBOX[_index_].Initialisation_OK = true;

				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
						: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

				// Incrementer le nombre d'objets present dans la fenetre parent
				INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

				// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
				// pour la restitution graphique des objets dans l'ordre de la creation
				for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
				{
					if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
					{
						INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("TEXTBOX:", _index_);
						break;
					}
				}

				// Banniere technique a la premiere initialisation d'une console
				if (INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Console)
				{
					if (!INST_INIT_GUI.GUI__TEXTBOX[_index_].Terminal_BannerShown)
					{
						double _bn_CLE = INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet._CLE_;
						int32_t _bn_uid = static_cast<int32_t>(noyau().get_id_Utilisateur(_bn_CLE));
						Chaine _bn_mode("USER");
						if (_bn_uid == 0)
							_bn_mode = "ADMIN";

						Chaine _bn_cpu = systeme().cpuid.NomProcesseur.sans_espaces();
						Chaine _bn_mem = texte(floor(static_cast<double>(_Memoire_actuel) / (1024 * 1024)));
						Chaine _bn_th = texte(cpinti::gestionnaire_tache::cpinti_get_nombre_threads());
						Chaine _bn_kn = texte("Cpcdos OS", _VERSION_MAJEUR, " ", _VERSION_MINEUR);
						Chaine _bn_osn = texte(noyau().get_id_OS(_bn_CLE));

						Chaine _bn;
						_bn += texte("[CpcdosC+ GUI Console]", CRLF);
						_bn += texte(" Kernel: ", _bn_kn, " (ID ", noyau().get_id_kernel(_bn_CLE), ")", CRLF);
						_bn += texte(" OS ID: ", _bn_osn, CRLF);
						_bn += texte(" CpcdosC+ v", _VERSION_CCP, ": READY", CRLF);
						_bn += texte(" Mode: ", _bn_mode, " (UID ", _bn_uid, ")", CRLF);
						_bn += texte(" CPU: ", _bn_cpu, CRLF);
						_bn += texte(" RAM: ", _bn_mem, " MB free", CRLF);
						_bn += texte(" Threads: ", _bn_th, CRLF);

						if (INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE.longueur() > 0)
							INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE += CRLF;
						INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE += _bn;
						INST_INIT_GUI.GUI__TEXTBOX[_index_].Terminal_InputStart = INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE.longueur();
						INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE.longueur());
						INST_INIT_GUI.GUI__TEXTBOX[_index_].Terminal_BannerShown = true;
					}
				}
			}
			else
			{
				if (debogage())
					journal(en_francais()
						? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
						: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
					: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			{
				int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
				int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE

				Chaine Texte = noyau().remplacer_Variable_DYN(Chaine(INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE), _CLE_, Chaine(RetourVAR));

				int32_t Pos_X = INST_INIT_GUI.GUI__TEXTBOX[_index_].POS_X + Pos_Fenetre_X;

				int32_t Pos_Y = INST_INIT_GUI.GUI__TEXTBOX[_index_].POS_Y + Pos_Fenetre_Y;

				int32_t Siz_X = INST_INIT_GUI.GUI__TEXTBOX[_index_].SIZ_X;
				int32_t Siz_Y = INST_INIT_GUI.GUI__TEXTBOX[_index_].SIZ_Y;

				int32_t AutoSizeIMG = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.AutoSizeIMG;

				int32_t Couleur_FOND_R = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Couleur_CTN_R;
				int32_t Couleur_FOND_V = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Couleur_CTN_V;
				int32_t Couleur_FOND_B = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Couleur_CTN_B;

				int32_t Couleur_FNT_R = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Couleur_FNT_R;
				int32_t Couleur_FNT_V = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Couleur_FNT_V;
				int32_t Couleur_FNT_B = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Couleur_FNT_B;

				int32_t BORDURE = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Bordure;
				int32_t Fond_Couleur = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Fond_Couleur ? -1 : 0;

				Chaine Image(INST_INIT_GUI.GUI__TEXTBOX[_index_].Image);
				Chaine Image_2(INST_INIT_GUI.GUI__TEXTBOX[_index_].Image_2);	// a utiliser quand le textebox est sombre
				Chaine Image_Ancien(INST_INIT_GUI.GUI__TEXTBOX[_index_].Image_Ancien);

				// Position du curseur d'edition utilisateur
				// Position par caracteres ASCII
				uint32_t UserEdit_Pos = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.UserEdit_Pos;
				int32_t TB_Scroll_Y = INST_INIT_GUI.GUI__TEXTBOX[_index_].Scroll_Y;
				bool Move_Keyb = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Move_Keyb;
				bool Pos_User_New = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Pos_User_New;
				int32_t Pos_User_Mouse_X = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Pos_User_Mouse_X;
				int32_t Pos_User_Mouse_Y = INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Pos_User_Mouse_Y;

				// Postion en unite de pixel pour l'affichage graphique
				int32_t UE_PosX = 0;
				int32_t UE_PosY = 0;

				// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
				sci().generer_ContextMenu_properties(sci().GUI_TYPE.TextBox, _index_, INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.OBJ_context_menu);

				// Si la couleur de fond est foncee, alors on utilise le curseur blanc
				if (Couleur_FOND_R < 100 && Couleur_FOND_V < 100 && Couleur_FOND_B < 100)
					Image = Image_2;

				// Si l'image precedente ne correspond pas a l'image actuel, c'est que l'image a change
				// C'est aussi probable que si on change d'adresse, cela ne fait rien
				if (!Image_Ancien.vide())
				{
					if (Image_Ancien != Image)
					{
						if (debogage())
							journal(en_francais()
								? texte("[SCI] CreerTextBox() [0x", Chaine::hexa(_CLE_), "] Le fichier image source '", Image_Ancien, "' a change --> '", Image, "'.")
								: texte("[SCI] CreerTextBox() [0x", Chaine::hexa(_CLE_), "] Source picture file '", Image_Ancien, "' has change --> '", Image, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

						// Supprimer les anciennes images!
						systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID);
						INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID = 0;
						systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID);
						INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID = 0;
					}
				}

				// DANS TOUS LES CAS :
				// S'il y a une image, et que le pointeur = NULL, alors on la charge en memoire et
				// on recupere son adresse memoire qu'on le stocke dans un pointeur.
				if (!Image.vide())
				{
					if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID) == nullptr)
					{
						// Obtenir la ,nouvelle adresse memoire de l'image

						// Si le developpeur indique deja un pointeur, alors on recupere ce dernier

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
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Bitmap definit depuis l'adresse [0x", adresse(IMG_ORIGINE), "] depuis l'index d'instance numero ", _index_, ".")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Bitmap defined from address [0x", adresse(IMG_ORIGINE), "] from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

							INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_PTR(texte("TextBox(", _index_, ")_DYN_PTR"), IMG_ORIGINE, static_cast<int32_t>(INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Handle));
						}
						else
						{
							if (debogage())
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Chargement de l'image de fond de ", Image)
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Loading background image from ", Image), dbg().Couleur_Action, DATE, RetourVAR.texte());

							// Save le path de l'image de cote
							INST_INIT_GUI.GUI__TEXTBOX[_index_].Image_Ancien = Image;

							// Charger l'image et recuperer son ID
							INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image), static_cast<int32_t>(INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Handle));

							INST_INIT_GUI.GUI__TEXTBOX[_index_].DejaSize = false;
							if (debogage())
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), "] ORIGINALE(", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, ") depuis l'index d'instance numero ", _index_, ".")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] ", Image, " --> id:", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), "] ORIGINAL(", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, ") from instance index number ", _index_, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}

						// Creer ce nouveau buffer uniquement en autosize 0 ou 1 car le 2 recreer un nouveau dans tous les cas
						if (AutoSizeIMG == 0 || AutoSizeIMG == 1)
						{
							if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Creation du buffer du conteneur --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Creating contener buffer --> bitmap ", Siz_X, "x", Siz_Y, "x", systeme().get_BitsparPixels(), " (", Siz_X * Siz_Y * systeme().get_BitsparPixels(), " octets)"), dbg().Couleur_Action, DATE, RetourVAR.texte());

							// Creer le buffeur memoire
							INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID = systeme().Memoire_MAP.Creer_BITMAP(texte("TexteBox(", _index_, ")"), Siz_X, Siz_Y, Couleur_FOND_R, Couleur_FOND_V, Couleur_FOND_B, 255, static_cast<int32_t>(INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Handle));

							if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							{
								if (en_francais())
								{
									journal(texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] (P1) Buffer du conteneur --> bitmap id:", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, " PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), "] cree!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
									journal(texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Couleur de fond RVB ", Couleur_FOND_R, ", ", Couleur_FOND_V, ", ", Couleur_FOND_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
								else
								{
									journal(texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] (P1) Contener buffer --> bitmap id:", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, " PTR:[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), "] created!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
									journal(texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), ") 0,0-", Siz_X, ",", Siz_Y, " : Background color RGB ", Couleur_FOND_R, ", ", Couleur_FOND_V, ", ", Couleur_FOND_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}

							if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Copie du bitmap ORIGINAL id:", reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), "] --> Vers le nouveau bitmap id:", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID)), "] ...")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Copy original bitmap id:", reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), "] --> to the new bitmap id:", INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID, " PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID)), "] ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

							// Copier le bitmap originale vers le bitmap courant
							systeme().Memoire_MAP.Copier_BITMAP(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID);

							if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Bitmap orignal copie!")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Orignal bitmap copied!"), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}
					}
				}

				// IF AutoSizeIMG = 0 Then
				// AutoSizeIMG = 0 : Normal l'image est coupe si plus grand que le bouton
				// + bordure de la couleur du bouton si plus petite
				if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
					journal(en_francais()
						? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Aucune modification de la taille de l'edit (", Siz_X, "x", Siz_Y, ")")
						: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] No modifications about size of edit bar(", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());
				// Else

				// IF AutoSizeIMG = 999 Then
				// ' Dimentions du bouton = dimentions de l'image

				// ' On recupere les informations X et Y d'une image
				// Siz_X = CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_x(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).IMG_ORG_ID)
				// Siz_Y = CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_y(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).IMG_ORG_ID)

				// ' Et on les transmets aux objets en meme temps que le PUT d'en bas!
				// this.INST_INIT_GUI.GUI__TEXTBOX(_index_).SIZ_X = Siz_X
				// this.INST_INIT_GUI.GUI__TEXTBOX(_index_).SIZ_Y = Siz_Y

				// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 AND this.INST_INIT_GUI.DEPLACEMENT = 0 Then
				// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] AutoSizeIMG:1 --> Ajustation du curseur d'edition selon les dimentions de l'image source de " & Siz_X & "x" & Siz_Y, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// else
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] AutoSizeIMG:1 --> Edition cursor ajusting according source image dimensions " & Siz_X & "x" & Siz_Y, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// End if
				// end if

				// ElseIF AutoSizeIMG = 999 Then
				// Dimentions de l'image = dimentions du bouton (Fonctions de redimentionnement)
				// /!\ Pour les prochaines version, utiliser la fonction IMG_Changer_taille_RAPIDE()
				// Et aussi eviter de RE-redimentionner si il a deja ete fait (Augmentation memoire!)

				// if this.INST_INIT_GUI.GUI__TEXTBOX(_index_).DejaSize = false Then
				// this.INST_INIT_GUI.GUI__TEXTBOX(_index_).DejaSize = true

				// ' Si EditBar_PTR est null c'est pas grave car la fonction IMG_Changer_taille() va re-creer une bitmap

				// ' Et la il va subir sa modificaion mouahahahha!
				// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] IMG_Changer_taille() source [0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ORG, 8) & "] --> " & Siz_X & "x" & Siz_Y & " (Ecrasement de [0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR, 8) & "])", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// else
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] IMG_Changer_taille() source [0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ORG, 8) & "] --> " & Siz_X & "x" & Siz_Y & " (Writing on [0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR, 8) & "])", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// End if
				// end if

				// ' On redimentionne l'image aux dimentions du bouton

				// IMG_Changer_taille(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ORG, this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR, Siz_X, Siz_Y)

				// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] Nouvelle taille " & Siz_X & "x" & Siz_Y & " concernant " & EditBar & " --> re-charge en memoire a l'adresse [0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR, 8) & "] depuis l'index d'instance numero " & _index_ & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// else
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] New size " & Siz_X & "x" & Siz_Y & " about " & EditBar & " --> re-loaded in memory at address [0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR, 8) & "] from instance index number  " & _index_ & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// End if
				// end if

				// ' Detruire l'ancienne adresse memoire si elle correspond a l'originale
				// IF NOT this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR = this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN Then

				// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] Destruction de l'ancien pointeur EditBar_PTR_ANCIEN[0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN, 8) & "]", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// else
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] Older pointer destroying EditBar_PTR_ANCIEN[0x" & HEX(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN, 8) & "]", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// End if
				// end if

				// ' Et qu'elle ne soit pas NULL evidement!
				// IF this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN <> 0 Then ImageDestroy(this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN)
				// this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN = 0

				// else
				// ' this.INST_INIT_GUI.GUI__TEXTBOX(_index_).DejaSize = true
				// End if

				// ' Copier l'adresse du pointeur de cote pour savoir futurement si le pointeur original a change
				// this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR_ANCIEN = this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR

				// Else

				// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] Bitmap deja redimentionne (" & Siz_X & "x" & Siz_Y & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// else
				// DEBUG("[SCI] Creer_TextBox() [0x" & hex(this._CLE_) & "] Already redimentionned bitmap (" & Siz_X & "x" & Siz_Y & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// End if
				// end if
				// End if
				// End if

				if (!Texte.vide())	// Enleve le bug du "-1"
				{
					// Si le multi-ligne est desactive, on supprime tous les CR-LF
					if (!INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Multi_Lignes)
					{
						Texte = noyau().remplacer_Caractere(Chaine(Texte), CR, "");
						Texte = noyau().remplacer_Caractere(Chaine(Texte), LF, "");
					}
				}

				{
					// Nombre de retour chariot
					int32_t NombreCRLF = noyau().compter_Caractere(Chaine(Texte), CRLF);
					int32_t NombreCR = noyau().compter_Caractere(Chaine(Texte), CR);
					int32_t NombreLF = noyau().compter_Caractere(Chaine(Texte), LF);

					Chaine TypeRetour;
					int32_t TypeRetourOct = 0;
					int32_t NombreLignes = 0;

					if (NombreCRLF > 0)
					{
						NombreLignes = NombreCRLF + 1;
						TypeRetour = CRLF;
						TypeRetourOct = 2;
					}
					else if (NombreLF > 0)
					{
						NombreLignes = NombreLF + 1;
						TypeRetour = LF;
						TypeRetourOct = 1;
					}
					else if (NombreCR > 0)
					{
						NombreLignes = NombreCR + 1;
						TypeRetour = CR;
						TypeRetourOct = 1;
					}
					else
					{
						NombreLignes = 1;
						TypeRetour.vider();
						TypeRetourOct = 0;
					}

					const std::unique_ptr<Chaine[]> Lignes(new Chaine[static_cast<size_t>(NombreLignes + 1)]);
					Chaine* const TableauLignes = Lignes.get();
					int32_t LaPlusGrand = 0;

					if (TypeRetourOct > 0)
					{
						int32_t PositionDebut = 1;
						int32_t PositionFin = Texte.cherche(TypeRetour);
						for (int32_t Boucle_texte = 1; Boucle_texte <= NombreLignes; Boucle_texte++)
						{
							TableauLignes[Boucle_texte] = Texte.milieu(PositionDebut, PositionFin - PositionDebut);

							// Si la ligne est la plus grande alors on la stocke
							if (TableauLignes[Boucle_texte].longueur() > LaPlusGrand)
								LaPlusGrand = TableauLignes[Boucle_texte].longueur();

							PositionDebut = PositionFin + TypeRetourOct;
							PositionFin = Texte.cherche(TypeRetour, PositionDebut);
						}
					}

					if (AutoSizeIMG == 0)
					{
						// AutoSizeIMG = 0 : Normal
						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Aucune modification de la taille du textebox(", Siz_X, "x", Siz_Y, ")")
								: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] No modifications about size of textbox(", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
					else if (AutoSizeIMG == 1)
					{
						// Dimentions du textebox = dimentions du texte

						// Si le CRLF est present
						if (NombreCRLF > 0)
							Siz_Y = 8 + NombreCRLF * 8;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
						else if (NombreLF > 0)
							Siz_Y = 8 + NombreLF * 8;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
						else if (NombreCR > 0)
							Siz_Y = 8 + NombreCR * 8;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
						else
							Siz_Y = 4 + 8;	// Aucun retour chariot, donc juste la taille Y du caractere ASCII (Et UTF8 a revoir!)

						if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
							journal(en_francais()
								? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Ajustation du textebox selon les dimentions de l'image source de ", Siz_X, "x", Siz_Y)
								: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] textbox ajusting according source image dimensions ", Siz_X, "x", Siz_Y), dbg().Couleur_Action, DATE, RetourVAR.texte());

						if (NombreLignes > 0)
						{
							Siz_X = 2 + LaPlusGrand * 8;
							INST_INIT_GUI.GUI__TEXTBOX[_index_].SIZ_X = Siz_X;
						}
						else
							INST_INIT_GUI.GUI__TEXTBOX[_index_].SIZ_X = Texte.longueur() * 8;

						INST_INIT_GUI.GUI__TEXTBOX[_index_].SIZ_Y = Siz_Y;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
					}
					else if (AutoSizeIMG == 2)
					{
						// Dimentions du textebox vectorisable pour reduire ou grossir du texte (peut devenir tres moche..)
					}

					int32_t UserEdit_Pos_Y = 0;
					if (true)
					{
						// Selon la position du curseur ASCII, on va determiner la position en pixel sur la GUI_Mode
						// en prennant en compte les retours chariots

						if (Pos_User_New)
						{
							// Ok pas besoin de y replacer
							INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.Pos_User_New = false;

							// Convertir la position souris en position caractere (utilise la largeur reelle de la police si disponible)
							if (!Move_Keyb)
							{
								int32_t Hauteur_Ligne = 8;	// hauteur ligne par defaut
								bool Utilise_Police = false;
								int32_t Index_Police = -1;
								int32_t Taille_Police = 8;
								if (systeme().font_manager.is_loaded)
								{
									if (systeme().font_manager.enable)
									{
										Chaine Nom_Police(systeme().font_manager.general_font);
										systeme().font_check_array(Taille_Police, Chaine(Nom_Police), Index_Police);
										if (Index_Police >= 0)
										{
											Hauteur_Ligne = systeme().font_manager.font_pos[Index_Police][Taille_Police].size_y;
											Utilise_Police = true;
										}
									}
								}

								// Ligne cliquee (Y) : le texte commence a PY+5 dans Ecrire_ecran_ml (+ scroll)
								int32_t Pos_Souris_Y = Pos_User_Mouse_Y - Pos_Y - 5 + TB_Scroll_Y;
								if (Pos_Souris_Y < 0)
									Pos_Souris_Y = 0;
								UserEdit_Pos_Y = Pos_Souris_Y / Hauteur_Ligne;	// 0-based
								if (UserEdit_Pos_Y >= NombreLignes)
									UserEdit_Pos_Y = NombreLignes - 1;
								if (UserEdit_Pos_Y < 0)
									UserEdit_Pos_Y = 0;

								// Caractere clique (X) : le texte commence a PX+4
								int32_t Pos_Souris_X = Pos_User_Mouse_X - Pos_X - 4;
								if (Pos_Souris_X < 0)
									Pos_Souris_X = 0;

								// Texte de la ligne cliquee
								Chaine Ligne_Cliquee;
								if (NombreLignes > 1)
									Ligne_Cliquee = TableauLignes[UserEdit_Pos_Y + 1];
								else
									Ligne_Cliquee = Texte;

								// Trouver le caractere en iterant glyph par glyph (selon la police) ou largeur fixe 8px
								int32_t Char_Sur_Ligne = 0;
								if (Utilise_Police)
								{
									int32_t Largeur_Acc = 0;
									for (int32_t i_char = 1; i_char <= Ligne_Cliquee.longueur(); i_char++)
									{
										int32_t Code_ASCII = Ligne_Cliquee.code(i_char) - 32;
										if (Code_ASCII < 0)
											Code_ASCII = 0;
										if (Code_ASCII > 128)
											Code_ASCII = 128;
										int32_t Largeur_Glyphe = systeme().font_manager.font_pos[Index_Police][Taille_Police].size_char[Code_ASCII];
										if (Largeur_Acc + Largeur_Glyphe / 2 >= Pos_Souris_X)	// Point milieu du glyphe : on s'arrete ici
											break;
										Largeur_Acc += Largeur_Glyphe;
										Char_Sur_Ligne++;
									}
								}
								else
								{
									Char_Sur_Ligne = Pos_Souris_X / 8;
									if (Char_Sur_Ligne > Ligne_Cliquee.longueur())
										Char_Sur_Ligne = Ligne_Cliquee.longueur();
								}

								// Position ASCII absolue dans le texte entier
								int32_t Pos_Debut_Ligne = 0;
								for (int32_t i_ligne = 0; i_ligne <= UserEdit_Pos_Y - 1; i_ligne++)
									Pos_Debut_Ligne += TableauLignes[i_ligne + 1].longueur() + TypeRetourOct;
								UserEdit_Pos = static_cast<uint32_t>(Pos_Debut_Ligne + Char_Sur_Ligne);

								// Gestion de la selection par glissement
								int32_t Ancre_Sel = INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Ancre;
								if (Ancre_Sel < 0)
								{
									// Premier clic : poser l'ancre, pas de selection
									INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Ancre = static_cast<int32_t>(UserEdit_Pos);
									INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Debut = -1;
									INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Fin = -1;
								}
								else
								{
									// En glissement : etendre la selection depuis l'ancre
									int32_t Pos_Curseur_Sel = static_cast<int32_t>(UserEdit_Pos);
									if (Pos_Curseur_Sel > Ancre_Sel)
									{
										INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Debut = Ancre_Sel;
										INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Fin = Pos_Curseur_Sel;
									}
									else if (Pos_Curseur_Sel < Ancre_Sel)
									{
										INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Debut = Pos_Curseur_Sel;
										INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Fin = Ancre_Sel;
									}
									else
									{
										INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Debut = -1;
										INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Fin = -1;
									}
								}
							}
						}

						// Si la position du curseur est plus grand que la taille du texte.
						if (UserEdit_Pos > static_cast<uint32_t>(Texte.longueur()))
							UserEdit_Pos = static_cast<uint32_t>(Texte.longueur());

						// Detecter le nombre de "touche entre" pour decendre le curseur
						Chaine Texte_Avant = INST_INIT_GUI.GUI__TEXTBOX[_index_].TEXTE.milieu(1, static_cast<int32_t>(UserEdit_Pos));

						// Connaitre le nombre de caractere avant le dernier CRLF relatif a la position du curseur
						Chaine CRLF_Avant = Texte_Avant.milieu(1, Texte_Avant.cherche_fin(TypeRetour));

						int32_t Nombre_CRLF = noyau().compter_Caractere(Chaine(Texte_Avant), Chaine(TypeRetour));

						if (Nombre_CRLF < 0)
							Nombre_CRLF = 0;
						if (Nombre_CRLF == 0)	// Pas de CRLF, pas de retrait de caracteres pour le curseur
							CRLF_Avant.vider();
						if (UserEdit_Pos_Y > 1)
							Nombre_CRLF = UserEdit_Pos_Y;

						// Mettre a jour la position ASCII si on deplace le curseur avec la souris
						INST_INIT_GUI.GUI__TEXTBOX[_index_].PROP_TYPE.UserEdit_Pos = UserEdit_Pos;

						// Pos ASCII   - Texte avant pour coller le curseur contre le textebox a gauche
						// Calcul de la position pixel du curseur selon la police active (glyphe reel ou 8px par defaut)
						if (systeme().font_manager.is_loaded)
						{
							if (systeme().font_manager.enable)
							{
								Chaine Nom_Police(systeme().font_manager.general_font);
								int32_t Index_Police = -1;
								int32_t Taille_Police = 8;
								systeme().font_check_array(Taille_Police, Chaine(Nom_Police), Index_Police);
								int32_t Hauteur_Ligne = 8;
								int32_t Curseur_Px = 0;
								if (Index_Police >= 0)
								{
									Hauteur_Ligne = systeme().font_manager.font_pos[Index_Police][Taille_Police].size_y;
									// Somme des largeurs reelles de chaque glyphe avant le curseur sur la ligne courante
									int32_t Nb_Char_Avant = static_cast<int32_t>(static_cast<uint32_t>(abs(static_cast<int32_t>(UserEdit_Pos - static_cast<uint32_t>(CRLF_Avant.longueur())))));
									Chaine Texte_Avant_Curseur = Texte.milieu(CRLF_Avant.longueur() + 1, Nb_Char_Avant);
									for (int32_t i_char = 1; i_char <= Texte_Avant_Curseur.longueur(); i_char++)
									{
										int32_t Code_ASCII = Texte_Avant_Curseur.code(i_char) - 32;
										if (Code_ASCII < 0)
											Code_ASCII = 0;
										if (Code_ASCII > 128)
											Code_ASCII = 128;
										Curseur_Px += systeme().font_manager.font_pos[Index_Police][Taille_Police].size_char[Code_ASCII];
									}
								}
								UE_PosX = Pos_X + Curseur_Px + 4;	// +4 = offset interne texte dans Ecrire_ecran_ml (PX+3+1)
								UE_PosY = Pos_Y + Nombre_CRLF * Hauteur_Ligne + 2 - TB_Scroll_Y;
							}
							else
							{
								UE_PosX = static_cast<int32_t>(static_cast<uint32_t>(Pos_X) + static_cast<uint32_t>(abs(static_cast<int32_t>(UserEdit_Pos - static_cast<uint32_t>(CRLF_Avant.longueur())))) * 8);
								UE_PosY = Pos_Y + Nombre_CRLF * 8 + 2 - TB_Scroll_Y;
							}
						}
						else
						{
							UE_PosX = static_cast<int32_t>(static_cast<uint32_t>(Pos_X) + static_cast<uint32_t>(abs(static_cast<int32_t>(UserEdit_Pos - static_cast<uint32_t>(CRLF_Avant.longueur())))) * 8);
							UE_PosY = Pos_Y + Nombre_CRLF * 8 + 2 - TB_Scroll_Y;
						}

						// locate 5, 5
						// Print "Nombre CRLF      :" & Nombre_CRLF & ".   "
						// print "Pos_User_New     :" & Pos_User_New & ".    "
						// print "Pos_User_Mouse_X :" & Pos_User_Mouse_X & ".   "
						// print "UserEdit_Pos     :" & UserEdit_Pos & ".   "
						// print "UE_PosX          :" & UE_PosX & ".   "
						// print "UE_PosY          :" & UE_PosY & ".   "

						// For Boucle_texte as integer = 1 to NombreLignes
						// TableauLignes
					}

					// Si il y a un fond de couleurs (COL:1)
					if (Fond_Couleur == -1)
						tracer(nullptr, zone_de(Pos_X, Pos_Y, Siz_X, Siz_Y), rvb(Couleur_FOND_R, Couleur_FOND_V, Couleur_FOND_B), PLEIN);

					// Surlignage de la selection (glissement souris)
					int32_t Sel_Debut_Abs = INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Debut;
					int32_t Sel_Fin_Abs = INST_INIT_GUI.GUI__TEXTBOX[_index_].Sel_Fin;
					if (Sel_Debut_Abs >= 0 && Sel_Fin_Abs > Sel_Debut_Abs)
					{
						int32_t Hauteur_Ligne = 8;
						int32_t Index_Police = -1;
						int32_t Taille_Police = 8;
						bool Utilise_Police = false;
						if (systeme().font_manager.is_loaded)
						{
							if (systeme().font_manager.enable)
							{
								Chaine Nom_Police(systeme().font_manager.general_font);
								systeme().font_check_array(Taille_Police, Chaine(Nom_Police), Index_Police);
								if (Index_Police >= 0)
								{
									Hauteur_Ligne = systeme().font_manager.font_pos[Index_Police][Taille_Police].size_y;
									Utilise_Police = true;
								}
							}
						}
						// Clipper dans la zone du textbox
						ecran_vue(Zone{ Pos_X, Pos_Y, Pos_X + Siz_X, Pos_Y + Siz_Y });
						int32_t Pos_Abs_Debut = 0;
						for (int32_t Boucle_Ligne = 1; Boucle_Ligne <= NombreLignes; Boucle_Ligne++)
						{
							Chaine Texte_Ligne;
							if (NombreLignes > 1)
								Texte_Ligne = TableauLignes[Boucle_Ligne];
							else
								Texte_Ligne = Texte;
							int32_t Longueur_Ligne = Texte_Ligne.longueur();
							// Intersection de la selection avec la ligne courante
							int32_t Debut_Sel_Ligne = Sel_Debut_Abs - Pos_Abs_Debut;
							int32_t Fin_Sel_Ligne = Sel_Fin_Abs - Pos_Abs_Debut;
							if (Debut_Sel_Ligne < 0)
								Debut_Sel_Ligne = 0;
							if (Fin_Sel_Ligne > Longueur_Ligne)
								Fin_Sel_Ligne = Longueur_Ligne;
							if (Debut_Sel_Ligne < Fin_Sel_Ligne)
							{
								int32_t Pos_Y_Ligne = Pos_Y + 5 + (Boucle_Ligne - 1) * Hauteur_Ligne - TB_Scroll_Y;
								int32_t Pos_X_Debut = 0;
								int32_t Pos_X_Fin = 0;
								if (Utilise_Police)
								{
									// Somme des largeurs de chaque glyphe pour determiner les pixels de selection
									for (int32_t i_char = 1; i_char <= Debut_Sel_Ligne; i_char++)
									{
										int32_t Code_ASCII = Texte_Ligne.code(i_char) - 32;
										if (Code_ASCII < 0)
											Code_ASCII = 0;
										if (Code_ASCII > 128)
											Code_ASCII = 128;
										Pos_X_Debut += systeme().font_manager.font_pos[Index_Police][Taille_Police].size_char[Code_ASCII];
									}
									Pos_X_Fin = Pos_X_Debut;
									for (int32_t i_char = Debut_Sel_Ligne + 1; i_char <= Fin_Sel_Ligne; i_char++)
									{
										int32_t Code_ASCII = Texte_Ligne.code(i_char) - 32;
										if (Code_ASCII < 0)
											Code_ASCII = 0;
										if (Code_ASCII > 128)
											Code_ASCII = 128;
										Pos_X_Fin += systeme().font_manager.font_pos[Index_Police][Taille_Police].size_char[Code_ASCII];
									}
								}
								else
								{
									Pos_X_Debut = Debut_Sel_Ligne * 8;
									Pos_X_Fin = Fin_Sel_Ligne * 8;
								}
								// Dessiner le rectangle de selection
								tracer(nullptr, Zone{ Pos_X + 4 + Pos_X_Debut, Pos_Y_Ligne, Pos_X + 4 + Pos_X_Fin - 1, Pos_Y_Ligne + Hauteur_Ligne - 1 }, rvb(30, 100, 210), PLEIN);
							}
							Pos_Abs_Debut += Longueur_Ligne + TypeRetourOct;
						}
						ecran_vue();	// Reinitialiser le clipping
					}

					// Afficher le texte (avec scroll si necessaire)
					if (Texte.longueur() > 0)
					{
						if (TB_Scroll_Y > 0)
						{
							// Rendu avec scroll : clipper au TextBox et dessiner chaque ligne avec offset
							ecran_vue(Zone{ Pos_X, Pos_Y, Pos_X + Siz_X, Pos_Y + Siz_Y });
							int32_t _sc_line_h = 8;
							if (systeme().font_manager.is_loaded)
							{
								if (systeme().font_manager.enable)
								{
									Chaine _scfn(systeme().font_manager.general_font);
									int32_t _scfn_idx = -1;
									int32_t _scfs_idx = 8;
									systeme().font_check_array(_scfs_idx, Chaine(_scfn), _scfn_idx);
									if (_scfn_idx >= 0)
										_sc_line_h = systeme().font_manager.font_pos[_scfn_idx][_scfs_idx].size_y;
								}
							}
							if (TypeRetourOct > 0)
							{
								int32_t _sc_posEnY = 1;
								for (int32_t _sc_boucle = 1; _sc_boucle <= NombreLignes; _sc_boucle++)
								{
									systeme().Memoire_MAP.Ecrire_ecran(Chaine(TableauLignes[_sc_boucle]), Pos_X + 4, Pos_Y + 5 + _sc_posEnY - TB_Scroll_Y, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
									_sc_posEnY = _sc_boucle * _sc_line_h + 1;
								}
							}
							else
								systeme().Memoire_MAP.Ecrire_ecran(Chaine(Texte), Pos_X + 4, Pos_Y + 5 - TB_Scroll_Y, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
							ecran_vue();
						}
						else
							systeme().Memoire_MAP.Ecrire_ecran_ml(Texte, TableauLignes, NombreLignes, TypeRetourOct, Pos_X, Pos_Y, Siz_X, Siz_Y, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
					}

					// Pointeur_IMG = this.INST_INIT_GUI.GUI__TEXTBOX(_index_).EditBar_PTR

					// Afficher l'EditBar

					if (INST_INIT_GUI.GUI__TEXTBOX[_index_].Affiche_EditBar)
					{
						if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID) != nullptr)
						{
							if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X, ",", Pos_Y, "-", Siz_X, ",", Siz_Y, " : Barre d'edition PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID)), "]")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X, ",", Pos_Y, "-", Siz_X, ",", Siz_Y, " : Edit bar PTR[0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ID)), "]"), dbg().Couleur_Action, DATE, RetourVAR.texte());

							// Couper la zone graphique pour couper le texte qui depasse
							ecran_vue(Zone{ Pos_X, Pos_Y, Pos_X + Siz_X, Pos_Y + Siz_Y });

							// Hop on dessine dans le buffer video
							systeme().Memoire_MAP.Dessiner_ecran(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID, UE_PosX, UE_PosY, 0, 0, 8, 13, true);

							ecran_vue();	// reset

							if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
								journal(en_francais()
									? texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), ") ", Siz_X, ",", Siz_Y, " : Contour barre d'edition RVB 020, 020, 020")
									: texte("[SCI] Creer_TextBox() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(INST_INIT_GUI.GUI__TEXTBOX[_index_].IMG_ORG_ID)), ") ", Siz_X, ",", Siz_Y, " : Edit Bar border RGB 020, 020, 020", Couleur_FNT_R, ", ", Couleur_FNT_V, ", ", Couleur_FNT_B), dbg().Couleur_Action, DATE, RetourVAR.texte());
						}
					}

					if (BORDURE == 1)
					{
						// Contour noirci
						tracer(nullptr, zone_de(Pos_X - 1, Pos_Y - 1, Siz_X + 1, Siz_Y + 1), rvb(20, 20, 20), CADRE);
					}
					else if (BORDURE == 2 || BORDURE == 0)	// Effet 3D
					{
						// Gauche
						tracer(nullptr, zone_de(Pos_X, Pos_Y + 1, 0, Siz_Y), rvb(200, 200, 200));

						// Haut
						tracer(nullptr, zone_de(Pos_X, Pos_Y, Siz_X, 0), rvb(200, 200, 200));

						// Droite
						tracer(nullptr, zone_de(Pos_X + Siz_X, Pos_Y + 1, 0, Siz_Y - 1), rvb(100, 100, 100));

						// Bas
						tracer(nullptr, zone_de(Pos_X, Pos_Y + Siz_Y + 1, Siz_X, 0), rvb(100, 100, 100));
					}

					if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
						journal(en_francais()
							? texte("[SCI] Creer_TextBox() Operations terminees. Retourne handle:", INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Handle)
							: texte("[SCI] Creer_TextBox() Finished operations. Return handle:", INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
				}
			}
		}
	}
	else
	{
		// Gros probleme...
	}

	return static_cast<int32_t>(INST_INIT_GUI.GUI__TEXTBOX[_index_].Identification_Objet.Handle);	// OK
}
