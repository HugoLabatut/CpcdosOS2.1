#include "noyau.h"
#include "valeurs.h"

// Service Creation Initialisation
// Gestionnaire graphique de Cpcdos

// Par Sebastien FAVIER
// Reecriture le 13/10/2016
// Mise a jour le 03/02/2021

// 03-JAN-2021	: Ajout du clic droit
// 20-JAN-2021	: Ajout de l'explorateur
// 15-10-2018	: Adaptation 2.1 beta 1.1
// 17-01-2018	: AJOUT du numero de handle temporaire pour le fond d'ecran
// 31-10-2017	: CORRECTION du support d'interaction graphique du textebox
// 26-10-2017	: AJOUT du support d'actualisation graphique du textebox et l'interaction clavier de base
// 06-07-2017	: Ajout des interacton indirect evenementielles KeyPress() et KeyPress(valeur)
// 01-06-2017	: Ajout des modes d'affichage du fond d'ecran
// 0 : Remplir l'�cran (PAR DEFAUT)
// 1 : Image ajust� � l'�cran
// 2 : Vignettes (02-06-2017)
// 3 : Image brute centr�
// 4 : Image brute

// 19-05-2017	: Readaptation du PNG et le picturebox

int32_t _SCI_Cpcdos_OSx__::Initialiser_ECRAN(const Chaine& Taille, int32_t Bits)
{
	// Initialiser l'affichage
	const Chaine Resolution = Taille.majuscules();
	int32_t Res_X = arrondi(Resolution.milieu(1, Resolution.cherche("X") - 1).valeur());
	int32_t Res_Y = arrondi(Resolution.milieu(Resolution.cherche("X") + 1).valeur());

	return Initialiser_ECRAN(Res_X, Res_Y, Bits);
}

int32_t _SCI_Cpcdos_OSx__::Initialiser_ECRAN(int32_t Res_X, int32_t Res_Y, int32_t Bits)
{
	// Initialiser l'affichage

	Chaine Message_erreur;

	journal(en_francais()
		? texte("[SCI] Test de la r\177775solution ", Res_X, "x", Res_Y, "x", Bits, " ...")
		: texte("[SCI] Testing screen resolution ", Res_X, "x", Res_Y, "x", Bits, " ..."), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CONS, RetourVAR.texte() });

	if (Res_X >= 320)	// Resolution X minimum
	{
		if (Res_Y >= 200)	// Resolution Y minimum
		{
			if (Bits >= 16)	// bpp minimum
			{
				if (Bits <= 32)	// bpp Maximum
				{
					// La structure d'entre a ete correctement respectee

					systeme().RetourVAR_resolution = RetourVAR;

					// Maintenant on teste si la resolution est disponible sur la carte graphique du PC
					if (systeme().test_Resolution(Res_X, Res_Y, Bits))
					{
						// ************ RESOLUTION SUPPORTEE ************

						journal(selon_langue("[SCI] R\177775solution compatible avec votre carte graphique. Tentative d'application...", "[SCI] Screen resolution is compatible with your graphique card. Attempted ..."), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CONS, RetourVAR.texte() });

						if (systeme().set_Resolution(Res_X, Res_Y, Bits))
						{
							// Savoir si on recharge les bitmaps ou non
							sci().Bit_Actuel = Bits;
							if (sci().Bit_Precedent == 0)
								sci().Bit_Precedent = Bits;

							// ************ OK FRANCKY ************
							journal(en_francais()
								? texte("[SCI] Resolution ", Res_X, "x", Res_Y, "x", Bits, " appliqu\177775e avec succes!")
								: texte("[SCI] Screen resolution ", Res_X, "x", Res_Y, "x", Bits, " applied with succes!"), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CONS, RetourVAR.texte() });

							// Si le bit de couleur est diffent, alors on recharge les bitmaps a la source
							if (sci().Bit_Precedent != sci().Bit_Actuel)
							{
								journal(en_francais()
									? texte("[SCI] Rechargement AUTO des bitmaps en ", Bit_Actuel, " bits...")
									: texte("[SCI] AUTO bitmaps reloading to ", Bit_Actuel, " bits..."), Journal{ dbg().Ecran, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CONS, RetourVAR.texte() });

								entrer_section_critique();

								// On reload tout
								systeme().Memoire_MAP.Auto_Reload_FILE();

								// On recupere le nouveau bit
								sci().Bit_Precedent = sci().Bit_Actuel;

								sortir_section_critique();
							}

							return 1;
						}
						else	// ************ GROS PROBLEME ************
						{
							// ************ OK FRANCKY ************

							Message_erreur = ERRAVT("ERR_052", 0);
							journal(texte("[SCI] ERR_052 : ", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());

							return 4;
						}
					}
					else	// ************ RESOLUTION NON SUPPORTEE ************
					{
						// ************ Elle n'est pas disponible ************
						journal(en_francais()
							? texte("[SCI] La r\177775solution de ", Res_X, "x", Res_Y, "x", Bits, " n'est pas support\177775 par votre systeme.")
							: texte("[SCI] Screen resolution ", Res_X, "x", Res_Y, "x", Bits, " isn't compatible with your system."), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());
						return 2;
					}
				}
				else
				{
					// ************ Erreurs de mise en forme des resolution ************
					// > 32 bits
					journal(selon_langue("[SCI] Je ne peux pas voir plus de couleurs que vos yeux le peuvent... 32 bits est mon maximum! C'est deja pas mal non?", "[SCI] I can't see more colors that your eyes can... 32 bits is my maximum! It's already good? no?"), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());
					return 3;
				}
			}
			else
			{
				// < 16 bits
				journal(selon_langue("[SCI] Je ne suis pas une vielle GameBoy qui ne sait pas afficher plus de couleurs. Mon minimum est 16 bits. Un peut de couleurs dans la vie quand meme! ;-)", "[SCI] I'm not a older GameBoy who can't display more colors. My minimum is 16 bits. A few colors in the live! ;-)"), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());
				return 3;
			}
		}
		else
		{
			// < 200px en Y
			journal(selon_langue("[SCI] Specifiez une resolution superieur ou egale a 320x200.", "[SCI] Please put a screen resolution > or = at 320x200."), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());
			return 2;
		}
	}
	else
	{
		// < 320px en X
		journal(selon_langue("[SCI] Specifiez une resolution superieur ou egale a 320x200.", "[SCI] Please put a screen resolution > or = at 320x200."), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());
		return 2;
	}
}

bool _SCI_Cpcdos_OSx__::charger_Curseurs_properties()
{
	// Cette fonction permet de charger les valeur de propriete du curseur

	journal(selon_langue("[SCI] Chargement des proprietes des curseurs graphiques", "[SCI] Loading gui cursor properties"), dbg().Couleur_Action, DATE | OBLIGATOIRE, RetourVAR.texte());

	// Vitesses max
	systeme().Mouse_max_Speed = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_MAX_SPEED", 3, _CLE_).valeur();
	systeme().Mouse_min_Speed = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_MIN_SPEED", 3, _CLE_).valeur();

	// Innercie
	systeme().Mouse_max_Speed = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_INERTIA_SPEED", 3, _CLE_).valeur();
	systeme().Mouse_min_Speed = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_CONSTANT_SPEED", 3, _CLE_).valeur();

	// Espacement du curseur de chargement
	systeme().CURSEUR_LOAD_POS_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LOAD_PX", 3, _CLE_).valeur());
	systeme().CURSEUR_LOAD_POS_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.LOAD_PY", 3, _CLE_).valeur());

	// Taille du curseur de resize
	systeme().CURSEUR_Resize_Siz_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_RESIZE_Size_X", 3, _CLE_).valeur());
	systeme().CURSEUR_Resize_Siz_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_RESIZE_Size_X", 3, _CLE_).valeur());

	systeme().CURSEUR_Resize_zone_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_RESIZE_zone_X", 3, _CLE_).valeur());
	systeme().CURSEUR_Resize_zone_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_RESIZE_zone_Y", 3, _CLE_).valeur());

	journal(selon_langue("[SCI] Proprietes du curseurs graphiques charg\177775s !", "[SCI] Gui cursors properties loaded !"), dbg().Couleur_OK, DATE | OBLIGATOIRE, RetourVAR.texte());

	return true;
}

int32_t _SCI_Cpcdos_OSx__::charger_Curseurs(int32_t Handle)
{
	// Cette fonction permet de charger les icones, et curseurs graphiques

	if (sci().GUI_Exec && sci().GUI_Mode)
	{
		journal(selon_langue("[SCI] Chargement des curseurs graphiques", "[SCI] Loading gui  cursor"), dbg().Couleur_Action, DATE | OBLIGATOIRE, RetourVAR.texte());

		Chaine var_LOAD_IMG = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_LOAD_IMG", 3, _CLE_);
		Chaine var_CURSOR_IMG = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_IMG", 3, _CLE_);
		Chaine var_CURSOR_REsize_IMG = ccp().CCP_Lire_Variable("CPC_GUI.CURSOR_RESIZE_IMG", 3, _CLE_);

		if (noyau().Fichier_Existe(Chaine(var_CURSOR_IMG)))
			systeme().CURSEUR_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(var_CURSOR_IMG), Handle);
		else
		{
			journal(selon_langue("[SCI] Impossible de charger le curseur", "[SCI] Unable to load gui cursor"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			return 0;
		}

		if (noyau().Fichier_Existe(Chaine(var_LOAD_IMG)))
			systeme().CURSEUR_LOAD_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(var_LOAD_IMG), Handle);
		else
		{
			journal(selon_langue("[SCI] Impossible de charger le curseur de 'chargement'", "[SCI] Unable to load 'loading' gui cursor"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			return 0;
		}

		if (noyau().Fichier_Existe(Chaine(var_CURSOR_REsize_IMG)))
			systeme().CURSEUR_Resize_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(var_CURSOR_REsize_IMG), Handle);
		else
		{
			journal(selon_langue("[SCI] Impossible de charger le curseur de 'resize'", "[SCI] Unable to load 'resize' gui cursor"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			return 0;
		}

		journal(selon_langue("[SCI] Curseurs graphiques charg\177775s !", "[SCI] Loaded gui cursors !"), dbg().Couleur_OK, DATE | OBLIGATOIRE, RetourVAR.texte());
		return 2;
	}
	else
		journal(selon_langue("[SCI] Veuillez executer cette commande en mode GUI", "[SCI] Please to execute thie comand in GUI mode"), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());

	return 0;
}

int32_t _SCI_Cpcdos_OSx__::charger_Fond(const Chaine& CHEMIN, int32_t Handle)
{
	// Cette fonction permet de charger le fond d'ecran en memoire dans la video page 3

	// Definir sur la VideoPage 3
	ecran_pages(noyau()._PAGE_VIDEO_FOND_IMG, noyau()._PAGE_VIDEO_WORK);
	ecran_verrouiller();

	int32_t Resolution_X = systeme().get_Resolution_X();
	int32_t Resolution_Y = systeme().get_Resolution_Y();

	Chaine Couleur_Arriereplan = ccp().CCP_Lire_Variable("SCR_COLOR", 3, _CLE_);
	int32_t Fond_R = arrondi(Couleur_Arriereplan.milieu(1, 3).valeur());
	int32_t Fond_V = arrondi(Couleur_Arriereplan.milieu(5, 3).valeur());
	int32_t Fond_B = arrondi(Couleur_Arriereplan.milieu(9, 3).valeur());
	Chaine Message_erreur;

	// Hauteur
	// Largeur
	int32_t Hauteur = 0;
	int32_t Largeur = 0;
	int32_t PosX = 0;
	int32_t PosY = 0;

	int32_t SCR_IMG_MODE = arrondi(ccp().CCP_Lire_Variable("SCR_IMG_MODE", 3, _CLE_).valeur());

	// Charger l'image

	int32_t ImageID = 0;

	systeme().RetourVAR_PNG = RetourVAR;

	// Eviter les plantages ;)
	if (Fond_R < 0)
		Fond_R = 0;
	if (Fond_V < 0)
		Fond_V = 0;
	if (Fond_B < 0)
		Fond_B = 0;
	if (Fond_R > 255)
		Fond_R = 255;
	if (Fond_V > 255)
		Fond_V = 255;
	if (Fond_B > 255)
		Fond_B = 255;

	// Couleur de fond par defaut (Temporaire)
	couleurs_texte(static_cast<int32_t>(rvb(255, 255, 255)), static_cast<int32_t>(rvb(Fond_R, Fond_V, Fond_B)));
	effacer_ecran();

	if (!CHEMIN.vide())
	{
		ImageID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(CHEMIN), Handle);

		Largeur = systeme().Memoire_MAP.Recuperer_BITMAP_x(ImageID);
		Hauteur = systeme().Memoire_MAP.Recuperer_BITMAP_y(ImageID);

		// MODE 0 : Remplir l'�cran (PAR DEFAUT)
		if (SCR_IMG_MODE == 0)
		{
			// Chercher le plus petit axe
			if (Hauteur < Largeur)
			{
				Largeur = arrondi(floor(Largeur / (static_cast<double>(Hauteur) / Resolution_Y)));
				Hauteur = Resolution_Y;
			}
			else if (Hauteur > Largeur)
			{
				Hauteur = arrondi(floor(Hauteur / (static_cast<double>(Largeur) / Resolution_X)));
				Largeur = Resolution_X;
			}

			// Centrer l'image
			PosX = arrondi(floor(static_cast<double>(Resolution_X) / 2 - static_cast<double>(Largeur) / 2));
			PosY = arrondi(floor(static_cast<double>(Resolution_Y) / 2 - static_cast<double>(Hauteur) / 2));

			if (ImageID > 0)
			{
				// On redimentionne l'image aux dimentions souhaite
				systeme().Memoire_MAP.ReSize_BITMAP(ImageID, Largeur, Hauteur);
			}
		}
		else if (SCR_IMG_MODE == 1)
		{
			// MODE 1 : Image ajust� � l'�cran

			// On cherche le plus grand axe pour le retrecir jusqu'au bords de l'ecran en
			// suivant l'algo pour que l'axe opposee suit sans perte
			if (Largeur > Resolution_X)
			{
				Hauteur = arrondi(floor(Hauteur / (static_cast<double>(Largeur) / Resolution_X)));
				Largeur = Resolution_X;
			}

			if (Hauteur > Resolution_Y)
			{
				Largeur = arrondi(floor(Largeur / (static_cast<double>(Hauteur) / Resolution_Y)));
				Hauteur = Resolution_Y;
			}

			// Centrer l'image
			PosX = arrondi(floor(static_cast<double>(Resolution_X) / 2 - static_cast<double>(Largeur) / 2));
			PosY = arrondi(floor(static_cast<double>(Resolution_Y) / 2 - static_cast<double>(Hauteur) / 2));

			// if IMAGE_FOND <> 0 Then
			if (ImageID != 0)
			{
				// On redimentionne l'image aux dimentions souhaite
				systeme().Memoire_MAP.ReSize_BITMAP(ImageID, Largeur, Hauteur);
			}
		}
		else if (SCR_IMG_MODE == 2)
		{
			// MODE 2 : Adapt� � l'�cran (peut deformer l'image)
			PosX = 0;
			PosY = 0;

			if (ImageID != 0)
			{
				// On redimentionne l'image aux dimentions souhaite
				systeme().Memoire_MAP.ReSize_BITMAP(ImageID, Resolution_X, Resolution_Y);
			}
		}
		else if (SCR_IMG_MODE == 3)
		{
			// MODE 3 : Vignettes

			// Allouer une image de la taille de l'ecran
			int32_t ImageID_FOND = systeme().Memoire_MAP.Creer_BITMAP("IMG_FOND_ReSized", Resolution_X, Resolution_Y, Handle);

			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ImageID_FOND) != nullptr && Largeur > 0 && Hauteur > 0)
			{
				// Repeter le morceau d'image jusqu'au bords de l'ecran en X et Y
				for (int32_t Boucle_X = 1; Boucle_X <= Resolution_X; Boucle_X += Largeur)
					for (int32_t Boucle_Y = 1; Boucle_Y <= Resolution_Y; Boucle_Y += Hauteur)
						image_poser(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ImageID_FOND), Boucle_X, Boucle_Y, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ImageID), POSE_ALPHA);
			}
			else
			{
				Message_erreur = ERRAVT("AVT_082", 0);
				journal(en_francais()
					? texte("[SCI] ", Message_erreur, " lors du chargement du fond d'ecran (ID:", ImageID, ").")
					: texte("[SCI] ", Message_erreur, " during loading background screen (ID:", ImageID, ")."), dbg().Couleur_ERREUR, DATE);
			}

			systeme().Memoire_MAP.Supprimer_BITMAP(ImageID);

			ImageID = ImageID_FOND;
		}
		else if (SCR_IMG_MODE == 4)
		{
			// MODE 4 : Image brute centr�
			PosX = arrondi(floor(static_cast<double>(systeme().get_Resolution_X()) / 2 - static_cast<double>(Largeur) / 2));
			PosY = arrondi(floor(static_cast<double>(systeme().get_Resolution_Y()) / 2 - static_cast<double>(Hauteur) / 2));
		}
		else
		{
			// MODE 5 : Image brute
			PosX = 0;
			PosY = 0;
		}

		if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ImageID) != nullptr)
		{
			// Placer l'image
			image_poser(nullptr, PosX, PosY, systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ImageID), POSE_ALPHA);

			sci().BACKGROUND_IMAGE = ImageID;
		}
		else
		{
			Message_erreur = ERRAVT("AVT_082", 0);
			journal(en_francais()
				? texte("[SCI] ", Message_erreur, " lors du chargement du fond d'ecran (ID:", ImageID, ").")
				: texte("[SCI] ", Message_erreur, " during loading background screen (ID:", ImageID, ")."), dbg().Couleur_ERREUR, DATE);
		}

		// Detruire l'ancienne adresse memoire
		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Supprimer_BITMAP(ImageID)
	}

	// Definition de la page de travail
	ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);

	return 1;
}

// Un nouveau menu contextuel : sans element
static void menu_vide(_Context_menu_& menu)
{
	for (_Context_menu_properties& e : menu.item_list) e.text.vider();
	menu.item_number = 0;
	valeurs_initiales(menu);
}

void _SCI_Cpcdos_OSx__::generer_ContextMenu_properties(int32_t TypeObjet, int32_t index, _Context_menu_& menu)
{
	// Cette fonction permet de generer un profil de menu contextuel pour chaque objets par defaut

	menu_vide(menu);
	Chaine obj_name;

	if (TypeObjet == sci().GUI_TYPE.Fenetre)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__FENETRE[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Window ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__FENETRE[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__FENETRE[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text = "Agrandir";
			menu.item_list[0].action = texte("window/ /sizeup ", obj_name);

			menu.item_list[1].text = "Retrecir";
			menu.item_list[1].action = texte("window/ /sizedown ", obj_name);

			menu.item_list[2].text = "Reduire";
			menu.item_list[2].action = texte("window/ /reduct ", obj_name);

			menu.item_list[3].text = "Fermer";
			menu.item_list[3].action = texte("close/ ", obj_name);

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 4;
		}
		else if (sci().INST_INIT_GUI.GUI__FENETRE[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.Bouton)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__BOUTON[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Button ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__BOUTON[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__BOUTON[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text.vider();
			menu.item_list[0].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 0;
		}
		else if (sci().INST_INIT_GUI.GUI__BOUTON[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.PictureBox)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__PICTUREBOX[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Picturebox ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__PICTUREBOX[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__PICTUREBOX[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text.vider();
			menu.item_list[0].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 0;
		}
		else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.TextBlock)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__TEXTBLOCK[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Textblock ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__TEXTBLOCK[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text.vider();
			menu.item_list[0].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 0;
		}
		else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.TextBox)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__TEXTBOX[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Textbox ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__TEXTBOX[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__TEXTBOX[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text = "Selectionner tout";
			menu.item_list[0].action.vider();

			menu.item_list[1].text = "Copier";
			menu.item_list[1].action = texte("#CTX_TEXTBOX_COPY ", sci().INST_INIT_GUI.GUI__TEXTBOX[index].Identification_Objet.Nom);

			menu.item_list[2].text = "Couper";
			menu.item_list[2].action = texte("#CTX_TEXTBOX_CUT ", sci().INST_INIT_GUI.GUI__TEXTBOX[index].Identification_Objet.Nom);

			menu.item_list[3].text = "Coller";
			menu.item_list[3].action = texte("#CTX_TEXTBOX_PAST ", sci().INST_INIT_GUI.GUI__TEXTBOX[index].Identification_Objet.Nom);

			menu.item_list[4].text = "-----";
			menu.item_list[4].action.vider();

			menu.item_list[5].text = "Supprimer";
			menu.item_list[5].action = texte("#CTX_TEXTBOX_DEL ", sci().INST_INIT_GUI.GUI__TEXTBOX[index].Identification_Objet.Nom);
		}
		else if (sci().INST_INIT_GUI.GUI__TEXTBOX[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}

		// IMPORTANT : Indiquer le nombre d'elements
		menu.item_number = 6;
	}
	else if (TypeObjet == sci().GUI_TYPE.ProgressBar)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__PROGRESSBAR[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Progressbar ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__PROGRESSBAR[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text.vider();
			menu.item_list[0].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 0;
		}
		else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.Checkbox)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__CHECKBOX[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Checkbox ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__CHECKBOX[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__CHECKBOX[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text.vider();
			menu.item_list[0].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 0;
		}
		else if (sci().INST_INIT_GUI.GUI__CHECKBOX[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.Explorer)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__EXPLORER[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Explorer ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__EXPLORER[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__EXPLORER[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text = "Rafraichir";
			menu.item_list[0].action.vider();

			menu.item_list[1].text = "-----";
			menu.item_list[1].action.vider();

			menu.item_list[2].text = "Selectionner tout";
			menu.item_list[2].action.vider();

			menu.item_list[3].text = "Coller";
			menu.item_list[3].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 4;
		}
		else if (sci().INST_INIT_GUI.GUI__EXPLORER[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
	else if (TypeObjet == sci().GUI_TYPE.Listbox)
	{
		// Recuperer le nom de l'objet
		obj_name = sci().INST_INIT_GUI.GUI__LISTBOX[index].Identification_Objet.Nom;

		if (debogage())
			journal(texte("[SCI] generer_ContextMenu_properties() Listbox ", obj_name, "(", index, ") CTX:", sci().INST_INIT_GUI.GUI__LISTBOX[index].PROP_TYPE.MENU_CTX), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (sci().INST_INIT_GUI.GUI__LISTBOX[index].PROP_TYPE.MENU_CTX == 1)
		{
			// Remplir les elements du clic droit
			menu.item_list[0].text = "Rafraichir";
			menu.item_list[0].action.vider();

			menu.item_list[1].text = "-----";
			menu.item_list[1].action.vider();

			menu.item_list[2].text = "Selectionner tout";
			menu.item_list[2].action.vider();

			menu.item_list[3].text = "Coller";
			menu.item_list[3].action.vider();

			// IMPORTANT : Indiquer le nombre d'elements
			menu.item_number = 4;
		}
		else if (sci().INST_INIT_GUI.GUI__LISTBOX[index].PROP_TYPE.MENU_CTX == 2)
		{
			// Personnalises!
			menu.item_number = arrondi(ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 2, _CLE_).valeur());

			if (debogage())
				journal(texte("[SCI] menu.item_number:", ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_number"), 3, _CLE_), "."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (menu.item_number > 0)
			{
				for (int32_t boucle_item = 0; boucle_item <= menu.item_number - 1; boucle_item++)
				{
					// Remplir les elements du clic droit

					menu.item_list[boucle_item].text = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_text[", boucle_item, "]"), 2, _CLE_);
					menu.item_list[boucle_item].action = ccp().CCP_Lire_Variable(texte(obj_name, ".ctx_action[", boucle_item, "]"), 2, _CLE_);

					if (debogage())
					{
						journal(texte("[SCI] menu.item_list(", boucle_item, ").text  :", menu.item_list[boucle_item].text, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
						journal(texte("[SCI] menu.item_list(", boucle_item, ").action:", menu.item_list[boucle_item].action, "."), dbg().Couleur_Action, DATE, RetourVAR.texte());
					}
				}
			}
		}
	}
}

bool _SCI_Cpcdos_OSx__::fermer_ContextMenu()
{
	// Cette fonction permet de fermer un menu contextuel

	// Si le menu contextuel est donc deja ouvert
	if (sci().ContextMenu_IsOpen)
	{
		// On le ferme
		if (sci().ContextMenu_handle > 0)
		{
			ccp().CpcdosCP_SHELL(texte("close/ /handle ", sci().ContextMenu_handle), _CLE_, 3, 0, "");
			// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("close/ Win_context_menu", This._CLE_, 3, 0, "")
			sci().ContextMenu_handle = 0;
			sci().ContextMenu_WinIndex = 0;
		}

		// Vider les proprietes, BOOOMM ! POULOULOUUUUUUUUUUUU
		menu_vide(sci().ContextMenu_INSTANCE);

		sci().ContextMenu_IsOpen = false;
		return true;
	}

	return false;
}

bool _SCI_Cpcdos_OSx__::creer_ContextMenu(int32_t Pos_X, int32_t Pos_Y, _Context_menu_& items)
{
	// Cette fonction permet d'afficher un menu contextuel a un emplacement

	if (items.item_number > 0)
	{
		if (debogage())
			journal(selon_langue("[SCI] creer_ContextMenu() Creation du menu contextuel.", "[SCI] creer_ContextMenu() Creating context menu."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		// Transferer le contenu des proprietes
		sci().ContextMenu_INSTANCE = items;

		int32_t Pagging_top = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CONTEXT.PAGGING.TOP", 3, _CLE_).valeur());
		int32_t Pagging_left = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CONTEXT.PAGGING.LEFT", 3, _CLE_).valeur());
		int32_t Pagging_right = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CONTEXT.PAGGING.RIGHT", 3, _CLE_).valeur());
		int32_t Size_X = 0;
		int32_t Size_Y = items.item_number * (8 + items._Space_items) + 10;

		// Chercher l'element le plus gros en taille X
		for (int32_t index_siz = 0; index_siz <= items.item_number; index_siz++)
		{
			if (items.item_list[index_siz].text.longueur() > Size_X)
				Size_X = (1 + items.item_list[index_siz].text.longueur()) * 8;
		}

		Size_X += Pagging_left * 2 + Pagging_right;

		// Fermer le menu contextuel si deja ouvert
		sci().fermer_ContextMenu();

		ccp().CpcdosCP_SHELL(texte("set/ Context_Menu_Handle = /F:gui.create_context_menu(", Pos_X, ",", Pos_Y, ",", Size_X, ",", Size_Y, ")"), _CLE_, 3, 0, "");
		sci().ContextMenu_handle = arrondi(ccp().CCP_Lire_Variable("Context_Menu_Handle", 3, _CLE_).valeur());

		for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
		{
			if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Handle == static_cast<uint32_t>(sci().ContextMenu_handle))
			{
				sci().ContextMenu_WinIndex = boucle;

				break;
			}
		}

		sci().ContextMenu_IsOpen = true;

		{
			int32_t ctx_red = 0;
			int32_t ctx_green = 0;
			int32_t ctx_blue = 0;

			int32_t txt_Pos_X = Pagging_left;
			int32_t txt_Pos_Y = Pagging_top;
			int32_t txt_Siz_x = Size_X - Pagging_right - Pagging_left;
			int32_t txt_Siz_y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CONTEXT.Text_Size_Y", 3, _CLE_).valeur());
			Chaine ctx_name;
			Chaine ctx_text;

			// Display textbloc items with events
			for (int32_t index = 0; index <= items.item_number - 1; index++)
			{
				ctx_name = texte(index);

				ctx_text = items.item_list[index].text;

				ctx_red = items.red;
				ctx_green = items.green;
				ctx_blue = items.blue;

				// Create textbloc
				ccp().CpcdosCP_SHELL(texte("/F:gui.textbloc_context_menu(", sci().ContextMenu_handle, ",", ctx_name, ",", ctx_text, ",", txt_Pos_X, ",", txt_Pos_Y, ",", txt_Siz_x, ",", txt_Siz_y, ",", ctx_red, ",", ctx_green, ",", ctx_blue, ")"), _CLE_, 3, 0, "");

				// Space items in pixels
				txt_Pos_Y += items._Space_items;
			}
		}
	}

	return true;
}

int32_t _SCI_Cpcdos_OSx__::creer_Msgbox(const Chaine& nom, const Chaine& message, const Chaine& titre_voulu, int32_t Type_Avertissement, int32_t Type_message, const Chaine& evenements, double /*CleID*/)
{
	Chaine nom_propriete(nom), Texte(message), Titre(titre_voulu), ev(evenements);
	// Cette fonction cree un messagebox

	int32_t Win_Position_X = 200;
	int32_t Win_Position_Y = 200;
	int32_t Win_Size_X = 400;
	int32_t Win_Size_Y = 100;

	// Choice language
	if (en_francais())
	{
		if (Titre.vide())
			Titre = texte("Message de ", noyau().get_OSPresent(sci().get_OSid()));
		if (nom_propriete.vide())
			nom_propriete = "msgbox_no_name";
	}
	else
	{
		if (Titre.vide())
			Titre = texte("Message from ", noyau().get_OSPresent(sci().get_OSid()));
		if (nom_propriete.vide())
			nom_propriete = "msgbox_no_name";
	}

	journal(en_francais()
		? texte("[SCI] creer_Msgbox() Creation d'un message box ", CRLF, "Texte  '", Texte, "'", CRLF, "Titre  '", Titre, "'", CRLF, "Erreur '", Type_Avertissement, "'", CRLF, "Type   '", Type_message, "'", CRLF, "Ev     '", ev, "'", CRLF, "Nom    '", nom_propriete, "'", CRLF)
		: texte("[SCI] creer_Msgbox() Creating msgbox ", CRLF, "Text  '", Texte, "'", CRLF, "Title '", Titre, "'", CRLF, "Error '", Type_Avertissement, "'", CRLF, "Type  '", Type_message, "'", CRLF, "Ev    '", ev, "'", CRLF, "Name  '", nom_propriete, "'", CRLF), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());

	// 0 = (par defaut) Sans icone particulier, simple message
	// 1 = Information
	// 2 = Question
	// 3 = Avertissement
	// 4 = Erreur

	int32_t Txt_Position_X = 20;
	int32_t Txt_Position_Y = 20;
	int32_t Txt_Size_X = 370;
	int32_t Txt_Size_Y = 50;

	int32_t ico_Position_X = 20;
	int32_t ico_Position_Y = 10;

	Chaine btn_Text("Ok");
	Chaine btn_image("BTN_GRA3.PNG");
	int32_t btn_Position_X = arrondi(static_cast<double>(Win_Size_X) / 2);
	int32_t btn_Position_Y = Win_Size_Y - 40;
	int32_t btn_Size_X = 80;
	int32_t btn_Size_Y = 24;

	// Normal
	Chaine msg_back_color("200,200,200");
	Chaine msg_win_icom("ICOM_DEF.PNG");
	Chaine msg_win_ico;

	if (Type_Avertissement == 1)	// INFORMATION
	{
		msg_back_color = "090,200,200";
		msg_win_icom = "ICOM_INF.PNG";
		msg_win_ico = "ICO_INF.PNG";

		Txt_Position_X = 80;
		Txt_Position_Y = 20;
		Txt_Size_X = 300;
		Txt_Size_Y = 50;
	}
	else if (Type_Avertissement == 2)	// QUESTION
	{
		msg_back_color = "090,090,200";
		msg_win_icom = "ICOM_QTN.PNG";
		msg_win_ico = "ICO_QTN.PNG";

		Txt_Position_X = 80;
		Txt_Position_Y = 20;
		Txt_Size_X = 300;
		Txt_Size_Y = 50;
	}
	else if (Type_Avertissement == 3)	// AVERTISSEMENT
	{
		msg_back_color = "200,170,090";
		msg_win_icom = "ICOM_AVT.PNG";
		msg_win_ico = "ICO_AVT.PNG";

		Txt_Position_X = 80;
		Txt_Position_Y = 20;
		Txt_Size_X = 300;
		Txt_Size_Y = 50;
	}
	else if (Type_Avertissement == 4)	// ERREUR
	{
		msg_back_color = "200,090,090";
		msg_win_icom = "ICOM_ERR.PNG";
		msg_win_ico = "ICO_ERR.PNG";

		Txt_Position_X = 80;
		Txt_Position_Y = 20;
		Txt_Size_X = 300;
		Txt_Size_Y = 50;
	}

	ccp().CpcdosCP_SHELL(texte("set/ win_msg_Handle = /F:gui.msgbox.window(", nom_propriete, ",", Titre, ",", Win_Position_X, ",", Win_Position_Y, ",", Win_Size_X, ",", Win_Size_Y, ",", msg_back_color, ",", msg_win_icom, ")"), _CLE_, 3, 0, "");
	int32_t win_msg_Handle = arrondi(ccp().CCP_Lire_Variable("win_msg_Handle", 3, _CLE_).valeur());

	ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.text(", nom_propriete, ",", win_msg_Handle, ",", Texte, ",", Txt_Position_X, ",", Txt_Position_Y, ",", Txt_Size_X, ",", Txt_Size_Y, ")"), _CLE_, 3, 0, "");

	if (!msg_win_ico.vide())
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.icon(", nom_propriete, ",", win_msg_Handle, ",", ico_Position_X, ",", ico_Position_Y, ",", msg_win_ico, ")"), _CLE_, 3, 0, "");

	if (Type_Avertissement == 0)	// Normal (OK)
	{
		btn_Text = "Ok";
		btn_image = "BTN_GRA2.png";

		btn_Position_X = arrondi(btn_Position_X - static_cast<double>(btn_Size_X) / 2);

		// Creer le bouton
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.button(", nom_propriete, ",", win_msg_Handle, "," "ok" ",", btn_Text, ",", btn_Position_X, ",", btn_Position_Y, ",", btn_Size_X, ",", btn_Size_Y, ",", btn_image, ",", ev, ")"), _CLE_, 3, 0, "");
	}
	else if (Type_Avertissement == 1)	// INFORMATION
	{
		btn_Text = "Ok";
		btn_image = "BTN_GRA2.png";

		btn_Position_X = arrondi(btn_Position_X - static_cast<double>(btn_Size_X) / 2);

		// Creer le bouton
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.button(", nom_propriete, ",", win_msg_Handle, "," "ok" ",", btn_Text, ",", btn_Position_X, ",", btn_Position_Y, ",", btn_Size_X, ",", btn_Size_Y, ",", btn_image, ",", ev, ")"), _CLE_, 3, 0, "");
	}
	else if (Type_Avertissement == 2)	// QUESTION
	{
		if (en_francais())
			btn_Text = "Oui";
		else
			btn_Text = "Yes";
		btn_image = "BTN_GREN.PNG";

		btn_Position_X = btn_Position_X - btn_Size_X - 30;

		// Creer le bouton
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.button(", nom_propriete, ",", win_msg_Handle, "," "yes" ",", btn_Text, ",", btn_Position_X, ",", btn_Position_Y, ",", btn_Size_X, ",", btn_Size_Y, ",", btn_image, ",", ev, ")"), _CLE_, 3, 0, "");

		if (en_francais())
			btn_Text = "Non";
		else
			btn_Text = "No";
		btn_image = "BTN_RED.PNG";

		btn_Position_X = btn_Position_X + btn_Size_X + 30;

		// Creer le bouton
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.button(", nom_propriete, ",", win_msg_Handle, "," "no" ",", btn_Text, ",", btn_Position_X, ",", btn_Position_Y, ",", btn_Size_X, ",", btn_Size_Y, ",", btn_image, ",", ev, ")"), _CLE_, 3, 0, "");
	}
	else if (Type_Avertissement == 3)	// AVERTISSEMENT
	{
		btn_Text = "Ok";
		btn_image = "BTN_GRA2.png";

		btn_Position_X = arrondi(btn_Position_X - static_cast<double>(btn_Size_X) / 2);

		// Creer le bouton
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.button(", nom_propriete, ",", win_msg_Handle, "," "ok" ",", btn_Text, ",", btn_Position_X, ",", btn_Position_Y, ",", btn_Size_X, ",", btn_Size_Y, ",", btn_image, ",", ev, ")"), _CLE_, 3, 0, "");
	}
	else if (Type_Avertissement == 4)	// ERREUR
	{
		btn_Text = "Ok";
		btn_image = "BTN_GRA2.png";

		btn_Position_X = arrondi(btn_Position_X - static_cast<double>(btn_Size_X) / 2);

		// Creer le bouton
		ccp().CpcdosCP_SHELL(texte("/F:gui.msgbox.button(", nom_propriete, ",", win_msg_Handle, "," "ok" ",", btn_Text, ",", btn_Position_X, ",", btn_Position_Y, ",", btn_Size_X, ",", btn_Size_Y, ",", btn_image, ",", ev, ")"), _CLE_, 3, 0, "");
	}

	// DEBUG(" ****** MSGBOX FINIT !", CPCDOS_INSTANCE.DEBUG_INSTANCE.ECRAN, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)

	// Declare/ gui.msgbox.icon(window_handle, pos_x, pos_y, path) : LEVEL(4)
	// Declare/ gui.msgbox.text(window_name, window_handle, Message, pos_x, pos_y) : LEVEL(4)
	// Declare/ gui.msgbox.icon(window_name, window_handle, pos_x, pos_y, img_path) : LEVEL(4)
	// Declare/ gui.msgbox.button(window_name, window_handle, name, text, pos_x, pos_y, size_x, size_y, img_path, exe_event) : LEVEL(4)

	return 1;
}

int32_t THREAD_Screen_Video(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	int32_t Pos_X = 0;
	int32_t Pos_Y = 0;
	int32_t Presente = 0;
	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;
	double Temps_Dernier_Flip = 0;
	double Temps_Restant = 0;

	while (EN_VIE)
	{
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
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{
			{
				// ********* D E B U T  *********
				// 60 FPS = 1/60 = 0.016 sec
				// 30 FPS = 1/30 = 0.033 secondes
				// Limiter le rendu a ~60 FPS pour liberer le CPU
				if (fabs(chrono() - Temps_Dernier_Flip) >= 0.033)	// ABS : l'heure peut reculer
				{
					if (sci().INST_INIT_GUI.DEPLACEMENT <= 0 || sci().INST_INIT_GUI.REDIMENTIONNEMENT <= 0)
					{
						Presente = systeme().cpc_GetMouse(Pos_X, Pos_Y);
						sci().Blitter_Video(Pos_X, Pos_Y, Presente);
					}
					Temps_Dernier_Flip = chrono();
				}

				// ********* F I N  *********
			}
		}

		// Dormir jusqu'a la prochaine image
		Temps_Restant = 0.033 - fabs(chrono() - Temps_Dernier_Flip);
		if (Temps_Restant < 0.001)
			Temps_Restant = 0.001;
		ceder(arrondi_u(floor(Temps_Restant * 1000000)));
	}

	return noyau().__THREAD_OK;
}

void _SCI_Cpcdos_OSx__::Blitter_Video()
{
	if (sci().GUI_Exec && sci().GUI_Mode)
	{
		int32_t Pos_X = 0;
		int32_t Pos_Y = 0;
		int32_t Presente = 0;

		Presente = systeme().cpc_GetMouse(Pos_X, Pos_Y);
		sci().Blitter_Video(Pos_X, Pos_Y, Presente);
	}
}

void _SCI_Cpcdos_OSx__::Blitter_Video(int32_t Pos_X, int32_t Pos_Y, int32_t SourisPresente)
{
	entrer_section_critique();
	if (sci().GUI_Exec && sci().GUI_Mode)
	{
		// Choisir les curseurs a afficher
		int32_t ID_1 = 0;
		int32_t ID_2 = 0;
		int32_t X_1 = 0;
		int32_t Y_1 = 0;
		int32_t X_2 = 0;
		int32_t Y_2 = 0;
		void* Image_1 = nullptr;
		void* Image_2 = nullptr;

		if (SourisPresente == 0)
		{
			if (systeme().Memoire_MAP.Recuperer_BITMAP_PTR(systeme().CURSEUR_Resize_ID) != nullptr && sci().INST_INIT_GUI.GUI__FENETRE[Fenetre_FOCUS(0)].PROP_TYPE.Sizeable_ANGL_display)
			{
				// ** CURSEUR de resize en bas a droite de la fenetre **
				ID_1 = systeme().CURSEUR_Resize_ID;
				X_1 = Pos_X + 6 - systeme().CURSEUR_Resize_Siz_X;
				Y_1 = Pos_Y + 4 - systeme().CURSEUR_Resize_Siz_Y;
			}
			else
			{
				// *** CURSEUR CUSTOM ***
				if (!systeme().UseFB_Mouse)
				{
					ID_1 = systeme().CURSEUR_ID;
					X_1 = Pos_X;
					Y_1 = Pos_Y;
				}

				// *** CURSEUR DE CHARGEMENT ***
				if (systeme().CURSEUR_LOAD_AFFICHER_STACK > 0)
				{
					ID_2 = systeme().CURSEUR_LOAD_ID;
					X_2 = Pos_X + systeme().CURSEUR_LOAD_POS_X;
					Y_2 = Pos_Y + systeme().CURSEUR_LOAD_POS_Y;
				}
			}

			if (ID_1 > 0)
				Image_1 = systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ID_1);
			if (ID_2 > 0)
				Image_2 = systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ID_2);
		}

		// Copier de la page WORK a la page MAIN (l'ecran) ce qui a change
		if (cpc_ecran_debut(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN, sci().IMGUI_mode ? -1 : 0, Image_1, X_1, Y_1, Image_2, X_2, Y_2) != 0)
		{
			if (Image_1 != nullptr)
				systeme().Memoire_MAP.Dessiner_ecran(noyau()._PAGE_VIDEO_MAIN, ID_1, X_1, Y_1, true);
			if (Image_2 != nullptr)
				systeme().Memoire_MAP.Dessiner_ecran(noyau()._PAGE_VIDEO_MAIN, ID_2, X_2, Y_2, true);
			cpc_ecran_fin();
		}
	}
	sortir_section_critique();
}

int32_t THREAD__SCI(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	// ============= PUBLIC VARIABLES =============
	int32_t Ancien_X = 0;
	int32_t Ancien_Y = 0;
	int32_t Ancien_Clic = 0;
	int32_t Ancien_Scroll = 0;
	int32_t Pos_X = 0;
	int32_t Pos_Y = 0;
	int32_t Scroll_Weel = 0;
	int32_t TypeClic = 0;
	int32_t Clip = 0;
	int32_t Presente = 0;
	bool InkeyRecup = false;
	Chaine ToucheRecupere;

	// ============= PUBLIC VARIABLES =============

	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;

	while (EN_VIE)
	{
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
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{
			{
				// ********* D E B U T  *********

				// On recommence ici, 200 fois par seconde
				ceder(5000);

				// Fermer le processus GUI (Ce qui va fermer automatiquement tous les threads associes)
				if (!sci().GUI_Mode)
					noyau().Fermer_processus(thread_struct.PROC_ID);

				if (sci().INST_INIT_GUI.DEPLACEMENT > 0 && sci().INST_INIT_GUI.REDIMENTIONNEMENT > 0)
				{
					// Presente = GetMouse(Pos_X, Pos_Y)

					sci().Blitter_Video(Pos_X, Pos_Y, Presente);
				}

				Ancien_X = Pos_X;
				Ancien_Y = Pos_Y;
				Ancien_Clic = TypeClic;
				Ancien_Scroll = Scroll_Weel;

				if (InkeyRecup)
				{
					// CPCDOS_INSTANCE.SYSTEME_INSTANCE.Touche_Inkey = ""
					InkeyRecup = false;
					ToucheRecupere.vider();
				}

				// Si textebox focus
				if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBox)
				{
					if (sci().GUI_Exec && sci().GUI_Mode)
					{
						ToucheRecupere += lire_clavier();

						// Ah, c'est un caractere special!
						if (ToucheRecupere.cherche("\377") > 0)
						{
							if (ToucheRecupere.longueur() == 2)
							{
								uint32_t Taille_Texte = 0;

								uint32_t UserEdit_Pos = sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].PROP_TYPE.UserEdit_Pos;

								// Index raccourci du TextBox focus
								int32_t _TBIdx_ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
								bool IsConsole = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].PROP_TYPE.Console;
								uint32_t ConsoleInputStart = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_InputStart);

								// Detection de la touche MAJ pour la selection clavier
								bool IsShift = touche_enfoncee(0x2A) || touche_enfoncee(0x36);
								uint32_t PosAvantMouvement = UserEdit_Pos;
								bool IsArrowForSel = false;
								// Si pas de MAJ, effacer la selection en cours
								if (!IsShift)
								{
									sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Ancre = -1;
									sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Debut = -1;
									sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Fin = -1;
								}

								// Compater l'ensemble des caracteres speciaux

								if (ToucheRecupere == systeme().KEY_LEFT)
								{
									if (IsConsole)
									{
										if (UserEdit_Pos > ConsoleInputStart)
											UserEdit_Pos--;
									}
									else
									{
										if (UserEdit_Pos != 0)
											UserEdit_Pos--;
									}
								}
								if (ToucheRecupere == systeme().KEY_RIGHT)
									UserEdit_Pos++;
								if (ToucheRecupere == systeme().KEY_BEGIN)
								{
									if (IsConsole)
										UserEdit_Pos = ConsoleInputStart;
									else
										UserEdit_Pos = 0;
								}
								if (ToucheRecupere == systeme().KEY_END)
									UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].TEXTE.longueur());

								// Marquer les touches de navigation pour la mise a jour selection MAJ+fleche
								if (((ToucheRecupere == systeme().KEY_LEFT || ToucheRecupere == systeme().KEY_RIGHT) || ToucheRecupere == systeme().KEY_BEGIN) || ToucheRecupere == systeme().KEY_END)
									IsArrowForSel = true;

								if (ToucheRecupere == systeme().KEY_TOP)
								{
									if (IsConsole)
									{
										// Mode terminal : naviguer dans l'historique des commandes (vers le haut)
										int32_t HistCount_UP = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistCount;
										int32_t HistIdx_UP = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistIndex;

										if (HistCount_UP > 0)
										{
											// Sauvegarder la saisie courante si on commence la navigation
											if (HistIdx_UP == -1)
											{
												sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistTemp = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE.milieu(static_cast<int32_t>(ConsoleInputStart + 1));
												HistIdx_UP = HistCount_UP - 1;
											}
											else if (HistIdx_UP > 0)
												HistIdx_UP--;

											// Remplacer le texte de saisie par la commande historique
											sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE.gauche(static_cast<int32_t>(ConsoleInputStart)), sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_Historique[HistIdx_UP]);
											sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistIndex = HistIdx_UP;
											UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE.longueur());
										}
									}
									else
									{
										// Mode normal : deplacer le curseur vers le haut
										Chaine TEXTE(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE);
										Chaine Texte_Avant = TEXTE.milieu(1, static_cast<int32_t>(UserEdit_Pos));
										Chaine Texte_Apres = TEXTE.milieu(static_cast<int32_t>(UserEdit_Pos));
										int32_t NombreCRLF = noyau().compter_Caractere(Chaine(TEXTE), CRLF);
										int32_t NombreCR = noyau().compter_Caractere(Chaine(TEXTE), CR);
										int32_t NombreLF = noyau().compter_Caractere(Chaine(TEXTE), LF);

										Chaine TypeRetour;
										int32_t TypeRetourOct = 0;

										if (NombreCRLF > 0)
										{
											TypeRetour = CRLF;
											TypeRetourOct = 2;
										}
										else if (NombreLF > 0)
										{
											TypeRetour = LF;
											TypeRetourOct = 1;
										}
										else if (NombreCR > 0)
										{
											TypeRetour = CR;
											TypeRetourOct = 1;
										}
										else
										{
											TypeRetour.vider();
											TypeRetourOct = 0;
										}

										int32_t Pos_CRLF_Avant = Texte_Avant.cherche_fin(TypeRetour);
										if (Pos_CRLF_Avant < 1)
											Pos_CRLF_Avant = 0;

										int32_t PosCRLF_Apres = Texte_Apres.cherche(TypeRetour);
										if (PosCRLF_Apres < 1)
											PosCRLF_Apres = 0;

										UserEdit_Pos = UserEdit_Pos - static_cast<uint32_t>(PosCRLF_Apres + Pos_CRLF_Avant + TypeRetourOct);
										if (UserEdit_Pos > static_cast<uint32_t>(TEXTE.longueur()))
											UserEdit_Pos = static_cast<uint32_t>(TEXTE.longueur());
										if (UserEdit_Pos < 1)
											UserEdit_Pos = 0;

										// Fin IsConsole Else (KEY_TOP)
									}
								}
								if (ToucheRecupere == systeme().KEY_DOWN)
								{
									if (IsConsole)
									{
										// Mode terminal : naviguer dans l'historique des commandes (vers le bas)
										int32_t HistCount_DN = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistCount;
										int32_t HistIdx_DN = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistIndex;

										if (HistIdx_DN >= 0)
										{
											if (HistIdx_DN < HistCount_DN - 1)
											{
												HistIdx_DN++;
												// Remplacer par la commande suivante
												sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE.gauche(static_cast<int32_t>(ConsoleInputStart)), sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_Historique[HistIdx_DN]);
											}
											else
											{
												HistIdx_DN = -1;
												// Restaurer la saisie originale
												sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE.gauche(static_cast<int32_t>(ConsoleInputStart)), sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistTemp);
											}
											sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Terminal_HistIndex = HistIdx_DN;
											UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE.longueur());
										}
									}
									else
									{
										// Mode normal : deplacer le curseur vers le bas
										Chaine TEXTE(sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].TEXTE);
										Chaine Texte_Avant = TEXTE.milieu(1, static_cast<int32_t>(UserEdit_Pos));
										Chaine Texte_Apres = TEXTE.milieu(static_cast<int32_t>(UserEdit_Pos));
										int32_t NombreCRLF = noyau().compter_Caractere(Chaine(TEXTE), CRLF);
										int32_t NombreCR = noyau().compter_Caractere(Chaine(TEXTE), CR);
										int32_t NombreLF = noyau().compter_Caractere(Chaine(TEXTE), LF);

										Chaine TypeRetour;
										int32_t TypeRetourOct = 0;

										if (NombreCRLF > 0)
										{
											TypeRetour = CRLF;
											TypeRetourOct = 2;
										}
										else if (NombreLF > 0)
										{
											TypeRetour = LF;
											TypeRetourOct = 1;
										}
										else if (NombreCR > 0)
										{
											TypeRetour = CR;
											TypeRetourOct = 1;
										}
										else
										{
											TypeRetour.vider();
											TypeRetourOct = 0;
										}

										int32_t NombreCaractere_Avant = 0;
										int32_t NombreCaractere_Apres = 0;
										int32_t Pos_CRLF_Avant = Texte_Avant.cherche_fin(TypeRetour);
										if (Pos_CRLF_Avant == 0)
										{
											Pos_CRLF_Avant = static_cast<int32_t>(UserEdit_Pos);	// Y'a pas de CRLF donc on est au debut
											NombreCaractere_Avant = static_cast<int32_t>(UserEdit_Pos - static_cast<uint32_t>(TypeRetourOct) - 1);
										}
										else
										{
											Pos_CRLF_Avant += TypeRetourOct * 2;
											NombreCaractere_Avant = static_cast<int32_t>(static_cast<uint32_t>(abs(static_cast<int32_t>(UserEdit_Pos - static_cast<uint32_t>(Pos_CRLF_Avant)))));
										}

										int32_t PosCRLF_Apres = Texte_Apres.cherche(TypeRetour);

										if (PosCRLF_Apres > 0)	// Uniquement s'il y a un CRLF a la fin. Autrement on zappe!
										{
											NombreCaractere_Apres = PosCRLF_Apres;

											UserEdit_Pos = static_cast<uint32_t>(NombreCaractere_Avant + NombreCaractere_Apres + TypeRetourOct) + UserEdit_Pos;

											if (UserEdit_Pos > static_cast<uint32_t>(TEXTE.longueur()))
												UserEdit_Pos = static_cast<uint32_t>(TEXTE.longueur());
										}
										// Fin IsConsole Else (KEY_DOWN)
									}
								}

								// Touche SUPPR : effacer le caractere suivant le curseur
								if (ToucheRecupere == systeme().KEY_DEL)
								{
									// En mode console, ne pas supprimer dans la zone output
									if (!IsConsole || UserEdit_Pos >= ConsoleInputStart)
									{
										Chaine TEXTE_DEL(sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE);
										if (TEXTE_DEL.longueur() > static_cast<int32_t>(UserEdit_Pos))
											sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].TEXTE = texte(TEXTE_DEL.gauche(static_cast<int32_t>(UserEdit_Pos)), TEXTE_DEL.milieu(static_cast<int32_t>(UserEdit_Pos + 2)));
									}
								}

								// Mise a jour de la selection clavier (MAJ + fleche de navigation)
								if (IsShift && IsArrowForSel)
								{
									if (sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Ancre < 0)
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Ancre = static_cast<int32_t>(PosAvantMouvement);
									int32_t _Ancre_ = sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Ancre;
									if (static_cast<int32_t>(UserEdit_Pos) < _Ancre_)
									{
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Debut = static_cast<int32_t>(UserEdit_Pos);
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Fin = _Ancre_;
									}
									else if (static_cast<int32_t>(UserEdit_Pos) > _Ancre_)
									{
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Debut = _Ancre_;
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Fin = static_cast<int32_t>(UserEdit_Pos);
									}
									else
									{
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Debut = -1;
										sci().INST_INIT_GUI.GUI__TEXTBOX[_TBIdx_].Sel_Fin = -1;
									}
								}

								// Jamais supperieur +1 au texte
								Taille_Texte = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].TEXTE.longueur());
								if (UserEdit_Pos > Taille_Texte)
									UserEdit_Pos = Taille_Texte;

								// Positionner le curseur!
								sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].PROP_TYPE.UserEdit_Pos = UserEdit_Pos;
								sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].PROP_TYPE.Pos_User_New = true;
								sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].PROP_TYPE.Move_Keyb = true;

								// Mettre a jour graphiquement
								sci().IUG_Updater(sci().GUI_TYPE.TextBox, sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX, sci().INST_INIT_GUI.POSITION[1]);

								// Et on vide le buffer que ca ne se repete pas
								ToucheRecupere.vider();
								InkeyRecup = true;

								continue;
							}
							else
							{
							}
						}
					}
				}

				// Faire clignoter le textebox FOCUS
				if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBox)
				{
					bool EstDifferent = sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].Affiche_EditBar;

					// Switch entre TRUE et FALSE toutes les 500ms
					sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].Affiche_EditBar = noyau().TIMING_500MS;

					// Mettre a jour graphiquement SEULEMENT si l'etat a change
					if (EstDifferent != sci().INST_INIT_GUI.GUI__TEXTBOX[sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX].Affiche_EditBar)
						sci().IUG_Updater(sci().GUI_TYPE.TextBox, sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX, sci().INST_INIT_GUI.POSITION[1]);
				}

				// Y'a quelque chose dans le buffer du clavier
				if (!ToucheRecupere.vide())
				{
					InkeyRecup = true;

					// ** E V E N E M E N T S  S A N S   I N T E R A C T I O N S   D I R E C T S **

					bool Pret_Pour_Evenement = false;
					int32_t Index_Focus_OBJ = 0;
					double _CLE_OBJ_ = 0;

					Chaine Nom_Objet;
					Chaine Texte_Obj;
					Chaine Fichier_evenement;

					Chaine Evenement_A_Executer;

					// On est deja focus sur une picturebox
					if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.PictureBox)
					{
						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__PICTUREBOX[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__PICTUREBOX[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__PICTUREBOX[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__PICTUREBOX[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.Bouton)
					{
						// On est deja focus sur un bouton

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__BOUTON[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__BOUTON[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__BOUTON[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__BOUTON[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBlock)
					{
						// On est deja focus sur un Textebloc

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__TEXTBLOCK[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__TEXTBLOCK[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__TEXTBLOCK[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__TEXTBLOCK[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBox)
					{
						// TexteBox

						bool PasDeINKEY = false;

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Compatibilite
						// IF ToucheRecupere = CR Then ToucheRecupere = CRLF
						// IF ToucheRecupere = LF Then ToucheRecupere = CRLF

						// Le multi-ligne est desactive
						if (!sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Multi_Lignes)
						{
							if (ToucheRecupere == CR)
								PasDeINKEY = true;
							if (ToucheRecupere == LF)
								PasDeINKEY = true;
						}

						Chaine console_avant_ligne;

						if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Editable)
						{
							// Des qu'on tape au clavier, on affiche la barre
							sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Affiche_EditBar = true;

							Chaine Texte_Avant;
							Chaine Texte_Apres;

							if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.vide())
							{
								Texte_Avant.vider();
								Texte_Apres.vider();
							}
							else
							{
								// On decoupe le texte selon la position du curseur utilisateur
								Texte_Avant = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.milieu(1, static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos));
								Texte_Apres = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.milieu(static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos + 1));
							}

							// Touche BackSpace on supprime le caractere AVANT la position du curseur
							if (ToucheRecupere == TOUCHE_BACK)
							{
								// Effacer + deplacer le curseur uniquement si y'a du texte..  ogique
								// En mode console, proteger la zone output
								uint32_t ConsProtect_BS = 0;
								if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Console)
									ConsProtect_BS = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_InputStart);

								if (!Texte_Avant.vide() && sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos > ConsProtect_BS)
								{
									Texte_Avant = Texte_Avant.milieu(1, Texte_Avant.longueur() - 1);
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos--;
								}
							}
							else if (ToucheRecupere == TOUCHE_SUPPR)
							{
								// Touche SUPPR on supprime le caractere APRES la position du curseur

								// Effacer (ne pas deplacer le curseur) uniquement si y'a du texte.. logique encore une fois
								// En mode console, proteger la zone output
								uint32_t ConsProtect_DEL = 0;
								if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Console)
									ConsProtect_DEL = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_InputStart);
								if (!Texte_Apres.vide() && sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos >= ConsProtect_DEL)
									Texte_Apres = Texte_Apres.milieu(2, Texte_Apres.longueur());
							}
							else
							{
								if (!PasDeINKEY)	// Si la touche ENTRE n'est PAS pressee et qu'on est en multi/mono ligne
								{
									// En mode console, forcer le curseur a la fin si on est dans la zone output
									if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Console)
									{
										uint32_t ConsInputStart_Ins = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_InputStart);
										if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos < ConsInputStart_Ins)
										{
											// Deplacer le curseur a la fin du texte
											sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.longueur());
											Texte_Avant = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE;
											Texte_Apres.vider();
										}
									}
									// Ajouter la touche pressee !
									Texte_Avant += ToucheRecupere;
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos++;
								}
							}

							// Et on assemble les deux parties
							sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE = texte(Texte_Avant, Texte_Apres);

							console_avant_ligne = Texte_Avant;

							// Actualiser l'affichage du textebox
							sci().IUG_Updater(sci().GUI_TYPE.TextBox, Index_Focus_OBJ, sci().INST_INIT_GUI.POSITION[1]);
						}

						// Si oui on recupere le nom de l'objet et sa cle numerique
						Nom_Objet = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Identification_Objet.Nom;
						_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Identification_Objet._CLE_;
						Texte_Obj = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE;

						// Si on est en mode CONSOLE GRAPHIQUE
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.Console)
						{
							bool touche_entre = false;
							if (ToucheRecupere == CR)
								touche_entre = true;
							if (ToucheRecupere == LF)
								touche_entre = true;
							if (ToucheRecupere == CRLF)
								touche_entre = true;

							// ' L'utilisateur presse la touche ENTRER
							if (touche_entre)
							{
								Chaine ligne_exec;

								// Mode CONSOLE : extraction depuis Terminal_InputStart
								int32_t TIS = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_InputStart;
								ligne_exec = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.milieu(TIS + 1);
								// Retirer le retour chariot final si present
								while (ligne_exec.code(ligne_exec.longueur()) == 13 || ligne_exec.code(ligne_exec.longueur()) == 10)
									ligne_exec = ligne_exec.gauche(ligne_exec.longueur() - 1);

								if (ligne_exec.longueur() > 0)
								{
									// Sauvegarder dans l'historique
									int32_t HC = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_HistCount;
									// Decaler l'historique si plein (50 max)
									if (HC >= 50)
									{
										for (int32_t _hi_ = 0; _hi_ <= 48; _hi_++)
											sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_Historique[_hi_] = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_Historique[_hi_ + 1];
										HC = 49;
									}
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_Historique[HC] = ligne_exec;
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_HistCount = HC + 1;
									// Reset navigation historique
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_HistIndex = -1;
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_HistTemp.vider();

									// ' Et on execute la ligne recuperee
									ccp().CpcdosCP_SHELL(Chaine(ligne_exec), _CLE_OBJ_, 2, 330, texte("#GUI_TXTBOX:", Index_Focus_OBJ));

									// S'assurer que la sortie se termine par un retour a la ligne pour que le prompt soit sur une nouvelle ligne
									Chaine _txt_apres(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE);
									if (_txt_apres.longueur() > 0)
									{
										int32_t _dernier = _txt_apres.droite(1).code();
										if (_dernier != 13 && _dernier != 10)
											sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE += CRLF;
									}

									// Mettre a jour la position du curseur a la fin du texte
									sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.longueur());
								}

								// Toujours mettre a jour InputStart (meme si commande vide)
								sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Terminal_InputStart = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.longueur();
								sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.longueur());
							}
						}

						// Auto-scroll : s'assurer que le curseur est visible dans le TextBox
						{
							int32_t _as_line_h = 8;
							if (systeme().font_manager.is_loaded)
							{
								if (systeme().font_manager.enable)
								{
									Chaine _asfn(systeme().font_manager.general_font);
									int32_t _asfn_idx = -1;
									int32_t _asfs_idx = 8;
									systeme().font_check_array(_asfs_idx, Chaine(_asfn), _asfn_idx);
									if (_asfn_idx >= 0)
										_as_line_h = systeme().font_manager.font_pos[_asfn_idx][_asfs_idx].size_y;
								}
							}
							// Compter le nombre de CRLF avant le curseur pour determiner la ligne courante
							int32_t _as_UserPos = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].PROP_TYPE.UserEdit_Pos);
							Chaine _as_TexteAvant = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].TEXTE.milieu(1, _as_UserPos);
							int32_t _as_NbLignes = noyau().compter_Caractere(Chaine(_as_TexteAvant), CRLF);
							if (_as_NbLignes <= 0)
								_as_NbLignes = noyau().compter_Caractere(Chaine(_as_TexteAvant), LF);
							if (_as_NbLignes <= 0)
								_as_NbLignes = noyau().compter_Caractere(Chaine(_as_TexteAvant), CR);
							if (_as_NbLignes < 0)
								_as_NbLignes = 0;
							// Position pixel du curseur (relative au debut du texte)
							int32_t _as_CursorY = _as_NbLignes * _as_line_h;
							int32_t _as_SizY = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].SIZ_Y;
							int32_t _as_ScrollY = sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Scroll_Y;
							// Si le curseur est en dessous de la zone visible, scroller vers le bas
							if (_as_CursorY + _as_line_h + 5 > _as_ScrollY + _as_SizY)
								sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Scroll_Y = _as_CursorY + _as_line_h + 5 - _as_SizY;
							// Si le curseur est au dessus de la zone visible, scroller vers le haut
							if (_as_CursorY < _as_ScrollY)
								sci().INST_INIT_GUI.GUI__TEXTBOX[Index_Focus_OBJ].Scroll_Y = _as_CursorY;
						}

						if (!Fichier_evenement.vide())
						{
							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.ProgressBar)
					{
						// Progressbar

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__PROGRESSBAR[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__PROGRESSBAR[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__PROGRESSBAR[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__PROGRESSBAR[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.Checkbox)
					{
						// Checkbox

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__CHECKBOX[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__CHECKBOX[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__CHECKBOX[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__CHECKBOX[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.Explorer)
					{
						// On est deja focus sur un explorer

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__EXPLORER[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__EXPLORER[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__EXPLORER[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__EXPLORER[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.Listbox)
					{
						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__LISTBOX[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__LISTBOX[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__LISTBOX[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__LISTBOX[Index_Focus_OBJ].TEXTE;

							// Go !
							Pret_Pour_Evenement = true;
						}
					}
					else if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.Fenetre)
					{
						// Autrement si on est focus uniquement sur une fenetre

						// Recuperer l'index et le fichier evenement
						Index_Focus_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
						Fichier_evenement = sci().INST_INIT_GUI.GUI__FENETRE[Index_Focus_OBJ].PROP_TYPE.Fichier_evenement;

						// Verifier s'il y a un ficheir evenement
						if (!Fichier_evenement.vide())
						{
							// Si oui on recupere le nom de l'objet et sa cle numerique
							Nom_Objet = sci().INST_INIT_GUI.GUI__FENETRE[Index_Focus_OBJ].Identification_Objet.Nom;
							_CLE_OBJ_ = sci().INST_INIT_GUI.GUI__FENETRE[Index_Focus_OBJ].Identification_Objet._CLE_;
							Texte_Obj = sci().INST_INIT_GUI.GUI__FENETRE[Index_Focus_OBJ].TITRE;
							// Go !
							Pret_Pour_Evenement = true;
						}
					}

					// Si un evenement est pret a etre execute, alors on l'execute!
					if (Pret_Pour_Evenement)
					{
						Chaine Retour_str;
						// Si c'est la touche ENTRER
						if ((ToucheRecupere == CRLF || ToucheRecupere == CR) || ToucheRecupere == LF)
						{
							Evenement_A_Executer = "KeyEnter";
							if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "(1)")) <= 0)
							{
								if (debogage())
									journal(en_francais()
										? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'.")
										: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

								// Enlever le CR/LF a la fin
								Texte_Obj = Texte_Obj.milieu(1, Texte_Obj.longueur() - ToucheRecupere.longueur());

								if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "(", Texte_Obj, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
								{
									sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "(1);");
									if (debogage())
										journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
								}

								if (debogage())
									journal(en_francais()
										? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'.")
										: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
								// black list?
							}
							// CRLF
						}

						Evenement_A_Executer = "KeyPress";
						if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "()")) <= 0)
						{
							if (debogage())
								journal(en_francais()
									? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
									: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

							if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "(", ToucheRecupere, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
							{
								sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "();");
								if (debogage())
									journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
							}

							if (debogage())
								journal(en_francais()
									? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
									: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
							// black list?
						}

						if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "(1)")) <= 0)
						{
							if (debogage())
								journal(en_francais()
									? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'.")
									: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
							if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
							{
								sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "(1);");
								if (debogage())
									journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":", Evenement_A_Executer, "(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
							}

							if (debogage())
								journal(en_francais()
									? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'.")
									: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
							// Black list?
						}
					}
				}

				Presente = systeme().cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, Clip);

				// Si le clic est a zero on l'annule
				if (sci().CLIC_PRESS_TITLE)
				{
					if (TypeClic == 0)
						sci().CLIC_PRESS_TITLE = false;
				}

				if (Presente != 0)
				{
					Chaine Message_erreur = ERRAVT("ERR_060", 0);
					journal(texte("[SCI] ", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);
				}
				else
				{
					// Si un bouton de la souris est bien presse!
					if ((TypeClic == 1 || TypeClic == 2) || TypeClic == 4)
					{
						// Si la fenetre n'est pas en etat de deplacement
						if (sci().INST_INIT_GUI.DEPLACEMENT == 0 && sci().INST_INIT_GUI.REDIMENTIONNEMENT == 0)
						{
							if (TypeClic == 2)	// DESACTIVATED
							{
								sci().Interaction_SOURIS_FENETRE(Pos_X, Pos_Y, TypeClic);
							}
							else
							{
								sci().Interaction_SOURIS_FENETRE(Pos_X, Pos_Y, TypeClic);

								// Si la fenetre clic droit n'est pas focus on ferme!
								if (sci().ContextMenu_WinIndex > 0)
								{
									if (sci().Fenetre_FOCUS(0) != sci().ContextMenu_WinIndex)
									{
										if (sci().ContextMenu_IsOpen)
											sci().fermer_ContextMenu();

										sci().ContextMenu_IsOpen = false;
									}
								}
							}
						}
						else
						{
							// Si la souris a bouge
							if (sci().A_POS_X != Pos_X || sci().A_POS_Y != Pos_Y)
							{
								ecran_verrouiller();
								// On stock les anciennes positions de la souris
								sci().A_POS_X = Pos_X;
								sci().A_POS_Y = Pos_Y;

								if (sci().INST_INIT_GUI.REDIMENTIONNEMENT == 0)
								{
									// Actualiser le fond
									sci().ActualiserGUI(3, sci().INST_INIT_GUI.DEPLACEMENT);
								}
								else
								{
									// Actualiser le fond
									sci().ActualiserGUI(3, sci().INST_INIT_GUI.REDIMENTIONNEMENT);
								}

								// Ne pas deplacer !
								if (sci().INST_INIT_GUI.REDIMENTIONNEMENT == 0)
								{
									// Deplacer la fenetre relatif a la position d'origine et de la souris
									sci().DeplacerFenetre_TO_POS(Pos_X - sci().INST_INIT_GUI.RELATIF_X, Pos_Y - sci().INST_INIT_GUI.RELATIF_Y);
								}
								else
									sci().DeplacerFenetre_TO_SIZE(Pos_X - sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.REDIMENTIONNEMENT].POS_X, Pos_Y - sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.REDIMENTIONNEMENT].POS_Y);

								ecran_deverrouiller();
								// doevents(0) ' 1 millisecondes
								sci().Blitter_Video(Pos_X, Pos_Y, Presente);
							}
							// Autrement on fait rien
						}
					}
					else
					{
						// Relachement : remettre l'etat initial du textbox pour le prochain clic
						if (sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBox)
						{
							int32_t Index_TB_Focus = sci().INST_INIT_GUI.GUI__FENETRE[sci().INST_INIT_GUI.POSITION[1]].OBJET_FOCUS_INDEX;
							sci().INST_INIT_GUI.GUI__TEXTBOX[Index_TB_Focus].PROP_TYPE.Pression = false;
							sci().INST_INIT_GUI.GUI__TEXTBOX[Index_TB_Focus].Sel_Ancre = -1;	// Plus d'ancre de selection apres relachement
						}
						if (sci().INST_INIT_GUI.DEPLACEMENT > 0 || sci().INST_INIT_GUI.REDIMENTIONNEMENT > 0)
						{
							ecran_verrouiller();
							// Si la fenetre etait en deplacement
							ecran_basculer(3, 2);

							int32_t var_redimentionnement = sci().INST_INIT_GUI.REDIMENTIONNEMENT;

							sci().INST_INIT_GUI.DEPLACEMENT = 0;
							sci().INST_INIT_GUI.REDIMENTIONNEMENT = 0;
							sci().ActualiserGUI(0, 0);

							sci().INST_INIT_GUI.RELATIF_X = 0;
							sci().INST_INIT_GUI.RELATIF_Y = 0;

							ecran_deverrouiller();

							// Executer l'evenement du ResizeEnd
							if (var_redimentionnement > 0)
								sci().Sizing_window_ending(var_redimentionnement);
						}
						else if (sci().INST_INIT_GUI.DEPLACEMENT <= 0 || sci().INST_INIT_GUI.REDIMENTIONNEMENT <= 0)
						{
							// doevents(0) ' 1 millisecondes
							// Si la fenetre est pas en deplacement mais les positions changes

							// Ici ou les principales interactions utilisateur graphiques se font !
							if (((Ancien_X != Pos_X || Ancien_Y != Pos_Y) || Ancien_Clic != TypeClic) || Ancien_Scroll != Scroll_Weel)
								sci().Interaction_SOURIS_FENETRE(Pos_X, Pos_Y, TypeClic);

							// --- Scroll molette pour TextBox ---
							if (Ancien_Scroll != Scroll_Weel)
							{
								int32_t _sw_FenIdx = sci().INST_INIT_GUI.POSITION[1];
								if (sci().INST_INIT_GUI.GUI__FENETRE[_sw_FenIdx].OBJET_FOCUS_TYPE == sci().GUI_TYPE.TextBox)
								{
									int32_t _sw_TBIdx = sci().INST_INIT_GUI.GUI__FENETRE[_sw_FenIdx].OBJET_FOCUS_INDEX;
									int32_t _sw_delta = Ancien_Scroll - Scroll_Weel;
									// Hauteur de ligne depuis le font manager
									int32_t _sw_line_h = 8;
									Chaine _sw_Nom_Police(systeme().font_manager.general_font);
									int32_t _sw_Index_Police = -1;
									int32_t _sw_Taille_Police = 8;
									systeme().font_check_array(_sw_Taille_Police, Chaine(_sw_Nom_Police), _sw_Index_Police);
									if (_sw_Index_Police >= 0)
										_sw_line_h = systeme().font_manager.font_pos[_sw_Index_Police][_sw_Taille_Police].size_y;
									if (_sw_line_h < 1)
										_sw_line_h = 8;
									// Appliquer le delta : 3 lignes par cran de molette
									sci().INST_INIT_GUI.GUI__TEXTBOX[_sw_TBIdx].Scroll_Y += _sw_delta * _sw_line_h * 3;
									// Clamper a 0 minimum
									if (sci().INST_INIT_GUI.GUI__TEXTBOX[_sw_TBIdx].Scroll_Y < 0)
										sci().INST_INIT_GUI.GUI__TEXTBOX[_sw_TBIdx].Scroll_Y = 0;
								}
							}
						}

						int32_t _index_ = sci().INST_INIT_GUI.POSITION[1];
						// Si le curseur est en bas a droite
						sci().INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Sizeable_ANGL_display = false;
						if (sci().INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Sizeable_ANGL)
						{
							int32_t Cur_Pos_X = 0;
							int32_t Cur_Pos_Y = 0;
							int32_t Cur_Molette = 0;
							int32_t Cur_Clic = 0;
							int32_t Cur_Clip = 0;

							systeme().cpc_GetMouse(Cur_Pos_X, Cur_Pos_Y, Cur_Molette, Cur_Clic, Cur_Clip);

							if (Cur_Pos_X >= sci().INST_INIT_GUI.GUI__FENETRE[_index_].POS_X + sci().INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_X - 40 && Cur_Pos_X < sci().INST_INIT_GUI.GUI__FENETRE[_index_].POS_X + sci().INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_X)
							{
								if (Cur_Pos_Y > sci().INST_INIT_GUI.GUI__FENETRE[_index_].POS_Y + sci().INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_Y - 40 && Cur_Pos_Y < sci().INST_INIT_GUI.GUI__FENETRE[_index_].POS_Y + sci().INST_INIT_GUI.GUI__FENETRE[_index_].SIZ_Y)
									sci().INST_INIT_GUI.GUI__FENETRE[_index_].PROP_TYPE.Sizeable_ANGL_display = true;
							}
						}
					}
				}

				// ********* F I N  *********
			}
		}
	}

	return noyau().__THREAD_OK;
}

int32_t THREAD_RefreshGUI_Elements(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;

	uint32_t Compteur = 0;

	uint32_t _OSID = thread_struct.OS_ID;

	while (EN_VIE)
	{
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
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{
			Compteur++;

			{
				// ********* D E B U T  *********
				int32_t Elements_Trouves = 0;
				int32_t Index_window = 0;
				if (sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBLOCK > 0)
				{
					// Actualiser toutes les TextBlock
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_TEXTBLOCK; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Index_FNT_PARENT;
								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].THREAD_OK = 1;
									sci().Creer_TextBlock(_INDEX_, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBLOCK)
										break;
								}
							}
						}
					}
				}

				Elements_Trouves = 0;

				if (sci().INST_INIT_GUI.RefreshGUI_Elements_PROGRESSBAR > 0)
				{
					// Actualiser tous les progressbar
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_PROGRESSBAR; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Index_FNT_PARENT;

								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].THREAD_OK = 1;
									sci().Creer_ProgressBar(_INDEX_, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_PROGRESSBAR)
										break;
								}
							}
						}
					}
				}

				Elements_Trouves = 0;

				if (sci().INST_INIT_GUI.RefreshGUI_Elements_BOUTON > 0)
				{
					// Actualiser tous les bouton
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_BOUTON; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Index_FNT_PARENT;

								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].THREAD_OK = 1;
									sci().Creer_Bouton(_INDEX_, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_BOUTON)
										break;
								}
							}
						}
					}
				}

				Elements_Trouves = 0;

				if (sci().INST_INIT_GUI.RefreshGUI_Elements_CHECKBOX > 0)
				{
					// Actualiser tous checkbox
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_CHECKBOX; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Index_FNT_PARENT;
								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].THREAD_OK = 1;
									sci().Creer_CheckBox(_INDEX_, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_CHECKBOX)
										break;
								}
							}
						}
					}
				}

				Elements_Trouves = 0;

				if (sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBOX > 0)
				{
					// Actualiser tous les textbox
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_TEXTBOX; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Index_FNT_PARENT;
								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].THREAD_OK = 1;

									sci().Creer_TextBox(_INDEX_, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBOX)
										break;
								}
							}
						}
					}
				}

				Elements_Trouves = 0;

				if (sci().INST_INIT_GUI.RefreshGUI_Elements_EXPLORER > 0)
				{
					// Actualiser tous les explorer
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_EXPLORER; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Index_FNT_PARENT;
								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_].THREAD_OK = 1;
									sci().Creer_Explorer(_INDEX_, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_EXPLORER)
										break;
								}
							}
						}
					}
				}

				if (sci().INST_INIT_GUI.RefreshGUI_Elements_LISTBOX > 0)
				{
					// Actualiser tous les LISTBOX
					for (int32_t _INDEX_ = 0; _INDEX_ <= noyau()._MAX_GUI_LISTBOX; _INDEX_++)
					{
						if (static_cast<uint32_t>(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.OS_id) == _OSID)
						{
							if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IUG_UPDATER > 0)
							{
								// Recuperer l'index de la fenetre
								Index_window = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Index_FNT_PARENT;
								if (!sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[Index_window].PROP_TYPE.Reduit)
								{
									sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_].THREAD_OK = 1;
									sci().Creer_ListBox(_INDEX_, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Index_FNT_PARENT);
									Elements_Trouves++;
									if (Elements_Trouves >= sci().INST_INIT_GUI.RefreshGUI_Elements_LISTBOX)
										break;
								}
							}
						}
					}
				}

				// ********* F I N  *********
			}
		}

		ceder(100000);	// 100 ms
	}

	return noyau().__THREAD_OK;
}

int32_t THREAD_IUG_PICTUREBOX(_STRUCT_THREAD_Cpcdos_OSx__& /*thread_struct*/)
{
	// ============= PUBLIC VARIABLES =============

	// ============= PUBLIC VARIABLES =============

	ceder(1000);

	entrer_section_critique();

	// Si l'updater est demandee et que le thread n'a pas ete lance
	for (int32_t Boucle_Picturebox = 1; Boucle_Picturebox <= noyau()._MAX_GUI_PICTUREBOX; Boucle_Picturebox++)
	{
		// doevents(100)

		if (sci().INST_INIT_GUI.GUI__PICTUREBOX[Boucle_Picturebox].IUG_UPDATER > 0)
		{
			if (sci().INST_INIT_GUI.GUI__PICTUREBOX[Boucle_Picturebox].THREAD_OK == 0)
			{
				// On sait que le thread n'a pas ete lance, donc on cherche le PID de la fenetre parent
				for (int32_t _INDEX_PID_ = 1; _INDEX_PID_ <= noyau()._MAX_GUI_FENETRE; _INDEX_PID_++)
				{
					if (sci().INST_INIT_GUI.GUI__PICTUREBOX[Boucle_Picturebox].Identification_Objet.Handle_PARENT == sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Handle)
					{
						if (!sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].PROP_TYPE.Reduit)
						{
							int32_t ID_Bitmap = sci().INST_INIT_GUI.GUI__PICTUREBOX[Boucle_Picturebox].IMG_ID;
							// On indique dans l'instance que le thread est bien en cours!
							sci().INST_INIT_GUI.GUI__PICTUREBOX[Boucle_Picturebox].THREAD_OK = 1;

							systeme().Memoire_MAP.Actu_Bitmap_TYPE[ID_Bitmap] = sci().GUI_TYPE.PictureBox;
							systeme().Memoire_MAP.Actu_Bitmap_PID[ID_Bitmap] = _INDEX_PID_;
							systeme().Memoire_MAP.Actu_Bitmap_Index[ID_Bitmap] = Boucle_Picturebox;
						}

						sortir_section_critique();
						return noyau().__THREAD_OK;
					}
				}
			}
		}
	}

	sortir_section_critique();

	return noyau().__THREAD_OK;
}

Chaine _SCI_Cpcdos_OSx__::IMG_Recuperer_Taille_XY(void*& Source)
{
	// Cette fonction permet de recuperer la taille en pixel d'un bitmap
	// du type hhhhXllll
	// Source	= Image source
	// Retourne Taille en px
	// "0" si probleme

	const InfosImage i = image_infos(Source);
	return i.pixels != nullptr ? texte(i.largeur, "X", i.hauteur) : texte("0");
}

int32_t _SCI_Cpcdos_OSx__::IMG_Recuperer_Taille_X(void*& Source)
{
	// Cette fonction permet de recuperer la taille en pixel d'un bitmap
	// Source	= Image source
	// Retourne Taille px en en X
	// "0" si probleme

	return image_infos(Source).largeur;
}

int32_t _SCI_Cpcdos_OSx__::IMG_Recuperer_Taille_Y(void*& Source)
{
	// Cette fonction permet de recuperer la taille en pixel d'un bitmap
	// du type hhhhXllll
	// Source	= Image source
	// Retourne Taille px en Y
	// "0" si probleme

	return image_infos(Source).hauteur;
}

int32_t _SCI_Cpcdos_OSx__::IMG_Recuperer_bpp(void*& /*Source*/)
{
	// Cette fonction permet de recuperer le bpp d'un bitmap
	// du type hhhhXllll
	// Source	= Image source
	// Retourne (8, 16, 21, 32) bits
	// 0 si probleme

	// IMG_Recuperer_bpp = val(Info_Affichage("0x02"))
	return systeme().get_BitsparPixels();
}

// Function _SCI_Cpcdos_OSx__.IMG_Changer_taille(byval Source as any ptr, Nouveau_X as integer, Nouveau_Y as integer) as any ptr

void* _SCI_Cpcdos_OSx__::IMG_Changer_taille(void*& Source, void*& Destination, int32_t Nouveau_X, int32_t Nouveau_Y, bool RegenBitmap)
{
	// Cette fonction permet de re-tailler la taille des images sans anti-alliasing
	// Source			= Image source
	// Nouveau_X		= Nouvelle taille en X
	// Nouveau_Y		= Nouvelle taille en Y
	// Retourne l'image, nullptr si la source n'est pas valide

	if (image_infos(Source).pixels == nullptr)
		return nullptr;

	entrer_section_critique();

	if (RegenBitmap)
		Destination = image_creer(Nouveau_X, Nouveau_Y, rvba(0, 0, 0, 0), systeme().get_BitsparPixels(true));

	image_retailler(Source, Destination, Nouveau_X, Nouveau_Y);

	sortir_section_critique();
	return Destination;
}

bool _SCI_Cpcdos_OSx__::FILE_FORMAT_load_icons()	// ID : 11111
{
	// Cette fonction permet de charger les icones graphiques des formats de fichiers :)
	// Bien qu'il soit evident qu'il faut que la commande SYS/ /fileformat-update soit execut�e

	journal(selon_langue("[SCI] FILE_FORMAT_load_icons() Chargement des icones graphiques.", "[SCI] FILE_FORMAT_load_icons() Loading graphic icon file."), dbg().Couleur_Action, DATE | OBLIGATOIRE);

	// Ne pas load si la GUI n'est pas en route
	if (!sci().GUI_Mode)
	{
		journal(selon_langue("[SCI] FILE_FORMAT_load_icons() Impossible de charger les icones. Veuillez utiliser cette fonction depuis une interface graphique.'", "[SCI] FILE_FORMAT_load_icons() Unable to load icons. Please use this function from GUI."), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
		return false;
	}

	// Uniquement s'il y a deja des formats
	if (noyau().FORMAT_nombre > 0)
	{
		for (int32_t boucle = 0; boucle <= sci().FORMAT_MAX; boucle++)
		{
			journal(texte("[SCI] FILE_FORMAT_load_icons() [", boucle, "] '", noyau().FORMAT_Icones_min[boucle], "' & '", noyau().FORMAT_Icones_max[boucle], " ... "), dbg().Couleur_Action, DATE);

			// Charger les grosses icones
			if (noyau().FORMAT_Icones_max[boucle] != "NULL")
				sci().FORMAT_file_icon_MAX_ID[boucle] = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(noyau().FORMAT_Icones_max[boucle]), sci().icon_ID);

			// Charger les petites icones
			if (noyau().FORMAT_Icones_min[boucle] != "NULL")
				sci().FORMAT_file_icon_MIN_ID[boucle] = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(noyau().FORMAT_Icones_min[boucle]), sci().icon_ID);
		}

		journal(selon_langue("[SCI] FILE_FORMAT_load_icons() Termine!", "[SCI] FILE_FORMAT_load_icons() Finished!"), dbg().Couleur_VALIDATION, DATE | OBLIGATOIRE);
		return true;
	}
	else
	{
		journal(selon_langue("[SCI] FILE_FORMAT_load_icons() Impossible de charger les icones. Veuillez mettre a jour la liste 'sys/ /fileformat-update'", "[SCI] FILE_FORMAT_load_icons() Unable to load icons. Please update list 'sys/ /fileformat-update'"), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
		return false;
	}
}
