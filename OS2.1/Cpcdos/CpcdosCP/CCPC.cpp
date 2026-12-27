#include "commande.h"

// CCPC : services du noyau pour la machine virtuelle CpcdosC+ (voir CCPC/include/ccpck.h)
// Chaque fonction est appelee par CCPC/src/kernel/glue.c

static void CCPC_Sortie(void* _SORTIE_, const Chaine& Texte)
{
	ccpc_k_put(_SORTIE_, Texte.donnees, Texte.longueur());
}

// Commande CpcdosC+ deja reconnue par la VM : la methode Cmd_* est appelee sans relire la ligne

extern "C" void ccpc_h_syscall(const ccpc_h_command* c, void* _SORTIE_)
{
	CommandeCCP CMD;

	CMD._COMMANDE_ = c->line;
	CMD.Commande = CMD._COMMANDE_;
	CMD._CLE_ = c->key;
	CMD.NIVEAU_CCP = c->level;
	CMD.Param_1 = c->p1;
	CMD.Param_2 = c->p2;
	CMD.Auth_Kernel = noyau().get_id_kernel(c->key);
	CMD.Auth_OS = noyau().get_id_OS(c->key);
	CMD.Auth_Utilisateur = noyau().get_id_Utilisateur(c->key);
	CMD.Auth_PID = noyau().get_id_PID(c->key);
	CMD.Auth_TID = noyau().get_id_TID(c->key);

	CMD.Affichage = dbg().Ecran;
	CMD.Niveau_2 = 2;
	if (c->p1 >= 330)
		CMD.RetourVAR = CMD.Param_2;
	if (c->pause && CMD.RetourVAR.vide())
		CMD.RetourVAR = "#PAUSE";
	if (c->same_id)
		CMD.SAME_ID = true;

	CMD.OnCherche = Chaine(c->name).minuscules();
	CMD.TailleComm = static_cast<int32_t>(strlen(c->name));
	CMD.CommPosition = c->word;

	journal_tentative(CMD);
	if (c->french)
		avertir_syntaxe_francaise(c->cmd, CMD.RetourVAR);
	journal(texte(selon_langue("[SHELL CC+] > Execution de : ", "[SHELL CC+] > Executing : "), CMD.Commande), dbg().Couleur_Normal, DATE, CMD.RetourVAR.texte());

	CMD.Executer(numero_commande(c->cmd));
	CMD.Conclure();
	CCPC_Sortie(_SORTIE_, CMD.Retour_CMD);
}

static bool CCPC_Sans_Valeur(ChaineFB& Contenu)
{
	return (Contenu == " #Fonction Cpcdos non disponible#" || Contenu == " #Cpcdos function not avaiable#") || Contenu == noyau()._CONTENU_IMPROPABLE;
}

// Variable du noyau "CPC.*". Retourne 0 si elle n'existe pas

extern "C" int ccpc_h_var(const char* Nom, double _CLE_, void* _SORTIE_)
{
	Chaine Contenu = ccp().Recherche_Fonction_Var(Nom, _CLE_);

	if (CCPC_Sans_Valeur(Contenu))
		return 0;

	CCPC_Sortie(_SORTIE_, Contenu);
	return 1;
}

// Fonction du noyau "CPC.*()" : une variable s'il n'y a pas d'arguments, sinon une fonction

Chaine CCP_Appel_Noyau(ChaineFB& Nom, ChaineFB& Arguments, double _CLE_, int32_t Niveau, ChaineFB& RetourVAR)
{
	if (Arguments.longueur() == 0)
	{
		Chaine Contenu = ccp().Recherche_Fonction_Var(Chaine(Nom), _CLE_);

		if (!CCPC_Sans_Valeur(Contenu))
			return Chaine(Contenu);
	}

	return ccp().Recherche_Fonction_CPCDOS(Chaine(Nom), Chaine(Arguments), 0, Niveau, noyau().get_id_kernel(_CLE_), noyau().get_id_OS(_CLE_), noyau().get_id_Utilisateur(_CLE_), noyau().get_id_PID(_CLE_), noyau().get_id_TID(_CLE_), Chaine(RetourVAR));
}

extern "C" void ccpc_h_fn(const char* Nom, const char* Arguments, double _CLE_, int Niveau, int Param_1, const char* Param_2, void* _SORTIE_)
{
	Chaine RetourVAR;

	Chaine Nom_(Nom);
	Chaine Arguments_(Arguments);

	if (Param_1 >= 330)
		RetourVAR = Param_2;

	CCPC_Sortie(_SORTIE_, CCP_Appel_Noyau(Nom_, Arguments_, _CLE_, Niveau, RetourVAR));
}

// Emplacement d'un fichier, comme le voit Fichier_Existe()

extern "C" void ccpc_h_path(const char* Chemin, void* _SORTIE_)
{
	Chaine Source(Chemin);

	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	CCPC_Sortie(_SORTIE_, systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false));
}

// Commande inconnue : un fichier a ouvrir ? Retourne 0 pour arreter le script (ERR_009)

extern "C" int ccpc_h_unknown(const char* Ligne, double _CLE_)
{
	Chaine Source(Ligne);

	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	if (noyau().Fichier_Existe(Chaine(Source)))
	{
		if (noyau().Executer_Fichier(Source, _CLE_))
			return 1;
		journal(texte("[CpcdosC+] Unknow file format '", Source, "'"), dbg().Couleur_ERREUR);
	}
	else
		journal(texte("[CpcdosC+] ", ERRAVT("ERR_009", 0), " " "\"", Ligne, "\"" "."), dbg().Couleur_ERREUR);

	return 0;
}

// SYS/ /SWITCH : numero de l'OS, -1 s'il n'existe pas

extern "C" int ccpc_h_os(const char* Nom)
{
	Chaine Nom_OS = Chaine(Nom).sans_espaces_droite().sans_espaces_gauche();
	int32_t Numero_OS = noyau().test_OSPresent(Chaine(Nom_OS));

	if (Numero_OS > -1)
	{
		sci().set_OSid(Numero_OS);
		journal(texte("[SHELL] OS -> '", Nom_OS, "' (OSID:", Numero_OS, ")"), dbg().Couleur_Action);
	}
	else if (en_francais())
		journal(texte("[CpcdosC+] Systeme d'exploitation '", Nom_OS, "' non present."), dbg().Couleur_ERREUR);
	else
		journal(texte("[CpcdosC+] Operating system '", Nom_OS, "' not found."), dbg().Couleur_ERREUR);

	return Numero_OS;
}

extern "C" int ccpc_h_thread()
{
	return static_cast<int>(noyau().get_ThreadEnCours());
}

extern "C" void ccpc_h_yield()
{
	if (!ccp().En_Section_Critique())
		ceder(0);
}

// Objets graphiques : un etat par fichier ou fonction en cours (_CCP_IUG__, types.h)

extern "C" void* ccpc_h_gui_open(double _CLE_, double Nouvelle_Cle)
{
	EtatObjets* IUG = new EtatObjets;

	if (IUG)
		IUG->Ouvrir(_CLE_, Nouvelle_Cle);
	return IUG;
}

extern "C" int ccpc_h_gui(void* _IUG_, const char* Retour, const char* Ligne, double Nouvelle_Cle, int Niveau, int Param_1, const char* Param_2)
{
	EtatObjets* IUG = static_cast<EtatObjets*>(_IUG_);
	Chaine RetourCCP(Retour);
	Chaine Buffer_lecture(Ligne);
	Chaine Param_2_(Param_2);
	Chaine RetourVAR;

	if (Param_1 >= 330)
		RetourVAR = Param_2_;

	return IUG->Traiter(RetourCCP, Buffer_lecture, Nouvelle_Cle, Niveau, Param_1, Param_2_, 1, RetourVAR);
}

extern "C" void ccpc_h_gui_close(void* _IUG_)
{
	delete static_cast<EtatObjets*>(_IUG_);
}

// Sablier

extern "C" void ccpc_h_busy(int Actif)
{
	if (Actif == 0)
		noyau().En_Charge(false);
	else
		noyau().En_Charge(true);
}

extern "C" void ccpc_h_message(const char* Code, const char* Objet)
{
	Chaine Texte;

	if (Chaine(Code) == "DEPTH")
	{
		if (en_francais())
			Texte = "Trop d'appels imbriques";
		else
			Texte = "Too many nested calls";
	}
	else if (Chaine(Code) == "OOM")
	{
		if (en_francais())
			Texte = "Memoire insuffisante";
		else
			Texte = "Out of memory";
	}
	else
	{
		Texte = Code;
		Texte = ERRAVT(Texte, 0);
	}

	journal(texte("[CpcdosC+] ", Texte, " " "\"", Objet, "\""), dbg().Couleur_ERREUR);
}

extern "C" void ccpc_h_trace(const char* Type_EVT, const char* Champ_1, const char* Champ_2, const char* Champ_3)
{
	ccp().CCP_Trace(Type_EVT, Champ_1, Champ_2, Champ_3);
}
