' Une commande CpcdosC+ en cours d'execution : ce que se partagent les etapes de CpcdosCP_SHELL()
'  CCP_CMD.bas	: preparation de la ligne, recherche de la commande, erreurs
'  CMD_*.bas	: les commandes, une methode chacune
'  LEGACY.bas	: ancien interpreteur des fichiers

' 0 : noyau sans l'ancien interpreteur (make LEGACY=0)
#ifndef CCP_LEGACY
	#define CCP_LEGACY 1
#endif

#define SHELLCCP CPCDOS_INSTANCE.SHELLCCP_INSTANCE

#ifndef _scope
	#define _scope do
	#define _end_scope loop while 0
#endif
#define _scope_SAUT_COMMANDE _scope
#define _end_scope_SAUT_COMMANDE _end_scope

Type _CCP_CMD__

	' Arguments de CpcdosCP_SHELL()
	_COMMANDE_				as String
	_CLE_					as double
	NIVEAU_CCP				as integer
	Param_1					as integer
	Param_2					as String

	Retour_CMD				as String				' Retour de CpcdosCP_SHELL()
	RetourVAR				as String				' Destination de l'affichage : @#variable ou @$fichier

	' Ligne
	Commande				as String				' Ligne prete a executer
	Param					as String				' Ce qui suit le nom de la commande
	OnCherche				as String				' Nom de la commande, en minuscules
	CommPosition			as integer				' Sa position
	TailleComm				as integer				' et sa taille
	testCMD					as integer				' Resultat de CCP_Verifier_Syntaxe()
	CommTrouve				as integer
	VerifierLabel			as integer
	Fini					as integer				' 0 : AIDE/ laisse la main a la commande suivante
	Affichage				as integer
	Message_erreur			as String

	' Identifiants de _CLE_
	Auth_Kernel				as uinteger
	Auth_OS					as uinteger
	Auth_Utilisateur		as uinteger
	Auth_PID				as uinteger
	Auth_TID				as uinteger

	' Aide
	AfficherAide			as integer				' 1:Lister 2:Contenu
	CommandesAide			as String
	Mess_Aide				as String
	Aide_Retour				as String

	' Execution d'un fichier
	SAME_ID					as boolean
	EXEC_FONCTION_FICHIER	as String
	Nom_Fichier_DBG			as String
	Numero_de_Ligne			as integer
	Niveau_2				as integer

	Declare Function Lancer				() as String

	Declare Function Preparer			() as integer	' 0:rien a faire 1:executer 2:invalide
	Declare Function Reconnaitre		() as integer	' 0 : commande inconnue
	Declare Function Chercher_Nom		(byval Premier as integer) as integer
	Declare Sub 	 Presse_Papier		()
	Declare Sub 	 Executer			(byval Numero as integer)
	Declare Sub 	 Appeler			(byval Numero as integer)
	Declare Sub 	 Conclure			()

	' Debut commun des commandes. Retourne 0 si la syntaxe est mauvaise
	Declare Function Lire_Param			(byval P1 as integer, byref P2 as String) as integer
	Declare Sub 	 Ajouter_Aide		(byref Francais as String, byref Anglais as String)
	Declare Sub 	 Afficher_Aide		()

	' EXE/
	Declare Sub 	 Fonction_Noyau		()
#if CCP_LEGACY = 1
	Declare Sub 	 Interpreter_Fichier	()
#endif


	' CMD_CONS.bas
	Declare Sub Cmd_Aide                  ()	' AIDE/ HELP/
	Declare Sub Cmd_Rem                   ()	' REM/
	Declare Sub Cmd_Cls                   ()	' CLS/
	Declare Sub Cmd_Txt                   ()	' TXT/
	Declare Sub Cmd_Pos                   ()	' POS/ LOC/
	Declare Sub Cmd_Stopk                 ()	' STOPK/
	Declare Sub Cmd_Couleurc              ()	' COULEURC/ COLORF/
	Declare Sub Cmd_Couleurf              ()	' COULEURF/ COLORB/
	Declare Sub Cmd_Message               ()	' MESSAGE/ MSGBOX/

	' CMD_FICH.bas
	Declare Sub Cmd_Supprimer             ()	' SUPPRIMER/ DELETE/
	Declare Sub Cmd_Copier                ()	' COPIER/ COPY/
	Declare Sub Cmd_Renommer              ()	' RENOMMER/ RENAME/
	Declare Sub Cmd_Dossier               ()	' DOSSIER/ FOLDER/
	Declare Sub Cmd_Rep                   ()	' REP/ DIR/
	Declare Sub Cmd_Decompresser          ()	' DECOMPRESSER/ DECOMPRESS/
	Declare Sub Cmd_Ouvrir                ()	' OUVRIR/ OPEN/
	Declare Sub Cmd_Ecrire                ()	' ECRIRE/ WRITE/

	' CMD_FLUX.bas
	Declare Sub Cmd_Set                   ()	' FIX/ SET/
	Declare Sub Cmd_Declarer              ()	' DECLARER/ DECLARE/
	Declare Sub Cmd_Fonction              ()	' FONCTION/ FUNCTION/
	Declare Sub Cmd_Retour                ()	' RETOUR/ RETURN/
	Declare Sub Cmd_Si                    ()	' SI/ IF/
	Declare Sub Cmd_Fin                   ()	' FIN/ END/
	Declare Sub Cmd_Stop                  ()	' STOP/
	Declare Sub Cmd_Aller                 ()	' ALLER/ GOTO/

	' CMD_OBJ.bas
	Declare Sub Cmd_IUG                   ()	' IUG/ GUI/
	Declare Sub Cmd_Creer                 ()	' CREER/ CREATE/
	Declare Sub Cmd_Fenetre               ()	' FENETRE/ WINDOW/
	Declare Sub Cmd_Imagebox              ()	' IMAGEBOX/ PICTUREBOX/
	Declare Sub Cmd_Bouton                ()	' BOUTON/ BUTTON/
	Declare Sub Cmd_Textebloc             ()	' TEXTEBLOC/ TEXTBLOCK/
	Declare Sub Cmd_Textebox              ()	' TEXTEBOX/ TEXTBOX/
	Declare Sub Cmd_Barreprogression      ()	' BARREPROGRESSION/ PROGRESSBAR/
	Declare Sub Cmd_Checkbox              ()	' CHECKBOX/
	Declare Sub Cmd_Explorer              ()	' EXPLORER/
	Declare Sub Cmd_Listbox               ()	' LISTBOX/
	Declare Sub Cmd_Actualiser            ()	' ACTUALISER/ REFRESH/
	Declare Sub Cmd_Fermer                ()	' FERMER/ CLOSE/

	' CMD_PROP.bas
	Declare Sub Cmd_Prop_Titre            ()	' .TITRE .TITLE
	Declare Sub Cmd_Prop_Nom              ()	' .NOM .NAME
	Declare Sub Cmd_Prop_Texte            ()	' .TEXTE .TEXT
	Declare Sub Cmd_Prop_Pid              ()	' .PID
	Declare Sub Cmd_Prop_Handle           ()	' .HANDLE
	Declare Sub Cmd_Prop_Valeur           ()	' .VALEUR .VALUE
	Declare Sub Cmd_Prop_Parametres       ()	' .PARAMETRES .PARAMETERS
	Declare Sub Cmd_Prop_Couleurfenetre   ()	' .COULEURFENETRE .WINDOWCOLOR
	Declare Sub Cmd_Prop_Couleurfond      ()	' .COULEURFOND .BACKCOLOR
	Declare Sub Cmd_Prop_Couleurtitre     ()	' .COULEURTITRE .TITLECOLOR
	Declare Sub Cmd_Prop_Couleurtexte     ()	' .COULEURTEXTE .TEXTCOLOR
	Declare Sub Cmd_Prop_Icone            ()	' .ICONE .ICON
	Declare Sub Cmd_Prop_Imgtitre         ()	' .IMGTITRE .TITLEIMG
	Declare Sub Cmd_Prop_Image            ()	' .IMAGE
	Declare Sub Cmd_Prop_Opacite          ()	' .OPACITE .OPACITY
	Declare Sub Cmd_Prop_Px               ()	' .PX
	Declare Sub Cmd_Prop_Py               ()	' .PY
	Declare Sub Cmd_Prop_Tx               ()	' .TX .SX
	Declare Sub Cmd_Prop_Ty               ()	' .TY .SY
	Declare Sub Cmd_Prop_Evenement        ()	' .EVENEMENT .EVENT

	' CMD_RES.bas
	Declare Sub Cmd_Ping                  ()	' PING/
	Declare Sub Cmd_Telecharger           ()	' TELECHARGER/ DOWNLOAD/
	Declare Sub Cmd_Serveur               ()	' SERVEUR/ SERVER/
	Declare Sub Cmd_Client                ()	' CLIENT/

	' CMD_SYS.bas
	Declare Sub Cmd_Ccp                   ()	' CCP/
	Declare Sub Cmd_Sys                   ()	' SYS/
	Declare Sub Cmd_Demarrer              ()	' DEMARRER/ START/
	Declare Sub Cmd_Login                 ()	' LOGIN/
	Declare Sub Cmd_Cmd                   ()	' CMD/
	Declare Sub Cmd_Dos                   ()	' DOS/

	' CMD_EXE.bas
	Declare Sub Cmd_Exe                   ()	' EXE/

End Type

' Fonction du noyau "CPC.*()" (CCPC.bas)
Declare Function CCP_Appel_Noyau (byref Nom as String, byref Arguments as String, byval _CLE_ as double, byval Niveau as integer, byref RetourVAR as String) as String
