#include "commande.h"

// Execution d'une commande CpcdosC+ : preparation de la ligne, recherche de la commande et erreurs
// Les commandes sont dans CMD_*.cpp
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// Noms francais et anglais, dans l'ordre de AIDE/. Le numero va de 1 a NB_COMMANDES
struct EntreeCommande
{
	const char* fr;
	const char* en;
	void (_CCP_CMD__::*executer)();
};

static const EntreeCommande COMMANDES[] =
{
	{ "aide/", "help/", &_CCP_CMD__::Cmd_Aide },
	{ "rem/", "rem/", &_CCP_CMD__::Cmd_Rem },
	{ "cls/", "cls/", &_CCP_CMD__::Cmd_Cls },
	{ "supprimer/", "delete/", &_CCP_CMD__::Cmd_Supprimer },
	{ "copier/", "copy/", &_CCP_CMD__::Cmd_Copier },
	{ "renommer/", "rename/", &_CCP_CMD__::Cmd_Renommer },
	{ "dossier/", "folder/", &_CCP_CMD__::Cmd_Dossier },
	{ "rep/", "dir/", &_CCP_CMD__::Cmd_Rep },
	{ "txt/", "txt/", &_CCP_CMD__::Cmd_Txt },
	{ "fix/", "set/", &_CCP_CMD__::Cmd_Set },
	{ "demarrer/", "start/", &_CCP_CMD__::Cmd_Demarrer },
	{ "iug/", "gui/", &_CCP_CMD__::Cmd_IUG },
	{ "fenetre/", "window/", &_CCP_CMD__::Cmd_Fenetre },
	{ "imagebox/", "picturebox/", &_CCP_CMD__::Cmd_Imagebox },
	{ "bouton/", "button/", &_CCP_CMD__::Cmd_Bouton },
	{ "textebloc/", "textblock/", &_CCP_CMD__::Cmd_Textebloc },
	{ "textebox/", "textbox/", &_CCP_CMD__::Cmd_Textebox },
	{ "barreprogression/", "progressbar/", &_CCP_CMD__::Cmd_Barreprogression },
	{ "checkbox/", "checkbox/", &_CCP_CMD__::Cmd_Checkbox },
	{ "explorer/", "explorer/", &_CCP_CMD__::Cmd_Explorer },
	{ "listbox/", "listbox/", &_CCP_CMD__::Cmd_Listbox },
	{ "actualiser/", "refresh/", &_CCP_CMD__::Cmd_Actualiser },
	{ "decompresser/", "decompress/", &_CCP_CMD__::Cmd_Decompresser },
	{ ".titre", ".title", &_CCP_CMD__::Cmd_Prop_Titre },
	{ ".nom", ".name", &_CCP_CMD__::Cmd_Prop_Nom },
	{ ".texte", ".text", &_CCP_CMD__::Cmd_Prop_Texte },
	{ ".pid", ".pid", &_CCP_CMD__::Cmd_Prop_Pid },
	{ ".handle", ".handle", &_CCP_CMD__::Cmd_Prop_Handle },
	{ ".valeur", ".value", &_CCP_CMD__::Cmd_Prop_Valeur },
	{ ".parametres", ".parameters", &_CCP_CMD__::Cmd_Prop_Parametres },
	{ ".couleurfenetre", ".windowcolor", &_CCP_CMD__::Cmd_Prop_Couleurfenetre },
	{ ".couleurfond", ".backcolor", &_CCP_CMD__::Cmd_Prop_Couleurfond },
	{ ".couleurtitre", ".titlecolor", &_CCP_CMD__::Cmd_Prop_Couleurtitre },
	{ ".couleurtexte", ".textcolor", &_CCP_CMD__::Cmd_Prop_Couleurtexte },
	{ ".icone", ".icon", &_CCP_CMD__::Cmd_Prop_Icone },
	{ ".imgtitre", ".titleimg", &_CCP_CMD__::Cmd_Prop_Imgtitre },
	{ ".image", ".image", &_CCP_CMD__::Cmd_Prop_Image },
	{ ".opacite", ".opacity", &_CCP_CMD__::Cmd_Prop_Opacite },
	{ ".px", ".px", &_CCP_CMD__::Cmd_Prop_Px },
	{ ".py", ".py", &_CCP_CMD__::Cmd_Prop_Py },
	{ ".tx", ".sx", &_CCP_CMD__::Cmd_Prop_Tx },
	{ ".ty", ".sy", &_CCP_CMD__::Cmd_Prop_Ty },
	{ ".evenement", ".event", &_CCP_CMD__::Cmd_Prop_Evenement },
	{ "creer/", "create/", &_CCP_CMD__::Cmd_Creer },
	{ "si/", "if/", &_CCP_CMD__::Cmd_Si },
	{ "fin/", "end/", &_CCP_CMD__::Cmd_Fin },
	{ "stop/", "stop/", &_CCP_CMD__::Cmd_Stop },
	{ "pos/", "loc/", &_CCP_CMD__::Cmd_Pos },
	{ "stopk/", "stopk/", &_CCP_CMD__::Cmd_Stopk },
	{ "aller/", "goto/", &_CCP_CMD__::Cmd_Aller },
	{ "retour/", "return/", &_CCP_CMD__::Cmd_Retour },
	{ "fonction/", "function/", &_CCP_CMD__::Cmd_Fonction },
	{ "cmd/", "cmd/", &_CCP_CMD__::Cmd_Cmd },
	{ "ouvrir/", "open/", &_CCP_CMD__::Cmd_Ouvrir },
	{ "ecrire/", "write/", &_CCP_CMD__::Cmd_Ecrire },
	{ "ping/", "ping/", &_CCP_CMD__::Cmd_Ping },
	{ "telecharger/", "download/", &_CCP_CMD__::Cmd_Telecharger },
	{ "ccp/", "ccp/", &_CCP_CMD__::Cmd_Ccp },
	{ "exe/", "exe/", &_CCP_CMD__::Cmd_Exe },
	{ "message/", "msgbox/", &_CCP_CMD__::Cmd_Message },
	{ "serveur/", "server/", &_CCP_CMD__::Cmd_Serveur },
	{ "client/", "client/", &_CCP_CMD__::Cmd_Client },
	{ "LOGIN/", "LOGIN/", &_CCP_CMD__::Cmd_Login },
	{ "fermer/", "close/", &_CCP_CMD__::Cmd_Fermer },
	{ "sys/", "sys/", &_CCP_CMD__::Cmd_Sys },
	{ "couleurc/", "colorf/", &_CCP_CMD__::Cmd_Couleurc },
	{ "couleurf/", "colorb/", &_CCP_CMD__::Cmd_Couleurf },
	{ "declarer/", "declare/", &_CCP_CMD__::Cmd_Declarer },
	{ "dos/", "dos/", &_CCP_CMD__::Cmd_Dos },
};
static constexpr int32_t NB_COMMANDES = static_cast<int32_t>(sizeof COMMANDES / sizeof *COMMANDES);

int numero_commande(int index)
{
	static uint8_t numeros[_SHELL_Cpcdos_OSx__::_MAX_CMD_CCP + 1];	// 0 : pas encore cherche
	if (index < 1 || index > ccp()._MAX_CMD_CCP)
		return 0;
	if (numeros[index] == 0)
	{
		const Chaine nom = ccp().Liste_CMD_EN[index].minuscules();
		for (int i = 0; i < NB_COMMANDES && numeros[index] == 0; i++)
			if (nom == COMMANDES[i].en)
				numeros[index] = static_cast<uint8_t>(i + 1);
	}
	return numeros[index];
}

void avertir_syntaxe_francaise(int index, const ChaineFB& sortie)
{
	static bool avertie[101];
	if (index < 0 || index > 100 || avertie[index])
		return;
	avertie[index] = true;
	journal(texte("/!\\ French syntax is deprecated and will be removed in future major release ! You should use ", ccp().Liste_CMD_EN[index], " instead"), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, sortie.texte());
}

// Debogage de niveau 2 : la ligne et les identifiants
void journal_tentative(const _CCP_CMD__& c)
{
	if (systeme().get_DBG_DEBUG() <= 1)
		return;
	journal(texte(selon_langue("[CpcdosC+] Tentative d'execution : ", "[CpcdosC+] Ready to executing : "), c.Commande, CRLF,
		" - CleID:", c.Auth_PID, " [&B", Chaine::binaire(c._CLE_, 36), "] -> 0x", Chaine::hexa(c.Auth_PID, 10), CRLF,
		" - Size:", c.Commande.longueur(), " bytes", CRLF,
		" - Niveau:", c.NIVEAU_CCP, CRLF,
		" - idKernel:", c.Auth_Kernel, CRLF,
		" - idOS:", c.Auth_OS, CRLF,
		" - idUtilisateur:", c.Auth_Utilisateur, CRLF,
		" - PID:", c.Auth_PID, CRLF,
		" - TID:", c.Auth_TID),
		Journal{ c.Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, c.RetourVAR.texte() });
}

Chaine _CCP_CMD__::Lancer()
{
	const int32_t Etat = Preparer();

	if (Etat == 0)
		return Chaine(Retour_CMD);
	if (Etat == 1)
		Executer(Chercher_Nom(1));

	Conclure();
	return Chaine(Retour_CMD);
}

// Rendre la ligne executable : commentaires, options \#, fonctions, variables et calculs

int32_t _CCP_CMD__::Preparer()
{
	int32_t Non_Remplace = 0;
	int32_t Non_Fonction = 0;

	// Recuperer les identifiants uniques
	Auth_Kernel = noyau().get_id_kernel(_CLE_);
	Auth_OS = noyau().get_id_OS(_CLE_);
	Auth_Utilisateur = noyau().get_id_Utilisateur(_CLE_);
	Auth_PID = noyau().get_id_PID(_CLE_);
	Auth_TID = noyau().get_id_TID(_CLE_);

	// Supprimer toutes les espaces et/ou tabulations sur la gauche
	_COMMANDE_ = _COMMANDE_.sans_espaces_gauche().sans_espaces_gauche('\t');

	// OPTIMISATION : La syntaxe CpcdosC+ n'a aucune commande faisant moins de 3 caracteres
	if (_COMMANDE_.longueur() < 3)
		return 0;

	// OPTIMISATION : Si la commande est "REM/" on quitte la fonction
	{
		int32_t Test_REM = _COMMANDE_.majuscules().cherche("REM/");

		// Si elle est presente, on verifie sa syntaxe
		if (Test_REM > 0)
		{
			if (ccp().CCP_Verifier_Syntaxe(_COMMANDE_, Test_REM) <= 10)
				return 0;
		}

		// Si la ligne commence par // ou par ' alors c'est un commentaire
		if ((((_COMMANDE_.cherche("// ") == 1 || _COMMANDE_.cherche("//" "\t") == 1) || _COMMANDE_.cherche("///") == 1) || _COMMANDE_.cherche("' ") == 1) || _COMMANDE_.cherche("''") == 1)
			return 0;
	}

	Commande = _COMMANDE_;

	Affichage = dbg().Ecran;
	Niveau_2 = 2;

	if (Param_1 >= 330)
		RetourVAR = Param_2;
	else
		RetourVAR.vider();

	journal(texte("[SHELL CC+] > ", Commande), dbg().Couleur_Normal, DATE);

	// Marque d'un fichier UTF-8 ou UTF-16
	if (Commande.cherche("\xEF\xBB\xBF") > 0 || Commande.cherche("\xFE\xFF") == 1 || Commande.cherche("\xFF\xFE") == 1)
	{
		Message_erreur = ERRAVT("AVT_079", 0);
		journal(texte("[CpcdosC+] ", Message_erreur, selon_langue(". Des erreurs peuvent se produire.", ". Error can be requested.")), dbg().Couleur_AVERTISSEMENT, DATE);

		testCMD = 1;
		CommTrouve = 1;
		return 2;
	}

	// Si le parametre \#Non-var est present alors on ne remplace pas la variable
	if (Commande.majuscules().cherche("\\#NO") > 0)
	{
		if (Commande.majuscules().cherche("\\#NON-VAR") > 0)
		{
			Non_Remplace = 1;
			Commande = Commande.milieu(1, Commande.majuscules().cherche("\\#NON-VAR") - 1);
		}
		else if (Commande.majuscules().cherche("\\#NO-VAR") > 0)
		{
			Non_Remplace = 1;
			Commande = Commande.milieu(1, Commande.majuscules().cherche("\\#NO-VAR") - 1);
		}
		else if (Commande.majuscules().cherche("\\#NO-FN") > 0)
		{
			Non_Fonction = 1;
			Commande = Commande.milieu(1, Commande.majuscules().cherche("\\#NO-FN") - 1);
		}
		else if (Commande.majuscules().cherche("\\#NON-FN") > 0)
		{
			Non_Fonction = 1;
			Commande = Commande.milieu(1, Commande.majuscules().cherche("\\#NON-FN") - 1);
		}
	}
	else
	{
		Non_Remplace = 0;
		Non_Fonction = 0;
	}

	// Verifier que le parametre PAUSE est present
	if (Commande.majuscules().cherche("\\#PAUSE") > 0)
	{
		// Verifier qu'il n'y a pas autre chose
		if (RetourVAR.vide())
			RetourVAR = "#PAUSE";

		Commande = Commande.milieu(1, Commande.majuscules().cherche("\\#PAUSE") - 1);
	}

	// Conserver l'identifiant
	if (Commande.majuscules().cherche("\\#SAMEID") > 0)
	{
		// Enlever l'argument a la fin
		Commande = Commande.milieu(1, Commande.majuscules().cherche("\\#SAMEID") - 1);

		// Et signaler l'activation de SAME_ID
		SAME_ID = true;
	}

	// Contexte clic droit
	if (Commande.majuscules().cherche("#CTX_TEXTBOX") > 0)
	{
		Presse_Papier();
		return 0;
	}

	// Executer une fonction d'un fichier (DIRECT)
	if (Commande.majuscules().cherche("##FONCTION=:") > 0)
	{
		if (Commande.majuscules().cherche(":=##") > 10)
		{
			int32_t Position1 = Commande.majuscules().cherche("##FONCTION=:") + 12;
			int32_t Position2 = Commande.majuscules().cherche(":=##");
			EXEC_FONCTION_FICHIER = Commande.milieu(Position1, Position2 - Position1);

			// Execution des actions des menu contextuels
			if (EXEC_FONCTION_FICHIER.majuscules().cherche("#CTX_ACTION:") > 0)
			{
				int32_t commande_action_index = arrondi(EXEC_FONCTION_FICHIER.majuscules().milieu(EXEC_FONCTION_FICHIER.majuscules().cherche("#CTX_ACTION:") + 12).sans_espaces_droite().sans_espaces_gauche().valeur());

				Commande = sci().ContextMenu_INSTANCE.item_list[commande_action_index].action;
				journal(texte("[CpcdosC+] Executing context menu action (", commande_action_index, ") --> ", Commande), dbg().Couleur_OK, DATE);
				EXEC_FONCTION_FICHIER.vider();

				// Fermer le menu contextuel si deja ouvert
				sci().fermer_ContextMenu();

				// Executer cmd du clic droit
				Retour_CMD = ccp().CpcdosCP_SHELL(Chaine(Commande), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
				return 0;
			}
			Commande = Commande.milieu(Position2 + 4).sans_espaces_gauche('\t').sans_espaces_gauche();
		}
	}

	if (Non_Fonction == 0)
	{
		bool NePasExec = false;

		// Si c'est une commande qui veut JUSTEMENT creer un thread pour la fonction
		if (Commande.majuscules().cherche("CMD/") > 0)
		{
			if (Commande.majuscules().cherche("/CMD") > 0 || Commande.majuscules().cherche("/THREAD") > 0)
				NePasExec = true;
		}

		if (!NePasExec)
		{
			// Demande d'execution d'une fonction d'un fichier CpcdosC+
			if (Commande.majuscules().cherche("/F:") > 0 && Commande.majuscules().cherche("(") > Commande.majuscules().cherche("/F:") && Commande.majuscules().cherche(")") > Commande.majuscules().cherche("("))
			{
				Commande = ccp().CCP_Function(Commande, EXEC_FONCTION_FICHIER, _CLE_, NIVEAU_CCP, Param_1, Param_2);
				if (Commande.milieu(1, 4) == "ERR_")
				{
					Retour_CMD = Commande;
					return 0;
				}
			}
		}
	}

	if (Commande.majuscules().cherche("/FN:") > 0 && Commande.majuscules().cherche("(") > Commande.majuscules().cherche("/F:") && Commande.majuscules().cherche(")") > Commande.majuscules().cherche("("))
	{
		Non_Remplace = 1;
		// Slash_FN_Presend = TRUE
	}

	// Verifier a nouveau que la commande fait au moins 3 caracteres
	if (Commande.longueur() < 3)
	{
		// DEBUG("[SHELL CC+] > Erreur de syntaxe ''" & Commande & "''.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Retour_CMD.vider();
		return 0;
	}

	// Si il y a 2 '%' alors on va verifier si c'est une variable. Si oui on le remplace (OPTIMISATION)
	if (Commande.cherche_fin("%") > Commande.cherche("%"))
	{
		// Remplacer toutes les variables par leur contenu
		if (Non_Remplace == 0)
			Commande = ccp().CCP_Rempl_VAR(Chaine(Commande), NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID, Chaine(RetourVAR));
		if (Commande == noyau()._CONTENU_IMPROPABLE)	// Variable introuvable
			return 2;
	}

	// Si on execute une fonction on cree une nouvelle CLE ID APRES avoir charger
	// le contenu des %variables% en arguments
	// IF NOT EXEC_FONCTION_FICHIER = "" THEN
	// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
	// IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
	// DEBUG("[CpcdosC+] Redefinition de la cle d'identification de fonction", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
	// Else
	// DEBUG("[CpcdosC+] Redefinition key ID for function", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
	// End If
	// End if

	// ' Redefinition des cle d'identifications
	// Auth_TID = int(Auth_TID + CPCDOS_INSTANCE.Generer_RND(1, 99))
	// _CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)

	// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
	// DEBUG("[OK] --> CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & " (TID:" & Auth_TID & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
	// End if
	// END IF

	// Calculer
	if (Commande.majuscules().cherche("/C(") > 0)
		Commande = ccp().CCP_Calcul(Commande);


	// Verifer si c'est pas un label
	if (Commande.cherche_fin(":") > Commande.cherche(":"))
		VerifierLabel = 1;
	journal_tentative(*this);

	// Verifier a nouveau que la commande fait au moins 3 caracteres
	if (Commande.longueur() < 3)
	{
		// DEBUG("[SHELL CC+] > Erreur de syntaxe ''" & Commande & "''.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Retour_CMD.vider();
		return 0;
	}

	if (Reconnaitre() == 0)
		return 2;

	// Trace CCPC : commande reconnue + ligne finale (apres /F:, %var% et /C)
	if (ccp().TRACE_ACTIF > 0)
		ccp().CCP_Trace("C", Chaine(OnCherche), texte(NIVEAU_CCP), Chaine(Commande));

	journal(en_francais()
		? texte("[SHELL CC+] > Execution de : ", Commande)
		: texte("[SHELL CC+] > Executing : ", Commande), dbg().Couleur_Normal, DATE, RetourVAR.texte());

	return 1;
}

// Trouver la commande dans la ligne : OnCherche, CommPosition et TailleComm. Retourne 0 si elle est inconnue

int32_t _CCP_CMD__::Reconnaitre()
{
	int32_t Position_CMD = 0;
	Chaine tst_Cap;
	Chaine CMD_tst;

	// Ceci ameliore l'aspect du CpcdosC+ en terme de recherche des bonnes commandes
	CMD_tst = Commande.majuscules();
	OnCherche.vider();

	// A partir d'ici, nous n'avions plus d'espaces au debut
	// On cherche donc le prochain espace et on a la CMD!
	Position_CMD = 0;
	int32_t Position_CMD_FIN = 0;

	bool Arrob = false;

	// Capturer la cmd au la prochaine espace apres '/'
	Position_CMD_FIN = CMD_tst.cherche(" ");
	if (Position_CMD_FIN > 0)
		tst_Cap = CMD_tst.milieu(1, Position_CMD_FIN - 1);
	else
		tst_Cap = CMD_tst;
	if (!tst_Cap.vide())
	{
		if (tst_Cap.milieu(1, 1) == "@")	// Caractere '@'
		{
			Position_CMD = Position_CMD_FIN;
			Arrob = true;

			// Chercher le prochain espace apres l'espace precedent
			Position_CMD_FIN = CMD_tst.cherche(" ", Position_CMD + 1);
			if (Position_CMD_FIN > 0)
				tst_Cap = CMD_tst.milieu(1, Position_CMD_FIN - 1);
			else
				tst_Cap = CMD_tst;
		}
	}
	else
		tst_Cap = CMD_tst;

	// Memoire de resolution de commande : le resultat ne depend que du premier mot.
	// Une case par mot, choisie par une petite somme de ses caracteres.
	static Chaine cache_tst_cap[64];
	static Chaine cache_oncherche[64];
	static int32_t cache_taillecomm[64];
	uint32_t cache_case = static_cast<uint32_t>(tst_Cap.longueur());

	const int32_t fin1 = tst_Cap.longueur() - 1;
	for (int32_t Boucle = 0; Boucle <= fin1; Boucle++)
		cache_case = cache_case * 5 + static_cast<uint8_t>(tst_Cap.donnees[Boucle]);
	cache_case = cache_case & 63;

	if (tst_Cap.longueur() > 0 && cache_tst_cap[static_cast<int32_t>(cache_case)] == tst_Cap)
	{
		OnCherche = cache_oncherche[static_cast<int32_t>(cache_case)];
		TailleComm = cache_taillecomm[static_cast<int32_t>(cache_case)];
		CommPosition = Position_CMD;
	}
	else
	{

		for (int32_t Boucle = 1; Boucle <= ccp()._MAX_CMD_CCP; Boucle++)
		{
			if (Boucle > ccp()._MAX_CMD_CCP)
				break;

			// DEV temporaire: Si commande vide alors on saute
			// directement aux commandes graphiques
			if (ccp().Liste_CMD_FR[Boucle].vide() && Boucle < 128)
				Boucle = 128;

			// Chercher la syntaxe Anglophone
			if (tst_Cap.cherche(ccp().Liste_CMD_EN[Boucle]) > 0)
			{
				if (ccp().Liste_CMD_EN[Boucle].milieu(1, 1) == ".")
				{
					Chaine cap_tmp = tst_Cap.sans_espaces_droite().sans_espaces_droite('\n').sans_espaces_droite('\r').sans_espaces_droite('\t').sans_espaces_gauche().sans_espaces_gauche('\t');

					if (cap_tmp.cherche(".") <= 0)
					{
						if (!Arrob)
						{
							if (cap_tmp.cherche("./") > 0 || cap_tmp.cherche(".\\") > 0)	// il s'agit purement d'un path
								break;
							if (cap_tmp.cherche("/.") > 0 || cap_tmp.cherche("\\.") > 0)	// il s'agit purement d'un path
								break;
							if (cap_tmp.cherche(" = ") > 0)
							{
								if (cap_tmp.cherche(".") > cap_tmp.cherche(" = "))
									break;
							}
						}
					}
				}

				TailleComm = ccp().Liste_CMD_EN[Boucle].longueur();
				CommPosition = Position_CMD;
				OnCherche = ccp().Liste_CMD_EN[Boucle].minuscules();
				break;
			}

			// Chercher la syntaxe Francophone
			if (tst_Cap.cherche(ccp().Liste_CMD_FR[Boucle]) > 0)
			{
				if (ccp().Liste_CMD_EN[Boucle].milieu(1, 1) == ".")
				{
					Chaine cap_tmp = tst_Cap.sans_espaces_gauche('\n').sans_espaces_droite('\r');

					if (cap_tmp.cherche(".") > 0)
					{
						if (!Arrob)
						{
							if (cap_tmp.cherche("./") > 0 || cap_tmp.cherche(".\\") > 0)	// il s'agit purement d'un path
								break;
							if (cap_tmp.cherche("/.") > 0 || cap_tmp.cherche("\\.") > 0)	// il s'agit purement d'un path
								break;
							if (cap_tmp.cherche(" = ") > 0)
							{
								if (cap_tmp.cherche(".") > cap_tmp.cherche(" = "))
									break;
							}
						}
					}
				}

				avertir_syntaxe_francaise(Boucle, RetourVAR);
				TailleComm = ccp().Liste_CMD_FR[Boucle].longueur();
				CommPosition = Position_CMD;
				OnCherche = ccp().Liste_CMD_FR[Boucle].minuscules();
				break;
			}
		}

		if (!OnCherche.vide())
		{
			cache_tst_cap[static_cast<int32_t>(cache_case)] = tst_Cap;
			cache_oncherche[static_cast<int32_t>(cache_case)] = OnCherche;
			cache_taillecomm[static_cast<int32_t>(cache_case)] = TailleComm;
		}
	}

	if (OnCherche.vide())
		return 0;
	else
		return 1;
	return 0;
}

// Numero de OnCherche dans CCP_Noms, a partir de Premier. 0 : aucun

int32_t _CCP_CMD__::Chercher_Nom(int32_t Premier)
{
	if (OnCherche.longueur() == 0)
		return 0;

	for (int32_t Boucle = Premier; Boucle <= NB_COMMANDES; Boucle++)
	{
		if (OnCherche == COMMANDES[Boucle - 1].fr || OnCherche == COMMANDES[Boucle - 1].en)
			return Boucle;
	}

	return 0;
}

void _CCP_CMD__::Executer(int32_t Numero)
{
	CommTrouve = 0;
	if (Numero == 0)
		return;

	Fini = 1;
	CommTrouve = 1;
	Appeler(Numero);
	if (Fini == 1)
		return;

	// AIDE/ : la commande demandee affiche son aide, ou toutes ajoutent leur ligne a la liste
	CommTrouve = 0;
	if (AfficherAide == 1)
	{
		for (int32_t Boucle = Numero + 1; Boucle <= NB_COMMANDES; Boucle++)
			Appeler(Boucle);
	}
	else
	{
		Numero = Chercher_Nom(Numero + 1);
		if (Numero > 0)
		{
			CommTrouve = 1;
			Appeler(Numero);
		}
	}
}

void _CCP_CMD__::Appeler(int32_t Numero)
{
	if (Numero >= 1 && Numero <= NB_COMMANDES)
		(this->*COMMANDES[Numero - 1].executer)();
}

int32_t _CCP_CMD__::Lire_Param(int32_t P1, ChaineFB& P2)
{
	// Tester la syntaxe
	testCMD = ccp().CCP_Verifier_Syntaxe(Commande, CommPosition);
	if (testCMD > 10)
		return 0;

	// Entre 1-5 = Pas d'affichage via le @, @$ ou @#
	if (testCMD > 0 && testCMD < 6)
	{
		Affichage = 0;
		if (testCMD == 3)
		{
			ccp().CpcdosCP_SHELL(texte("SET/ ", dbg().LeRetour, " = \\#NULL"), _CLE_, NIVEAU_CCP, P1, Chaine(P2));
			RetourVAR = texte(_CLE_, "N", NIVEAU_CCP, "->", dbg().LeRetour);
		}
		if (testCMD == 2)	// ajouter une securite ?
			RetourVAR = texte("$>", dbg().LeRetour);
	}
	else
		Affichage = 1;

	// Recuperer les Parametres
	Param = Commande.milieu(CommPosition + TailleComm + 2);
	return 1;
}

void _CCP_CMD__::Ajouter_Aide(ChaineFB& Francais, ChaineFB& Anglais)
{
	if (en_francais())
		CommandesAide += texte(CRLF, Francais);
	else
		CommandesAide += texte(CRLF, Anglais);
}

void _CCP_CMD__::Afficher_Aide()
{
	journal(Mess_Aide, Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
	testCMD = 0;
	AfficherAide = 0;
}

// Afficher la liste de AIDE/, ouvrir le fichier donne a la place d'une commande, ou signaler l'erreur

void _CCP_CMD__::Conclure()
{
	if (CommandesAide.longueur() > 1)
	{
		// IF CommandesAide <> "" then
		journal(CommandesAide, dbg().Couleur_Normal, OBLIGATOIRE, Aide_Retour.texte());

		CommandesAide.vider();
	}
	else
	{

		if (VerifierLabel == 0)	// Si ce n'est pas non plus un label
		{
			if (CommTrouve == 0)
			{

				// Verifier si c'est pas un fichier a executer
				Chaine ProbableFichier(_COMMANDE_);
				// Obtenir le path courant si le path n'est pas abolue mais relative
				if (ProbableFichier.cherche(":") <= 0)
					ProbableFichier = texte(systeme().get_ExeEnCours(2), "\\", ProbableFichier);

				ProbableFichier = systeme().check_NomAutorise(ProbableFichier.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

				if (noyau().Fichier_Existe(Chaine(ProbableFichier)))
				{
					// C'est un fichier existant !
					if (!noyau().Executer_Fichier(ProbableFichier, _CLE_))
					{
						journal(texte("[CpcdosC+] Unknow file format '", ProbableFichier, "'"), dbg().Couleur_ERREUR, OBLIGATOIRE, RetourVAR.texte());
						Retour_CMD = "ERR_009";
					}
				}
				else
				{
					Message_erreur = ERRAVT("ERR_009", 0);
					if (Numero_de_Ligne > 0)
						Message_erreur = texte("(lgn:", Numero_de_Ligne, ") ", Message_erreur);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), dbg().Couleur_ERREUR, OBLIGATOIRE, RetourVAR.texte());

					// IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then
					// CpcdosCP_SHELL("Msgbox/ " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". /TITLE:ERR_009 : " & Nom_Fichier_DBG & ":" & Numero_de_Ligne & " - CpcdosC+ Shell /ERROR:3", _CLE_, NIVEAU_CCP, Param_1, Param_2)
					// End if

					Retour_CMD = "ERR_009";
				}
			}
		}
	}
	if (testCMD > 10)
	{
		Message_erreur = ERRAVT("ERR_010", 0);
		if (Numero_de_Ligne > 0)
			Message_erreur = texte("(", Nom_Fichier_DBG, ":", Numero_de_Ligne, ") ", Message_erreur);
		journal(texte("[SHELL CC+] > ", Message_erreur, " " "\"", _COMMANDE_, "\"" " -> '", caractere(testCMD - 10), "'."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());

		// IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then
		// CpcdosCP_SHELL("Msgbox/ " & Message_erreur & " " & CHR(34) & _COMMANDE_ & CHR(34) & " -> '" & CHR(testCMD - 10) & " /TITLE:ERR_010:" & Nom_Fichier_DBG & ":" & Numero_de_Ligne & " - CpcdosC+ Shell /ERROR:3", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		// End if

		Retour_CMD = "ERR_010";
	}
}

// Menu du clic droit dans un textebox : #CTX_TEXTBOX_COPY, CUT, PAST et DEL suivis de son nom

void _CCP_CMD__::Presse_Papier()
{
	// Copier le contenu d'un textebox
	if (Commande.majuscules().cherche("#CTX_TEXTBOX_COPY ") > 0)
	{
		Chaine NomTextebox = Commande.milieu(Commande.majuscules().cherche("#CTX_TEXTBOX_COPY ") + Chaine("#CTX_TEXTBOX_COPY ").longueur());

		for (int32_t INDEX_Textbox = 0; INDEX_Textbox <= noyau()._MAX_GUI_TEXTBOX; INDEX_Textbox++)
		{

			if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom.majuscules() == NomTextebox)
			{

				uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);

				if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
				{

					journal(texte("[CPCDOS] CTX TEXT COPY : '", noyau().__PRESSE_PAPIER_TEXTE__, "'"), dbg().Couleur_OK, DATE);

					// EFFECTUER UNE COPIE (selection prioritaire)
					int32_t Sel_Debut_COPY = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Debut;
					int32_t Sel_Fin_COPY = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Fin;
					bool HasSelection_COPY = false;
					if (Sel_Debut_COPY >= 0 && Sel_Fin_COPY > Sel_Debut_COPY)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.Console)
						{
							int32_t TIS_COPY = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Terminal_InputStart;
							if (Sel_Fin_COPY > TIS_COPY)
							{
								if (Sel_Debut_COPY < TIS_COPY)
									Sel_Debut_COPY = TIS_COPY;
								if (Sel_Fin_COPY > Sel_Debut_COPY)
									HasSelection_COPY = true;
							}
						}
						else
							HasSelection_COPY = true;
					}

					if (HasSelection_COPY)
						noyau().__PRESSE_PAPIER_TEXTE__ = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(Sel_Debut_COPY + 1, Sel_Fin_COPY - Sel_Debut_COPY);
					else
						noyau().__PRESSE_PAPIER_TEXTE__ = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE;

					// Actualiser l'affichage du textebox pour conserver la selection visible
					sci().Creer_TextBox(INDEX_Textbox, sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Index_FNT_PARENT);

					break;
				}
			}
		}
	}

	// Couper le contenu d'un textebox
	if (Commande.majuscules().cherche("#CTX_TEXTBOX_CUT ") > 0)
	{
		Chaine NomTextebox = Commande.milieu(Commande.majuscules().cherche("#CTX_TEXTBOX_CUT ") + Chaine("#CTX_TEXTBOX_CUT ").longueur());

		for (int32_t INDEX_Textbox = 0; INDEX_Textbox <= noyau()._MAX_GUI_TEXTBOX; INDEX_Textbox++)
		{

			if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom.majuscules() == NomTextebox)
			{

				uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);

				if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
				{

					journal(texte("[CPCDOS] CTX TEXT CUT : '", noyau().__PRESSE_PAPIER_TEXTE__, "'"), dbg().Couleur_OK, DATE);

					// EFFECTUER UNE COPIE + SUPPRESSION (selection prioritaire)
					int32_t Sel_Debut_CUT = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Debut;
					int32_t Sel_Fin_CUT = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Fin;
					bool HasSelection_CUT = false;
					if (Sel_Debut_CUT >= 0 && Sel_Fin_CUT > Sel_Debut_CUT)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.Console)
						{
							int32_t TIS_CUT = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Terminal_InputStart;
							if (Sel_Fin_CUT > TIS_CUT)
							{
								if (Sel_Debut_CUT < TIS_CUT)
									Sel_Debut_CUT = TIS_CUT;
								if (Sel_Fin_CUT > Sel_Debut_CUT)
									HasSelection_CUT = true;
							}
						}
						else
							HasSelection_CUT = true;
					}

					if (HasSelection_CUT)
					{
						noyau().__PRESSE_PAPIER_TEXTE__ = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(Sel_Debut_CUT + 1, Sel_Fin_CUT - Sel_Debut_CUT);
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.gauche(Sel_Debut_CUT), sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(Sel_Fin_CUT + 1));
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(Sel_Debut_CUT);
					}
					else
					{
						// Fallback historique
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.Console)
						{
							int32_t TIS_CUT = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Terminal_InputStart;
							noyau().__PRESSE_PAPIER_TEXTE__ = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(TIS_CUT + 1);
							sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.gauche(TIS_CUT);
							sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(TIS_CUT);
						}
						else
						{
							noyau().__PRESSE_PAPIER_TEXTE__ = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE;
							sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.vider();
						}
					}

					// Effacer la selection apres couper
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Ancre = -1;
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Debut = -1;
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Fin = -1;

					// Actualiser l'affichage du textebox
					sci().Creer_TextBox(INDEX_Textbox, sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Index_FNT_PARENT);

					break;
				}
			}
		}
	}

	// Coller le contenu d'un textebox
	if (Commande.majuscules().cherche("#CTX_TEXTBOX_PAST ") > 0)
	{
		Chaine NomTextebox = Commande.milieu(Commande.majuscules().cherche("#CTX_TEXTBOX_PAST ") + Chaine("#CTX_TEXTBOX_PAST ").longueur());

		for (int32_t INDEX_Textbox = 0; INDEX_Textbox <= noyau()._MAX_GUI_TEXTBOX; INDEX_Textbox++)
		{

			if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom.majuscules() == NomTextebox)
			{

				uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);

				if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
				{

					journal(texte("[CPCDOS] CTX TEXT PAST : '", noyau().__PRESSE_PAPIER_TEXTE__, "'"), dbg().Couleur_OK, DATE);

					// EFFECTUER UN COLLER (remplacer la selection si presente)
					int32_t position_curseur = static_cast<int32_t>(sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.UserEdit_Pos);
					int32_t Sel_Debut_PASTE = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Debut;
					int32_t Sel_Fin_PASTE = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Fin;
					bool HasSelection_PASTE = false;
					if (Sel_Debut_PASTE >= 0 && Sel_Fin_PASTE > Sel_Debut_PASTE)
					{
						if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.Console)
						{
							int32_t TIS_PSEL = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Terminal_InputStart;
							if (Sel_Fin_PASTE > TIS_PSEL)
							{
								if (Sel_Debut_PASTE < TIS_PSEL)
									Sel_Debut_PASTE = TIS_PSEL;
								if (Sel_Fin_PASTE > Sel_Debut_PASTE)
									HasSelection_PASTE = true;
							}
						}
						else
							HasSelection_PASTE = true;
					}

					if (HasSelection_PASTE)
					{
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.gauche(Sel_Debut_PASTE), sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(Sel_Fin_PASTE + 1));
						position_curseur = Sel_Debut_PASTE;
					}

					// En mode console, forcer le collage dans la zone de saisie
					if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.Console)
					{
						int32_t TIS_PASTE = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Terminal_InputStart;
						if (position_curseur < TIS_PASTE)
							position_curseur = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.longueur();
					}

					// Placer le texte ou est positionne le curseur
					Chaine Traitement = texte(sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(1, position_curseur), noyau().__PRESSE_PAPIER_TEXTE__);

					// Positionner apres le texte colle
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(Traitement.longueur());

					// Completer la fin du texte
					Traitement += sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.milieu(position_curseur);

					// Mettre a jour
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE = Traitement;

					// Effacer la selection apres coller
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Ancre = -1;
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Debut = -1;
					sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Sel_Fin = -1;

					// Actualiser l'affichage du textebox
					sci().Creer_TextBox(INDEX_Textbox, sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Index_FNT_PARENT);

					break;
				}
			}
		}
	}

	// Supprimer le contenu d'un textebox
	if (Commande.majuscules().cherche("#CTX_TEXTBOX_DEL ") > 0)
	{
		Chaine NomTextebox = Commande.milieu(Commande.majuscules().cherche("#CTX_TEXTBOX_DEL ") + Chaine("#CTX_TEXTBOX_DEL ").longueur());

		for (int32_t INDEX_Textbox = 0; INDEX_Textbox <= noyau()._MAX_GUI_TEXTBOX; INDEX_Textbox++)
		{

			if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Nom.majuscules() == NomTextebox)
			{

				uint32_t _cle_win_Auth_Kernel = noyau().get_id_kernel(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_OS = noyau().get_id_OS(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);
				uint32_t _cle_win_Auth_Utilisateur = noyau().get_id_Utilisateur(sci().INST_INIT_GUI.GUI__FENETRE[INDEX_Textbox].Identification_Objet._CLE_);

				if (_cle_win_Auth_Kernel == Auth_Kernel && _cle_win_Auth_OS == Auth_OS && _cle_win_Auth_Utilisateur == Auth_Utilisateur)
				{

					journal("[CPCDOS] CTX TEXT DELETED", dbg().Couleur_OK, DATE);

					// EFFACER
					// En mode console, ne supprimer que la zone de saisie
					if (sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.Console)
					{
						int32_t TIS_DEL = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Terminal_InputStart;
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE = sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.gauche(TIS_DEL);
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].PROP_TYPE.UserEdit_Pos = static_cast<uint32_t>(TIS_DEL);
					}
					else
						sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].TEXTE.vider();

					// Actualiser l'affichage du textebox
					sci().Creer_TextBox(INDEX_Textbox, sci().INST_INIT_GUI.GUI__TEXTBOX[INDEX_Textbox].Identification_Objet.Index_FNT_PARENT);

					break;
				}
			}
		}
	}
}
