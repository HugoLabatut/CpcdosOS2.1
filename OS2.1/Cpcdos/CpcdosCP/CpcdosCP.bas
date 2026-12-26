' Moteur/SHELL CpcdosC+ - Interpreteur commandes

' Par Sebastien FAVIER
' Reecriture le 16/01/2017
' Mise a jour le 27/06/2020

' 27-01-2020	: Modification du texte de GUI/
'					Ajout de la commande ACUTALISER/
' 16-10-2018	: Adaptation 2.1 beta 1.1
' 17-01-2018	: CORRECTION de la commande Fermer/ (Close/ en angais)
'					La fermeture par le Handle, et Thread ID ne fonctionnait pas
'					+ Ajout du parametre SYS/ /BITMAP , /LISTE , /TAILLE , /RECHARGER
' 17-12-2017	: AJOUT du CheckBox/ et de l'effet de survole
'					+ AJOUT de l'effet de survole du bouton
' 16-12-2017	: AJOUT de l'argument DIR/ /B pour afficher les informations breves des repertoires
' 14-12-2017	: AJOUT des parametres SYS/ /OS:NomDeOS pour switcher sur un autre OS
'						Demarrer/ NomDeOS pour demarrer un OS
'						IUG/ /OS:NomDeOS Pour afficher le graphique d'un OS
' 11-12-2017	: CORRECTION des arguments de fonctions qui �taient ressortait toujours en majuscule.
' 06-12-2017	: CORRECTION IMPORTANTE de bugs d'allocation memoire a chaud
'					Ajout des scopes pour separer les bloc de memoires prives
' 22-11-2017	: AJOUT de BarreProgression/ (ProgressBar/ en anglais) et de la propriete .VALEUR (.VALUE en anglais)
' 21-11-2017 	: AJOUT de la commande REP/ (DIR/ en anglais) pour lister le contenu des repertoires avec les filtres '.\*'
' 19-11-2017	: MODIFICATION/OPTIMISATION de la leture des commentaires completement jumpe
'					+ CORRECTION de la lecture des fonctions en commentaires
' 14-11-2017	: CORRECTION de la commande anglaise "TextBlock/" qui n'�tait pas reconnue par le SHELL
'					Modification des varariables des executables "_EXE_**"
' 11-11-2017	: AJOUT (fin) des commandes SUPPRIMER/ RENOMMER/ DOSSIER/ COPIER/
' 07-11-2017	: CORRECTION d'un bug interne lors d'utilisation de variables apr�s l'utilisation d'une commande graphique
'					qui rempla�ait le num�ro de TID par celui de l'objet graphique en cours d'op�ration.
' 19-10-2017	: AJOUT de la possibilite de recuperer le contenu des proprietes graphiques via @#
'					+ Correction le 31-10-2017 en ajoutant le nom de variable apres le '#' et lancer un FIX/
' 19-09-2017	: AJOUT du parametre SYS/ /PROCESSUS pour creer un nouveau processus et donc nouveau PID
' 17-09-2017	: AJOUT des fonctions de fermeture des objets par HANDLE et NOM processus
' 15-09-2017	: AJOUT de la notion du 'handle' pour unifier toutes instance graphiques
' 17-08-2017	: AJOUT des commandes de gestion des ports COM
' 14-08-2017	: AJOUT de la precision evenementielle (Preciser le ou les nom d'evenements)
'					Afin d'optimiser la recherche de fonctions.
' 18-07-2017	: AJOUT de SYS/ /OS avec
'					+ /update pour mettre a jour la liste des OS
'					+ /Liste pour afficher la liste des OS
'					+ /nb pour afficher le nombre d'OS
' 06-07-2017	: CORRECTION d'un probleme de fonctions introuvables declares lies a la case. Elle n'est plus sensible!
' 21-06-2017	: AJOUT du support de la modification des proprietes graphiques pour la fenetre.
' 30-05-2017	: AJOUT de la propriete PARAMETRES pour les fenetres.
'					+ Renommage de la propriete TYPE en PARAMETRES (+picturebox)
' 29-05-2017	: AJOUT des proprietes ICONE et environnement graphique personnalisables depuis EV_GUI.CPC
' 26-05-2017	: AJOUT du support evenementielle du CLIC sur picturebox
' 11-05-2017	: CORRECTIONS Sleeps + "SYS/ /DEBUG"
' 09-05-2017	: CORRECTION de la confusion du thread SERVEUR et CLIENT qui affiche "cr�e" alors que non
' 08-05-2017	: CORRECTION des problemes lie aux niveau de publicites
' 19-04-2017	: Correction du changement de resolution si /MENU = 1
'					+ Le 'recherche en mode standard' encombrant pour le debugage
' 18-04-2017	: Ajout de \#NON-FN et \#NO-FN pour ne pas executer les fonctions /F:
'					+ Correction de l'�cran noir apr�s un stopK/
' 14-04-2017	: Correction de \#PAUSE
' 11-04-2017	: Serveur/ Renvoie '1' s'il a bien ete cree.
' 07-04-2017	: Ajout de la section critique CpcdosC+.
'				: SI/ ajout de '=='
' 23-03-2017	: Jout de la gestion des tableaux
'					+ Creation de tableaux automatiques
' 22-03-2017	: Ajout de FIX/ /TOUCHE /ATOUCHE /KEY /AKEY
' 20-03-2017	: Correction bugs appel de fonctions -> Crash 
'					+ Correction bug niveau privacite dans les fonctions
'					+ "double lecture" des lignes vides
'					+ ---> MEGA Optimisation
'					+ Correction Operande vide SI/ "" = ... toujours vraie
'					+ Bug SI/ N= ou !=
' 08-03-2017	: Correction bugs de PID & Cle + Retour valeur @# DANS les fonctions + SI/ != string
' 04-02-2017	: SERVEUR/ & CLIENT/ Ajout de l'attente ou attente en millisecondes d'une reception requete avec /ATTENDRE ou /WAIT
' 02-03-2017	: Ajout de FIX/ /Q
' 01-03-2017	: Ajout de \#PAUSE pour mettre en pause les defilement
' 24-02-2017	: Amelioration des erreurs serveur/ client/
' 23-02-2017	: Correction de la commande "Client/ /envoyer:n Serveur/ /stop:n" qui fonctionnait pas
' 22-02-2017 	: Correction & readaptation de la commande COULEURC/, ECRIRE/ et FONCTION/
' 16-02-2017	: FIX/ on peut mettre autant d'espaces avant "=" et meme sans avant et apres 
' 14-02-2017	: Finalisation des commandes SERVEUR/ et CLIENT/


#include "cpcdos.bi"
#include "CCP_CMD.bi"


#print
#print ============ Shell Cpcdos CpcdosC+ ==============

#print * Init CMD_CpcdosCP
Sub _SHELL_Cpcdos_OSx__._INIT_CpcdosCP_CMD()
	if CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[SHELL] Initialisation du shell ...",  CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	else
		DEBUG("[SHELL] Shell intialization...",  CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	End if
	this.Liste_CMD_FR(1) = "REM/"				: this.Liste_CMD_EN(1) = "REM/"
	this.Liste_CMD_FR(2) = "AIDE/"				: this.Liste_CMD_EN(2) = "HELP/"
	this.Liste_CMD_FR(3) = "CLS/"				: this.Liste_CMD_EN(3) = "CLS/"
	this.Liste_CMD_FR(4) = "TXT/"				: this.Liste_CMD_EN(4) = "TXT/"
	this.Liste_CMD_FR(5) = "FIX/"				: this.Liste_CMD_EN(5) = "SET/"
	this.Liste_CMD_FR(6) = "ALLER/"				: this.Liste_CMD_EN(6) = "GOTO/"
	this.Liste_CMD_FR(7) = "CCP/"				: this.Liste_CMD_EN(7) = "CCP/"
	this.Liste_CMD_FR(8) = "EXE/"				: this.Liste_CMD_EN(8) = "EXE/"
	this.Liste_CMD_FR(9) = "SYS/"				: this.Liste_CMD_EN(9) = "SYS/"
	this.Liste_CMD_FR(10) = "FERMER/"			: this.Liste_CMD_EN(10) = "CLOSE/"
	this.Liste_CMD_FR(11) = "COULEURC/"			: this.Liste_CMD_EN(11) = "COLORF/"
	this.Liste_CMD_FR(12) = "STOPK/"			: this.Liste_CMD_EN(12) = "STOPK/"
	this.Liste_CMD_FR(13) = "SERVEUR/"			: this.Liste_CMD_EN(13) = "SERVER/"
	this.Liste_CMD_FR(14) = "PING/"				: this.Liste_CMD_EN(14) = "PING/"
	this.Liste_CMD_FR(15) = "TELECHARGER/"		: this.Liste_CMD_EN(15) = "DOWNLOAD/"
	this.Liste_CMD_FR(16) = "DOS/"				: this.Liste_CMD_EN(16) = "DOS/"
	this.Liste_CMD_FR(17) = "CMD/"				: this.Liste_CMD_EN(17) = "CMD/"
	this.Liste_CMD_FR(18) = "LOGIN/"			: this.Liste_CMD_EN(18) = "LOGIN/"
	this.Liste_CMD_FR(19) = "OUVRIR/"			: this.Liste_CMD_EN(19) = "OPEN/"
	this.Liste_CMD_FR(20) = "TEXTEBLOC/"		: this.Liste_CMD_EN(20) = "TEXTBLOCK/" ' correction 14/07/2017 avec le 'LOC/'
	this.Liste_CMD_FR(21) = "SI/"				: this.Liste_CMD_EN(21) = "IF/"
	this.Liste_CMD_FR(22) = "FIN/"				: this.Liste_CMD_EN(22) = "END/"
	this.Liste_CMD_FR(23) = "FONCTION/"			: this.Liste_CMD_EN(23) = "FUNCTION/"
	this.Liste_CMD_FR(24) = "ECRIRE/"			: this.Liste_CMD_EN(24) = "WRITE/"
	this.Liste_CMD_FR(25) = "DECLARER/"			: this.Liste_CMD_EN(25) = "DECLARE/"
	this.Liste_CMD_FR(26) = "IUG/"				: this.Liste_CMD_EN(26) = "GUI/"
	this.Liste_CMD_FR(27) = "STOP/"				: this.Liste_CMD_EN(27) = "STOP/"
	this.Liste_CMD_FR(28) = "RETOUR/"			: this.Liste_CMD_EN(28) = "RETURN/"
	this.Liste_CMD_FR(29) = "FENETRE/"			: this.Liste_CMD_EN(29) = "WINDOW/"
	this.Liste_CMD_FR(30) = "CREER/"			: this.Liste_CMD_EN(30) = "CREATE/"
	this.Liste_CMD_FR(31) = "IMAGEBOX/"			: this.Liste_CMD_EN(31) = "PICTUREBOX/"
	this.Liste_CMD_FR(32) = "CLIENT/"			: this.Liste_CMD_EN(32) = "CLIENT/"
	this.Liste_CMD_FR(33) = "COULEURF/"			: this.Liste_CMD_EN(33) = "COLORB/"
	this.Liste_CMD_FR(34) = "BOUTON/"			: this.Liste_CMD_EN(34) = "BUTTON/"
	this.Liste_CMD_FR(35) = "POS/"				: this.Liste_CMD_EN(35) = "LOC/"
	this.Liste_CMD_FR(36) = "DEMARRER/"			: this.Liste_CMD_EN(36) = "START/"
	this.Liste_CMD_FR(37) = "SUPPRIMER/"		: this.Liste_CMD_EN(37) = "DELETE/"
	this.Liste_CMD_FR(38) = "COPIER/"			: this.Liste_CMD_EN(38) = "COPY/"
	this.Liste_CMD_FR(39) = "DEPLACER/"			: this.Liste_CMD_EN(39) = "MOVE/"
	this.Liste_CMD_FR(40) = "RENOMMER/"			: this.Liste_CMD_EN(40) = "RENAME/"
	this.Liste_CMD_FR(41) = "TEXTEBOX/"			: this.Liste_CMD_EN(41) = "TEXTBOX/"
	this.Liste_CMD_FR(42) = "DOSSIER/"			: this.Liste_CMD_EN(42) = "FOLDER/"
	this.Liste_CMD_FR(43) = "REP/"				: this.Liste_CMD_EN(43) = "DIR/"
	this.Liste_CMD_FR(44) = "BARREPROGRESSION/"	: this.Liste_CMD_EN(44) = "PROGRESSBAR/"
	this.Liste_CMD_FR(45) = "MESSAGE/"			: this.Liste_CMD_EN(45) = "MSGBOX/"
	this.Liste_CMD_FR(46) = "CHECKBOX/"			: this.Liste_CMD_EN(46) = "CHECKBOX/"
	this.Liste_CMD_FR(47) = "ACTUALISER/"		: this.Liste_CMD_EN(47) = "REFRESH/"
	this.Liste_CMD_FR(48) = "DECOMPRESSER/"		: this.Liste_CMD_EN(48) = "DECOMPRESS/"
	this.Liste_CMD_FR(49) = "COMPRESSER/"		: this.Liste_CMD_EN(49) = "COMPRESS/"
	this.Liste_CMD_FR(50) = "EXPLORER/"			: this.Liste_CMD_EN(50) = "EXPLORER/"
	this.Liste_CMD_FR(51) = "LISTBOX/"			: this.Liste_CMD_EN(51) = "LISTBOX/"
	' this.Liste_CMD_FR(52) = "fix/"			: this.Liste_CMD_EN(52) = "set/"
	' this.Liste_CMD_FR(53) = "fix/"			: this.Liste_CMD_EN(53) = "set/"
	' this.Liste_CMD_FR(54) = "fix/"			: this.Liste_CMD_EN(54) = "set/"

	' Proprietes de la GUI toujours a partir de 128. Ce qui laisse 127 Commande cpcdosc+
	this.Liste_CMD_FR(128) = ".COULEURTITRE"	: this.Liste_CMD_EN(128) = ".TITLECOLOR"
	this.Liste_CMD_FR(129) = ".NOM"				: this.Liste_CMD_EN(129) = ".NAME"
	this.Liste_CMD_FR(130) = ".PID"				: this.Liste_CMD_EN(130) = ".PID"
	this.Liste_CMD_FR(131) = ".PARAMETRES"		: this.Liste_CMD_EN(131) = ".PARAMETERS"
	this.Liste_CMD_FR(132) = ".PX"				: this.Liste_CMD_EN(132) = ".PX"
	this.Liste_CMD_FR(133) = ".PY"				: this.Liste_CMD_EN(133) = ".PY"
	this.Liste_CMD_FR(134) = ".TX"				: this.Liste_CMD_EN(134) = ".SX"
	this.Liste_CMD_FR(135) = ".TY"				: this.Liste_CMD_EN(135) = ".SY"
	this.Liste_CMD_FR(136) = ".COULEURFENETRE"	: this.Liste_CMD_EN(136) = ".WINDOWCOLOR"
	this.Liste_CMD_FR(137) = ".TITRE"			: this.Liste_CMD_EN(137) = ".TITLE"
	this.Liste_CMD_FR(138) = ".COULEURFOND"		: this.Liste_CMD_EN(138) = ".BACKCOLOR"
	this.Liste_CMD_FR(139) = ".ICONE"			: this.Liste_CMD_EN(139) = ".ICON"
	this.Liste_CMD_FR(140) = ".IMGTITRE"		: this.Liste_CMD_EN(140) = ".TITLEIMG"
	this.Liste_CMD_FR(141) = ".IMAGE"			: this.Liste_CMD_EN(141) = ".IMAGE"
	this.Liste_CMD_FR(142) = ".OPACITE"			: this.Liste_CMD_EN(142) = ".OPACITY"
	this.Liste_CMD_FR(143) = ".COULEURTEXTE"	: this.Liste_CMD_EN(143) = ".TEXTCOLOR"
	this.Liste_CMD_FR(144) = ".EVENEMENT"		: this.Liste_CMD_EN(144) = ".EVENT"
	this.Liste_CMD_FR(145) = ".TEXTE"			: this.Liste_CMD_EN(145) = ".TEXT"
	this.Liste_CMD_FR(146) = ".HANDLE"			: this.Liste_CMD_EN(146) = ".HANDLE"
	this.Liste_CMD_FR(147) = ".VALEUR"			: this.Liste_CMD_EN(147) = ".VALUE"
	' this.Liste_CMD_FR(148) = ".COULEURFOND"	: this.Liste_CMD_EN(148) = ".BACKCOLOR"
	' this.Liste_CMD_FR(149) = ".COULEURFOND"	: this.Liste_CMD_EN(149) = ".BACKCOLOR"
	' this.Liste_CMD_FR(150) = ".COULEURFOND"	: this.Liste_CMD_EN(150) = ".BACKCOLOR"


	' For index as uinteger = 0 to this.MEMOIRE_CCP.CpcdosCP_Variable_MAXI
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau1_nom(index)	= String(64, 0) ' Procedure
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau2_nom(index)	= String(64, 0) ' application
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau3_nom(index)	= String(64, 0) ' Utilisateur
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau4_nom(index)	= String(64, 0) ' OS
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau5_nom(index)	= String(64, 0) ' Kernel
	' Next index
	
	' For index as uinteger = 0 to this.MEMOIRE_CCP.CpcdosCP_Variable_MAXI
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau1_Donnees(index)	= String(256, 0) ' Procedure
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau2_Donnees(index)	= String(256, 0) ' application
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau3_Donnees(index)	= String(256, 0) ' Utilisateur
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau4_Donnees(index)	= String(256, 0) ' OS
		' this.MEMOIRE_CCP.CpcdosCP_Variable_Niveau5_Donnees(index)	= String(256, 0) ' Kernel
	' Next index
	
	' For index as uinteger = 0 to this.MEMOIRE_CCP._MAX_FONCTION_PUBLIC
		' this.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(index) = 280395
		' this.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(index) = 280395
		' this.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(index) = String(256, 0)
		' this.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(index) = String(256, 0)
	' Next index
	
	' RAZ
	
	ccpc_k_init()
	
	For index as uinteger = 0 to this.MEMOIRE_CCP._MAX_FONCTION_PUBLIC
		this.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(index) = 0
		this.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(index) = 0
		this.MEMOIRE_CCP.TAB_FONCTION_CCP_CLE(index) = 0
		this.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(index) = "" 
		this.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(index) = "" 
	Next index
	
	DEBUG("[OK]",  CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
End sub

#print * SHELL CpcdosC+
Function _SHELL_Cpcdos_OSx__.CpcdosCP_SHELL(ByVal _COMMANDE_ as String, byval _CLE_ as double, byval NIVEAU_CCP as integer, byval Param_1 as Integer, byval Param_2 as String) as String
	' Cette fonction permet d'interpreter une commande de syntaxe CpcdosC+ aux fonctionnalites du noyau
	' 	_COMMANDE_	: Commande CpcdosC+
	'	_CLE_		: Kernel, OS, utilisateur, processus et thread
	'	NIVEAU_CCP	: Niveau des variables
	'	Param_1		: _CCPC_LIGNE_PRETE - Param_1 si la ligne vient de la VM (CCPC.bi), >= 330 : Param_2 = destination de l'affichage
	'	Param_2		: "#GUI_TXTBOX:n" si la commande vient d'une console graphique
	
	' Voir CCP_CMD.bas
	Dim CMD as _CCP_CMD__
	
	CMD._COMMANDE_ = _COMMANDE_
	CMD._CLE_ = _CLE_
	CMD.NIVEAU_CCP = NIVEAU_CCP
	CMD.Param_1 = Param_1
	CMD.Param_2 = Param_2
	
	return CMD.Lancer()
End Function
