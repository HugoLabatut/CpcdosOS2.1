#include <memory>

#include "noyau.h"

int32_t _SCI_Cpcdos_OSx__::Creer_TextBlock(int32_t _index_, int32_t _INDEX_PID_)
{
	journal(texte("[SCI] Creer_TextBlock() IND:", _index_, " [0x", Chaine::hexa(_CLE_), "] '", INST_INIT_GUI.GUI__TEXTBLOCK[_index_].Identification_Objet.Nom, "' --> window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Identification_Objet.Nom, "'"), dbg().Couleur_Action, DATE, RetourVAR.texte());

	if (GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[SCI] Creer_TextBlock() Creation du textebloc en cours ...", "[SCI] Creer_TextBlock() Graphic textblock creation in progress ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		if (!INST_INIT_GUI.GUI__TEXTBLOCK[_index_].Initialisation_OK)
		{
			// Premiere initialisation
			INST_INIT_GUI.GUI__TEXTBLOCK[_index_].Initialisation_OK = true;

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Premiere initialisation")
					: texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] First initialization ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Incrementer le nombre d'objets present dans la fenetre parent
			INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Nombre_OBJETS++;

			// Chercher un emplacement libre pour stocker le numero d'index correspondant a l'objet
			// pour la restitution graphique des objets dans l'ordre de la creation
			for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			{
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free].vide())
				{
					INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].Ordre_OBJETS[index_free] = texte("TEXTBLOCK:", _index_);
					break;
				}
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Proprietes deja initialises")
					: texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Properties already initialised"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}

		if (debogage())
			journal(en_francais()
				? texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Recuperation des donnees d'instances depuis la memoire SCI...")
				: texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Getting instance data from SCI memory ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

		int32_t Pos_Fenetre_X = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_X;
		int32_t Pos_Fenetre_Y = INST_INIT_GUI.GUI__FENETRE[_INDEX_PID_].POS_Y;	// + this.INST_INIT_GUI.GUI__FENETRE(_INDEX_PID_).SIZ_TITRE

		Chaine Texte = noyau().remplacer_Variable_DYN(Chaine(INST_INIT_GUI.GUI__TEXTBLOCK[_index_].TEXTE), _CLE_, Chaine(RetourVAR));

		int32_t Pos_X = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].POS_X + Pos_Fenetre_X;

		int32_t Pos_Y = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].POS_Y + Pos_Fenetre_Y;

		int32_t Siz_X = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].SIZ_X;
		int32_t Siz_Y = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].SIZ_Y;

		int32_t AutoSizeIMG = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.AutoSizeIMG;

		int32_t Couleur_FOND_R = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Couleur_CTN_R;
		int32_t Couleur_FOND_V = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Couleur_CTN_V;
		int32_t Couleur_FOND_B = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Couleur_CTN_B;

		int32_t Couleur_FNT_R = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Couleur_FNT_R;
		int32_t Couleur_FNT_V = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Couleur_FNT_V;
		int32_t Couleur_FNT_B = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Couleur_FNT_B;

		int32_t BORDURE = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Bordure;
		int32_t Fond_Couleur = INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.Fond_Couleur ? -1 : 0;

		// Nombre de retour chariot
		int32_t NombreCRLF = noyau().compter_Caractere(Chaine(Texte), CRLF);
		int32_t NombreCR = noyau().compter_Caractere(Chaine(Texte), CR);
		int32_t NombreLF = noyau().compter_Caractere(Chaine(Texte), LF);

		// Generer les proprietes par defaut d'un menu contextuel d'un objet graphique
		sci().generer_ContextMenu_properties(sci().GUI_TYPE.TextBlock, _index_, INST_INIT_GUI.GUI__TEXTBLOCK[_index_].PROP_TYPE.OBJ_context_menu);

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
				TableauLignes[Boucle_texte] = Texte.milieu(PositionDebut, PositionFin - 1 - PositionDebut);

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
					? texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Aucune modification de la taille du textebloc(", Siz_X, "x", Siz_Y, ")")
					: texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] No modifications about size of textbloc(", Siz_X, "x", Siz_Y, ")"), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}
		else if (AutoSizeIMG == 1)
		{
			// Dimentions du textebloc = dimentions du texte

			// Si le CRLF est present
			if (NombreCRLF > 0)
				Siz_Y = 8 + NombreCRLF * 8;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
			else if (NombreLF > 0)
				Siz_Y = 8 + NombreLF * 8;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
			else if (NombreCR > 0)
				Siz_Y = 8 + NombreCR * 8;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
			else
				Siz_Y = 4 + 8;	// Aucun retour chariot, donc juste la taille Y du caractere ASCII (Et UTF8 a revoir!)

			Siz_Y = Siz_Y + 8;

			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(en_francais()
					? texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Ajustation du textebloc selon les dimentions de l'image source de ", Siz_X, "x", Siz_Y)
					: texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] textblock ajusting according source image dimensions ", Siz_X, "x", Siz_Y), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (NombreLignes > 0)
			{
				Siz_X = 6 + LaPlusGrand * 8;
				INST_INIT_GUI.GUI__TEXTBLOCK[_index_].SIZ_X = Siz_X;
			}
			else
				INST_INIT_GUI.GUI__TEXTBLOCK[_index_].SIZ_X = Texte.longueur() * 8;

			INST_INIT_GUI.GUI__TEXTBLOCK[_index_].SIZ_Y = Siz_Y;	// ---> Multiplier taille du caractere par le nombre de retour de lignes (Revoir avec l'UTF8)
		}
		else if (AutoSizeIMG == 2)
		{
			// Dimentions du textebloc vectorisable pour reduire ou grossir du texte (peut devenir tres moche..)
		}

		// Si il y a un fond de couleurs (COL:1)
		if (Fond_Couleur == -1)
			tracer(nullptr, zone_de(Pos_X, Pos_Y, Siz_X, Siz_Y), rvb(Couleur_FOND_R, Couleur_FOND_V, Couleur_FOND_B), PLEIN);

		// Afficher le texte
		if (Texte.longueur() > 0)
		{
			int32_t Position_Texte_X = Pos_X;
			int32_t Position_Texte_Y = Pos_Y;

			if (debogage() && INST_INIT_GUI.DEPLACEMENT == 0)
				journal(en_francais()
					? texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Position_Texte_X, ",", Position_Texte_Y, ": Texte du Textebloc '", Texte, "' RVB ", Couleur_FNT_R, ", ", Couleur_FNT_V, ", ", Couleur_FNT_B)
					: texte("[SCI] Creer_TextBlock() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Position_Texte_X, ",", Position_Texte_Y, ": Textblock text '", Texte, "' RGB ", Couleur_FNT_R, ", ", Couleur_FNT_V, ", ", Couleur_FNT_B), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Ecrire le texte sur le buffer
			systeme().Memoire_MAP.Ecrire_ecran_ml(Texte, TableauLignes, NombreLignes, TypeRetourOct, Position_Texte_X + 1, Position_Texte_Y, Siz_X + 1, Siz_Y + 1, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);
			// Ecrire les caracteres dans le bufer
			// if TypeRetourOct > 0 Then
			// Dim PositionEnY as integer = 1
			// For Boucle_texte as integer = 1 to NombreLignes

			// Draw String (Position_Texte_X + 1, Position_Texte_Y + PositionEnY), TableauLignes(Boucle_texte), RGB(Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B) ' TEMP. Faire sorte a ce que le texte soit decoupe pour le multi-ligne ou non
			// PositionEnY = (Boucle_texte * 8) + 1
			// Next Boucle_texte
			// Else
			// Draw String (Position_Texte_X + 1, Position_Texte_Y + 1), Texte, RGB(Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B) ' TEMP. Faire sorte a ce que le texte soit decoupe pour le multi-ligne ou non
			// End if
		}

		if (BORDURE == 1)
		{
			// Contour noirci
			tracer(nullptr, zone_de(Pos_X - 1, Pos_Y - 1, Siz_X + 1, Siz_Y + 1), rvb(20, 20, 20), CADRE);
		}
		else if (BORDURE == 2)	// Effet 3D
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
				? texte("[SCI] Creer_TextBlock() Operations terminees. Retourne handle:", INST_INIT_GUI.GUI__TEXTBLOCK[_index_].Identification_Objet.Handle)
				: texte("[SCI] Creer_TextBlock() Finished operations. Return handle:", INST_INIT_GUI.GUI__TEXTBLOCK[_index_].Identification_Objet.Handle), dbg().Couleur_Action, DATE, RetourVAR.texte());
	}
	else
	{
		// Gros probleme...
	}

	return static_cast<int32_t>(INST_INIT_GUI.GUI__TEXTBLOCK[_index_].Identification_Objet.Handle);	// OK
}
