' Contient les declaration des fonctions et variables concernant 
' le shell/moteur CpcdosC+

' Par Sebastien FAVIER
' Reecriture le 16/01/2017
' Mise a jour le 27/01/2020

Type _SHELL_Memoire_CCP__ 
	private:
	
	public:
	
		CONST _MAX_FONCTION_ARGS			as integer = 24 ' 24 arguments etant temporaire
		CONST _MAX_FONCTION_PUBLIC			as integer = 256 ' idem
		
		CONST _MAX_LABEL					as integer = 32
	
		' Les variables sont dans la VM CCPC : ccpc_k_set() et ccpc_k_get() (CCPC.bi)

		' Tableau des noms de fonctions, arguments, source et niveau
		TAB_FONCTION_CCP_ARG				(0 to _MAX_FONCTION_PUBLIC) 	as Integer
		TAB_FONCTION_CCP_NIV				(0 to _MAX_FONCTION_PUBLIC)		as Integer
		TAB_FONCTION_CCP_CLE				(0 to _MAX_FONCTION_PUBLIC)		as double
		TAB_FONCTION_CCP_NOM				(0 to _MAX_FONCTION_PUBLIC) 	as string
		TAB_FONCTION_CCP_SRC				(0 to _MAX_FONCTION_PUBLIC) 	as string

End type


Type _SHELL_Cpcdos_OSx__ 
	public:
	
		' Utilises par les commandes : CpcdosCP/CMD_*.bas
		MEMOIRE_CCP				as 	_SHELL_Memoire_CCP__
		SECTION_CRITIQUE		as boolean = FALSE 
	
		CONST _MAX_CMD_CCP 		as integer = 150
		
				' Liste des commandes Francaises et anglaises
		Liste_CMD_FR			(0 to _MAX_CMD_CCP) 		as String
		Liste_CMD_EN			(0 to _MAX_CMD_CCP) 		as String
	
	
		Cpcdos_Optimisation 	as integer

		' Mode trace CCPC (phase 0) : CCP/ /TRACE = 1
		'  Journalise lignes, commandes, variables et retours dans TRACE.LOG
		'  = 2 : seulement les variables, avec le bytecode de la VM
		TRACE_ACTIF				as integer = 0

		' Moteur qui execute les fichiers : CCP/ /ENGINE = VM | LEGACY
		'  1 : la VM CCPC, 0 : l'ancien interpreteur (CpcdosCP/LEGACY.bas)
		MOTEUR_VM				as integer = 1
		Declare Function En_Section_Critique		() as boolean
		Declare Sub 	 CCP_Trace					(byval Type_EVT as String, byval Champ_1 as String, byval Champ_2 as String, byval Champ_3 as String)

		Declare Sub 	 _INIT_CpcdosCP_CMD			()
		Declare Function CpcdosCP_SHELL				(ByVal _COMMANDE_ as String, byval _CLE as double, byval NIVEAU_CCP as integer, byval Param_1 as integer, byval Param_2 as String) as String
		Declare Function CCP_Verifier_Syntaxe		(_COMMANDE_ as String, Position as integer) as integer
		
		
		Declare Function CCP_Rempl_VAR				(byval Commande as string, byval niveau as integer, byval _id_kernel as uinteger, byval _id_os as uinteger, byval _id_utilisateur as uinteger, byval _id_PID as uinteger, byval _id_TID as uinteger, byval RetourVAR as String) as string
		Declare Function Recherche_Fonction_Var		(byval Buffer_lecture_VAR as string, byval _CLE_ as double) as string
		Declare Function Recherche_Fonction_CPCDOS	(byval CCP_Fonction_EXEC as string, byval Arguments as string, byval P1 as integer, byval NIVEAU_CCP as integer, byval _id_kernel as uinteger, byval _id_os as uinteger, byval _id_utilisateur as uinteger, byval _id_PID as uinteger, byval _id_TID as uinteger, byval RetourVAR as string) as string
		Declare Function get_DonneesQuotesPROP_GUI	(Donnees as String) as String
		Declare Function CCP_Function				(Commande as string, Fichier as string, _CLE_ as double, NIVEAU_CCP as integer, P3 as integer, P4 as string) as string
		Declare Function CCP_Calcul					(Commande as string) as string
		Declare Function Gest_variables_ENREG 		(Nom_Var as string, donnees as string, niveau as integer, _CLE_ as double) as integer
		Declare Function Gest_variables_ENREG 		(Nom_Var as string, donnees as string, niveau as integer, _id_kernel as uinteger, _id_os as uinteger, _id_utilisateur as uinteger, _id_PID as uinteger, _id_TID as uinteger) as integer
		Declare Function CCP_Lire_Variable			(Nom as string, niveau as integer, _CLE_ as double) as string
		Declare Function Gest_variables_LIRE 		(Nom as string, niveau as integer, _id_kernel as uinteger, _id_os as uinteger, _id_utilisateur as uinteger, _id_PID as uinteger, _id_TID as uinteger) as string
		Declare Function Gest_variables_Suppr 		(Nom as string, niveau as integer, _id_kernel as uinteger, _id_os as uinteger, _id_utilisateur as uinteger, _id_PID as uinteger, _id_TID as uinteger) as integer
		Declare Function Gest_variables_GrapNIV 	(Nom as string, niveau as integer, niveauDEST as integer, _id_kernel as uinteger, _id_os as uinteger, _id_utilisateur as uinteger, _id_PID as uinteger, _id_TID as uinteger) as integer
		Declare Function Gest_variables_Verif 		(Nom_verif as string, niveau as integer, _id_kernel as uinteger, _id_os as uinteger, _id_utilisateur as uinteger, _id_PID as uinteger, _id_TID as uinteger) as double
End type