#include "commande.h"

// Objets graphiques des fichiers CpcdosC+ (_CCP_IUG__, types.h)
// Les commandes WINDOW/, .title, CREATE/... rendent "IUG:...", traite ici
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

void _CCP_IUG__::Ouvrir(double Cle, double NouvelleCle)
{
	int32_t Auth_OS = static_cast<int32_t>(noyau().get_id_OS(Cle));
	int32_t Auth_PID = static_cast<int32_t>(noyau().get_id_PID(Cle));
	int32_t Auth_TID = static_cast<int32_t>(noyau().get_id_TID(Cle));

	_CLE_ = Cle;
	Nouvelle_Cle_GUI = NouvelleCle;

	Nouvelle_OS_ID = Auth_OS;
	GUI__PROC_PARENT = noyau().get_Nom_Processus(static_cast<uint32_t>(Auth_PID));
	GUI__PID_PARENT = Auth_PID;
	GUI__THREAD_PARENT = noyau().get_Nom_Thread(static_cast<uint32_t>(Auth_TID));
	GUI__TID_PARENT = Auth_TID;
	GUI__PROP_TITRE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE", 3, _CLE_);
	GUI__PROP_TITRE_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE_PX", 3, _CLE_).valeur());
	GUI__PROP_TITRE_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE_PY", 3, _CLE_).valeur());
	GUI__IUG_UPDATER = 100;
	GUI__PROP_DEPLACABLE = true;
	GUI__PROP_SIZEABLE_ANGL = true;
	GUI__PROP_COLLISION = true;
	GUI__PROP_SIZEABLE = true;
	GUI__PROP_REDUCTABLE = true;
	GUI__PROP_FERMABLE = true;
	GUI__PROP_TYPE_BORDURE = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BORD", 3, _CLE_).valeur());
	GUI__PROP_TYPE_Ombre = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.SHADOW", 3, _CLE_).valeur());
	GUI__PROP_TYPE_Editable = true;
	GUI__PROP_TYPE_Ombre_RVB = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.SHADOW_RGB", 3, _CLE_);
	GUI__PROP_OMBRE_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.SHADOW_PX", 3, _CLE_).valeur());
	GUI__PROP_OMBRE_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.SHADOW_PY", 3, _CLE_).valeur());
	GUI__PROP_COULEURALPHA = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ALPHA", 3, _CLE_);
	GUI__PROP_COULEURTITRE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE_RGB", 3, _CLE_);
	GUI__PROP_COULEURTEXTE = ccp().CCP_Lire_Variable("CPC_GUI.TEXT_RGB", 3, _CLE_);
	GUI__PROP_COULEURFENETRE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.RGB", 3, _CLE_);
	GUI__PROP_COULEURFOND = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BACKGROUND_RGB", 3, _CLE_);
	GUI__PROP_COULEUR = ccp().CCP_Lire_Variable("CPC_GUI.RGB", 3, _CLE_);
	GUI__PROP_EditBar = ccp().CCP_Lire_Variable("CPC_GUI.TEXTBOX.EDITBAR", 3, _CLE_);
	GUI__PROP_EditBar_L = ccp().CCP_Lire_Variable("CPC_GUI.TEXTBOX.EDITBAR_L", 3, _CLE_);
	GUI__PROP_ICONE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO", 3, _CLE_);
	GUI__PROP_ICONE_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_PX", 3, _CLE_).valeur());
	GUI__PROP_ICONE_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_PY", 3, _CLE_).valeur());
	GUI__PROP_ICONE_POS = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_POSITION", 3, _CLE_).valeur());
	GUI__PROP_ICONE_TX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_SX", 3, _CLE_).valeur());
	GUI__PROP_ICONE_TY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_SY", 3, _CLE_).valeur());
	if (ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO_S", 3, _CLE_).valeur() == 1)
		GUI__PROP_ICONE_T = true;
	else
		GUI__PROP_ICONE_T = false;
	GUI__PROP_BT_CLOSE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE", 3, _CLE_);
	GUI__PROP_BT_CLOSE_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE_PX", 3, _CLE_).valeur());
	GUI__PROP_BT_CLOSE_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE_PY", 3, _CLE_).valeur());
	GUI__PROP_BT_CLOSE_POS = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE_POSITION", 3, _CLE_).valeur());
	GUI__PROP_BT_CLOSE_TX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE_SX", 3, _CLE_).valeur());
	GUI__PROP_BT_CLOSE_TY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE_SY", 3, _CLE_).valeur());
	if (ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_CLOSE_S", 3, _CLE_).valeur() == 1)
		GUI__PROP_BT_CLOSE_T = true;
	else
		GUI__PROP_BT_CLOSE_T = false;
	GUI__PROP_BT_SIZEUP = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP", 3, _CLE_);
	GUI__PROP_BT_SIZEUP_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP_PX", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEUP_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP_PY", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEUP_POS = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP_POSITION", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEUP_TX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP_SX", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEUP_TY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP_SY", 3, _CLE_).valeur());
	if (ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEUP_S", 3, _CLE_).valeur() == 1)
		GUI__PROP_BT_SIZEUP_T = true;
	else
		GUI__PROP_BT_SIZEUP_T = false;
	GUI__PROP_BT_SIZEDOWN = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN", 3, _CLE_);
	GUI__PROP_BT_SIZEDOWN_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN_PX", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEDOWN_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN_PY", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEDOWN_POS = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN_POSITION", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEDOWN_TX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN_SX", 3, _CLE_).valeur());
	GUI__PROP_BT_SIZEDOWN_TY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN_SY", 3, _CLE_).valeur());
	if (ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_SIZEDOWN_S", 3, _CLE_).valeur() == 1)
		GUI__PROP_BT_SIZEDOWN_T = true;
	else
		GUI__PROP_BT_SIZEDOWN_T = false;
	GUI__PROP_BT_REDUCT = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT", 3, _CLE_);
	GUI__PROP_BT_REDUCT_PX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT_PX", 3, _CLE_).valeur());
	GUI__PROP_BT_REDUCT_PY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT_PY", 3, _CLE_).valeur());
	GUI__PROP_BT_REDUCT_POS = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT_POSITION", 3, _CLE_).valeur());
	GUI__PROP_BT_REDUCT_TX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT_SX", 3, _CLE_).valeur());
	GUI__PROP_BT_REDUCT_TY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT_SY", 3, _CLE_).valeur());
	if (ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BT_REDUCT_S", 3, _CLE_).valeur() == 1)
		GUI__PROP_BT_REDUCT_T = true;
	else
		GUI__PROP_BT_REDUCT_T = false;
	GUI__PROP_IMGTITRE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE_IMG", 3, _CLE_);
	GUI__PROP_FOND_COULEUR = true;
	GUI__PROP_CTX = -1;
	GUI__PROP_PX = 100;
	GUI__PROP_PY = 100;
	GUI__PROP_TX = 150;
	GUI__PROP_TY = 100;
	GUI__PROP_TTITRE = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE_SY", 3, _CLE_).valeur());
}

double _CCP_IUG__::Cle_Commande(ChaineFB& Buffer_lecture, double Nouvelle_Cle)
{
	if (Modification_IUG)
	{
		Chaine TestTemp = Buffer_lecture.majuscules();
		if (ccp().CCP_Verifier_Syntaxe(TestTemp, TestTemp.cherche("CREER/")) > 10)
			return Nouvelle_Cle_GUI;
		if (ccp().CCP_Verifier_Syntaxe(TestTemp, TestTemp.cherche("CREATE/")) > 10)
			return Nouvelle_Cle_GUI;
	}

	return Nouvelle_Cle;
}

int32_t _CCP_IUG__::Traiter(ChaineFB& RetourCCP, ChaineFB& Buffer_lecture, double Nouvelle_Cle, int32_t Niveau_2, int32_t Param_1, ChaineFB& Param_2, int32_t Affichage, ChaineFB& RetourVAR)
{
	int32_t Cle_Conservee = 0;

	// **** Declarations d'objets graphiques ****

	// ICI placer le mode d'edition des objets ! :)

	// Si on est en mode edition ou non
	if (RetourCCP.cherche("~MODIF#") > 0)
	{
		Modification_IUG = true;

		if (RetourCCP.majuscules().cherche("/TID") > 0)
			Modification_IUG_TID = RetourCCP.milieu(1 + 4, RetourCCP.cherche("~MODIF#") - 1).valeur();

		RetourCCP = RetourCCP.milieu(1, RetourCCP.cherche("~MODIF#") - 1);
	}

	// Dans la meme fenetre, il n'est pas possible d'avoir les memes noms d'objets
	// mais possible dans plusieurs fenetres

	if (RetourCCP.cherche(":FENETRE_NOM=") > 0)
	{
		IUG_CREATION_FENETRE = RetourCCP.milieu(RetourCCP.cherche(":FENETRE_NOM=") + 13);

		if (Modification_IUG)
		{
			_INDEX_FENETRE_ = 0;
			while (_INDEX_FENETRE_ <= noyau()._MAX_GUI_FENETRE)
			{

				if (IUG_CREATION_FENETRE == sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom)
				{

					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition de la fenetre(", _INDEX_FENETRE_, ") '", IUG_CREATION_FENETRE, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Window(", _INDEX_FENETRE_, ") edition mode for '", IUG_CREATION_FENETRE, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Index_ENFANT = _INDEX_FENETRE_;
						GUI__Index_ENFANT = _INDEX_FENETRE_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Handle);

						// Proprietes uniques de l'objet concerne
						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.OS_id;

						GUI__DEJA_INITIALISE = true;

						IUG_CREATION_FENETRE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom;

						GUI__PROP_TITRE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE;
						GUI__PROP_TITRE_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_TITRE_X;
						GUI__PROP_TITRE_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_TITRE_Y;

						GUI__PROP_TITRE_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE_IMG_ID;
						GUI__PROP_BUFFER_TITRE_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BUFFER_TITRE_IMG_ID;
						GUI__PROP_BUFFER_TITRE_2_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BUFFER_TITRE_2_IMG_ID;
						GUI__PROP_BUFFER_WIN_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BUFFER_WIN_IMG_ID;
						GUI__PROP_BUFFER_OMBRE_WIN_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BUFFER_OMBRE_WIN_IMG_ID;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_Y;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.LES_TYPES;

						GUI__PROP_CONTENEUR_COMPLET = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].CONTENEUR_COMPLET;

						GUI__PROP_ALPHA_MODE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Alpha_Mode;
						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Blurry_Mode;

						GUI__PROP_IMGTITRE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].IMG_TITRE;

						// Icone application
						GUI__PROP_ICONE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].ICONE;

						GUI__PROP_ICONE_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].ICONE_IMG_ID;
						GUI__PROP_ICONE_ORG_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].ICONE_ORG_IMG_ID;

						GUI__PROP_ICONE_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_ICONE_X;
						GUI__PROP_ICONE_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_ICONE_Y;
						GUI__PROP_ICONE_POS = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_ICONE_POS;
						GUI__PROP_ICONE_TX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_ICONE_X;
						GUI__PROP_ICONE_TY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_ICONE_Y;
						GUI__PROP_ICONE_T = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_ICONE;

						// Icone bouton fermeture
						GUI__PROP_BT_CLOSE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BT_CLOSE;

						GUI__PROP_BT_CLOSE_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BT_CLOSE_IMG_ID;
						GUI__PROP_BT_CLOSE_ORG_IMG_ID = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BT_CLOSE_ORG_IMG_ID;

						GUI__PROP_BT_CLOSE_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X;
						GUI__PROP_BT_CLOSE_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y;
						GUI__PROP_BT_CLOSE_POS = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_POS;
						GUI__PROP_BT_CLOSE_TX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X;
						GUI__PROP_BT_CLOSE_TY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_Y;
						GUI__PROP_BT_CLOSE_T = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE;

						// Icone bouton agrandissement
						GUI__PROP_BT_SIZEUP = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BT_SIZEUP;
						GUI__PROP_BT_SIZEUP_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X;
						GUI__PROP_BT_SIZEUP_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y;
						GUI__PROP_BT_SIZEUP_TX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X;
						GUI__PROP_BT_SIZEUP_TY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_Y;
						GUI__PROP_BT_SIZEUP_T = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP;

						// Icone retrecissement
						GUI__PROP_BT_SIZEDOWN = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BT_SIZEDOWN;
						GUI__PROP_BT_SIZEDOWN_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X;
						GUI__PROP_BT_SIZEDOWN_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y;
						GUI__PROP_BT_SIZEDOWN_TX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X;
						GUI__PROP_BT_SIZEDOWN_TY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_Y;
						GUI__PROP_BT_SIZEDOWN_T = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN;

						// Icone reduction
						GUI__PROP_BT_REDUCT = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].BT_REDUCT;
						GUI__PROP_BT_REDUCT_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X;
						GUI__PROP_BT_REDUCT_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y;
						GUI__PROP_BT_REDUCT_TX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X;
						GUI__PROP_BT_REDUCT_TY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_Y;
						GUI__PROP_BT_REDUCT_T = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT;

						GUI__PROP_TTITRE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du titre de la fenetre  ===> GUI__PROP_COULEURTITRE
						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURTITRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_TITRE_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur de l'ombre sous la fenetre  ===> GUI__PROP_TYPE_Ombre_RVB
						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_TYPE_Ombre_RVB = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Couleur_OMBRE_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						GUI__PROP_OMBRE_PX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Ombre_PX;
						GUI__PROP_OMBRE_PY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Ombre_PY;

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.TYPE_OBJ;

						// Fond bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.DESKTOPMODE;

						// Bordure
						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Bordure;

						// Deplacable
						GUI__PROP_DEPLACABLE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Deplacable != 0;

						GUI__PROP_REDUCTABLE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Reductable;
						GUI__PROP_SIZEABLE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Sizeable;
						GUI__PROP_SIZEABLE_ANGL = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Sizeable_ANGL;
						GUI__PROP_PRIORITY = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.IsPriority ? -1 : 0;

						GUI__PROP_MINIMAL_SIZE_X = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Minimal_size_X;
						GUI__PROP_MINIMAL_SIZE_Y = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Minimal_size_Y;
						GUI__PROP_MAXIMAL_SIZE_X = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Maximal_size_X;
						GUI__PROP_MAXIMAL_SIZE_Y = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Maximal_size_Y;

						GUI__PROP_COLLISION = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Collision;
						GUI__PROP_FERMABLE = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fermable;

						GUI__PROP_TASKBAR = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.TaskBar;
						GUI__PROP_No_TASKBAR = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.NoTaskBar;

						// Ombre sous la fenetre
						GUI__PROP_TYPE_Ombre = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Ombre;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Liste_Evenements.majuscules();
						break;
					}
				}
				_INDEX_FENETRE_++;
			}
		}
	}
	else if (RetourCCP.cherche(":BOUTON_NOM=") > 0)
	{
		IUG_CREATION_BOUTON = RetourCCP.milieu(RetourCCP.cherche(":BOUTON_NOM=") + 12);

		if (Modification_IUG)
		{
			_INDEX_BOUTON_ = 0;
			while (_INDEX_BOUTON_ <= noyau()._MAX_GUI_BOUTON)
			{

				if (IUG_CREATION_BOUTON == sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Nom)
				{
					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition du bouton(", _INDEX_BOUTON_, ") '", IUG_CREATION_BOUTON, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Button(", _INDEX_BOUTON_, ") edition mode for '", IUG_CREATION_BOUTON, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du picturebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						if (GUI__PROP_TYPE_BORDURE >= 1)
							GUI__PROP_TYPE_BORDURE = 1;
						else
							GUI__PROP_TYPE_BORDURE = 0;

						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 0;
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Index_ENFANT = _INDEX_BOUTON_;
						GUI__Index_ENFANT = _INDEX_BOUTON_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.Handle);

						IUG_CREATION_BOUTON = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].Identification_Objet.OS_id;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].SIZ_Y;

						GUI__PROP_IMAGE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IMAGE;
						GUI__PROP_IMAGE_ANCIEN = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IMAGE_ANCIEN;

						GUI__PROP_IMAGE_ID = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IMG_ID;
						GUI__PROP_IMAGE_ORG_ID = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IMG_ORG_ID;
						GUI__PROP_IMAGE_SURVOLE_ID = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IMG_SURVOLE_ID;
						GUI__PROP_IMAGE_SURVOLE_ORG_ID = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].IMG_SURVOLE_ORG_ID;

						// GUI__PROP_IMAGEPTR 		= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(_INDEX_BOUTON_).IMG_PTR
						// GUI__PROP_IMAGEPTR_ORG	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(_INDEX_BOUTON_).IMG_PTR_ORG
						// GUI__PROP_IMAGEPTR_ANCIEN	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(_INDEX_BOUTON_).IMG_PTR_ANCIEN

						GUI__PROP_BIT_ORG = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].BIT_ORG;

						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].TEXTE;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Blurry_Mode;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.LES_TYPES;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].DejaSize = false;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.DESKTOPMODE;

						// Bordure
						if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Bordure >= 1)
							sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Bordure = 1;
						else
							sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Bordure = 0;

						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Alpha);

						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_BOUTON_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_BOUTON_++;
			}
		}
	}
	else if (RetourCCP.cherche(":PICTUREBOX_NOM=") > 0)
	{
		IUG_CREATION_PICTUREBOX = RetourCCP.milieu(RetourCCP.cherche(":PICTUREBOX_NOM=") + 16);

		if (Modification_IUG)
		{
			_INDEX_PICTUREBOX_ = 0;
			while (_INDEX_PICTUREBOX_ <= noyau()._MAX_GUI_PICTUREBOX)
			{

				if (IUG_CREATION_PICTUREBOX == sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Nom)
				{
					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition du picturebox(", _INDEX_PICTUREBOX_, ") '", IUG_CREATION_PICTUREBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Picturebox(", _INDEX_PICTUREBOX_, ") edition mode for '", IUG_CREATION_PICTUREBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du picturebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 0;
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Index_ENFANT = _INDEX_PICTUREBOX_;
						GUI__Index_ENFANT = _INDEX_PICTUREBOX_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.Handle);

						IUG_CREATION_PICTUREBOX = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].Identification_Objet.OS_id;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].SIZ_Y;

						GUI__PROP_IMAGE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].IMAGE;
						GUI__PROP_IMAGE_ANCIEN = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].IMAGE_ANCIEN;

						GUI__PROP_IMAGE_ID = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].IMG_ID;
						GUI__PROP_IMAGE_ORG_ID = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].IMG_ORG_ID;

						// GUI__PROP_IMAGEPTR 		= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(_INDEX_PICTUREBOX_).IMG_PTR
						// GUI__PROP_IMAGEPTR_ORG	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(_INDEX_PICTUREBOX_).IMG_PTR_ORG
						// GUI__PROP_IMAGEPTR_ANCIEN	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(_INDEX_PICTUREBOX_).IMG_PTR_ANCIEN

						GUI__PROP_BIT_ORG = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].BIT_ORG;

						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].TEXTE;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.LES_TYPES;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].DejaSize = false;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Blurry_Mode;

						GUI__PROP_SURBRILLE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Surbrillance;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.DESKTOPMODE;

						// Bordure
						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_PICTUREBOX_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_PICTUREBOX_++;
			}
		}
	}
	else if (RetourCCP.cherche(":TEXTEBLOC_NOM=") > 0)
	{
		IUG_CREATION_TEXTEBLOCK = RetourCCP.milieu(RetourCCP.cherche(":TEXTEBLOC_NOM=") + 15);

		if (Modification_IUG)
		{
			_INDEX_TEXTBLOCK_ = 0;
			while (_INDEX_TEXTBLOCK_ <= noyau()._MAX_GUI_TEXTBLOCK)
			{

				if (IUG_CREATION_TEXTEBLOCK == sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Nom)
				{
					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition du textebloc(", _INDEX_TEXTBLOCK_, ") '", IUG_CREATION_TEXTEBLOCK, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Textblock(", _INDEX_TEXTBLOCK_, ") edition mode for '", IUG_CREATION_TEXTEBLOCK, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du picturebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Fond couleur
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 0;
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Index_ENFANT = _INDEX_TEXTBLOCK_;
						GUI__Index_ENFANT = _INDEX_TEXTBLOCK_;

						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.Handle);

						IUG_CREATION_TEXTEBLOCK = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].Identification_Objet.OS_id;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_PICTUREBOX_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].SIZ_Y;

						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].TEXTE;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.LES_TYPES;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].DejaSize = false;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Blurry_Mode;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.DESKTOPMODE;

						// Couleur de fond OUI ou NON
						GUI__PROP_FOND_COULEUR = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Fond_Couleur;

						// Bordure
						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_TEXTBLOCK_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_TEXTBLOCK_++;
			}
		}
	}
	else if (RetourCCP.cherche(":TEXTEBOX_NOM=") > 0)
	{
		IUG_CREATION_TEXTEBOX = RetourCCP.milieu(RetourCCP.cherche(":TEXTEBOX_NOM=") + 14);

		if (Modification_IUG)
		{
			_INDEX_TEXTBOX_ = 0;
			while (_INDEX_TEXTBOX_ <= noyau()._MAX_GUI_TEXTBOX)
			{

				if (IUG_CREATION_TEXTEBOX == sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Nom)
				{

					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition du textebox(", _INDEX_TEXTBOX_, ") '", IUG_CREATION_TEXTEBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Textbox(", _INDEX_TEXTBOX_, ") edition mode for '", IUG_CREATION_TEXTEBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du textebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Fond couleur
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 1;
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Index_ENFANT = _INDEX_TEXTBOX_;
						GUI__Index_ENFANT = _INDEX_TEXTBOX_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.Handle);

						IUG_CREATION_TEXTEBOX = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].Identification_Objet.OS_id;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.LES_TYPES;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].SIZ_Y;

						GUI__PROP_IMAGE_ID = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].IMG_ID;
						GUI__PROP_IMAGE_ORG_ID = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].IMG_ORG_ID;

						// Texte par defaut
						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].TEXTE;

						// Si ce texte est editable
						GUI__PROP_TYPE_Editable = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Editable;

						GUI__PROP_TYPE_MultiLignes = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Multi_Lignes;
						GUI__PROP_TYPE_Console = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Console;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].DejaSize = false;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Blurry_Mode;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.DESKTOPMODE;

						// Couleur de fond OUI ou NON
						GUI__PROP_FOND_COULEUR = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Fond_Couleur;

						// Bordure
						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_TEXTBOX_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_TEXTBOX_++;
			}
		}
	}
	else if (RetourCCP.cherche(":PROGRESSBAR_NOM=") > 0)
	{
		IUG_CREATION_PROGRESSBAR = RetourCCP.milieu(RetourCCP.cherche(":PROGRESSBAR_NOM=") + 17);

		GUI__PROP_AUTOSIZE = 2;

		if (Modification_IUG)
		{
			_INDEX_PROGRESSBAR_ = 0;
			while (_INDEX_PROGRESSBAR_ <= noyau()._MAX_GUI_PROGRESSBAR)
			{

				if (IUG_CREATION_PROGRESSBAR == sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Nom)
				{

					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition de la barre de progression(", _INDEX_PROGRESSBAR_, ") '", IUG_CREATION_PROGRESSBAR, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Progress Bar(", _INDEX_PROGRESSBAR_, ") edition mode for '", IUG_CREATION_PROGRESSBAR, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du textebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Fond couleur
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 0;
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Index_ENFANT = _INDEX_PROGRESSBAR_;
						GUI__Index_ENFANT = _INDEX_PROGRESSBAR_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.Handle);

						IUG_CREATION_PROGRESSBAR = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet._CLE_;
						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].Identification_Objet.OS_id;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.LES_TYPES;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].SIZ_Y;

						GUI__PROP_IMAGE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].IMAGE;
						GUI__PROP_IMAGE_ANCIEN = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].IMAGE_ANCIEN;

						GUI__PROP_IMAGE_ID = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].IMG_ID;
						GUI__PROP_IMAGE_prog_ID = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].IMG_prog_ID;
						GUI__PROP_IMAGE_ORG_ID = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].IMG_ORG_ID;

						// GUI__PROP_IMAGEPTR 		= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(_INDEX_PROGRESSBAR_).IMG_PTR	 		' Obtenir le pointeur du context GZE
						// GUI__PROP_IMAGEPTR_ORG	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(_INDEX_PROGRESSBAR_).IMG_PTR_ORG	 	' Obtenir le pointeur du context GZE
						// GUI__PROP_IMAGEPTR_ANCIEN = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(_INDEX_PROGRESSBAR_).IMG_PTR_ANCIEN	' Obtenir le pointeur du context GZE

						GUI__PROP_BIT_ORG = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].BIT_ORG;	// precedent BIT

						// Texte par defaut
						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].TEXTE;

						GUI__PROP_VALEUR = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].VALEUR;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Blurry_Mode;

						// Pour la barre de progression, ne pas passer en dessous de 0% et pas depasser 100%
						if (GUI__PROP_VALEUR > 100)
							GUI__PROP_VALEUR = 100;
						else if (GUI__PROP_VALEUR < 0)
							GUI__PROP_VALEUR = 0;

						// Si ce texte est editable
						GUI__PROP_TYPE_Editable = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Editable;

						GUI__PROP_TYPE_MultiLignes = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Multi_Lignes;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].DejaSize = false;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.DESKTOPMODE;

						// Couleur de fond OUI ou NON
						GUI__PROP_FOND_COULEUR = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Fond_Couleur;

						// Bordure
						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_PROGRESSBAR_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_PROGRESSBAR_++;
			}
		}
	}
	else if (RetourCCP.cherche(":CHECKBOX_NOM=") > 0)
	{
		IUG_CREATION_CHECKBOX = RetourCCP.milieu(RetourCCP.cherche(":CHECKBOX_NOM=") + 14);

		GUI__PROP_AUTOSIZE = 1;

		if (Modification_IUG)
		{
			_INDEX_CHECKBOX_ = 0;
			while (_INDEX_CHECKBOX_ <= noyau()._MAX_GUI_CHECKBOX)
			{

				if (IUG_CREATION_CHECKBOX == sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Nom)
				{

					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition d'un check box(", _INDEX_CHECKBOX_, ") '", IUG_CREATION_CHECKBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Check box(", _INDEX_CHECKBOX_, ") edition mode for '", IUG_CREATION_CHECKBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du textebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Fond couleur
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 0;
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Index_ENFANT = _INDEX_CHECKBOX_;
						GUI__Index_ENFANT = _INDEX_PROGRESSBAR_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.Handle);

						IUG_CREATION_CHECKBOX = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet._CLE_;
						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].Identification_Objet.OS_id;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.LES_TYPES;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].SIZ_Y;

						GUI__PROP_IMAGE_ID = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].IMG_ID;
						GUI__PROP_IMAGE_fond_ID = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].IMG_fond_ID;
						GUI__PROP_IMAGE_ORG_ID = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].IMG_ORG_ID;

						// Texte par defaut
						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].TEXTE;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Blurry_Mode;

						GUI__PROP_VALEUR = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].VALEUR;

						// Pour la barre de progression, ne pas passer en dessous de 0% et pas depasser 100%
						if (GUI__PROP_VALEUR > 100)
							GUI__PROP_VALEUR = 100;
						else if (GUI__PROP_VALEUR < 0)
							GUI__PROP_VALEUR = 0;

						// Si ce texte est editable
						GUI__PROP_TYPE_Editable = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Editable;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].DejaSize = false;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFENETRE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.DESKTOPMODE;

						// Couleur de fond OUI ou NON
						GUI__PROP_FOND_COULEUR = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Fond_Couleur;

						// Bordure
						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Alpha);

						// Menu contextuel
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 0;
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_CHECKBOX_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_CHECKBOX_++;
			}
		}
	}
	else if (RetourCCP.cherche(":EXPLORER_NOM=") > 0)
	{
		IUG_CREATION_EXPLORER = RetourCCP.milieu(RetourCCP.cherche(":EXPLORER_NOM=") + 14);

		if (Modification_IUG)
		{
			_INDEX_EXPLORER_ = 0;
			while (_INDEX_EXPLORER_ <= noyau()._MAX_GUI_EXPLORER)
			{

				if (IUG_CREATION_EXPLORER == sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Nom)
				{
					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet._CLE_) && noyau().get_id_PID(_CLE_) == noyau().get_id_PID(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet._CLE_))
					{

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition du explorer(", _INDEX_EXPLORER_, ") '", IUG_CREATION_EXPLORER, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Explorer(", _INDEX_EXPLORER_, ") edition mode for '", IUG_CREATION_EXPLORER, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du picturebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						if (GUI__PROP_TYPE_BORDURE >= 1)
							GUI__PROP_TYPE_BORDURE = 1;
						else
							GUI__PROP_TYPE_BORDURE = 0;

						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 1;
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Index_ENFANT = _INDEX_EXPLORER_;
						GUI__Index_ENFANT = _INDEX_EXPLORER_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.Handle);

						IUG_CREATION_EXPLORER = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Identification_Objet.OS_id;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].SIZ_Y;

						GUI__PROP_IMAGE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].IMAGE;
						GUI__PROP_IMAGE_ANCIEN = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].IMAGE_ANCIEN;

						// GUI__PROP_IMAGE_ORG_ID	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(_INDEX_EXPLORER_).IMG_ORG_ID

						GUI__PROP_IMG_BUFFER_ID = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].IMG_BUFFER_ID;
						GUI__PROP_IMG_SELECTEUR_ID = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].IMG_SELECTEUR_ID;
						GUI__PROP_IMG_SCROLL_ID = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].IMG_SCROLL_ID;

						GUI__PROP_SCROLLING_Y = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].SCROLLING_Y;
						GUI__PROP_Mode_Affichage = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].Mode_Affichage;

						GUI__PROP_BIT_ORG = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].BIT_ORG;

						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].TEXTE;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.LES_TYPES;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].DejaSize = false;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Blurry_Mode;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURTEXTE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.DESKTOPMODE;

						// Bordure
						if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Bordure >= 1)
							sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Bordure = 1;
						else
							sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Bordure = 0;

						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_EXPLORER_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_EXPLORER_++;
			}
		}
	}
	else if (RetourCCP.cherche(":LISTBOX_NOM=") > 0)
	{
		IUG_CREATION_LISTBOX = RetourCCP.milieu(RetourCCP.cherche(":LISTBOX_NOM=") + 13);

		if (Modification_IUG)
		{
			_INDEX_LISTBOX_ = 0;
			while (_INDEX_LISTBOX_ <= noyau()._MAX_GUI_LISTBOX)
			{

				if (IUG_CREATION_LISTBOX == sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Nom)
				{

					// Verifier si la cle d'identification KERNEL, OS, USER, et PID est identique
					if (noyau().get_id_kernel(_CLE_) == noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet._CLE_) && noyau().get_id_OS(_CLE_) == noyau().get_id_OS(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet._CLE_) && noyau().get_id_Utilisateur(_CLE_) == noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet._CLE_))
					{
						// CPCDOS_INSTANCE.get_id_PID(_CLE_) 			= CPCDOS_INSTANCE.get_id_PID(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(_INDEX_LISTBOX_).Identification_Objet._CLE_) Then

						Chaine ADD_NUM_R;
						Chaine ADD_NUM_V;
						Chaine ADD_NUM_B;

						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] GUI --> Mode edition du listbox(", IUG_CREATION_LISTBOX, ") '", IUG_CREATION_LISTBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_))
								: texte("[CpcdosC+] GUI --> Listbox(", IUG_CREATION_LISTBOX, ") edition mode for '", IUG_CREATION_LISTBOX, "' UID:", noyau().get_id_Utilisateur(_CLE_), " PID:", noyau().get_id_PID(_CLE_), " TID:", noyau().get_id_TID(_CLE_)), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						if (debogage())
							journal(selon_langue("[CpcdosC+] Recuperation des proprietes grahpiques en memoire...", "[CpcdosC+] Recovery graphical properties in memory..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						// Couleur du picturebox ===> GUI__PROP_COULEURFOND
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

						// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

						// Transparence generale  ===> GUI_PROP_COULEURALPHA
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

						// Bordure
						if (GUI__PROP_TYPE_BORDURE >= 1)
							GUI__PROP_TYPE_BORDURE = 1;
						else
							GUI__PROP_TYPE_BORDURE = 0;

						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

						// Menu context
						if (GUI__PROP_CTX == -1)
							GUI__PROP_CTX = 1;
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

						// Evenement
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
						sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

						GUI__DEJA_INITIALISE = true;

						// Proprietes d'identification du Processus hebergeur
						GUI__PROC_PARENT = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Proc_PARENT;
						GUI__PID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.PID_PARENT);

						// Proprietes d'identification du Thread executif
						GUI__THREAD_PARENT = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Thread_PARENT;
						GUI__TID_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.TID_PARENT);

						// Proprietes d'identification d'Objet graphique hebergeur
						GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Fenetre_PARENT;
						GUI__Index_FNT_PARENT = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Index_FNT_PARENT;
						GUI__Handle_PARENT = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Handle_PARENT);

						// Proprietes d'identification de l'Objet concerne
						GUI__Nom = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Nom;
						sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Index_ENFANT = _INDEX_LISTBOX_;
						GUI__Index_ENFANT = _INDEX_LISTBOX_;
						GUI__Handle = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.Handle);

						IUG_CREATION_LISTBOX = GUI__Nom;

						Nouvelle_Cle_GUI = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet._CLE_;

						Nouvelle_OS_ID = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Identification_Objet.OS_id;

						// Proprietes uniques de l'objet concerne
						GUI__PROP_UPDATER = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].IUG_UPDATER;
						GUI__THREAD_OK = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].THREAD_OK;

						GUI__PROP_TYPE_ContextMenu = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.ContextMenu;

						GUI__PROP_PX = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].POS_X;
						GUI__PROP_PY = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].POS_Y;

						GUI__PROP_TX = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].SIZ_X;
						GUI__PROP_TY = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].SIZ_Y;

						GUI__PROP_IMAGE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].IMAGE;
						GUI__PROP_IMAGE_ANCIEN = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].IMAGE_ANCIEN;

						// GUI__PROP_IMAGE_ORG_ID	= CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(_INDEX_LISTBOX_).IMG_ORG_ID

						GUI__PROP_IMG_BUFFER_ID = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].IMG_BUFFER_ID;
						GUI__PROP_IMG_SELECTEUR_ID = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].IMG_SELECTEUR_ID;
						GUI__PROP_IMG_SCROLL_ID = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].IMG_SCROLL_ID;

						GUI__PROP_SCROLLING_Y = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].SCROLLING_Y;
						GUI__PROP_Mode_Affichage = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].Mode_Affichage;

						GUI__PROP_BIT_ORG = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].BIT_ORG;

						GUI__PROP_TEXTE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].TEXTE;

						GUI__PROP_TYPE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.LES_TYPES;

						GUI__PROP_AUTOSIZE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.AutoSizeIMG;

						sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].DejaSize = false;

						GUI__PROP_BLURRY_MODE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Blurry_Mode;

						// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURTEXTE = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_FNT_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_R < 1)
							ADD_NUM_R = "000";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_R < 10)
							ADD_NUM_R = "00";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_R < 100)
							ADD_NUM_R = "0";

						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_V < 1)
							ADD_NUM_V = "000";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_V < 10)
							ADD_NUM_V = "00";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_V < 100)
							ADD_NUM_V = "0";

						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_B < 1)
							ADD_NUM_B = "000";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_B < 10)
							ADD_NUM_B = "00";
						else if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_B < 100)
							ADD_NUM_B = "0";
						GUI__PROP_COULEURFOND = texte(ADD_NUM_R, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_R, ",", ADD_NUM_V, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_V, ",", ADD_NUM_B, sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Couleur_CTN_B);

						ADD_NUM_R.vider();
						ADD_NUM_V.vider();
						ADD_NUM_B.vider();

						// Type
						GUI__PROP_TYPE_OBJ = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.TYPE_OBJ;

						// Mode bureau
						GUI__PROP_TYPE_DESKTOPMODE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.DESKTOPMODE;

						// Bordure
						if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Bordure >= 1)
							sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Bordure = 1;
						else
							sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Bordure = 0;

						GUI__PROP_TYPE_BORDURE = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Bordure;

						// Transparence generale  ===> GUI__PROP_COULEURALPHA
						GUI__PROP_COULEURALPHA = texte(sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Alpha);

						// Menu contextuel
						GUI__PROP_CTX = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.MENU_CTX;

						// Fichier de fonction source pour les evenement des objets
						GUI__PROP_EVENEMENT = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Fichier_evenement;
						GUI__PROP_EVENEMENT_DISPO = sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_LISTBOX_].PROP_TYPE.Liste_Evenements.majuscules();

						break;
					}
				}
				_INDEX_LISTBOX_++;
			}
		}
	}
	else if (RetourCCP.cherche("IUG:FENETRE_FIN") > 0)
	{
		// Les fins des declaration d'objets
		IUG_CREATION_FENETRE.vider();
	}
	else if (RetourCCP.cherche("IUG:BOUTON_FIN") > 0)
		IUG_CREATION_BOUTON.vider();
	else if (RetourCCP.cherche("IUG:PICTUREBOX_FIN") > 0)
		IUG_CREATION_PICTUREBOX.vider();
	else if (RetourCCP.cherche("IUG:TEXTEBLOC_FIN") > 0)
		IUG_CREATION_TEXTEBLOCK.vider();
	else if (RetourCCP.cherche("IUG:TEXTBOX_FIN") > 0)
		IUG_CREATION_TEXTEBOX.vider();
	else if (RetourCCP.cherche("IUG:PROGRESSBAR_FIN") > 0)
		IUG_CREATION_PROGRESSBAR.vider();
	else if (RetourCCP.cherche("IUG:CHECKBOX_FIN") > 0)
		IUG_CREATION_CHECKBOX.vider();
	else if (RetourCCP.cherche("IUG:EXPLORER_FIN") > 0)
		IUG_CREATION_EXPLORER.vider();
	else if (RetourCCP.cherche("IUG:LISTBOX_FIN") > 0)
		IUG_CREATION_LISTBOX.vider();
	else if (RetourCCP.cherche("IUG:PROP_TITRE=") > 0)
	{
		// **** Proprietes graphiques ****
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_TITRE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_TITRE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_TITRE = RetourCCP.milieu(RetourCCP.cherche(":PROP_TITRE=") + 12);
	}
	else if (RetourCCP.cherche("IUG:PROP_TEXTE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_TEXTE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_TEXTE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_TEXTE = RetourCCP.milieu(RetourCCP.cherche(":PROP_TEXTE=") + 12);
	}
	else if (RetourCCP.cherche("IUG:PROP_NOM=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__Nom), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__Nom, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__Nom = RetourCCP.milieu(RetourCCP.cherche(":PROP_NOM=") + 10);
	}
	else if (RetourCCP.cherche("IUG:PROP_PID=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PID_PARENT), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__PID_PARENT), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PID_PARENT = arrondi(RetourCCP.milieu(RetourCCP.cherche(":PROP_PID=") + 10).valeur());
	}
	else if (RetourCCP.cherche("IUG:PROP_HANDLE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__Handle_PARENT), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__Handle_PARENT), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
		{
			GUI__Handle_PARENT = arrondi(RetourCCP.milieu(RetourCCP.cherche(":PROP_HANDLE=") + 13).valeur());
			// Trouver les derniers elements pour optimiser et corriger certain bugs
			for (int32_t boucle = 0; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
			{
				if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Handle == static_cast<uint32_t>(GUI__Handle_PARENT))
				{
					GUI__Index_FNT_PARENT = boucle;
					GUI__Fenetre_PARENT = sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Nom;
					break;
				}
			}
		}
	}
	else if (RetourCCP.cherche("IUG:PROP_TYPE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_TYPE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_TYPE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
		{
			GUI__PROP_TYPE = RetourCCP.milieu(RetourCCP.cherche(":PROP_TYPE=") + 11).majuscules();

			// *** Detection des parametres ***

			// UPD=UPDate pour creer un thread qui met a jour constament le contenu
			if (GUI__PROP_TYPE.cherche("UPD:0") > 0)
				GUI__PROP_UPDATER = 0;
			if (GUI__PROP_TYPE.cherche("UPD:1") > 0)
				GUI__PROP_UPDATER = 1;

			// Afficher barre de titre cliquable
			if (GUI__PROP_TYPE.cherche("CTN:0") > 0)
				GUI__PROP_CONTENEUR_COMPLET = false;
			if (GUI__PROP_TYPE.cherche("CTN:1") > 0)
				GUI__PROP_CONTENEUR_COMPLET = true;

			// Modes d'alpha (0: (defaut) TOUT , 1:Conteneur, 2:Barre de titre)
			if (GUI__PROP_TYPE.cherche("ALPHAMODE:0") > 0)
				GUI__PROP_ALPHA_MODE = 0;
			if (GUI__PROP_TYPE.cherche("ALPHAMODE:1") > 0)
				GUI__PROP_ALPHA_MODE = 1;
			if (GUI__PROP_TYPE.cherche("ALPHAMODE:2") > 0)
				GUI__PROP_ALPHA_MODE = 2;

			if (GUI__PROP_TYPE.cherche("BLURRY:0") > 0)
				GUI__PROP_BLURRY_MODE = 0;
			if (GUI__PROP_TYPE.cherche("BLURRY:1") > 0)
				GUI__PROP_BLURRY_MODE = 1;
			if (GUI__PROP_TYPE.cherche("BLURRY:2") > 0)
				GUI__PROP_BLURRY_MODE = 2;
			if (GUI__PROP_TYPE.cherche("BLURRY:3") > 0)
				GUI__PROP_BLURRY_MODE = 3;
			if (GUI__PROP_TYPE.cherche("BLURRY:4") > 0)
				GUI__PROP_BLURRY_MODE = 4;
			if (GUI__PROP_TYPE.cherche("BLURRY:5") > 0)
				GUI__PROP_BLURRY_MODE = 5;
			if (GUI__PROP_TYPE.cherche("BLURRY:6") > 0)
				GUI__PROP_BLURRY_MODE = 6;
			if (GUI__PROP_TYPE.cherche("BLURRY:7") > 0)
				GUI__PROP_BLURRY_MODE = 7;
			if (GUI__PROP_TYPE.cherche("BLURRY:8") > 0)
				GUI__PROP_BLURRY_MODE = 8;
			if (GUI__PROP_TYPE.cherche("BLURRY:9") > 0)
				GUI__PROP_BLURRY_MODE = 9;

			if (GUI__PROP_TYPE.cherche("SURBRILLE:") > 0)
				GUI__PROP_SURBRILLE = arrondi(GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("SURBRILLE:") + 10, 3).valeur());

			if (GUI__PROP_TYPE.cherche("COL:0") > 0)
				GUI__PROP_FOND_COULEUR = false;
			if (GUI__PROP_TYPE.cherche("COL:1") > 0)
				GUI__PROP_FOND_COULEUR = true;

			// Menu contextuel
			if (GUI__PROP_TYPE.cherche("CTX:0") > 0)
				GUI__PROP_CTX = 0;
			if (GUI__PROP_TYPE.cherche("CTX:1") > 0)
				GUI__PROP_CTX = 1;
			if (GUI__PROP_TYPE.cherche("CTX:2") > 0)
				GUI__PROP_CTX = 2;

			// Mode d'affichage image
			if (GUI__PROP_TYPE.cherche("IMGAUTO:0") > 0)	// Par defaut
				GUI__PROP_AUTOSIZE = 0;
			if (GUI__PROP_TYPE.cherche("IMGAUTO:1") > 0)	// Adapte a l'image
				GUI__PROP_AUTOSIZE = 1;
			if (GUI__PROP_TYPE.cherche("IMGAUTO:2") > 0)	// Adapte au picturebox appel les fonctions de resize
				GUI__PROP_AUTOSIZE = 2;

			// Mode affichage Explorer
			if (GUI__PROP_TYPE.cherche("EXPLOREMODE:0") > 0)	// Mode petite liste
				GUI__PROP_Mode_Affichage = 0;
			if (GUI__PROP_TYPE.cherche("EXPLOREMODE:1") > 0)	// Mode moyenne liste
				GUI__PROP_Mode_Affichage = 1;
			if (GUI__PROP_TYPE.cherche("EXPLOREMODE:2") > 0)	// Mode icones
				GUI__PROP_Mode_Affichage = 2;

			if (GUI__PROP_TYPE.cherche("DESKTOPMODE:1") > 0)
				GUI__PROP_TYPE_DESKTOPMODE = true;
			if (GUI__PROP_TYPE.cherche("DESKTOPMODE:0") > 0)
				GUI__PROP_TYPE_DESKTOPMODE = false;

			// Type de fenetre
			if (GUI__PROP_TYPE.cherche("TYPE:0") > 0)
				GUI__PROP_TYPE_OBJ = 0;
			if (GUI__PROP_TYPE.cherche("TYPE:1") > 0)
				GUI__PROP_TYPE_OBJ = 1;
			if (GUI__PROP_TYPE.cherche("TYPE:2") > 0)
				GUI__PROP_TYPE_OBJ = 2;
			if (GUI__PROP_TYPE.cherche("TYPE:3") > 0)
				GUI__PROP_TYPE_OBJ = 3;
			if (GUI__PROP_TYPE.cherche("TYPE:4") > 0)
				GUI__PROP_TYPE_OBJ = 4;
			if (GUI__PROP_TYPE.cherche("TYPE:5") > 0)
				GUI__PROP_TYPE_OBJ = 5;
			if (GUI__PROP_TYPE.cherche("TYPE:6") > 0)
				GUI__PROP_TYPE_OBJ = 6;
			if (GUI__PROP_TYPE.cherche("TYPE:7") > 0)
				GUI__PROP_TYPE_OBJ = 7;
			if (GUI__PROP_TYPE.cherche("TYPE:8") > 0)
				GUI__PROP_TYPE_OBJ = 8;

			if (GUI__PROP_TYPE.cherche("BORD:0") > 0)
				GUI__PROP_TYPE_BORDURE = 0;
			if (GUI__PROP_TYPE.cherche("BORD:1") > 0)
				GUI__PROP_TYPE_BORDURE = 1;
			if (GUI__PROP_TYPE.cherche("BORD:2") > 0)
				GUI__PROP_TYPE_BORDURE = 2;
			if (GUI__PROP_TYPE.cherche("BORD:3") > 0)
				GUI__PROP_TYPE_BORDURE = 3;
			if (GUI__PROP_TYPE.cherche("BORD:4") > 0)
				GUI__PROP_TYPE_BORDURE = 4;
			if (GUI__PROP_TYPE.cherche("BORD:5") > 0)
				GUI__PROP_TYPE_BORDURE = 5;

			if (GUI__PROP_TYPE.cherche("BORDER:0") > 0)
				GUI__PROP_TYPE_BORDURE = 0;
			if (GUI__PROP_TYPE.cherche("BORDER:1") > 0)
				GUI__PROP_TYPE_BORDURE = 1;
			if (GUI__PROP_TYPE.cherche("BORDER:2") > 0)
				GUI__PROP_TYPE_BORDURE = 2;
			if (GUI__PROP_TYPE.cherche("BORDER:3") > 0)
				GUI__PROP_TYPE_BORDURE = 3;
			if (GUI__PROP_TYPE.cherche("BORDER:4") > 0)
				GUI__PROP_TYPE_BORDURE = 4;
			if (GUI__PROP_TYPE.cherche("BORDER:5") > 0)
				GUI__PROP_TYPE_BORDURE = 5;

			if (GUI__PROP_TYPE.cherche("MOVE:0") > 0)
				GUI__PROP_DEPLACABLE = false;
			if (GUI__PROP_TYPE.cherche("MOVE:1") > 0)
				GUI__PROP_DEPLACABLE = true;

			if (GUI__PROP_TYPE.cherche("SIZ:0") > 0)
				GUI__PROP_SIZEABLE_ANGL = false;
			if (GUI__PROP_TYPE.cherche("SIZ:1") > 0)
				GUI__PROP_SIZEABLE_ANGL = true;

			if (GUI__PROP_TYPE.cherche("PRIORITY:0") > 0)
				GUI__PROP_PRIORITY = 0;
			if (GUI__PROP_TYPE.cherche("PRIORITY:1") > 0)
				GUI__PROP_PRIORITY = -1;

			if (GUI__PROP_TYPE.cherche("MINSIZ_X:") > 0)
			{
				Chaine temp_var = GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("MINSIZ_X:") + 9);
				GUI__PROP_MINIMAL_SIZE_X = arrondi(temp_var.milieu(1, temp_var.cherche("P") - 1).valeur());
			}

			if (GUI__PROP_TYPE.cherche("MINSIZ_Y:") > 0)
			{
				Chaine temp_var = GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("MINSIZ_Y:") + 9);
				GUI__PROP_MINIMAL_SIZE_Y = arrondi(temp_var.milieu(1, temp_var.cherche("P") - 1).valeur());
			}

			if (GUI__PROP_TYPE.cherche("MAXSIZ_X:") > 0)
			{
				Chaine temp_var = GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("MAXSIZ_X:") + 9);
				GUI__PROP_MAXIMAL_SIZE_X = arrondi(temp_var.milieu(1, temp_var.cherche("P") - 1).valeur());
			}

			if (GUI__PROP_TYPE.cherche("MAXSIZ_Y:") > 0)
			{
				Chaine temp_var = GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("MAXSIZ_Y:") + 9);
				GUI__PROP_MAXIMAL_SIZE_Y = arrondi(temp_var.milieu(1, temp_var.cherche("P") - 1).valeur());
			}

			if (GUI__PROP_TYPE.cherche("COLLISION:0") > 0)
				GUI__PROP_COLLISION = false;
			if (GUI__PROP_TYPE.cherche("COLLISION:1") > 0)
				GUI__PROP_COLLISION = true;

			if (GUI__PROP_TYPE.cherche("CLOSE:1") > 0)
				GUI__PROP_FERMABLE = true;
			if (GUI__PROP_TYPE.cherche("CLOSE:0") > 0)
				GUI__PROP_FERMABLE = false;

			if (GUI__PROP_TYPE.cherche("TASKBAR:0") > 0)
				GUI__PROP_TASKBAR = 0;
			if (GUI__PROP_TYPE.cherche("TASKBAR:1") > 0)
				GUI__PROP_TASKBAR = 1;
			if (GUI__PROP_TYPE.cherche("TASKBAR:2") > 0)
				GUI__PROP_TASKBAR = 2;

			if (GUI__PROP_TYPE.cherche("TASKBARHIDE:0") > 0)
				GUI__PROP_No_TASKBAR = false;
			if (GUI__PROP_TYPE.cherche("TASKBARHIDE:1") > 0)
				GUI__PROP_No_TASKBAR = true;

			if (GUI__PROP_TYPE.cherche("SIZBTN:0") > 0)
				GUI__PROP_SIZEABLE = false;
			if (GUI__PROP_TYPE.cherche("SIZBTN:1") > 0)
				GUI__PROP_SIZEABLE = true;

			if (GUI__PROP_TYPE.cherche("REDUC:0") > 0)
				GUI__PROP_REDUCTABLE = false;
			if (GUI__PROP_TYPE.cherche("REDUC:1") > 0)
				GUI__PROP_REDUCTABLE = true;

			if (GUI__PROP_TYPE.cherche("SHADOW:") > 0)
				GUI__PROP_TYPE_Ombre = arrondi(GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("SHADOW:") + 7, 3).valeur());
			if (GUI__PROP_TYPE.cherche("OMBRE:") > 0)
				GUI__PROP_TYPE_Ombre = arrondi(GUI__PROP_TYPE.milieu(GUI__PROP_TYPE.cherche("OMBRE:") + 6, 3).valeur());

			if (GUI__PROP_TYPE.cherche("EDIT:0") > 0)
				GUI__PROP_TYPE_Editable = false;
			if (GUI__PROP_TYPE.cherche("EDIT:1") > 0)
				GUI__PROP_TYPE_Editable = true;

			if (GUI__PROP_TYPE.cherche("MODIF:0") > 0)
				GUI__PROP_TYPE_Editable = false;
			if (GUI__PROP_TYPE.cherche("MODIF:1") > 0)
				GUI__PROP_TYPE_Editable = true;

			if (GUI__PROP_TYPE.cherche("MULTILINES:0") > 0)
				GUI__PROP_TYPE_MultiLignes = false;
			if (GUI__PROP_TYPE.cherche("MULTILINES:1") > 0)
				GUI__PROP_TYPE_MultiLignes = true;

			if (GUI__PROP_TYPE.cherche("MULTILINE:0") > 0)
				GUI__PROP_TYPE_MultiLignes = false;
			if (GUI__PROP_TYPE.cherche("MULTILINE:1") > 0)
				GUI__PROP_TYPE_MultiLignes = true;

			if (GUI__PROP_TYPE.cherche("MULTILIGNE:0") > 0)
				GUI__PROP_TYPE_MultiLignes = false;
			if (GUI__PROP_TYPE.cherche("MULTILIGNE:1") > 0)
				GUI__PROP_TYPE_MultiLignes = true;

			if (GUI__PROP_TYPE.cherche("MULTILIGNES:0") > 0)
				GUI__PROP_TYPE_MultiLignes = false;
			if (GUI__PROP_TYPE.cherche("MULTILIGNES:1") > 0)
				GUI__PROP_TYPE_MultiLignes = true;

			if (GUI__PROP_TYPE.cherche("CONSOLE:0") > 0)
				GUI__PROP_TYPE_Console = false;
			if (GUI__PROP_TYPE.cherche("CONSOLE:1") > 0)
			{
				GUI__PROP_TYPE_Console = true;
				GUI__PROP_TYPE_Editable = true;
				GUI__PROP_TYPE_MultiLignes = true;
			}

			if (GUI__PROP_TYPE.cherche("MENUCONTEXT:0") > 0)
				GUI__PROP_TYPE_ContextMenu = 0;
			if (GUI__PROP_TYPE.cherche("MENUCONTEXT:1") > 0)
				GUI__PROP_TYPE_ContextMenu = 1;
			if (GUI__PROP_TYPE.cherche("MENUCONTEXT:2") > 0)
				GUI__PROP_TYPE_ContextMenu = 2;
		}
	}
	else if (RetourCCP.cherche("IUG:PROP_COULEURFENETRE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_COULEURFENETRE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_COULEURFENETRE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_COULEURFENETRE = RetourCCP.milieu(RetourCCP.cherche(":PROP_COULEURFENETRE=") + 21);
	}
	else if (RetourCCP.cherche("IUG:PROP_COULEURFOND=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_COULEURFOND), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_COULEURFOND, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_COULEURFOND = RetourCCP.milieu(RetourCCP.cherche(":PROP_COULEURFOND=") + 18);
	}
	else if (RetourCCP.cherche("IUG:PROP_COULEURTITRE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_COULEURTITRE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_COULEURTITRE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_COULEURTITRE = RetourCCP.milieu(RetourCCP.cherche(":PROP_COULEURTITRE=") + 19);
	}
	else if (RetourCCP.cherche("IUG:PROP_COULEURTEXTE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_COULEURTEXTE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_COULEURTEXTE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_COULEURTEXTE = RetourCCP.milieu(RetourCCP.cherche(":PROP_COULEURTEXTE=") + 19);
	}
	else if (RetourCCP.cherche("IUG:PROP_PX=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_PX), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__PROP_PX), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_PX = arrondi(RetourCCP.milieu(RetourCCP.cherche(":PROP_PX=") + 9).valeur());
	}
	else if (RetourCCP.cherche("IUG:PROP_PY=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_PY), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__PROP_PY), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_PY = arrondi(RetourCCP.milieu(RetourCCP.cherche(":PROP_PY=") + 9).valeur());
	}
	else if (RetourCCP.cherche("IUG:PROP_TX=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_TX), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__PROP_TX), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_TX = arrondi(RetourCCP.milieu(RetourCCP.cherche(":PROP_TX=") + 9).valeur());
	}
	else if (RetourCCP.cherche("IUG:PROP_TY=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_TY), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__PROP_TY), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_TY = arrondi(RetourCCP.milieu(RetourCCP.cherche(":PROP_TY=") + 9).valeur());
	}
	else if (RetourCCP.cherche("IUG:ICONE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_ICONE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_ICONE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_ICONE = RetourCCP.milieu(RetourCCP.cherche(":ICONE=") + 7);
	}
	else if (RetourCCP.cherche("IUG:IMGTITRE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_IMGTITRE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_IMGTITRE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_IMGTITRE = RetourCCP.milieu(RetourCCP.cherche(":IMGTITRE=") + 10);
	}
	else if (RetourCCP.cherche("IUG:IMAGE=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_IMAGE), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_IMAGE, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_IMAGE = RetourCCP.milieu(RetourCCP.cherche(":IMAGE=") + 7).sans_espaces_gauche();
	}
	else if (RetourCCP.cherche("IUG:VALEUR=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{

			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_VALEUR), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(texte(GUI__PROP_VALEUR), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_VALEUR = arrondi(RetourCCP.milieu(RetourCCP.cherche(":VALEUR=") + 8).sans_espaces_gauche().valeur());
	}
	else if (RetourCCP.cherche("IUG:PROP_ALPHA=") > 0)
	{
		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_COULEURALPHA), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_COULEURALPHA, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
			GUI__PROP_COULEURALPHA = RetourCCP.milieu(RetourCCP.cherche(":PROP_ALPHA=") + 12).sans_espaces_gauche();
	}
	else if (RetourCCP.cherche("IUG:PROP_EVENEMENT=") > 0)
	{

		if (RetourCCP.cherche("#@#RETOUR-VAL#") > 0)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", RetourCCP.milieu(RetourCCP.cherche("#@#RETOUR-VAL#") + 14), " = ", GUI__PROP_EVENEMENT), Nouvelle_Cle, Niveau_2, Param_1, Chaine(Param_2));
			journal(GUI__PROP_EVENEMENT, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else
		{
			GUI__PROP_EVENEMENT = RetourCCP.milieu(RetourCCP.cherche(":PROP_EVENEMENT=") + 16).sans_espaces_gauche();
			// Si la liste des evenements est indique
			if (GUI__PROP_EVENEMENT.cherche("=") > 0)
			{
				GUI__PROP_EVENEMENT_DISPO = GUI__PROP_EVENEMENT.milieu(GUI__PROP_EVENEMENT.cherche("=") + 1).sans_espaces_gauche().majuscules();
				GUI__PROP_EVENEMENT = GUI__PROP_EVENEMENT.milieu(1, GUI__PROP_EVENEMENT.cherche("=") - 1).sans_espaces_gauche();
			}
			else
				GUI__PROP_EVENEMENT_DISPO.vider();
		}
	}
	else if (RetourCCP.cherche("IUG:CREER!") > 0)
	{
		// CREATION GRAPHIQUE FINAL !
		if (!IUG_CREATION_FENETRE.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{

				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Nom = IUG_CREATION_FENETRE;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.TITRE = GUI__PROP_TITRE;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_TITRE_X = GUI__PROP_TITRE_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_TITRE_Y = GUI__PROP_TITRE_PY;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.TITRE_IMG_ID = GUI__PROP_TITRE_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BUFFER_TITRE_IMG_ID = GUI__PROP_BUFFER_TITRE_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BUFFER_TITRE_2_IMG_ID = GUI__PROP_BUFFER_TITRE_2_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BUFFER_WIN_IMG_ID = GUI__PROP_BUFFER_WIN_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BUFFER_OMBRE_WIN_IMG_ID = GUI__PROP_BUFFER_OMBRE_WIN_IMG_ID;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.CONTENEUR_COMPLET = GUI__PROP_CONTENEUR_COMPLET;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.Alpha_Mode = GUI__PROP_ALPHA_MODE;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.IMG_TITRE = GUI__PROP_IMGTITRE;

			// Icone application
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.ICONE = GUI__PROP_ICONE;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.ICONE_IMG_ID = GUI__PROP_ICONE_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.ICONE_ORG_IMG_ID = GUI__PROP_ICONE_ORG_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_ICONE_X = GUI__PROP_ICONE_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_ICONE_Y = GUI__PROP_ICONE_PY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_ICONE_POS = GUI__PROP_ICONE_POS;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_ICONE_X = GUI__PROP_ICONE_TX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_ICONE_Y = GUI__PROP_ICONE_TY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_ICONE = GUI__PROP_ICONE_T;

			// Icone bouton fermeture
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BT_CLOSE = GUI__PROP_BT_CLOSE;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BT_CLOSE_IMG_ID = GUI__PROP_BT_CLOSE_IMG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BT_CLOSE_ORG_IMG_ID = GUI__PROP_BT_CLOSE_ORG_IMG_ID;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_CLOSE_X = GUI__PROP_BT_CLOSE_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_CLOSE_Y = GUI__PROP_BT_CLOSE_PY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_CLOSE_POS = GUI__PROP_BT_CLOSE_POS;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_CLOSE_X = GUI__PROP_BT_CLOSE_TX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_CLOSE_Y = GUI__PROP_BT_CLOSE_TY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_CLOSE = GUI__PROP_BT_CLOSE_T;

			// Icone bouton agrandissement
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BT_SIZEUP = GUI__PROP_BT_SIZEUP;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_SIZEUP_X = GUI__PROP_BT_SIZEUP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_SIZEUP_Y = GUI__PROP_BT_SIZEUP_PY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_SIZEUP_POS = GUI__PROP_BT_SIZEUP_POS;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_SIZEUP_X = GUI__PROP_BT_SIZEUP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_SIZEUP_Y = GUI__PROP_BT_SIZEUP_TY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_SIZEUP = GUI__PROP_BT_SIZEUP_T;

			// Icone application
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BT_SIZEDOWN = GUI__PROP_BT_SIZEDOWN;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_SIZEDOWN_X = GUI__PROP_BT_SIZEDOWN_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_SIZEDOWN_Y = GUI__PROP_BT_SIZEDOWN_PY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_SIZEDOWN_POS = GUI__PROP_BT_SIZEDOWN_POS;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_SIZEDOWN_X = GUI__PROP_BT_SIZEDOWN_TX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_SIZEDOWN_Y = GUI__PROP_BT_SIZEDOWN_TY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_SIZEDOWN = GUI__PROP_BT_SIZEDOWN_T;

			// Icone application
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.BT_REDUCT = GUI__PROP_BT_REDUCT;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_REDUCT_X = GUI__PROP_BT_REDUCT_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_REDUCT_Y = GUI__PROP_BT_REDUCT_PY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.POS_BT_REDUCT_POS = GUI__PROP_BT_REDUCT_POS;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_REDUCT_X = GUI__PROP_BT_REDUCT_TX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_REDUCT_Y = GUI__PROP_BT_REDUCT_TY;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_BT_REDUCT = GUI__PROP_BT_REDUCT_T;

			if (!GUI__PROP_CONTENEUR_COMPLET)
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_TITRE = GUI__PROP_TTITRE;
			else
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.SIZ_TITRE = 0;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			// Couleur de la fenetre en general  ===> GUI__PROP_COULEURFENETRE
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_R = arrondi(GUI__PROP_COULEURFENETRE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_V = arrondi(GUI__PROP_COULEURFENETRE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_B = arrondi(GUI__PROP_COULEURFENETRE.milieu(9, 3).valeur());

			// Couleur du conteneur  ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur du titre de la fenetre  ===> GUI__PROP_COULEURTITRE
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_TITRE_R = arrondi(GUI__PROP_COULEURTITRE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_TITRE_V = arrondi(GUI__PROP_COULEURTITRE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_TITRE_B = arrondi(GUI__PROP_COULEURTITRE.milieu(9, 3).valeur());

			// Couleur de l'ombre sous la fenetre  ===> GUI__PROP_TYPE_Ombre_RVB
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_OMBRE_R = arrondi(GUI__PROP_TYPE_Ombre_RVB.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_OMBRE_V = arrondi(GUI__PROP_TYPE_Ombre_RVB.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Couleur_OMBRE_B = arrondi(GUI__PROP_TYPE_Ombre_RVB.milieu(9, 3).valeur());

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Ombre_PX = GUI__PROP_OMBRE_PX;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Ombre_PY = GUI__PROP_OMBRE_PY;

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Deplacable
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Deplacable = GUI__PROP_DEPLACABLE ? -1 : 0;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Reductable = GUI__PROP_REDUCTABLE;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Sizeable = GUI__PROP_SIZEABLE;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Sizeable_ANGL = GUI__PROP_SIZEABLE_ANGL;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.IsPriority = GUI__PROP_PRIORITY != 0;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Minimal_size_X = GUI__PROP_MINIMAL_SIZE_X;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Minimal_size_Y = GUI__PROP_MINIMAL_SIZE_Y;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Maximal_size_X = GUI__PROP_MAXIMAL_SIZE_X;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Maximal_size_Y = GUI__PROP_MAXIMAL_SIZE_Y;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Collision = GUI__PROP_COLLISION;

			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Fermable = GUI__PROP_FERMABLE;

			// Barre des taches (Toujours au premier plan)
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.TaskBar = GUI__PROP_TASKBAR;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.NoTaskBar = GUI__PROP_No_TASKBAR;

			// Ombre sous la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Ombre = GUI__PROP_TYPE_Ombre;

			// Transparence generale  ===> GUI__PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 1;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Fichier de fonction source pour les evenement des objets
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_KeyPress = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__FENETRE.PROP_TYPE.EV_KeyEnter = true;
			}

			// On cree la fenetre
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Fenetre, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, GUI__Index_ENFANT));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Fenetre, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_BOUTON.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Nom = IUG_CREATION_BOUTON;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_SURVOLE = ccp().CCP_Lire_Variable("CPC_GUI.BUTTON.SURVOLE", 3, _CLE_).majuscules();

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_SURVOLE_OPACITE = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.BUTTON.SURVOLE_OPACITE", 3, _CLE_).valeur());

			if (sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_SURVOLE_OPACITE < 0)
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_SURVOLE_OPACITE = 0;
			else if (sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_SURVOLE_OPACITE > 255)
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_SURVOLE_OPACITE = 255;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE = GUI__PROP_IMAGE;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMAGE_ANCIEN = GUI__PROP_IMAGE_ANCIEN;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMG_ID = GUI__PROP_IMAGE_ID;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMG_ORG_ID = GUI__PROP_IMAGE_ORG_ID;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMG_SURVOLE_ID = GUI__PROP_IMAGE_SURVOLE_ID;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IMG_SURVOLE_ORG_ID = GUI__PROP_IMAGE_SURVOLE_ORG_ID;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.BIT_ORG = GUI__PROP_BIT_ORG;	// Obtenir le pointeur du context GZE

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_BOUTON++;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 0;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__BOUTON.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer le bouton
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Bouton, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, GUI__Index_ENFANT));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Bouton, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_PICTUREBOX.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Nom = IUG_CREATION_PICTUREBOX;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMAGE = GUI__PROP_IMAGE;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMAGE_ANCIEN = GUI__PROP_IMAGE_ANCIEN;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMG_ID = GUI__PROP_IMAGE_ID;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMG_ORG_ID = GUI__PROP_IMAGE_ORG_ID;

			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMG_PTR			= GUI__PROP_IMAGEPTR ' Obtenir le pointeur du context GZE
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMG_PTR_ORG		= GUI__PROP_IMAGEPTR_ORG ' Obtenir le pointeur du context GZE
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IMG_PTR_ANCIEN	= GUI__PROP_IMAGEPTR_ANCIEN ' Obtenir le pointeur du context GZE

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.BIT_ORG = GUI__PROP_BIT_ORG;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_PICTUREBOX++;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Surbrillance = GUI__PROP_SURBRILLE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Couleur fond OUI ou NON
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 0;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PICTUREBOX.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer le picturebox
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.PictureBox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, GUI__Index_ENFANT));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.PictureBox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_TEXTEBLOCK.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Nom = IUG_CREATION_TEXTEBLOCK;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBLOCK++;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Couleur de fond OUI ou NON
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 0;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBLOCK.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer le bouton
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.TextBlock, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, GUI__Index_ENFANT));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.TextBlock, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_TEXTEBOX.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Nom = IUG_CREATION_TEXTEBOX;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBOX++;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Image = GUI__PROP_EditBar;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Image_2 = GUI__PROP_EditBar_L;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.IMG_ID = GUI__PROP_IMAGE_ID;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.IMG_ORG_ID = GUI__PROP_IMAGE_ORG_ID;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Editable = GUI__PROP_TYPE_Editable;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Multi_Lignes = GUI__PROP_TYPE_MultiLignes;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Console = GUI__PROP_TYPE_Console;

			// Initialiser Console : InputStart a la fin du texte initial, HistIndex a -1
			if (GUI__PROP_TYPE_Console)
			{
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.Terminal_HistIndex = -1;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(GUI__PROP_TEXTE.longueur());
			}

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Couleur de fond OUI ou NON
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 1;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__TEXTBOX.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer le bouton
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.TextBox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, _INDEX_TEXTBOX_));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.TextBox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_PROGRESSBAR.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Nom = IUG_CREATION_PROGRESSBAR;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_PROGRESSBAR++;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.VALEUR = GUI__PROP_VALEUR;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMAGE = GUI__PROP_IMAGE;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMAGE_ANCIEN = GUI__PROP_IMAGE_ANCIEN;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMG_ID = GUI__PROP_IMAGE_ID;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMG_prog_ID = GUI__PROP_IMAGE_prog_ID;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMG_ORG_ID = GUI__PROP_IMAGE_ORG_ID;

			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMG_PTR								= GUI__PROP_IMAGEPTR ' Obtenir le pointeur du context GZE
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMG_PTR_ORG							= GUI__PROP_IMAGEPTR_ORG ' Obtenir le pointeur du context GZE
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.IMG_PTR_ANCIEN							= GUI__PROP_IMAGEPTR_ANCIEN ' Obtenir le pointeur du context GZE

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.BIT_ORG = GUI__PROP_BIT_ORG;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Multi_Lignes = GUI__PROP_TYPE_MultiLignes;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Couleur de fond OUI ou NON
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 0;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__PROGRESSBAR.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer le bouton
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.ProgressBar, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, _INDEX_PROGRESSBAR_));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.ProgressBar, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_CHECKBOX.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Nom = IUG_CREATION_CHECKBOX;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_CHECKBOX++;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.VALEUR = GUI__PROP_VALEUR;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMAGE = GUI__PROP_IMAGE;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMAGE_ANCIEN = GUI__PROP_IMAGE_ANCIEN;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_ID = GUI__PROP_IMAGE_ID;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_fond_ID = GUI__PROP_IMAGE_fond_ID;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_ORG_ID = GUI__PROP_IMAGE_ORG_ID;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_PTR								= GUI__PROP_IMAGEPTR ' Obtenir le pointeur du context GZE
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_PTR_ORG							= GUI__PROP_IMAGEPTR_ORG ' Obtenir le pointeur du context GZE
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_PTR_ANCIEN						= GUI__PROP_IMAGEPTR_ANCIEN ' Obtenir le pointeur du context GZE

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.BIT_ORG = GUI__PROP_BIT_ORG;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Multi_Lignes = GUI__PROP_TYPE_MultiLignes;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.SIZ_Y = GUI__PROP_TY;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_TX = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CHECKBOX.SX", 3, _CLE_).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_TY = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.CHECKBOX.SX", 3, _CLE_).valeur());

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_CHECKED = ccp().CCP_Lire_Variable("CPC_GUI.CHECKBOX.IMG_CHECKED", 3, _CLE_).majuscules();
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_CHECKED_SURVOLE = ccp().CCP_Lire_Variable("CPC_GUI.CHECKBOX.IMG_SURVOLE_CHECKED", 3, _CLE_).majuscules();
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_NCHECKED = ccp().CCP_Lire_Variable("CPC_GUI.CHECKBOX.IMG_NOCHECKED", 3, _CLE_).majuscules();
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.IMG_NCHECKED_SURVOLE = ccp().CCP_Lire_Variable("CPC_GUI.CHECKBOX.IMG_SURVOLE_NOCHECKED", 3, _CLE_).majuscules();

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			// Couleur de fond OUI ou NON
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Fond_Couleur = GUI__PROP_FOND_COULEUR;

			// Menu contextuel
			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 0;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__CHECKBOX.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer le bouton
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Checkbox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, _INDEX_CHECKBOX_));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Checkbox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_EXPLORER.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Nom = IUG_CREATION_EXPLORER;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_SURVOLE = ccp().CCP_Lire_Variable("CPC_GUI.BUTTON.SURVOLE", 3, _CLE_).majuscules();

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_SURVOLE_OPACITE = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.BUTTON.SURVOLE_OPACITE", 3, _CLE_).valeur());

			if (sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_SURVOLE_OPACITE < 0)
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_SURVOLE_OPACITE = 0;
			else if (sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_SURVOLE_OPACITE > 255)
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_SURVOLE_OPACITE = 255;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE = GUI__PROP_IMAGE;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMAGE_ANCIEN = GUI__PROP_IMAGE_ANCIEN;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMG_BUFFER_ID = GUI__PROP_IMG_BUFFER_ID;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMG_SELECTEUR_ID = GUI__PROP_IMG_SELECTEUR_ID;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IMG_SCROLL_ID = GUI__PROP_IMG_SCROLL_ID;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.SCROLLING_Y = GUI__PROP_SCROLLING_Y;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.Mode_Affichage = GUI__PROP_Mode_Affichage;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__EXPLORER.IMG_SURVOLE_ID 		= GUI__PROP_IMAGE_SURVOLE_ID
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__EXPLORER.IMG_SURVOLE_ORG_ID 	= GUI__PROP_IMAGE_SURVOLE_ORG_ID

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.BIT_ORG = GUI__PROP_BIT_ORG;	// Obtenir le pointeur du context GZE

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_EXPLORER++;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.SIZ_Y = GUI__PROP_TY;

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 1;
			// Menu contextuel
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__EXPLORER.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer l'explorer
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Explorer, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, _INDEX_EXPLORER_));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Explorer, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}
		else if (!IUG_CREATION_LISTBOX.vide())
		{
			Chaine Retour_Resultat;

			if (Modification_IUG)
			{
				if (GUI__Handle_PARENT > 0)
				{
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);
					// GUI__Handle_PARENT = 0
				}
			}
			else
				Nouvelle_Cle_GUI = Nouvelle_Cle;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet._CLE_ = Nouvelle_Cle_GUI;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.OS_id = Nouvelle_OS_ID;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Initialisation_OK = GUI__DEJA_INITIALISE;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Proc_PARENT = GUI__PROC_PARENT;	// Nom du processus parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.PID_PARENT = static_cast<uint32_t>(GUI__PID_PARENT);	// PID du parent

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Thread_PARENT = GUI__THREAD_PARENT;	// Nom du thread parent (Optionnel)
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.TID_PARENT = static_cast<uint32_t>(GUI__TID_PARENT);	// Nom du thread parent (Optionnel)

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Fenetre_PARENT = GUI__Fenetre_PARENT;	// Nom de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Index_FNT_PARENT = GUI__Index_FNT_PARENT;	// Index de la fenetre
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Handle_PARENT = static_cast<uint32_t>(GUI__Handle_PARENT);	// Handle de la fenetre hebergeur

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Nom = IUG_CREATION_LISTBOX;	// Nom de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Index_ENFANT = GUI__Index_ENFANT;	// Index de l'objet
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Identification_Objet.Handle = static_cast<uint32_t>(GUI__Handle);	// Handle de l'objet (Unique)

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_SURVOLE = ccp().CCP_Lire_Variable("CPC_GUI.BUTTON.SURVOLE", 3, _CLE_).majuscules();

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_SURVOLE_OPACITE = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.BUTTON.SURVOLE_OPACITE", 3, _CLE_).valeur());

			if (sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_SURVOLE_OPACITE < 0)
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_SURVOLE_OPACITE = 0;
			else if (sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_SURVOLE_OPACITE > 255)
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_SURVOLE_OPACITE = 255;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE = GUI__PROP_IMAGE;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMAGE_ANCIEN = GUI__PROP_IMAGE_ANCIEN;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMG_BUFFER_ID = GUI__PROP_IMG_BUFFER_ID;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMG_SELECTEUR_ID = GUI__PROP_IMG_SELECTEUR_ID;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IMG_SCROLL_ID = GUI__PROP_IMG_SCROLL_ID;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.SCROLLING_Y = GUI__PROP_SCROLLING_Y;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.Mode_Affichage = GUI__PROP_Mode_Affichage;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Blurry_Mode = GUI__PROP_BLURRY_MODE;

			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__LISTBOX.IMG_SURVOLE_ID 		= GUI__PROP_IMAGE_SURVOLE_ID
			// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.TEMP_GUI__LISTBOX.IMG_SURVOLE_ORG_ID 	= GUI__PROP_IMAGE_SURVOLE_ORG_ID

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.BIT_ORG = GUI__PROP_BIT_ORG;	// Obtenir le pointeur du context GZE

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.IUG_UPDATER = GUI__PROP_UPDATER;
			sci().INST_INIT_GUI.RefreshGUI_Elements_LISTBOX++;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.TEXTE = GUI__PROP_TEXTE;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.ContextMenu = GUI__PROP_TYPE_ContextMenu;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.POS_X = GUI__PROP_PX;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.POS_Y = GUI__PROP_PY;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.SIZ_X = GUI__PROP_TX;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.SIZ_Y = GUI__PROP_TY;

			// Type
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.TYPE_OBJ = GUI__PROP_TYPE_OBJ;

			// Mode bureau
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.DESKTOPMODE = GUI__PROP_TYPE_DESKTOPMODE;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.LES_TYPES = GUI__PROP_TYPE;

			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.AutoSizeIMG = GUI__PROP_AUTOSIZE;

			// Couleur du picturebox ===> GUI__PROP_COULEURFOND
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_CTN_R = arrondi(GUI__PROP_COULEURFOND.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_CTN_V = arrondi(GUI__PROP_COULEURFOND.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_CTN_B = arrondi(GUI__PROP_COULEURFOND.milieu(9, 3).valeur());

			// Couleur de la police d'ecriture ===> GUI__PROP_COULEURTEXTE
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_FNT_R = arrondi(GUI__PROP_COULEURTEXTE.milieu(1, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_FNT_V = arrondi(GUI__PROP_COULEURTEXTE.milieu(5, 3).valeur());
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Couleur_FNT_B = arrondi(GUI__PROP_COULEURTEXTE.milieu(9, 3).valeur());

			// Transparence generale  ===> GUI_PROP_COULEURALPHA
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Alpha = arrondi(GUI__PROP_COULEURALPHA.valeur());

			// Bordure
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Bordure = GUI__PROP_TYPE_BORDURE;

			if (GUI__PROP_CTX == -1)
				GUI__PROP_CTX = 1;
			// Menu contextuel
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.MENU_CTX = GUI__PROP_CTX;

			// Evenement
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Fichier_evenement = GUI__PROP_EVENEMENT;
			sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.Liste_Evenements = GUI__PROP_EVENEMENT_DISPO;

			// Cette partie permet de gagner des performances en autorisant seulement la recherche
			// de quelques evenements. Si rien n'est precise, il recherchera tout.
			if (GUI__PROP_EVENEMENT_DISPO.longueur() > 0)
			{

				// Si le developpeur precise les evenements alors on interdit tout
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_Click = false;
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseEnter = false;
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseMove = false;
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseLeave = false;
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseClick = false;
				sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_KeyPress = false;

				// Et on autorise certain evenements
				if (GUI__PROP_EVENEMENT_DISPO.cherche("CLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_Click = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEENTER") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseEnter = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSELEAVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseLeave = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSEMOVE") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseMove = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("MOUSECLICK") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_MouseClick = true;
				if (GUI__PROP_EVENEMENT_DISPO.cherche("KEYPRESS") > 0)
					sci().INST_INIT_GUI.TEMP_GUI__LISTBOX.PROP_TYPE.EV_KeyPress = true;
			}

			// Creer la listbox
			if (Modification_IUG)
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Listbox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, _INDEX_LISTBOX_));
			else
				Retour_Resultat = texte(sci().CPC__GUI_Init_obj(sci().GUI_TYPE.Listbox, sci().INST_INIT_GUI, arrondi_u(Nouvelle_Cle_GUI), Modification_IUG, 0));

			// On re-execute la commande mais uniquement pour faire un debug pour recuperer
			// le numero de PID et pouvoir le socker dans une variable
			// Ca ne vas pas re-creer la fenetre mais ca va simplement renvoyer un texte garce a /#RENVOIDEBUG:
			RetourCCP = ccp().CpcdosCP_SHELL(texte(Buffer_lecture, " /#RENVOIDEBUG:", Retour_Resultat), Nouvelle_Cle_GUI, Niveau_2, Param_1, Chaine(Param_2));
		}

		if (Nouvelle_Cle_GUI == Nouvelle_Cle)
			Cle_Conservee = 1;
		Nouvelle_Cle_GUI = Nouvelle_Cle;

		// Remettre les proprietes de type a zero
		GUI__PROP_UPDATER = 0;
		GUI__PROP_AUTOSIZE = 0;

		GUI__Index_ENFANT = 0;
		GUI__Handle = 0;

		IUG_CREATION_FENETRE.vider();
		IUG_CREATION_BOUTON.vider();
		IUG_CREATION_PICTUREBOX.vider();
		IUG_CREATION_TEXTEBOX.vider();
		IUG_CREATION_TEXTEBLOCK.vider();
		IUG_CREATION_PROGRESSBAR.vider();
		IUG_CREATION_CHECKBOX.vider();
		IUG_CREATION_EXPLORER.vider();
		IUG_CREATION_LISTBOX.vider();

		GUI__PROP_VALEUR = 0;

		GUI__PROP_CONTENEUR_COMPLET = false;
		GUI__PROP_ALPHA_MODE = 0;
		GUI__PROP_BLURRY_MODE = 0;
		GUI__PROP_SURBRILLE = 0;
		Modification_IUG = false;
		GUI__PROP_TYPE_OBJ = 0;
		GUI__PROP_TYPE_DESKTOPMODE = false;
		GUI__PROP_DEPLACABLE = true;
		GUI__PROP_REDUCTABLE = true;
		GUI__PROP_SIZEABLE = true;
		GUI__PROP_SIZEABLE_ANGL = true;

		GUI__PROP_PRIORITY = 0;

		GUI__PROP_MINIMAL_SIZE_X = 0;
		GUI__PROP_MINIMAL_SIZE_Y = 0;
		GUI__PROP_MAXIMAL_SIZE_X = 0;
		GUI__PROP_MAXIMAL_SIZE_Y = 0;

		GUI__PROP_COLLISION = true;
		GUI__PROP_FERMABLE = true;
		GUI__PROP_TASKBAR = 0;
		GUI__PROP_No_TASKBAR = false;
		GUI__PROP_TYPE_BORDURE = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BORD", 3, _CLE_).valeur());
		GUI__PROP_TYPE_Ombre = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.SHADOW", 3, _CLE_).valeur());
		GUI__PROP_COULEURALPHA = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ALPHA", 3, _CLE_);

		// Et les couleurs etc. par defaut
		GUI__PROP_COULEURTITRE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.TITLE_RGB", 3, _CLE_);
		GUI__PROP_COULEURTEXTE = ccp().CCP_Lire_Variable("CPC_GUI.TEXT_RGB", 3, _CLE_);
		GUI__PROP_COULEURFENETRE = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.RGB", 3, _CLE_);
		GUI__PROP_COULEURFOND = ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.BACKGROUND_RGB", 3, _CLE_);
		GUI__PROP_COULEUR = ccp().CCP_Lire_Variable("CPC_GUI.RGB", 3, _CLE_);

		GUI__PROP_TYPE_Console = false;

		GUI__PROP_IMG_BUFFER_ID = 0;
		GUI__PROP_IMG_SELECTEUR_ID = 0;
		GUI__PROP_IMG_SCROLL_ID = 0;

		GUI__PROP_SCROLLING_Y = 0;
		GUI__PROP_Mode_Affichage = 0;

		// Menu contextuel
		GUI__PROP_CTX = -1;

		// Pour eviter la redondance.
		GUI__PROP_EVENEMENT.vider();
		GUI__PROP_EVENEMENT_DISPO.vider();
	}

	return Cle_Conservee;
}
