#include "commande.h"

// Moteur/SHELL CpcdosC+ - Interpreteur commandes

// Par Sebastien FAVIER
// Reecriture le 16/01/2017
// Mise a jour le 27/06/2020

// 27-01-2020	: Modification du texte de GUI/
// Ajout de la commande ACUTALISER/
// 16-10-2018	: Adaptation 2.1 beta 1.1
// 17-01-2018	: CORRECTION de la commande Fermer/ (Close/ en angais)
// La fermeture par le Handle, et Thread ID ne fonctionnait pas
// + Ajout du parametre SYS/ /BITMAP , /LISTE , /TAILLE , /RECHARGER
// 17-12-2017	: AJOUT du CheckBox/ et de l'effet de survole
// + AJOUT de l'effet de survole du bouton
// 16-12-2017	: AJOUT de l'argument DIR/ /B pour afficher les informations breves des repertoires
// 14-12-2017	: AJOUT des parametres SYS/ /OS:NomDeOS pour switcher sur un autre OS
// Demarrer/ NomDeOS pour demarrer un OS
// IUG/ /OS:NomDeOS Pour afficher le graphique d'un OS
// 11-12-2017	: CORRECTION des arguments de fonctions qui etaient ressortait toujours en majuscule.
// 06-12-2017	: CORRECTION IMPORTANTE de bugs d'allocation memoire a chaud
// Ajout des scopes pour separer les bloc de memoires prives
// 22-11-2017	: AJOUT de BarreProgression/ (ProgressBar/ en anglais) et de la propriete .VALEUR (.VALUE en anglais)
// 21-11-2017 	: AJOUT de la commande REP/ (DIR/ en anglais) pour lister le contenu des repertoires avec les filtres '.\*'
// 19-11-2017	: MODIFICATION/OPTIMISATION de la leture des commentaires completement jumpe
// + CORRECTION de la lecture des fonctions en commentaires
// 14-11-2017	: CORRECTION de la commande anglaise "TextBlock/" qui n'etait pas reconnue par le SHELL
// Modification des varariables des executables "_EXE_**"
// 11-11-2017	: AJOUT (fin) des commandes SUPPRIMER/ RENOMMER/ DOSSIER/ COPIER/
// 07-11-2017	: CORRECTION d'un bug interne lors d'utilisation de variables apres l'utilisation d'une commande graphique
// qui remplacait le numero de TID par celui de l'objet graphique en cours d'operation.
// 19-10-2017	: AJOUT de la possibilite de recuperer le contenu des proprietes graphiques via @#
// + Correction le 31-10-2017 en ajoutant le nom de variable apres le '#' et lancer un FIX/
// 19-09-2017	: AJOUT du parametre SYS/ /PROCESSUS pour creer un nouveau processus et donc nouveau PID
// 17-09-2017	: AJOUT des fonctions de fermeture des objets par HANDLE et NOM processus
// 15-09-2017	: AJOUT de la notion du 'handle' pour unifier toutes instance graphiques
// 17-08-2017	: AJOUT des commandes de gestion des ports COM
// 14-08-2017	: AJOUT de la precision evenementielle (Preciser le ou les nom d'evenements)
// Afin d'optimiser la recherche de fonctions.
// 18-07-2017	: AJOUT de SYS/ /OS avec
// + /update pour mettre a jour la liste des OS
// + /Liste pour afficher la liste des OS
// + /nb pour afficher le nombre d'OS
// 06-07-2017	: CORRECTION d'un probleme de fonctions introuvables declares lies a la case. Elle n'est plus sensible!
// 21-06-2017	: AJOUT du support de la modification des proprietes graphiques pour la fenetre.
// 30-05-2017	: AJOUT de la propriete PARAMETRES pour les fenetres.
// + Renommage de la propriete TYPE en PARAMETRES (+picturebox)
// 29-05-2017	: AJOUT des proprietes ICONE et environnement graphique personnalisables depuis EV_GUI.CPC
// 26-05-2017	: AJOUT du support evenementielle du CLIC sur picturebox
// 11-05-2017	: CORRECTIONS Sleeps + "SYS/ /DEBUG"
// 09-05-2017	: CORRECTION de la confusion du thread SERVEUR et CLIENT qui affiche "cree" alors que non
// 08-05-2017	: CORRECTION des problemes lie aux niveau de publicites
// 19-04-2017	: Correction du changement de resolution si /MENU = 1
// + Le 'recherche en mode standard' encombrant pour le debugage
// 18-04-2017	: Ajout de \#NON-FN et \#NO-FN pour ne pas executer les fonctions /F:
// + Correction de l'ecran noir apres un stopK/
// 14-04-2017	: Correction de \#PAUSE
// 11-04-2017	: Serveur/ Renvoie '1' s'il a bien ete cree.
// 07-04-2017	: Ajout de la section critique CpcdosC+.
// : SI/ ajout de '=='
// 23-03-2017	: Jout de la gestion des tableaux
// + Creation de tableaux automatiques
// 22-03-2017	: Ajout de FIX/ /TOUCHE /ATOUCHE /KEY /AKEY
// 20-03-2017	: Correction bugs appel de fonctions -> Crash
// + Correction bug niveau privacite dans les fonctions
// + "double lecture" des lignes vides
// + ---> MEGA Optimisation
// + Correction Operande vide SI/ "" = ... toujours vraie
// + Bug SI/ N= ou !=
// 08-03-2017	: Correction bugs de PID & Cle + Retour valeur @# DANS les fonctions + SI/ != string
// 04-02-2017	: SERVEUR/ & CLIENT/ Ajout de l'attente ou attente en millisecondes d'une reception requete avec /ATTENDRE ou /WAIT
// 02-03-2017	: Ajout de FIX/ /Q
// 01-03-2017	: Ajout de \#PAUSE pour mettre en pause les defilement
// 24-02-2017	: Amelioration des erreurs serveur/ client/
// 23-02-2017	: Correction de la commande "Client/ /envoyer:n Serveur/ /stop:n" qui fonctionnait pas
// 22-02-2017 	: Correction & readaptation de la commande COULEURC/, ECRIRE/ et FONCTION/
// 16-02-2017	: FIX/ on peut mettre autant d'espaces avant "=" et meme sans avant et apres
// 14-02-2017	: Finalisation des commandes SERVEUR/ et CLIENT/

void _SHELL_Cpcdos_OSx__::_INIT_CpcdosCP_CMD()
{
	journal(selon_langue("[SHELL] Initialisation du shell ...", "[SHELL] Shell intialization..."), dbg().Couleur_SURBRILLE, SUITE | DATE);
	Liste_CMD_FR[1] = "REM/";
	Liste_CMD_EN[1] = "REM/";
	Liste_CMD_FR[2] = "AIDE/";
	Liste_CMD_EN[2] = "HELP/";
	Liste_CMD_FR[3] = "CLS/";
	Liste_CMD_EN[3] = "CLS/";
	Liste_CMD_FR[4] = "TXT/";
	Liste_CMD_EN[4] = "TXT/";
	Liste_CMD_FR[5] = "FIX/";
	Liste_CMD_EN[5] = "SET/";
	Liste_CMD_FR[6] = "ALLER/";
	Liste_CMD_EN[6] = "GOTO/";
	Liste_CMD_FR[7] = "CCP/";
	Liste_CMD_EN[7] = "CCP/";
	Liste_CMD_FR[8] = "EXE/";
	Liste_CMD_EN[8] = "EXE/";
	Liste_CMD_FR[9] = "SYS/";
	Liste_CMD_EN[9] = "SYS/";
	Liste_CMD_FR[10] = "FERMER/";
	Liste_CMD_EN[10] = "CLOSE/";
	Liste_CMD_FR[11] = "COULEURC/";
	Liste_CMD_EN[11] = "COLORF/";
	Liste_CMD_FR[12] = "STOPK/";
	Liste_CMD_EN[12] = "STOPK/";
	Liste_CMD_FR[13] = "SERVEUR/";
	Liste_CMD_EN[13] = "SERVER/";
	Liste_CMD_FR[14] = "PING/";
	Liste_CMD_EN[14] = "PING/";
	Liste_CMD_FR[15] = "TELECHARGER/";
	Liste_CMD_EN[15] = "DOWNLOAD/";
	Liste_CMD_FR[16] = "DOS/";
	Liste_CMD_EN[16] = "DOS/";
	Liste_CMD_FR[17] = "CMD/";
	Liste_CMD_EN[17] = "CMD/";
	Liste_CMD_FR[18] = "LOGIN/";
	Liste_CMD_EN[18] = "LOGIN/";
	Liste_CMD_FR[19] = "OUVRIR/";
	Liste_CMD_EN[19] = "OPEN/";
	Liste_CMD_FR[20] = "TEXTEBLOC/";
	Liste_CMD_EN[20] = "TEXTBLOCK/";	// correction 14/07/2017 avec le 'LOC/'
	Liste_CMD_FR[21] = "SI/";
	Liste_CMD_EN[21] = "IF/";
	Liste_CMD_FR[22] = "FIN/";
	Liste_CMD_EN[22] = "END/";
	Liste_CMD_FR[23] = "FONCTION/";
	Liste_CMD_EN[23] = "FUNCTION/";
	Liste_CMD_FR[24] = "ECRIRE/";
	Liste_CMD_EN[24] = "WRITE/";
	Liste_CMD_FR[25] = "DECLARER/";
	Liste_CMD_EN[25] = "DECLARE/";
	Liste_CMD_FR[26] = "IUG/";
	Liste_CMD_EN[26] = "GUI/";
	Liste_CMD_FR[27] = "STOP/";
	Liste_CMD_EN[27] = "STOP/";
	Liste_CMD_FR[28] = "RETOUR/";
	Liste_CMD_EN[28] = "RETURN/";
	Liste_CMD_FR[29] = "FENETRE/";
	Liste_CMD_EN[29] = "WINDOW/";
	Liste_CMD_FR[30] = "CREER/";
	Liste_CMD_EN[30] = "CREATE/";
	Liste_CMD_FR[31] = "IMAGEBOX/";
	Liste_CMD_EN[31] = "PICTUREBOX/";
	Liste_CMD_FR[32] = "CLIENT/";
	Liste_CMD_EN[32] = "CLIENT/";
	Liste_CMD_FR[33] = "COULEURF/";
	Liste_CMD_EN[33] = "COLORB/";
	Liste_CMD_FR[34] = "BOUTON/";
	Liste_CMD_EN[34] = "BUTTON/";
	Liste_CMD_FR[35] = "POS/";
	Liste_CMD_EN[35] = "LOC/";
	Liste_CMD_FR[36] = "DEMARRER/";
	Liste_CMD_EN[36] = "START/";
	Liste_CMD_FR[37] = "SUPPRIMER/";
	Liste_CMD_EN[37] = "DELETE/";
	Liste_CMD_FR[38] = "COPIER/";
	Liste_CMD_EN[38] = "COPY/";
	Liste_CMD_FR[39] = "DEPLACER/";
	Liste_CMD_EN[39] = "MOVE/";
	Liste_CMD_FR[40] = "RENOMMER/";
	Liste_CMD_EN[40] = "RENAME/";
	Liste_CMD_FR[41] = "TEXTEBOX/";
	Liste_CMD_EN[41] = "TEXTBOX/";
	Liste_CMD_FR[42] = "DOSSIER/";
	Liste_CMD_EN[42] = "FOLDER/";
	Liste_CMD_FR[43] = "REP/";
	Liste_CMD_EN[43] = "DIR/";
	Liste_CMD_FR[44] = "BARREPROGRESSION/";
	Liste_CMD_EN[44] = "PROGRESSBAR/";
	Liste_CMD_FR[45] = "MESSAGE/";
	Liste_CMD_EN[45] = "MSGBOX/";
	Liste_CMD_FR[46] = "CHECKBOX/";
	Liste_CMD_EN[46] = "CHECKBOX/";
	Liste_CMD_FR[47] = "ACTUALISER/";
	Liste_CMD_EN[47] = "REFRESH/";
	Liste_CMD_FR[48] = "DECOMPRESSER/";
	Liste_CMD_EN[48] = "DECOMPRESS/";
	Liste_CMD_FR[49] = "COMPRESSER/";
	Liste_CMD_EN[49] = "COMPRESS/";
	Liste_CMD_FR[50] = "EXPLORER/";
	Liste_CMD_EN[50] = "EXPLORER/";
	Liste_CMD_FR[51] = "LISTBOX/";
	Liste_CMD_EN[51] = "LISTBOX/";
	// this.Liste_CMD_FR(52) = "fix/"			: this.Liste_CMD_EN(52) = "set/"
	// this.Liste_CMD_FR(53) = "fix/"			: this.Liste_CMD_EN(53) = "set/"
	// this.Liste_CMD_FR(54) = "fix/"			: this.Liste_CMD_EN(54) = "set/"

	// Proprietes de la GUI toujours a partir de 128. Ce qui laisse 127 Commande cpcdosc+
	Liste_CMD_FR[128] = ".COULEURTITRE";
	Liste_CMD_EN[128] = ".TITLECOLOR";
	Liste_CMD_FR[129] = ".NOM";
	Liste_CMD_EN[129] = ".NAME";
	Liste_CMD_FR[130] = ".PID";
	Liste_CMD_EN[130] = ".PID";
	Liste_CMD_FR[131] = ".PARAMETRES";
	Liste_CMD_EN[131] = ".PARAMETERS";
	Liste_CMD_FR[132] = ".PX";
	Liste_CMD_EN[132] = ".PX";
	Liste_CMD_FR[133] = ".PY";
	Liste_CMD_EN[133] = ".PY";
	Liste_CMD_FR[134] = ".TX";
	Liste_CMD_EN[134] = ".SX";
	Liste_CMD_FR[135] = ".TY";
	Liste_CMD_EN[135] = ".SY";
	Liste_CMD_FR[136] = ".COULEURFENETRE";
	Liste_CMD_EN[136] = ".WINDOWCOLOR";
	Liste_CMD_FR[137] = ".TITRE";
	Liste_CMD_EN[137] = ".TITLE";
	Liste_CMD_FR[138] = ".COULEURFOND";
	Liste_CMD_EN[138] = ".BACKCOLOR";
	Liste_CMD_FR[139] = ".ICONE";
	Liste_CMD_EN[139] = ".ICON";
	Liste_CMD_FR[140] = ".IMGTITRE";
	Liste_CMD_EN[140] = ".TITLEIMG";
	Liste_CMD_FR[141] = ".IMAGE";
	Liste_CMD_EN[141] = ".IMAGE";
	Liste_CMD_FR[142] = ".OPACITE";
	Liste_CMD_EN[142] = ".OPACITY";
	Liste_CMD_FR[143] = ".COULEURTEXTE";
	Liste_CMD_EN[143] = ".TEXTCOLOR";
	Liste_CMD_FR[144] = ".EVENEMENT";
	Liste_CMD_EN[144] = ".EVENT";
	Liste_CMD_FR[145] = ".TEXTE";
	Liste_CMD_EN[145] = ".TEXT";
	Liste_CMD_FR[146] = ".HANDLE";
	Liste_CMD_EN[146] = ".HANDLE";
	Liste_CMD_FR[147] = ".VALEUR";
	Liste_CMD_EN[147] = ".VALUE";
	// this.Liste_CMD_FR(148) = ".COULEURFOND"	: this.Liste_CMD_EN(148) = ".BACKCOLOR"
	// this.Liste_CMD_FR(149) = ".COULEURFOND"	: this.Liste_CMD_EN(149) = ".BACKCOLOR"
	// this.Liste_CMD_FR(150) = ".COULEURFOND"	: this.Liste_CMD_EN(150) = ".BACKCOLOR"

	// For index as uinteger = 0 to this.MEMOIRE_CCP.CpcdosCP_Variable_MAXI
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau1_nom(index)	= String(64, 0) ' Procedure
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau2_nom(index)	= String(64, 0) ' application
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau3_nom(index)	= String(64, 0) ' Utilisateur
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau4_nom(index)	= String(64, 0) ' OS
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau5_nom(index)	= String(64, 0) ' Kernel
	// Next index

	// For index as uinteger = 0 to this.MEMOIRE_CCP.CpcdosCP_Variable_MAXI
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau1_Donnees(index)	= String(256, 0) ' Procedure
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau2_Donnees(index)	= String(256, 0) ' application
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau3_Donnees(index)	= String(256, 0) ' Utilisateur
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau4_Donnees(index)	= String(256, 0) ' OS
	// this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau5_Donnees(index)	= String(256, 0) ' Kernel
	// Next index

	// For index as uinteger = 0 to this.MEMOIRE_CCP._MAX_FONCTION_PUBLIC
	// this.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(index) = 280395
	// this.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(index) = 280395
	// this.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(index) = String(256, 0)
	// this.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(index) = String(256, 0)
	// Next index

	// RAZ

	ccpc_k_init();

	for (uint32_t index = 0; index <= MEMOIRE_CCP._MAX_FONCTION_PUBLIC; index++)
	{
		MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[static_cast<int32_t>(index)] = 0;
		MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[static_cast<int32_t>(index)] = 0;
		MEMOIRE_CCP.TAB_FONCTION_CCP_CLE[static_cast<int32_t>(index)] = 0;
		MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[static_cast<int32_t>(index)].vider();
		MEMOIRE_CCP.TAB_FONCTION_CCP_SRC[static_cast<int32_t>(index)].vider();
	}

	journal("[OK]", dbg().Couleur_OK);
}

Chaine _SHELL_Cpcdos_OSx__::CpcdosCP_SHELL(Chaine&& _COMMANDE_, double _CLE_, int32_t NIVEAU_CCP, int32_t Param_1, Chaine&& Param_2)
{
	// Cette fonction permet d'interpreter une commande de syntaxe CpcdosC+ aux fonctionnalites du noyau
	// _COMMANDE_	: Commande CpcdosC+
	// _CLE_		: Kernel, OS, utilisateur, processus et thread
	// NIVEAU_CCP	: Niveau des variables
	// Param_1		: >= 330 : Param_2 = destination de l'affichage
	// Param_2		: "#GUI_TXTBOX:n" si la commande vient d'une console graphique

	// Voir CCP_CMD.cpp
	CommandeCCP CMD;

	CMD._COMMANDE_ = _COMMANDE_;
	CMD._CLE_ = _CLE_;
	CMD.NIVEAU_CCP = NIVEAU_CCP;
	CMD.Param_1 = Param_1;
	CMD.Param_2 = Param_2;

	return CMD.Lancer();
}
