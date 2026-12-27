#include "noyau.h"
#include "pixels.h"

// Contient des fonctions et variables concernant
// le systeme de Cpcdos

// Par Sebastien FAVIER
// Reecriture le 15/10/2018
// Mise a jour le 05/03/2021

// 05-02-2021	: Ajout des conditions de securit�
// 15-10-2018	: Adaptation en beta 2.1
// 19-01-2018	: AJOUT du garbage collector pour les bitmaps (GUI)
// 17-11-2017 	: AJOUT du gestionnaire de bitmaps
// 07-11-2020	: AJOUT de la suppression des bitmaps par 1 numero de handle
// 10-09-2020	: CORRECTIONS des crashs provoque par des pointeurs NULL, et NON verifies !

// M E M O I R E   B I T M A P

int32_t _memoire_bitmap::Bloc_Libre()
{
	// Permet de chercher un bloc d'espace libre
	// Renvoie un numero d'ID

	for (int32_t Boucle = 1; Boucle <= _MAX_BITMAP_ID; Boucle++)
	{
		if (!utilise[Boucle])
		{

			// Une fois qu'on a trouve un emplacement libre, on renvoie le numero
			return Boucle;
		}
	}

	return -1;
}

int32_t _memoire_bitmap::Creer_BITMAP(int32_t TX_, int32_t TY_, int32_t Handle)
{
	return Creer_BITMAP("_SANS_NOM_", TX_, TY_, 0, 0, 0, 0, Handle);
}

int32_t _memoire_bitmap::Creer_BITMAP(const Chaine& Nom_, int32_t TX_, int32_t TY_, int32_t Handle)
{
	return Creer_BITMAP(Nom_, TX_, TY_, 0, 0, 0, 0, Handle);
}

int32_t _memoire_bitmap::Creer_BITMAP(int32_t TX_, int32_t TY_, int32_t Rouge, int32_t Vert, int32_t Bleu, int32_t OpaciteAlpha_, int32_t Handle)
{
	return Creer_BITMAP("_SANS_NOM_", TX_, TY_, Rouge, Vert, Bleu, OpaciteAlpha_, Handle);
}

int32_t _memoire_bitmap::Creer_BITMAP(const Chaine& Nom_, int32_t TX_, int32_t TY_, int32_t Rouge, int32_t Vert, int32_t Bleu, int32_t OpaciteAlpha_, int32_t Handle)
{
	// Permet de creer un bitmap vide, et renvoie son numero d'ID

	// Rechercher un emplacement libre
	int32_t Index_Libre = Bloc_Libre();

	return Creer_BITMAP(Index_Libre, Nom_, TX_, TY_, Rouge, Vert, Bleu, OpaciteAlpha_, Handle);
}

int32_t _memoire_bitmap::Creer_BITMAP_depuis_PTR(const Chaine& Nom_, void* Pointeur, int32_t Handle)
{
	return Creer_BITMAP_depuis_PTR(Nom_, Pointeur, Handle, 0, 0);
}

int32_t _memoire_bitmap::Creer_BITMAP_depuis_PTR(const Chaine& Nom_, void* Pointeur, int32_t Handle, int32_t /*TX_*/, int32_t /*TY_*/)
{
	return Creer_BITMAP_depuis_PTR(Nom_, Pointeur, Handle, 0, 0, 0);
}

int32_t _memoire_bitmap::Creer_BITMAP_depuis_PTR(const Chaine& Nom_, void* Pointeur, int32_t Handle, int32_t Tag_ID, int32_t TX_, int32_t TY_)
{
	// Rechercher un emplacement libre

	if (Pointeur != nullptr)
	{
		int32_t Index_Libre = Bloc_Libre();

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() parent handle:", Handle, " (id:", Index_Libre, " (TAG_ID:", Tag_ID, ") depuis l'offset [0x", adresse(Pointeur), "] Nom:", Nom_)
				: texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() parent handle:", Handle, " id:", Index_Libre, " (TAG_ID:", Tag_ID, ") from l'offset [0x", adresse(Pointeur), "] Name:", Nom_), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (Index_Libre < 0)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return -1;
		}

		// Pas une image, et aucune taille donnee
		if (!image_infos(Pointeur).pixels && TX_ <= 0 && TY_ <= 0)
		{
			journal(selon_langue(" [ERREUR] Creer_BITMAP_depuis_PTR() aucune informations. Impossible de continuer", " [ERROR] Creer_BITMAP_depuis_PTR() nothing informations. Unable to continue"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		const int32_t Bits_ = systeme().get_BitsparPixels(true);

		// Recuperer le pointeur du bitmap
		donnees_RVBA[Index_Libre] = Pointeur;

		// Et push ses donnees
		handle_parent[Index_Libre] = Handle;
		Nom[Index_Libre] = Nom_;
		Taille[Index_Libre] = TX_ * TY_ * Bits_;
		this->TX[Index_Libre] = TX_;
		this->TY[Index_Libre] = TY_;
		bits[Index_Libre] = Bits_;
		OpaciteAlpha[Index_Libre] = 255;
		utilise[Index_Libre] = true;
		LoadFromPTR[Index_Libre] = true;
		this->tag_id[Index_Libre] = Tag_ID;

		if (debogage())
			journal(en_francais()
				? texte(" [OK] id:", Index_Libre, " offset depuis le bitmap existant [0x", adresse(donnees_RVBA[Index_Libre]), "] ", TX_, "x", TY_, " ", Bits_, " bits - handle:", Handle, ".")
				: texte(" [OK] id:", Index_Libre, " offset from existing bitmap [0x", adresse(donnees_RVBA[Index_Libre]), "] ", TX_, "x", TY_, " ", Bits_, " bits - handle:", Handle, "."), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return Index_Libre;
	}
	else
		journal(en_francais()
			? texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() [ERREUR] ptr [0x", adresse(Pointeur), "]")
			: texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() [ERROR] ptr[0x", adresse(Pointeur), "]"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
	return 0;
}

int32_t _memoire_bitmap::Creer_BITMAP(int32_t NumeroID, const Chaine& Nom_, int32_t TX_, int32_t TY_, int32_t Rouge, int32_t Vert, int32_t Bleu, int32_t OpaciteAlpha_, int32_t Handle)
{
	int32_t resultat = 0;
	if (NumeroID > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Creer_BITMAP() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return -1;
		}

		entrer_section_critique();

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Creer_BITMAP() parent handle:", Handle, " id:", NumeroID, " Nom:", Nom_, " ", TX_, "x", TY_, " RVBA(", Rouge, ",", Vert, ",", Bleu, ",", OpaciteAlpha_, ")")
				: texte("[_memoire_bitmap] Creer_BITMAP() parent handle:", Handle, " id:", NumeroID, " Name:", Nom_, " ", TX_, "x", TY_, " RGBA(", Rouge, ",", Vert, ",", Bleu, ",", OpaciteAlpha_, ")"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		// Si les coordonees X,Y sont inferieur a 1
		if (TX_ < 1 || TY_ < 1)
		{
			sortir_section_critique();
			return 0;
		}

		int32_t Bits_ = systeme().get_BitsparPixels(true);

		// Creer le buffer. Sans canal alpha, un fond invisible est en couleur transparente
		const bool magenta = Bits_ <= 16 && OpaciteAlpha_ == 0;
		donnees_RVBA[NumeroID] = image_creer(TX_, TY_, magenta ? 0x00FF00FFu : rvba(Rouge, Vert, Bleu, OpaciteAlpha_), Bits_);

		// Et push ses donnees
		handle_parent[NumeroID] = Handle;
		Nom[NumeroID] = Nom_;
		Taille[NumeroID] = TX_ * TY_ * Bits_;
		TX[NumeroID] = TX_;
		TY[NumeroID] = TY_;
		bits[NumeroID] = Bits_;
		OpaciteAlpha[NumeroID] = OpaciteAlpha_;
		utilise[NumeroID] = true;
		EstFILE[NumeroID] = false;
		tag_id[NumeroID] = 0;

		journal(en_francais()
			? texte(" [OK] offset bitmap [0x", adresse(donnees_RVBA[NumeroID]), "]")
			: texte(" [OK] bitmap offset [0x", adresse(donnees_RVBA[NumeroID]), "]"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		resultat = NumeroID;

		sortir_section_critique();
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Creer_BITMAP() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] Creer_BITMAP() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return -1;
	}
	return resultat;
}

int32_t _memoire_bitmap::Creer_BITMAP_depuis_FILE(Chaine&& ImageSource, int32_t Handle)
{
	// Permet de charger un fichier jpg, png, bmp.. et le stocker en memoire
	// puis renvoie un numero d'ID

	if (Handle > 0)
	{
		// Rechercher un emplacement libre
		int32_t Index_Libre = Bloc_Libre();
		int32_t Hauteur = 0;
		int32_t Largeur = 0;
		int32_t Bits_ = systeme().get_BitsparPixels();

		if (debogage())
			journal(texte("[_memoire_bitmap] Creer_BITMAP_depuis_FILE() parent handle:", Handle, " Source '", ImageSource, "'"), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

		if (Index_Libre < 0)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Creer_BITMAP_depuis_PTR() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return -1;
		}

		// Si aucune image a ete specifie
		if (ImageSource.vide())
			return 0;

		// Creer le buffer
		donnees_RVBA[Index_Libre] = noyau().Charger_Image(Chaine(ImageSource), Hauteur, Largeur);

		if (donnees_RVBA[Index_Libre] == nullptr)
		{
			if (debogage())
				journal(selon_langue("Creer_BITMAP_depuis_FILE() [ERREUR] Bitmap nulle", "Creer_BITMAP_depuis_FILE() [ERROR] null bitmap"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());
			return -1;
		}

		// Et push ses donnees
		handle_parent[Index_Libre] = Handle;
		Nom[Index_Libre] = ImageSource;
		Taille[Index_Libre] = Hauteur * Largeur * Bits_;
		TX[Index_Libre] = Largeur;
		TY[Index_Libre] = Hauteur;
		bits[Index_Libre] = Bits_;
		EstFILE[Index_Libre] = true;
		utilise[Index_Libre] = true;
		tag_id[Index_Libre] = 0;

		if (debogage())
			journal(en_francais()
				? texte("Creer_BITMAP_depuis_FILE() [OK] id:", Index_Libre, " offset bitmap [0x", adresse(donnees_RVBA[Index_Libre]), "] ", Bits_, " bits")
				: texte("Creer_BITMAP_depuis_FILE() [OK] id:", Index_Libre, " bitmap offset [0x", adresse(donnees_RVBA[Index_Libre]), "] ", Bits_, " bits"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return Index_Libre;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Creer_BITMAP_depuis_FILE() [ERREUR] Handle : ", Handle)
			: texte("[_memoire_bitmap] Creer_BITMAP_depuis_FILE() [ERROR] Handle : ", Handle), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return -1;
	}
}

bool _memoire_bitmap::apply_blurry(int32_t NumeroID, int32_t intensite)
{
	return apply_blurry(0, NumeroID, intensite);
}

bool _memoire_bitmap::apply_blurry(int32_t NumeroID_background, int32_t NumeroID, int32_t intensite)
{
	// Permet d'appliquer du flou sur une image

	journal(texte("apply_blurry() NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("apply_blurry() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return true;
		}

		if (utilise[NumeroID])
		{

			// Supprimer_BITMAP(NumeroID)

			// Detruire l'ancien pointeur !!!

			void* tmp1 = Recuperer_BITMAP_PTR(NumeroID);
			void* bitmap_blurred = systeme().buffer_to_blurry(tmp1, intensite);
			const bool fait = Modifier_BITMAP_depuis_PTR_CP(NumeroID, bitmap_blurred);
			if (fait && bitmap_blurred != nullptr)
				image_detruire(bitmap_blurred);

			// Le fond de l'objet, s'il en a un
			if (NumeroID_background > 0)
				return apply_blurry(0, NumeroID_background, intensite);
			return fait;
		}
		else
			return false;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] apply_blurry() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] apply_blurry() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Reload_FILE(int32_t NumeroID)
{
	// Permet de recharger un fichier PNG via son ID
	// Dans le cas ou on change de BITS
	if (NumeroID > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Reload_FILE() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return true;
		}

		if (utilise[NumeroID])
		{

			Supprimer_BITMAP(NumeroID);

			if (EstFILE[NumeroID])
			{
				int32_t Bits_ = systeme().get_BitsparPixels();
				int32_t Hauteur = 0;
				int32_t Largeur = 0;
				// Detruire l'ancien pointeur !!!
				Chaine ImageSource(Nom[NumeroID]);

				donnees_RVBA[NumeroID] = noyau().Charger_Image(Chaine(ImageSource), Hauteur, Largeur);
				Taille[NumeroID] = Hauteur * Largeur * Bits_;
				TX[NumeroID] = Largeur;
				TY[NumeroID] = Hauteur;
				bits[NumeroID] = Bits_;
				return true;
			}
			else
				return false;
		}
		else
			return false;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Reload_FILE() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] Reload_FILE() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Auto_Reload_FILE()
{
	// Permet de recharger tous les fichier image en memoire
	// Dans le cas ou on change de BITS

	if (debogage())
		journal(selon_langue("[_memoire_bitmap] Auto_Reload_FILE() Suppression et rechargement de toutes les references BITMAP", "[_memoire_bitmap] Auto_Reload_FILE() Deleting all and reloading BITMAP references"), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

	for (int32_t Boucle = 1; Boucle <= _MAX_BITMAP_ID; Boucle++)
		Supprimer_BITMAP(Boucle);

	if (debogage())
	{
		if (en_francais())
		{
			journal("[_memoire_bitmap] Auto_Reload_FILE() [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());
			journal("[_memoire_bitmap] Auto_Reload_FILE() Deferencement des identifiants des ressources graphiques des objets ...", dbg().Couleur_Action, SIMPLE, systeme().RetourVAR_PNG.texte());
		}
		else
		{
			journal("[_memoire_bitmap] Auto_Reload_FILE() [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());
			journal("[_memoire_bitmap] Auto_Reload_FILE() Deleting graphic objects  ressource id references...", dbg().Couleur_Action, SIMPLE, systeme().RetourVAR_PNG.texte());
		}
	}

	Supprimer_ID_Objets();

	if (debogage())
		journal("[_memoire_bitmap] Auto_Reload_FILE() [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

	return true;
}

bool _memoire_bitmap::Supprimer_ID_Objets()
{
	// Cette fonction permet de supprimer toutes les references des bitmap OBJETS
	// pour que chaque objet les rechargent independament!

	// Chercher les fenetres
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Initialisation_OK)
		{

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_CLOSE_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_CLOSE_ORG_IMG_ID = 0;

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_ORG_IMG_ID = 0;

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].TITRE_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BUFFER_TITRE_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BUFFER_TITRE_2_IMG_ID = 0;

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BUFFER_WIN_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BUFFER_OMBRE_WIN_IMG_ID = 0;

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_SIZEUP_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_SIZEUP_IMG_ORG_ID = 0;

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_SIZEDOWN_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_SIZEDOWN_IMG_ORG_ID = 0;

			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_REDUCT_IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__FENETRE[boucle].BT_REDUCT_IMG_ORG_ID = 0;
		}
	}

	// Chercher les boutons
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Initialisation_OK)
		{

			sci().INST_INIT_GUI.GUI__BOUTON[boucle].IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__BOUTON[boucle].IMG_ORG_ID = 0;
			sci().INST_INIT_GUI.GUI__BOUTON[boucle].IMG_SURVOLE_ID = 0;
		}
	}

	// Chercher les picturebox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Initialisation_OK)
		{

			sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].IMG_ORG_ID = 0;
		}
	}

	// Textbloc (Y'en a pas !)
	// For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBLOCK
	// if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Initialisation_OK = TRUE Then
	// End if
	// Next boucle

	// Chercher les TextBox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Initialisation_OK)
		{

			sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].IMG_ORG_ID = 0;
		}
	}

	// Chercher les Progressbar
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Initialisation_OK)
		{

			sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].IMG_prog_ID = 0;
			sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].IMG_ORG_ID = 0;
		}
	}

	// Chercher les checkbox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Initialisation_OK)
		{

			sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].IMG_ID = 0;
			sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].IMG_fond_ID = 0;
			sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].IMG_ORG_ID = 0;
		}
	}

	return true;
}

int32_t _memoire_bitmap::Dupliquer_BITMAP(int32_t NumeroID)
{
	// Permet de dupliquer un bitmap dans un nouvel ID
	// Retourne le numero ID

	if (NumeroID > 0)
	{
		int32_t NouvelID = 0;

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dupliquer_BITMAP() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return -1;
		}

		if (debogage())
			journal(texte("[_memoire_bitmap] Dupliquer_BITMAP() id:", NumeroID), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Dupliquer_BITMAP() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Dupliquer_BITMAP() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return 0;
		}
		if (utilise[NumeroID])
		{

			// On cree chercher un nouveau bloc vide
			NouvelID = Bloc_Libre();

			if (NouvelID < 0)
			{
				journal(en_francais()
					? texte("[_memoire_bitmap] Dupliquer_BITMAP() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
					: texte("[_memoire_bitmap] Dupliquer_BITMAP() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
				return -1;
			}

			// On copie l'originale dans ce nouveau bloc
			if (!Copier_BITMAP(NumeroID, NouvelID))
				return -1;
			else
			{
				// Et on le retourne une fois copie
				return NouvelID;
			}
		}
		else
			return 0;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dupliquer_BITMAP() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] Dupliquer_BITMAP() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return -1;
	}
}

bool _memoire_bitmap::Copier_BITMAP(int32_t NumeroID_SOURCE, int32_t NumeroID_DESTINATION)
{
	// Permet de copier un bitmap dans un autre depuis son ID
	// TRUE : ok
	// FALSE: Probleme

	if (NumeroID_SOURCE > 0 && NumeroID_DESTINATION > 0)
	{

		if (NumeroID_SOURCE > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Copier_BITMAP() [ERROR] NumeroID_SOURCE : ", NumeroID_SOURCE, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (NumeroID_DESTINATION > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Copier_BITMAP() [ERROR] NumeroID_DESTINATION : ", NumeroID_DESTINATION, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Copier_BITMAP() id source:", NumeroID_SOURCE, " id destination:", NumeroID_DESTINATION)
				: texte("[_memoire_bitmap] Copier_BITMAP() source id:", NumeroID_SOURCE, " destination id:", NumeroID_DESTINATION), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID_SOURCE >= _MAX_BITMAP_ID || NumeroID_DESTINATION >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Copier_BITMAP() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Copier_BITMAP() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (utilise[NumeroID_SOURCE])
		{
			int32_t OpAlpha_ = 0;
			int32_t TX_ = 0;
			int32_t TY_ = 0;
			int32_t handle_ = 0;
			Chaine Nom_;

			// On recupere les proprietes d'ID d'origine
			OpAlpha_ = bits[NumeroID_SOURCE];
			TX_ = TX[NumeroID_SOURCE];
			TY_ = TY[NumeroID_SOURCE];
			Nom_ = Nom[NumeroID_SOURCE];
			handle_ = handle_parent[NumeroID_SOURCE];

			// On supprime l'ancien ID
			Supprimer_BITMAP(NumeroID_DESTINATION);

			// Et on le recree!
			if (Creer_BITMAP(NumeroID_DESTINATION, Nom_, TX_, TY_, 255, 0, 255, OpAlpha_, handle_) == 0)
				return false;

			// Une fois cree, on modifie son PTR depuis une autre source (NumeroID_SOURCE)
			// IF Modifier_BITMAP_CP(NumeroID_DESTINATION, NumeroID_SOURCE, 0, 0) = FALSE Then
			if (!Modifier_BITMAP_depuis_PTR_CP(NumeroID_DESTINATION, donnees_RVBA[NumeroID_SOURCE]))
				return false;
		}

		if (debogage())
			journal(en_francais()
				? texte(" [OK] Nouvel offset bitmap RVBA [0x", adresse(donnees_RVBA[NumeroID_DESTINATION]), "]")
				: texte(" [OK] New RVBA bitmap offset [0x", adresse(donnees_RVBA[NumeroID_DESTINATION]), "]"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return true;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Copier_BITMAP() [ERREUR] NumeroID_SOURCE ", NumeroID_SOURCE, " NumeroID_DESTINATION :", NumeroID_DESTINATION)
			: texte("[_memoire_bitmap] Copier_BITMAP() [ERROR] NumeroID_SOURCE ", NumeroID_SOURCE, " NumeroID_DESTINATION :", NumeroID_DESTINATION), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

int32_t _memoire_bitmap::ReSize_BITMAP_NewID(int32_t NumeroID, int32_t TX_, int32_t TY_)
{
	// Cette fonction permet de re-sizer un bitmap en creant un nouveau ID

	int32_t Index_Libre = 0;
	int32_t Bits_ = 0;
	void* IMG_PTR_TMP = nullptr;

	if (NumeroID > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("ReSize_BITMAP_NewID() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] ReSize_BITMAP_NewID() id:", NumeroID, " source [0x", adresse(donnees_RVBA[NumeroID]), "] Taille finale:", TX_, "x", TY_)
				: texte("[_memoire_bitmap] ReSize_BITMAP_NewID() id:", NumeroID, " source [0x", adresse(donnees_RVBA[NumeroID]), "] finale size:", TX_, "x", TY_), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] ReSize_BITMAP_NewID() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] ReSize_BITMAP_NewID() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return -1;
		}

		Index_Libre = Dupliquer_BITMAP(NumeroID);

		if (Index_Libre > 0)
		{
			Bits_ = systeme().get_BitsparPixels();

			if (debogage())
				journal(texte("[_memoire_bitmap] ReSize_BITMAP_NewID() Destination id:", Index_Libre, " PTR [0x", adresse(donnees_RVBA[Index_Libre]), "]"), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

			sci().IMG_Changer_taille(donnees_RVBA[NumeroID], IMG_PTR_TMP, TX_, TY_, true);

			if (!Modifier_BITMAP_depuis_PTR(Index_Libre, IMG_PTR_TMP))
			{
				journal(selon_langue(" [ERREUR] ReSize_BITMAP_NewID()", " [ERROR] ReSize_BITMAP_NewID()"), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());

				return -1;
			}

			Taille[Index_Libre] = TY_ * TX_ * Bits_;
			TX[Index_Libre] = TX_;
			TY[Index_Libre] = TY_;
			bits[Index_Libre] = Bits_;

			if (debogage())
				journal(en_francais()
					? texte(" [OK] id:", Index_Libre, " Offset bitmap modifie [0x", adresse(donnees_RVBA[Index_Libre]), "]")
					: texte(" [OK] id:", Index_Libre, " Modified bitmap offset [0x", adresse(donnees_RVBA[Index_Libre]), "]"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

			return Index_Libre;
		}
		else
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] ReSize_BITMAP_NewID() [ERREUR] Index_Libre : ", Index_Libre)
				: texte("[_memoire_bitmap] ReSize_BITMAP_NewID() [ERROR] Index_Libre : ", Index_Libre), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return -1;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] ReSize_BITMAP_NewID() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] ReSize_BITMAP_NewID() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return -1;
	}
}

bool _memoire_bitmap::ReSize_BITMAP(int32_t NumeroID, int32_t TX_, int32_t TY_)
{
	// Cette fonction permet de re-sizer un bitmap en gardant son ID

	if (NumeroID > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("ReSize_BITMAP() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (debogage())
			journal(texte("[_memoire_bitmap] ReSize_BITMAP() id:", NumeroID, " duplication 'tmp' ..."), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] ReSize_BITMAP() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] ReSize_BITMAP() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return true;
		}

		int32_t ReSize_TMP = Dupliquer_BITMAP(NumeroID);

		if (ReSize_TMP > 0)
		{

			int32_t Bits_ = systeme().get_BitsparPixels();

			if (debogage())
				journal(en_francais()
					? texte("[_memoire_bitmap] ReSize_BITMAP() OK id:", NumeroID, " Taille finale:", TX_, "x", TY_, " ", Bits_, " bits source (tmp:", ReSize_TMP, ") [0x", adresse(donnees_RVBA[ReSize_TMP]), "] Destination id:", NumeroID, " [0x", adresse(donnees_RVBA[NumeroID]), "]")
					: texte("[_memoire_bitmap] ReSize_BITMAP() OK id:", NumeroID, " Final size:", TX_, "x", TY_, " ", Bits_, " bits source (tmp:", ReSize_TMP, ") [0x", adresse(donnees_RVBA[ReSize_TMP]), "] Destination id:", NumeroID, " [0x", adresse(donnees_RVBA[NumeroID]), "]"), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

			// Si la taille est idem
			if (Recuperer_BITMAP_x(ReSize_TMP) == TX_ && Recuperer_BITMAP_y(ReSize_TMP) == TY_)
			{
				journal(en_francais()
					? texte("[_memoire_bitmap] ReSize_BITMAP() [AVERTISSEMENT] La taille souhaitee est identique (", TX_, "x", TY_, "). Duplication effectuee")
					: texte("[_memoire_bitmap] ReSize_BITMAP() [WARNING] The desired size is the same (", TX_, "x", TY_, "). Duplication done."), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

				// Conserver la version duplicated !
				donnees_RVBA[NumeroID] = donnees_RVBA[ReSize_TMP];
			}
			else
			{
				// Resizer
				donnees_RVBA[NumeroID] = sci().IMG_Changer_taille(donnees_RVBA[ReSize_TMP], donnees_RVBA[NumeroID], TX_, TY_, true);

				// Et supprimer le duplicat
				Supprimer_BITMAP(ReSize_TMP);
			}

			// Transmettre les informations
			Taille[NumeroID] = TY_ * TX_ * Bits_;
			TX[NumeroID] = TX_;
			TY[NumeroID] = TY_;
			bits[NumeroID] = Bits_;

			if (debogage())
				journal(en_francais()
					? texte(" [OK] id:", NumeroID, " Offset bitmap [0x", adresse(donnees_RVBA[NumeroID]), "]")
					: texte(" [OK] id:", NumeroID, " Bitmap offset [0x", adresse(donnees_RVBA[NumeroID]), "]"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

			return true;
		}
		else
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] ReSize_BITMAP() [ERREUR] ReSize_TMP : ", ReSize_TMP)
				: texte("[_memoire_bitmap] ReSize_BITMAP() [ERROR] ReSize_TMP : ", ReSize_TMP), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] ReSize_BITMAP() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] ReSize_BITMAP() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Modifier_BITMAP_depuis_PTR(int32_t NumeroID, void* Pointeur)
{
	// Permet de modifier le pointeur du bitmap par un autre

	if (NumeroID > 0 && Pointeur != nullptr)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Modifier_BITMAP_depuis_PTR() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR() id source:", NumeroID, " offset [0x", adresse(Pointeur), "]")
				: texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR() source id:", NumeroID, " offset [0x", adresse(Pointeur), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return true;
		}

		donnees_RVBA[NumeroID] = Pointeur;

		if (debogage())
			journal(" [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return true;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR() [ERREUR] NumeroID : ", NumeroID, " ptr [0x", adresse(Pointeur), "]")
			: texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR() [ERROR] NumeroID : ", NumeroID, " ptr [0x", adresse(Pointeur), "]"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Modifier_BITMAP_depuis_PTR_CP(int32_t NumeroID, void* Pointeur)
{
	// Permet de dupliquer pointeur bitmap

	if (NumeroID > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Modifier_BITMAP_CP() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (debogage())
			journal(texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR_CP() Pointeur source [0x", adresse(donnees_RVBA[NumeroID]), "] destination offset [0x", adresse(Pointeur), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR_CP() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR_CP() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (Pointeur != nullptr)
		{
			// Placer l'image dans l'autre buffer
			image_poser(donnees_RVBA[NumeroID], 0, 0, Pointeur, POSE_ALPHA);
		}
		else
			return false;

		if (debogage())
			journal(en_francais()
				? texte(" [OK] bitmap transfere vers strcture [0x", adresse(Pointeur), "]")
				: texte(" [OK] bitmap transfered to structure [0x", adresse(Pointeur), "]"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return true;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR_CP() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] Modifier_BITMAP_depuis_PTR_CP() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Modifier_BITMAP_CP(int32_t NumeroID, int32_t NumeroID_Dest, int32_t PX, int32_t PY)
{
	return Modifier_BITMAP_CP(NumeroID, NumeroID_Dest, PX, PY, 0);
}

bool _memoire_bitmap::Modifier_BITMAP_CP(int32_t NumeroID, int32_t NumeroID_Dest, int32_t PX, int32_t PY, int32_t alpha_)
{
	// Permet de dupliquer pointeur bitmap

	if (NumeroID > 0 && NumeroID_Dest > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Modifier_BITMAP_CP() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (NumeroID_Dest > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Modifier_BITMAP_CP() [ERROR] NumeroID_Dest : ", NumeroID_Dest, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (debogage())
			journal(texte("[_memoire_bitmap] Modifier_BITMAP_CP() id source:", NumeroID, " id:", NumeroID_Dest), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_CP() Pointeur source [0x", adresse(donnees_RVBA[NumeroID]), "] destination relatif pos(", PX, "x", PY, ") offset [0x", adresse(donnees_RVBA[NumeroID_Dest]), "]")
				: texte("[_memoire_bitmap] Modifier_BITMAP_CP() source pointer [0x", adresse(donnees_RVBA[NumeroID]), "] destination relative pos(", PX, "x", PY, ") offset [0x", adresse(donnees_RVBA[NumeroID_Dest]), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID || NumeroID_Dest >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_CP() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Modifier_BITMAP_CP() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (donnees_RVBA[NumeroID_Dest] != nullptr && donnees_RVBA[NumeroID] != nullptr)
		{
			// Placer l'image dans l'autre buffer
			if (alpha_ > 0)
				image_poser(donnees_RVBA[NumeroID_Dest], PX, PY, donnees_RVBA[NumeroID], POSE_ALPHA, alpha_);
			else
				image_poser(donnees_RVBA[NumeroID_Dest], PX, PY, donnees_RVBA[NumeroID], POSE_ALPHA);
		}
		else
		{

			return false;
		}

		if (debogage())
			journal(" [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return true;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Modifier_BITMAP_CP() [ERREUR] NumeroID : ", NumeroID, " NumeroID_Dest:", NumeroID_Dest)
			: texte("[_memoire_bitmap] Modifier_BITMAP_CP() [ERROR] NumeroID : ", NumeroID, " NumeroID_Dest:", NumeroID_Dest), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Modifier_BITMAP_texte(int32_t NumeroID, const Chaine& Texte, int32_t police_size, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	// Permet d'ecrire du texte sur un bitmap avec une taille de police specifique
	if (systeme().font_manager.is_loaded && systeme().font_manager.enable)
	{
		if (systeme().font_manager.general_font.vide())
			systeme().font_manager.general_font = systeme().font_manager.font_name[0];
		return Ecrire_ecran_font(NumeroID, Chaine(Texte), police_size, systeme().font_manager.general_font, PX, PY, R, V, B);
	}
	return Modifier_BITMAP_texte(NumeroID, Texte, PX, PY, R, V, B);
}

bool _memoire_bitmap::Modifier_BITMAP_texte(int32_t NumeroID, const Chaine& Texte, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	// Permet d'ecrire du texte sur un bitmap

	if (systeme().font_manager.is_loaded && systeme().font_manager.enable)
	{
		if (debogage())
			journal("Modifier_BITMAP_texte() : Font enabled !", dbg().Couleur_OK, OBLIGATOIRE);

		if (systeme().font_manager.general_font.vide())
			systeme().font_manager.general_font = systeme().font_manager.font_name[0];
		return Ecrire_ecran_font(NumeroID, Chaine(Texte), 12, systeme().font_manager.general_font, PX, PY, R, V, B);
	}

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Modifier_BITMAP_texte() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_texte() Texte:'", Texte, "' ", PX, "x", PY, " id source:", NumeroID, " PTR[0x", adresse(donnees_RVBA[NumeroID]), "]")
				: texte("[_memoire_bitmap] Modifier_BITMAP_texte() Texte:'", Texte, "' ", PX, "x", PY, " source id:", NumeroID, " PTR[0x", adresse(donnees_RVBA[NumeroID]), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (NumeroID >= _MAX_BITMAP_ID)
		{
			journal(en_francais()
				? texte("[_memoire_bitmap] Modifier_BITMAP_texte() [ERREUR] Bitmap ID ressources max ateinte ", _MAX_BITMAP_ID, ".")
				: texte("[_memoire_bitmap] Modifier_BITMAP_texte() [ERROR] Bitmap ID full ", _MAX_BITMAP_ID, "."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		// Faire sorte a ce que le texte soit decoupe pour le multi-ligne ou non
		ecrire_pixels(donnees_RVBA[NumeroID], PX, PY, Texte, rvb(R, V, B));

		if (debogage())
			journal(" [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return true;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Modifier_BITMAP_texte() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] Modifier_BITMAP_texte() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

bool _memoire_bitmap::Modifier_BITMAP_texte(void* Pointeur, const Chaine& Texte, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	// Permet d'ecrire du texte sur un bitmap

	if (Pointeur != nullptr)
	{

		if (debogage())
			journal(texte("[_memoire_bitmap] Modifier_BITMAP_texte() Texte:'", Texte, "' ", PX, "x", PY, " source PTR[0x", adresse(Pointeur), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (Pointeur == nullptr)
			return false;

		// Faire sorte a ce que le texte soit decoupe pour le multi-ligne ou non
		ecrire_pixels(Pointeur, PX, PY, Texte, rvb(R, V, B));

		if (debogage())
			journal(" [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

		return true;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Modifier_BITMAP_texte() [ERREUR] ptr [0x", adresse(Pointeur), "]")
			: texte("[_memoire_bitmap] Modifier_BITMAP_texte() [ERROR] ptr [0x", adresse(Pointeur), "]"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
}

void* _memoire_bitmap::Recuperer_BITMAP_PTR(int32_t NumeroID)
{
	// Permet de recuperer le pointeur via son ID

	if (NumeroID > 0)
	{

		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_PTR() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return nullptr;
		}

		// Ah.. Ici le bit est different... Faut donc le recharger!
		if (EstFILE[NumeroID])
		{
			if (bits[NumeroID] != systeme().get_BitsparPixels())
			{
				journal(en_francais()
					? texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() : Bit de couleur different pour (", NumeroID, ") source:", bits[NumeroID], " actuel:", systeme().get_BitsparPixels(true), " rechargement du fichier source ...")
					: texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() : Unable to load bitmap, ID (", NumeroID, ") source:", bits[NumeroID], " actual:", systeme().get_BitsparPixels(true), " reloading source file ..."), dbg().Couleur_AVERTISSEMENT, SIMPLE, systeme().RetourVAR_PNG.texte());

				if (!Reload_FILE(NumeroID))
				{
					journal(en_francais()
						? texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() : Impossible de recharger le bitmap, l'ID (", NumeroID, ") n'existe pas ou le fichier de ressource n'est pas attribue.")
						: texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() : Unable to load bitmap, ID (", NumeroID, ") not exist, or ressource file isn't attributed."), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());
					return nullptr;
				}
			}
		}
		else
		{
			if (bits[NumeroID] != systeme().get_BitsparPixels())
				journal(en_francais()
					? texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() : Pas de recharge, plantage possible : Bit de couleur different pour (", NumeroID, ") source:", bits[NumeroID], " actuel:", systeme().get_BitsparPixels(true))
					: texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() : No reload, crash is possible : Unable to load bitmap, ID (", NumeroID, ") source:", bits[NumeroID], " actual:", systeme().get_BitsparPixels(true)), dbg().Couleur_AVERTISSEMENT, SIMPLE, systeme().RetourVAR_PNG.texte());

			// Function = CPCDOS_INSTANCE.SYSTEME_INSTANCE.bit_converter(this.donnees_RVBA(NumeroID))
		}

		return donnees_RVBA[NumeroID];
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() [ERREUR] NumeroID : ", NumeroID)
			: texte("[_memoire_bitmap] Recuperer_BITMAP_PTR() [ERROR] NumeroID : ", NumeroID), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		// Toujours renvoyer un pointeur nul en cas d'ID invalide.
		// "false" vaut -1 en FB et peut etre pris comme pointeur non nul.
		return nullptr;
	}
}

int32_t _memoire_bitmap::Recuperer_BITMAP_x(int32_t NumeroID)
{
	// Permet de recuperer la taille x

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_x() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		return TX[NumeroID];
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_x() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_x() [ERROR] NumeroID ", NumeroID, "."), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());
		return 0;
	}
}

int32_t _memoire_bitmap::Recuperer_BITMAP_y(int32_t NumeroID)
{
	// Permet de recuperer la taille y

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_y() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		return TY[NumeroID];
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_y() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_y() [ERROR] NumeroID ", NumeroID, "."), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());
		return 0;
	}
}

int32_t _memoire_bitmap::Recuperer_BITMAP_bits(int32_t NumeroID)
{
	// Permet de recuperer le bits
	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_bits() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		return bits[NumeroID];
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_bits() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_bits() [ERROR] NumeroID ", NumeroID, "."), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());
		return 0;
	}
}

Chaine _memoire_bitmap::Recuperer_BITMAP_xybit(int32_t NumeroID)
{
	// Recuperer x, y, bits

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_xybit() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return Chaine("");
		}

		return texte(TX[NumeroID], "x", TY[NumeroID], "x", bits[NumeroID]);
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_xybit() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_xybit() [ERROR] NumeroID ", NumeroID, "."), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());
		return Chaine("");
	}
}

int32_t _memoire_bitmap::Recuperer_BITMAP_taille(int32_t NumeroID)
{
	// Permet de recuperer la taille en octets

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_taille() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		return Taille[NumeroID];
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_taille() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_taille() [ERROR] NumeroID ", NumeroID, "."), dbg().Couleur_ERREUR, SIMPLE, systeme().RetourVAR_PNG.texte());
		return 0;
	}
}

int32_t _memoire_bitmap::Recuperer_BITMAP_Nombre()
{
	// Permet de recuperer le nombre d'elements

	int32_t Valeur = 0;
	for (int32_t Boucle = 1; Boucle <= _MAX_BITMAP_ID; Boucle++)
	{
		if (utilise[Boucle])
			Valeur++;
	}

	return Valeur;
}

Chaine _memoire_bitmap::Recuperer_BITMAP_Liste()
{
	// Permet de recuperer la liste des elements

	int32_t Valeur = 0;
	Chaine Texte;
	Chaine AjoutFILE;
	Chaine AjoutHANDLE;
	for (int32_t Boucle = 1; Boucle <= _MAX_BITMAP_ID; Boucle++)
	{
		if (utilise[Boucle])
		{
			Valeur++;
			if (EstFILE[Boucle])
				AjoutFILE = "FILE";
			else
				AjoutFILE.vider();
			if (handle_parent[Boucle] > 0)
				AjoutHANDLE = systeme().getHandleType(handle_parent[Boucle]);
			else
				AjoutHANDLE = "ERR";
			Texte += texte(Valeur, ") id:", Boucle, " handle:", handle_parent[Boucle], "[", AjoutHANDLE, "] ", TX[Boucle], "x", TY[Boucle], "x", bits[Boucle], " ", Taille[Boucle], "b" " PTR[0x", adresse(donnees_RVBA[Boucle]), "] '", Nom[Boucle], "' (", AjoutFILE, ")", CRLF);
		}
	}

	return Chaine(Texte);
}

uint32_t _memoire_bitmap::Recuperer_BITMAP_Taille()
{
	// Permet de recuperer la taille en octets

	uint32_t Taille_F = 0;
	for (int32_t Boucle = 1; Boucle <= _MAX_BITMAP_ID; Boucle++)
	{
		if (utilise[Boucle])
			Taille_F += static_cast<uint32_t>(Taille[Boucle]);
	}

	return Taille_F;
}

int32_t _memoire_bitmap::Recuperer_BITMAP_id_by_Handle(int32_t handle)
{
	// Recuperer l'ID via son numero de handle

	if (handle > 0)
	{
		for (int32_t boucle = 0; boucle <= _MAX_BITMAP_ID; boucle++)
		{
			if (handle_parent[boucle] == handle)
				return boucle;	// Retourner son ID
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_id_by_Handle() [ERREUR] handle ", handle)
			: texte("[_memoire_bitmap] Recuperer_BITMAP_id_by_Handle() [ERROR] handle ", handle), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return -1;
	}
	return 0;
}

void* _memoire_bitmap::Recuperer_BITMAP_ptr_by_Handle(int32_t handle)
{
	// Recuperer le pointeur via son numero de handle (le premier de la liste)

	if (handle > 0)
	{
		for (int32_t boucle = 0; boucle <= _MAX_BITMAP_ID; boucle++)
		{
			if (handle_parent[boucle] == handle)
				return donnees_RVBA[boucle];
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_ptr_by_Handle() [ERREUR] handle ", handle)
			: texte("[_memoire_bitmap] Recuperer_BITMAP_ptr_by_Handle() [ERROR] handle ", handle), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return nullptr;
	}
	return nullptr;
}

int32_t _memoire_bitmap::Recuperer_BITMAP_Handle(int32_t NumeroID)
{
	// Permet de recuperer le numero dee handle de l'objet parent

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_Handle() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		if (utilise[NumeroID])
			return handle_parent[NumeroID];
	}
	else
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_Handle() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Recuperer_BITMAP_Handle() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

	return 0;
}

Chaine _memoire_bitmap::Recuperer_BITMAP_nom(int32_t NumeroID)
{
	// Permet de recuperer la taille en octets

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_nom() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return Chaine("<null>");
		}

		return Chaine(Nom[NumeroID]);
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_nom() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_nom() [ERROR] NumeroID", NumeroID, "."), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return Chaine("<null>");
	}
}

int32_t _memoire_bitmap::Recuperer_BITMAP_tag_id(int32_t NumeroID)
{
	// Permet de recuperer le tagid

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Recuperer_BITMAP_tag_id() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return 0;
		}

		return tag_id[NumeroID];
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Recuperer_BITMAP_tag_id() [ERREUR] NumeroID ", NumeroID, ".")
			: texte("[_memoire_bitmap] Recuperer_BITMAP_tag_id() [ERROR] NumeroID", NumeroID, "."), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return 0;
	}
}

Chaine _memoire_bitmap::GarbageCollector()
{
	// Cette fonction permet de supprimer tous les bitmaps qui ne sont plus references par
	// leur numero de handle.

	int32_t NombreBitmaps = 0;
	int32_t NombreErreurs = 0;
	uint32_t MemoireLibere = 0;

	int32_t Taille_ = 0;
	int32_t Handle = 0;
	void* offset = nullptr;

	Chaine Resultat;

	if (debogage())
		journal(selon_langue("[_memoire_bitmap] GarbageCollector() : Recherche des bitmaps non references par leur handle parent ...", "[_memoire_bitmap] GarbageCollector() : Research unreferenced bitmaps with their parent handle ..."), dbg().Couleur_Action, DATE, systeme().RetourVAR_PNG.texte());

	for (int32_t Boucle = 1; Boucle <= _MAX_BITMAP_ID; Boucle++)
	{

		// Si cette reference est en memoire
		if (utilise[Boucle])
		{

			// Si le handle n'existe plus
			if (systeme().getHandleType(handle_parent[Boucle]) == "null")
			{

				if (debogage())
					journal(en_francais()
						? texte("Garbage collector --> Reference BITMAP nulle trouve! id:", Boucle, " a l'adresse [0x", adresse(donnees_RVBA[Boucle]), "] associe au numero de handle:", handle_parent[Boucle], " qui n'existe plus. Suppression en cours!")
						: texte("Garbage collector --> Null BITMAP reference found! id:", Boucle, " at address [0x", adresse(donnees_RVBA[Boucle]), "] associed to handle:", handle_parent[Boucle], " who not exist. Deleting in progress!"), dbg().Couleur_AVERTISSEMENT, DATE, systeme().RetourVAR_PNG.texte());

				Taille_ = this->Taille[Boucle];
				Handle = handle_parent[Boucle];
				offset = donnees_RVBA[Boucle];

				// On le supprime illico de la memoire
				if (Supprimer_BITMAP(Boucle))
				{

					// Incrementer le nombre de bitmaps non references
					NombreBitmaps++;

					// Incrementer le nombre d'octets libere
					MemoireLibere += static_cast<uint32_t>(Taille_);

					if (debogage())
						journal(en_francais()
							? texte("[OK] Garbage collector --> id:", Boucle, " PTR[0x", adresse(offset), "] handle:", Handle, " supprime!")
							: texte("[OK] Garbage collector --> id:", Boucle, " PTR[0x", adresse(offset), "] handle:", Handle, " deleted!"), dbg().Couleur_VALIDATION, DATE, systeme().RetourVAR_PNG.texte());
				}
				else
				{
					NombreErreurs++;
					// Ooups une erreur
					if (debogage())
						journal(en_francais()
							? texte("[ERREUR] Garbage collector --> id:", Boucle, " PTR[0x", adresse(donnees_RVBA[Boucle]), "] handle:", handle_parent[Boucle], " Impossible de le supprimer")
							: texte("[ERROR] Garbage collector --> id:", Boucle, " PTR[0x", adresse(donnees_RVBA[Boucle]), "] handle:", handle_parent[Boucle], " unable to delete"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
				}
			}
		}
	}

	if (debogage())
		journal(en_francais()
			? texte("[_memoire_bitmap] GarbageCollector() : Recherche terminee. ", NombreBitmaps, " bitmaps supprimes ", floor(static_cast<double>(MemoireLibere) / 1024), " Ko libere")
			: texte("[_memoire_bitmap] GarbageCollector() : End of research. ", NombreBitmaps, " deleted bitmaps ", floor(static_cast<double>(MemoireLibere) / 1024), " Kb free"), dbg().Couleur_OK, DATE, systeme().RetourVAR_PNG.texte());

	if (NombreBitmaps > 0)
	{
		if (en_francais())
			Resultat = texte(NombreBitmaps, " bitmaps ", floor(static_cast<double>(MemoireLibere) / 1024), " ko");
		else
			Resultat = texte(NombreBitmaps, " bitmaps ", floor(static_cast<double>(MemoireLibere) / 1024), " kb");
	}

	return Chaine(Resultat);
}

int32_t _memoire_bitmap::IsPresent_BITMAP_byhandle(int32_t handle)
{
	// Cette fonction permet de tester la presence d'un bitmap asocie a un numero de handle
	// Retourne le numero d'ID
	if (handle > 0)
	{
		for (int32_t boucle = 1; boucle <= _MAX_BITMAP_ID; boucle++)
		{
			if (utilise[boucle])
			{

				// Si le numero de handle correspond
				if (handle_parent[boucle] == handle)
				{

					return boucle;
				}
			}
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] IsPresent_BITMAP_byhandle() [ERREUR] handle ", handle)
			: texte("[_memoire_bitmap] IsPresent_BITMAP_byhandle() [ERROR] handle ", handle), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return -1;
	}
	return 0;
}

int32_t _memoire_bitmap::Supprimer_BITMAP_byhandle(int32_t handle)
{
	// Permet de supprimer TOUS les bitmaps d'un handle

	if (handle > 0)
	{
		int32_t trouve = 0;
		// parcourir toute la memoire a la recherche des handle
		for (int32_t boucle = 1; boucle <= _MAX_BITMAP_ID; boucle++)
		{
			if (utilise[boucle])
			{

				// Si le numero de handle correspond
				if (handle_parent[boucle] == handle)
				{

					trouve++;

					// on le supprime!
					Supprimer_BITMAP(boucle);
				}
			}
		}

		// Retourner le resultat
		return trouve;
	}
	return 0;
}

bool _memoire_bitmap::Supprimer_BITMAP(int32_t NumeroID)
{
	// Permet de supprimer un bitmap

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Supprimer_BITMAP() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (utilise[NumeroID])
		{

			if (!LoadFromPTR[NumeroID])	// Ne pas supprimer si c'est charge depuis un pointeur tiers
			{
				if (donnees_RVBA[NumeroID] != nullptr)
				{

					if (debogage())
						journal(en_francais()
							? texte("[_memoire_bitmap] Supprimer_BITMAP() id ", NumeroID, " Nom:'", Nom[NumeroID], "' handle:", handle_parent[NumeroID], " Offset:[0x", adresse(donnees_RVBA[NumeroID]), "]")
							: texte("[_memoire_bitmap] Supprimer_BITMAP() id ", NumeroID, " Name:'", Nom[NumeroID], "' handle:", handle_parent[NumeroID], " Offset:[0x", adresse(donnees_RVBA[NumeroID]), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());
					image_detruire(donnees_RVBA[NumeroID]);
					donnees_RVBA[NumeroID] = nullptr;
					bits[NumeroID] = 0;
					OpaciteAlpha[NumeroID] = 0;
					TX[NumeroID] = 0;
					TY[NumeroID] = 0;
					Taille[NumeroID] = 0;
					handle_parent[NumeroID] = 0;
					Nom[NumeroID].vider();
					utilise[NumeroID] = false;
					EstFILE[NumeroID] = false;
					Notification[NumeroID] = false;
					LoadFromPTR[NumeroID] = false;
					Actu_Bitmap_TYPE[NumeroID] = 0;
					Actu_Bitmap_PID[NumeroID] = 0;
					Actu_Bitmap_Index[NumeroID] = 0;
					tag_id[NumeroID] = 0;

					if (debogage())
						journal(en_francais()
							? texte(" [OK] ", NumeroID, " supprime")
							: texte(" [OK] ", NumeroID, " deleted"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

					return true;
				}
			}
			else
			{
				if (debogage())
					journal(en_francais()
						? texte("[_memoire_bitmap] Supprimer_BITMAP() id ", NumeroID, " est un pointeur tiers Offset:[0x", adresse(donnees_RVBA[NumeroID]), "]. Suppression non autorise.")
						: texte("[_memoire_bitmap] Supprimer_BITMAP() id ", NumeroID, " is a external pointer Offset:[0x", adresse(donnees_RVBA[NumeroID]), "] Deleting is not autorized."), dbg().Couleur_AVERTISSEMENT, SUITE | DATE, systeme().RetourVAR_PNG.texte());
			}
		}
		else
		{

			if (debogage())
				journal(en_francais()
					? texte("[_memoire_bitmap] Supprimer_BITMAP() id ", NumeroID, " introuvable !")
					: texte("[_memoire_bitmap] Supprimer_BITMAP() id ", NumeroID, " not found !"), dbg().Couleur_ERREUR, SUITE | DATE, systeme().RetourVAR_PNG.texte());
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Supprimer_BITMAP() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Supprimer_BITMAP() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}

	return false;
}

void _memoire_bitmap::Actualise(int32_t NumeroID, bool valeur)
{
	// Cette fonction permet de notifier dans l'ID que le contenu est reactualise

	// DEBUG("*** SET Actualise(" & ID & ") = " & valeur & "." , CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, "")

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Actualise() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return;
		}

		systeme().Memoire_MAP.Notification[NumeroID] = valeur;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Actualise() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Actualise() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return;
	}
}

// #2

bool _memoire_bitmap::Actualise(int32_t NumeroID)
{
	bool resultat = false;
	// Cette fonction permet de savoir s'il y a eu du contenu reactualise ou non

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Actualise#2() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		resultat = systeme().Memoire_MAP.Notification[NumeroID];

		systeme().Memoire_MAP.Notification[NumeroID] = false;
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Actualise() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Actualise() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

bool _memoire_bitmap::Ecrire_ecran_ml(int32_t PAGE_VIDEO, const Chaine& Texte, ChaineFB* TableauLignes, int32_t NombreLignes, int32_t TypeRetourOct, int32_t PX, int32_t PY, int32_t SX, int32_t SY, int32_t R, int32_t V, int32_t B)
{
	bool resultat = false;
	// On definit la page video avant de dessiner
	if (PAGE_VIDEO >= 0)
	{
		ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
		resultat = Ecrire_ecran_ml(Texte, TableauLignes, NombreLignes, TypeRetourOct, PX, PY, SX, SY, R, V, B);
		ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Ecrire_ecran_ml() [ERREUR] PAGE_VIDEO ", PAGE_VIDEO)
			: texte("[_memoire_bitmap] Ecrire_ecran_ml() [ERROR] PAGE_VIDEO ", PAGE_VIDEO), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

bool _memoire_bitmap::Ecrire_ecran_ml(const Chaine& Texte, ChaineFB* TableauLignes, int32_t NombreLignes, int32_t TypeRetourOct, int32_t PX, int32_t PY, int32_t SX, int32_t SY, int32_t R, int32_t V, int32_t B)
{
	int32_t Position_Texte_X = PX + 3;
	int32_t Position_Texte_Y = PY + 4;

	if (sci().GUI_Mode)
	{
		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Ecrire_ecran() Texte:'", Texte, "' Nombre lignes:", NombreLignes, " R:", R, " V:", V, " B:", B, " ", PX, "x", PY, " source PTR SCREEN[0x", adresse(systeme().get_EcranPTR()), "]")
				: texte("[_memoire_bitmap] Ecrire_ecran() Text:'", Texte, "' Lines number:", NombreLignes, " R:", R, " G:", V, " B:", B, " ", PX, "x", PY, " source PTR SCREEN[0x", adresse(systeme().get_EcranPTR()), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		// Couper la zone graphique pour couper le texte qui depasse
		ecran_vue(Zone{ PX, PY, PX + SX, PY + SY });
		// Ecrire les caracteres dans le bufer
		if (TypeRetourOct > 0)
		{
			// Hauteur de ligne selon la police active (evite le rendu avec la police par defaut apres Entree)
			int32_t _ml_line_h = 8;
			if (systeme().font_manager.is_loaded)
			{
				if (systeme().font_manager.enable)
				{
					Chaine _mlfn(systeme().font_manager.general_font);
					int32_t _mlfn_idx = -1;
					int32_t _mlfs_idx = 8;
					systeme().font_check_array(_mlfs_idx, Chaine(_mlfn), _mlfn_idx);
					if (_mlfn_idx >= 0)
						_ml_line_h = systeme().font_manager.font_pos[_mlfn_idx][_mlfs_idx].size_y;
				}
			}
			int32_t PositionEnY = 1;
			for (int32_t Boucle_texte = 1; Boucle_texte <= NombreLignes; Boucle_texte++)
			{
				// Utiliser Ecrire_ecran (route vers Ecrire_ecran_font si police active) au lieu de Draw String
				Ecrire_ecran(TableauLignes[Boucle_texte], Position_Texte_X + 1, Position_Texte_Y + PositionEnY, R, V, B);
				PositionEnY = Boucle_texte * _ml_line_h + 1;
			}
		}
		else
			systeme().Memoire_MAP.Ecrire_ecran(Chaine(Texte), Position_Texte_X + 1, Position_Texte_Y + 1, R, V, B);
		ecran_vue();	// reset

		return true;
	}
	return false;
}

// HEX_color_volatile

// Copier une lettre de l'image d'une police en haut de la destination, dans la
// couleur voulue. Les glyphes sont blancs, leur intensite est dans le canal alpha.
// Sans canal alpha (16 bits), tout ce qui n'est pas en couleur transparente est
// la lettre. Le morceau doit etre dans la source
static void copier_lettre(void* destination, int x, void* source, int source_x, int source_y, int largeur, int hauteur, uint32_t couleur)
{
	const InfosImage s = image_infos(source);
	const InfosImage d = image_infos(destination);
	if (s.octets_pixel != d.octets_pixel || x < 0)
		return;

	if (largeur > d.largeur - x)
		largeur = d.largeur - x;
	if (hauteur > d.hauteur)
		hauteur = d.hauteur;

	if (d.octets_pixel == 2)
	{
		const uint8_t couleurs[8] = { 255, 0, 255, 255,
			static_cast<uint8_t>(couleur >> 16), static_cast<uint8_t>(couleur >> 8), static_cast<uint8_t>(couleur), 255 };
		uint16_t c[2];
		image_convertir_ligne(couleurs, 32, c, systeme().get_BitsparPixels(true), 2);
		for (int y = 0; y < hauteur; y++)
		{
			const uint16_t* de = reinterpret_cast<const uint16_t*>(s.pixels + (source_y + y) * s.pas) + source_x;
			uint16_t* vers = reinterpret_cast<uint16_t*>(d.pixels + y * d.pas) + x;
			for (int i = 0; i < largeur; i++)
				if (de[i] != c[0])
					vers[i] = c[1];
		}
	}
	if (d.octets_pixel != 4)
		return;

	for (int y = 0; y < hauteur; y++)
		px_lettre(reinterpret_cast<u32*>(d.pixels + y * d.pas + x * 4),
			reinterpret_cast<const u32*>(s.pixels + (source_y + y) * s.pas + source_x * 4), largeur, couleur);
}

bool _memoire_bitmap::Ecrire_ecran_font(int32_t bitmap_id, Chaine&& Texte, int32_t police_size, const Chaine& police_name, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	// This allow to write to screen with font.
	if (sci().GUI_Mode)
	{
		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Ecrire_ecran_font() Bitmap ID:", bitmap_id, " Texte:'", Texte, "' font:", police_name, " (", police_size, ") " " R:", R, " V:", V, " B:", B, " ", PX, "x", PY, " source PTR SCREEN[0x", adresse(systeme().get_EcranPTR()), "]")
				: texte("[_memoire_bitmap] Ecrire_ecran_font() Bitmap ID:", bitmap_id, " Text:'", Texte, "' font:", police_name, " (", police_size, ") " " R:", R, " G:", V, " B:", B, " ", PX, "x", PY, " source PTR SCREEN[0x", adresse(systeme().get_EcranPTR()), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		// Convert size and names font to index array
		int32_t police_size_index = police_size;
		int32_t police_name_index = -1;
		systeme().font_check_array(police_size_index, Chaine(police_name), police_name_index);

		if (police_name_index < 0 || police_size_index < 0)
			return false;

		int32_t texte_len = Texte.longueur();
		if (texte_len <= 0)
			return true;

		int32_t Size_text_len = systeme().font_len(Texte, police_size_index, police_name_index);
		if (Size_text_len <= 0)
			return true;

		if (debogage())
			journal(texte("[_memoire_bitmap] Ecrire_ecran_font() Pixel text size with this font : ", Size_text_len), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());


		// Getting bitmap font ID
		int32_t font_img_ID = systeme().font_manager.font_img_id[police_name_index];
		if (font_img_ID <= 0)
			return false;
		int32_t font_img_SX = Recuperer_BITMAP_x(font_img_ID);
		int32_t font_img_SY = Recuperer_BITMAP_y(font_img_ID);
		if (font_img_SX <= 0 || font_img_SY <= 0)
			return false;

		// Getting ORG positionning
		int32_t font_PY = systeme().font_manager.font_pos[police_name_index][police_size_index].org_y;

		// Getting X Y char size
		int32_t font_SX = systeme().font_manager.font_pos[police_name_index][police_size_index].width;
		// size_y = hauteur reelle du glyphe rendu dans l'atlas (sans le padding de cellule height)
		int32_t font_SY = systeme().font_manager.font_pos[police_name_index][police_size_index].size_y;
		if (font_SX <= 0 || font_SY <= 0)
			return false;

		// DEBUG
		if (debogage())
		{
			journal(texte("Ecrire_ecran_font() : police_name(", police_name_index, "):'", police_name, "' font_size(", police_size_index, "):'", police_size, "'."), dbg().Couleur_OK, OBLIGATOIRE);
			systeme().debug_font(police_name_index, police_size_index);
		}

		// Pre-calcul des offsets X de glyphes pour eviter une somme a chaque caractere.
		int32_t glyph_offset_x[129] = {};
		glyph_offset_x[0] = 0;
		for (int32_t index_off = 1; index_off <= 128; index_off++)
			glyph_offset_x[index_off] = glyph_offset_x[index_off - 1] + systeme().font_manager.font_pos[police_name_index][police_size_index].size_char[index_off - 1];

		// Create text buffer for final GUI drawing
		int32_t buffer_text_font = Creer_BITMAP("FONT_BUFFER", Size_text_len, font_SY, 0, 0, 0, 0, 2222);

		// Create char buffer : alloue a chaque appel pour eviter toute collision inter-threads
		// (l'ancien buffer Static etait partage entre threads → race condition → crash)
		int32_t buffer_char = Creer_BITMAP("FONT_CHAR_BUFFER", font_SX, font_SY, 0, 0, 0, 0, 2222);

		void* ptr_font_src = nullptr;
		void* ptr_buffer_text = nullptr;
		void* ptr_buffer_char = nullptr;

		if (utilise[font_img_ID])
			ptr_font_src = donnees_RVBA[font_img_ID];
		if (utilise[buffer_text_font])
			ptr_buffer_text = donnees_RVBA[buffer_text_font];
		if (utilise[buffer_char])
			ptr_buffer_char = donnees_RVBA[buffer_char];

		if ((ptr_font_src == nullptr || ptr_buffer_text == nullptr) || ptr_buffer_char == nullptr)
		{
			journal("Ecrire_ecran_font() : Abort, invalid bitmap pointer (font/buffer).", dbg().Couleur_ERREUR, OBLIGATOIRE);
			Supprimer_BITMAP(buffer_char);
			Supprimer_BITMAP(buffer_text_font);
			return false;
		}

		int32_t Texte_PX_accumulation = 1;

		HEX_color_volatile = static_cast<uint32_t>(R);
		HEX_color_volatile = (HEX_color_volatile << 8) + static_cast<uint32_t>(V);
		HEX_color_volatile = (HEX_color_volatile << 8) + static_cast<uint32_t>(B);

		for (int32_t boucle_char = 1; boucle_char <= texte_len; boucle_char++)
		{
			// Getting ASCII number char per char
			int32_t index_char = Texte.code(boucle_char) - 32;
			if (index_char < 0)
				index_char = 0;
			if (index_char > 128)
				index_char = 0;

			int32_t PosCharPX = glyph_offset_x[index_char];

			// org_y dans l'ini est en 1-indexed : le glyphe commence a org_y-1 en 0-indexed
			int32_t PosCharPY = font_PY - 1;

			int32_t Siz_CharSX = systeme().font_manager.font_pos[police_name_index][police_size_index].size_char[index_char];
			int32_t Siz_CharSY = font_SY;
			if (Siz_CharSX <= 0)
				continue;

			// Clip glyph read inside source font bitmap to prevent runtime faults on Get.
			if (PosCharPX < 0 || PosCharPY < 0)
				continue;
			if (PosCharPX >= font_img_SX || PosCharPY >= font_img_SY)
				continue;
			if (PosCharPX + Siz_CharSX > font_img_SX)
				Siz_CharSX = font_img_SX - PosCharPX;
			if (PosCharPY + Siz_CharSY > font_img_SY)
				Siz_CharSY = font_img_SY - PosCharPY;
			if (Siz_CharSX > font_SX)
				Siz_CharSX = font_SX;
			if (Siz_CharSY > font_SY)
				Siz_CharSY = font_SY;
			if (Texte_PX_accumulation > Size_text_len)
				continue;
			if (Texte_PX_accumulation + Siz_CharSX - 1 > Size_text_len)
				Siz_CharSX = Size_text_len - Texte_PX_accumulation + 1;
			if (Siz_CharSX <= 0 || Siz_CharSY <= 0)
				continue;

			entrer_section_critique();
			// Getting char into font bitmap
			if (debogage())
				journal(texte("Ecrire_ecran_font() : Getting '", caractere(index_char + 32), "' (ASCII MAP:", index_char, ") char, position (", PosCharPX, "x", PosCharPY, ") size (", Siz_CharSX, "x", Siz_CharSY, ")."), dbg().Couleur_OK, OBLIGATOIRE);

			// Writing char into final buffer with his position
			if (debogage())
				journal(texte("Ecrire_ecran_font() : Writing ", buffer_char, " [0x", adresse(ptr_buffer_char), "] to buffer ", buffer_text_font, " [0x", adresse(ptr_buffer_text), "] at ", Texte_PX_accumulation, " in X."), dbg().Couleur_OK, OBLIGATOIRE);

			copier_lettre(ptr_buffer_text, Texte_PX_accumulation, ptr_font_src, PosCharPX, PosCharPY, Siz_CharSX, Siz_CharSY, HEX_color_volatile);

			// Accumulation char size by char size
			Texte_PX_accumulation += Siz_CharSX;

			sortir_section_critique();
		}

		// Writing final buffer to screen
		if (debogage())
			journal(texte("Ecrire_ecran_font() : Writing ", buffer_text_font, " [0x", adresse(Recuperer_BITMAP_PTR(buffer_text_font)), "] to screen"), dbg().Couleur_OK, OBLIGATOIRE);

		// Write on screen on directly on buffer
		// Revalider le buffer texte juste avant l'ecriture finale pour eviter un pointeur stale
		if (!utilise[buffer_text_font])
		{
			journal("Ecrire_ecran_font() : Abort, text buffer released before final write.", dbg().Couleur_ERREUR, OBLIGATOIRE);
			Supprimer_BITMAP(buffer_text_font);
			return false;
		}
		ptr_buffer_text = donnees_RVBA[buffer_text_font];
		if (ptr_buffer_text == nullptr)
		{
			journal("Ecrire_ecran_font() : Abort, invalid text buffer pointer before final write.", dbg().Couleur_ERREUR, OBLIGATOIRE);
			Supprimer_BITMAP(buffer_char);
			Supprimer_BITMAP(buffer_text_font);
			return false;
		}

		entrer_section_critique();
		if (bitmap_id > 0)
		{
			void* ptr_target_bitmap = nullptr;
			if (utilise[bitmap_id])
				ptr_target_bitmap = donnees_RVBA[bitmap_id];
			if (ptr_target_bitmap == nullptr)
			{
				journal("Ecrire_ecran_font() : Abort, invalid target bitmap pointer.", dbg().Couleur_ERREUR, OBLIGATOIRE);
				sortir_section_critique();
				Supprimer_BITMAP(buffer_char);
				Supprimer_BITMAP(buffer_text_font);
				return false;
			}
			image_poser(ptr_target_bitmap, PX, PY, ptr_buffer_text, POSE_ALPHA);
		}
		else
			image_poser(nullptr, PX, PY, ptr_buffer_text, POSE_ALPHA);
		sortir_section_critique();

		if (debogage())
			journal("Ecrire_ecran_font() : OK", dbg().Couleur_OK, OBLIGATOIRE);

		// Clean buffers (les deux sont alloues par appel, les deux doivent etre detruits)
		Supprimer_BITMAP(buffer_text_font);
		Supprimer_BITMAP(buffer_char);

		if (debogage())
			journal("Ecrire_ecran_font() : Clean buffers OK", dbg().Couleur_OK, OBLIGATOIRE);

		return true;
	}

	return false;
}

bool _memoire_bitmap::Ecrire_ecran(Chaine&& Texte, int32_t police_size, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	return Ecrire_ecran(0, Chaine(Texte), police_size, PX, PY, R, V, B);
}

bool _memoire_bitmap::Ecrire_ecran(int32_t ID_buffer, Chaine&& Texte, int32_t police_size, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	if (systeme().font_manager.is_loaded && systeme().font_manager.enable)
	{
		if (systeme().font_manager.general_font.vide())
			systeme().font_manager.general_font = systeme().font_manager.font_name[0];
		return Ecrire_ecran_font(ID_buffer, Chaine(Texte), police_size, systeme().font_manager.general_font, PX, PY, R, V, B);
	}
	return Ecrire_ecran(ID_buffer, Chaine(Texte), PX, PY, R, V, B);
}

bool _memoire_bitmap::Ecrire_ecran(Chaine&& Texte, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	return Ecrire_ecran(0, Chaine(Texte), PX, PY, R, V, B);
}

bool _memoire_bitmap::Ecrire_ecran(int32_t ID_buffer, Chaine&& Texte, int32_t PX, int32_t PY, int32_t R, int32_t V, int32_t B)
{
	if (systeme().font_manager.is_loaded && systeme().font_manager.enable)
	{
		if (debogage())
			journal("Ecrire_ecran() : Font enabled !", dbg().Couleur_OK, OBLIGATOIRE);
		if (systeme().font_manager.general_font.vide())
			systeme().font_manager.general_font = systeme().font_manager.font_name[0];
		return Ecrire_ecran_font(ID_buffer, Chaine(Texte), 8, systeme().font_manager.general_font, PX, PY, R, V, B);
	}

	// Permet d'ecrire du texte sur un l'ecran directement
	if (sci().GUI_Mode)
	{
		if (debogage())
			journal(en_francais()
				? texte("[_memoire_bitmap] Ecrire_ecran() ID bitmap : ", ID_buffer, " Texte:'", Texte, "' " " R:", R, " V:", V, " B:", B, " ", PX, "x", PY, " source PTR SCREEN[0x", adresse(systeme().get_EcranPTR()), "]")
				: texte("[_memoire_bitmap] Ecrire_ecran() ID bitmap : ", ID_buffer, "Texte:'", Texte, "' " " R:", R, " G:", V, " B:", B, " ", PX, "x", PY, " source PTR SCREEN[0x", adresse(systeme().get_EcranPTR()), "]"), dbg().Couleur_Action, SUITE | DATE, systeme().RetourVAR_PNG.texte());

		if (ID_buffer > 0)
		{
			// Faire sorte a ce que le texte soit decoupe pour le multi-ligne ou non
			ecrire_pixels(Recuperer_BITMAP_PTR(ID_buffer), PX, PY, Texte, rvb(R, V, B));
		}
		else
			ecrire_pixels(nullptr, PX, PY, Texte, rvb(R, V, B));

		if (debogage())
			journal(" [OK]", dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());
		return true;
	}
	return false;
}

bool _memoire_bitmap::Capture_ecran(int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX, int32_t SY)
{
	// Capturer un morceau de l'ecran
	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Capture_ecran() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr)
			{
				if (PX <= 0)
					PX = 1;
				if (PY <= 0)
					PY = 1;

				if (SX < 1)
					SX = 1;
				if (SY < 1)
					SY = 1;

				if (PX + SX - 1 >= systeme().get_Resolution_X())
					SX = SX - (PX + SX - systeme().get_Resolution_X());
				if (PY + SY - 1 >= systeme().get_Resolution_Y())
					SY = SY - (PY + SY - systeme().get_Resolution_Y());

				image_capturer(nullptr, Zone{ PX, PY, PX + SX - 1, PY + SY - 1 }, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID));
				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Capture_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Capture_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

void* _memoire_bitmap::Capture_bitmap(int32_t NumeroID_source, int32_t PX, int32_t PY, int32_t SX, int32_t SY)
{
	// This function allow to capture bitmap area into bitmap
	// Use ptr to destination for not generate new memory bloc
	if (NumeroID_source > 0)
	{
		if (NumeroID_source > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Capture_bitmap() [ERROR] NumeroID : ", NumeroID_source, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return nullptr;
		}

		void* Destination_ptr = image_creer(SX, SY, 0xFFFF00FF);

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_source) != nullptr)
			{
				if (PX <= 0)
					PX = 1;
				if (PY <= 0)
					PY = 1;

				if (SX < 1)
					SX = 1;
				if (SY < 1)
					SY = 1;

				journal(texte("Capture_bitmap() : Source(", NumeroID_source, ") : 0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_source)), " PX:", PX, " PY:", PY, " SX:", SX - 1, " SY:", SY - 1, " Destination: 0x", adresse(Destination_ptr), "."), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
				// PX + SX debordait de la destination d'une ligne et d'une colonne
				image_capturer(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_source), Zone{ PX, PY, PX + SX - 1, PY + SY - 1 }, Destination_ptr);
				return Destination_ptr;
			}
			else
				return nullptr;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Capture_bitmap() [ERREUR] NumeroID ", NumeroID_source)
			: texte("[_memoire_bitmap] Capture_bitmap() [ERROR] NumeroID ", NumeroID_source), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return nullptr;
	}
	return nullptr;
}

// #1

bool _memoire_bitmap::Dessiner_ecran(int32_t PAGE_VIDEO, int32_t NumeroID, int32_t PX, int32_t PY)
{
	bool resultat = false;
	// On definit la page video avant de dessiner
	if (PAGE_VIDEO >= 0 && NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#1() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
			resultat = Dessiner_ecran(NumeroID, PX, PY);
			ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

// #2

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY)
{
	// Permet de dessiner le bitmap sur l'ecran
	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#2() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr)
			{
				image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), POSE_ALPHA);
				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #3

bool _memoire_bitmap::Dessiner_ecran(int32_t PAGE_VIDEO, int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2)
{
	bool resultat = false;
	// On definit la page video avant de dessiner
	if (PAGE_VIDEO >= 0 && NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#3() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
			resultat = Dessiner_ecran(NumeroID, PX, PY, SX1, SY1, SX2, SY2);
			ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

// #4

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2)
{
	// Permet de dessiner le bitmap sur l'ecran
	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#4() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr)
			{
				image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);
				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #5

bool _memoire_bitmap::Dessiner_ecran(int32_t PAGE_VIDEO, int32_t NumeroID, int32_t PX, int32_t PY, bool CanalAlpha)
{
	bool resultat = false;
	// On definit la page video avant de dessiner
	if (PAGE_VIDEO >= 0 && NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#5() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
			resultat = Dessiner_ecran(NumeroID, PX, PY, CanalAlpha);
			ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

// #6

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY, bool CanalAlpha)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#6() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr)
			{
				if (CanalAlpha)
				{
					if (systeme().get_BitsparPixels() == 32)
					{
						// put (PX, PY), CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Alpha, 255
						image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), POSE_ALPHA);
					}
					else
						image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), POSE_ALPHA);
				}
				else
					image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), POSE_ALPHA);

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #7

bool _memoire_bitmap::Dessiner_ecran(int32_t PAGE_VIDEO, int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, bool CanalAlpha)
{
	bool resultat = false;
	// On definit la page video avant de dessiner

	if (PAGE_VIDEO >= 0 && NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#7() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
			resultat = Dessiner_ecran(NumeroID, PX, PY, SX1, SY1, SX2, SY2, CanalAlpha);
			ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

// #8
// Function _memoire_bitmap.Dessiner_ecran(byval NumeroID as integer, PX as integer, PY as integer, SX1 as integer, SY1 as integer, SX2 as integer, SY2 as integer, Effet as integer) as boolean
// ' Permet de dessiner le bitmap sur l'ecran avec le canal alpha

// IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = True Then
// if CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) > 0 AND NumeroID > 0 Then
// if Effet = 0 Then
// put (PX, PY), CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), (SX1, SY1)-(SX2, SY2), OR
// elseif Effet = 1 Then
// put (PX, PY), CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), (SX1, SY1)-(SX2, SY2), XOR
// Function = true
// Else
// Function = false
// End if
// End if
// End Function

// #9

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, bool CanalAlpha)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#9() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr && NumeroID > 0)
			{
				if (CanalAlpha)
				{
					if (systeme().get_BitsparPixels() == 32)
					{
						// put (PX, PY), CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), (SX1, SY1)-(SX2, SY2), Alpha, 255
						image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);
					}
					else
						image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);
				}
				else
					image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_PSET);

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #10

bool _memoire_bitmap::Dessiner_ecran(int32_t PAGE_VIDEO, int32_t NumeroID, int32_t PX, int32_t PY, bool CanalAlpha, int32_t Valeur)
{
	bool resultat = false;
	// On definit la page video avant de dessiner

	if (PAGE_VIDEO >= 0 && NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#10() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
			resultat = Dessiner_ecran(NumeroID, PX, PY, CanalAlpha, Valeur);
			ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

// #11

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY, bool CanalAlpha, int32_t valeur)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha et l'opacite

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#11() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr && NumeroID > 0)
			{
				if (CanalAlpha)
					image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), POSE_ALPHA, valeur);
				else
					image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), POSE_ALPHA);

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #12

bool _memoire_bitmap::Dessiner_ecran(int32_t PAGE_VIDEO, int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, bool CanalAlpha, int32_t valeur)
{
	bool resultat = false;
	// On definit la page video avant de dessiner

	if (PAGE_VIDEO >= 0 && NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#12() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			ecran_pages(PAGE_VIDEO, PAGE_VIDEO);
			resultat = Dessiner_ecran(NumeroID, PX, PY, SX1, SY1, SX2, SY2, CanalAlpha, valeur);
			ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] PAGE_VIDEO ", PAGE_VIDEO, " NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return resultat;
}

// #13

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, bool CanalAlpha, int32_t valeur)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha et l'opacite
	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#13() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}
		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr && NumeroID > 0)
			{
				if (CanalAlpha)
					image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA, valeur);
				else
					image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);
				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// Poser un morceau d'image avec un des effets d'effet_img ; les _custom_... ne font rien
static void poser_effet(void* dest, int x, int y, void* source, const Zone& z, int32_t effet, int32_t valeur)
{
	switch (effet)
	{
		case EFFET_PSET:			image_poser(dest, x, y, source, z, POSE_PSET); break;
		case EFFET_PRESET:		image_poser(dest, x, y, source, z, POSE_PRESET); break;
		case EFFET_AND:			image_poser(dest, x, y, source, z, POSE_AND); break;
		case EFFET_OR:			image_poser(dest, x, y, source, z, POSE_OR); break;
		case EFFET_XOR:			image_poser(dest, x, y, source, z, POSE_XOR); break;
		case EFFET_TRANS:		image_poser(dest, x, y, source, z, POSE_TRANS); break;
		case EFFET_ALPHA:		image_poser(dest, x, y, source, z, POSE_ALPHA); break;
		case EFFET_ALPHA_VALUE:	image_poser(dest, x, y, source, z, POSE_ALPHA, valeur); break;
		case EFFET_ADD:			image_poser(dest, x, y, source, z, POSE_ADD); break;
		case EFFET_ADD_VALUE:	image_poser(dest, x, y, source, z, POSE_ADD, valeur); break;
		case EFFET_SHADOW_EFFECT: image_poser(dest, x, y, source, z, POSE_AND); break;
	}
}

// #14

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID_Source, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, int32_t NumeroID_Destination, bool CanalAlpha, bool /*noth*/)
{
	// Permet de dessiner le bitmap dans un autre bitmap

	if (NumeroID_Source > 0)
	{

		if (NumeroID_Source > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#14() [ERROR] NumeroID_Source : ", NumeroID_Source, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source) != nullptr && systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Destination) != nullptr && NumeroID_Destination > 0 && NumeroID_Source > 0)
			{
				if (CanalAlpha)
				{
					if (systeme().get_BitsparPixels() == 32)
						image_poser(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Destination), PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);
					else
					{
						// put CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Destination), (PX, PY), CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source), (SX1, SY1)-(SX2, SY2), Alpha, 255
						image_poser(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Destination), PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);
					}
				}
				else
					image_poser(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Destination), PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source), Zone{ SX1, SY1, SX2, SY2 }, POSE_ALPHA);

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID_Source ", NumeroID_Source)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID_Source ", NumeroID_Source), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #15

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID_Source, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, int32_t NumeroID_Destination, int32_t effet, int32_t valeur, bool /*ef*/)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha et l'opacite

	if (NumeroID_Source > 0)
	{

		if (NumeroID_Source > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#15() [ERROR] NumeroID_Source : ", NumeroID_Source, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source) != nullptr && systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Destination) != nullptr && NumeroID_Destination > 0 && NumeroID_Source > 0)
			{

				poser_effet(Recuperer_BITMAP_PTR(NumeroID_Destination), PX, PY, Recuperer_BITMAP_PTR(NumeroID_Source), Zone{ SX1, SY1, SX2, SY2 }, effet, valeur);

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID_Source ", NumeroID_Source)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID_Source ", NumeroID_Source), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

// #16

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID_Source, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, int32_t effet, int32_t valeur, bool /*ef*/)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha et l'opacite

	if (NumeroID_Source > 0)
	{

		if (NumeroID_Source > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#16() [ERROR] NumeroID_Source : ", NumeroID_Source, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID_Source) != nullptr && NumeroID_Source > 0)
			{

				poser_effet(nullptr, PX, PY, Recuperer_BITMAP_PTR(NumeroID_Source), Zone{ SX1, SY1, SX2, SY2 }, effet, valeur);

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID_Source ", NumeroID_Source)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID_Source ", NumeroID_Source), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}

bool _memoire_bitmap::Dessiner_ecran(int32_t NumeroID, int32_t PX, int32_t PY, int32_t SX1, int32_t SY1, int32_t SX2, int32_t SY2, float Surbrillance)
{
	// Permet de dessiner le bitmap sur l'ecran avec le canal alpha

	if (NumeroID > 0)
	{
		if (NumeroID > systeme().Memoire_MAP._MAX_BITMAP_ID)
		{
			journal(texte("Dessiner_ecran#16() [ERROR] NumeroID : ", NumeroID, " too big! Unable to use this ! (MAX ", systeme().Memoire_MAP._MAX_BITMAP_ID, ")"), dbg().Couleur_ERREUR, DATE, systeme().RetourVAR_PNG.texte());
			return false;
		}

		if (sci().GUI_Mode)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID) != nullptr && NumeroID > 0)
			{

				image_poser(nullptr, PX, PY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(NumeroID), Zone{ SX1, SY1, SX2, SY2 }, POSE_ADD, arrondi(Surbrillance));

				return true;
			}
			else
				return false;
		}
	}
	else
	{
		journal(en_francais()
			? texte("[_memoire_bitmap] Dessiner_ecran() [ERREUR] NumeroID ", NumeroID)
			: texte("[_memoire_bitmap] Dessiner_ecran() [ERROR] NumeroID ", NumeroID), dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
		return false;
	}
	return false;
}
