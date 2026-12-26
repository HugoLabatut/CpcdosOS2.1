' Commandes CpcdosC+ : Systeme
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Systeme

' ===============================================================
' CCP/
' Commande pour configurer le CpcdosC+
Sub _CCP_CMD__.Cmd_Ccp() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" ccp/                       Configuration du CpcdosC+", _
		             " ccp/                       CpcdosC+ configuration")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de modifier des Parametres du CpcdosC+"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /fix.niveau"
			Mess_Aide &= CRLF & "      Permet de configurer le niveau de la variable (niveau de privacit�)"
			Mess_Aide &= CRLF & "       Priv� procedure&fonction --> ccp/ /fix.niveau = 1"
			Mess_Aide &= CRLF & "       Priv� Application        --> ccp/ /fix.niveau = 2"
			Mess_Aide &= CRLF & "       Publique Utilisateur     --> ccp/ /fix.niveau = 3"
			Mess_Aide &= CRLF & "       Publique OS              --> ccp/ /fix.niveau = 4"
			Mess_Aide &= CRLF & "       Publique Kernel          --> ccp/ /fix.niveau = 5"
			Mess_Aide &= CRLF & "      Et toutes les variables cr�es seront affect�s par le niveau indiqu�"
			Mess_Aide &= CRLF & "      Penser donc a r�tablir le niveau souhait� pour ne pas affecter le reste"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /lang"
			Mess_Aide &= CRLF & "      Permet de d�finir la langue du systeme"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "      Exemples :"
			Mess_Aide &= CRLF & "       Retourne la langue en cours [FR] ou [EN]"
			Mess_Aide &= CRLF & "        ccp/ /lang"
			Mess_Aide &= CRLF & "       Definit la langue en Francais (French language)"
			Mess_Aide &= CRLF & "        ccp/ /lang = FR"
			Mess_Aide &= CRLF & "       Definit la langue en Anglais (English language)"
			Mess_Aide &= CRLF & "        ccp/ /lang = EN"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /change:Ma_Variable"
			Mess_Aide &= CRLF & "     Ceci permet de bloquer le thread en cours jusqu'a que 'Ma_Variable'"
			Mess_Aide &= CRLF & "      change de contenu"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /pause"
			Mess_Aide &= CRLF & "      Permet de mettre en pause le thread en cours (le programme)"
			Mess_Aide &= CRLF & "      pendant un temps definit en millisecondes"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "     Exemples:"
			Mess_Aide &= CRLF & "      Faire une pause de 500ms"
			Mess_Aide &= CRLF & "       ccp/ /pause 500"
			Mess_Aide &= CRLF & "      Faire une pause de 1 secondes et 200 millisecondes"
			Mess_Aide &= CRLF & "       ccp/ /pause 1200"
			Mess_Aide &= CRLF & "      Faire une pause de 25 micro secondes"
			Mess_Aide &= CRLF & "       ccp/ /pause 0.025"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /optimisation"
			Mess_Aide &= CRLF & "       Permet d'activer ou non l'analyse des programmes avant execution"
			Mess_Aide &= CRLF & "        afin de permettre de trouver une eventuelle optimisation du code"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "     Exemples:"
			Mess_Aide &= CRLF & "      Activer l'optimisation"
			Mess_Aide &= CRLF & "       ccp/ /optimisation = 1"
			Mess_Aide &= CRLF & "      Activer l'optimisation avec temporisation du scheduleur"
			Mess_Aide &= CRLF & "       ccp/ /optimisation = 2"
			Mess_Aide &= CRLF & "      Desactiver l'optimisation"
			Mess_Aide &= CRLF & "       ccp/ /optimisation = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /test"
			Mess_Aide &= CRLF & "      Permet de tester le noyau et CPinti avec 3 niveaux differents"
			Mess_Aide &= CRLF & "      Simple test     : ccp/ /test   ou  ccp/ /test1"
			Mess_Aide &= CRLF & "      Test difficile  : ccp/ /test2"
			Mess_Aide &= CRLF & "      Test tres hard  : ccp/ /test3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /DEBUT_SECTION_CRITIQUE"
			Mess_Aide &= CRLF & "      Permet de bloquer toutes interruptions et tous les autres threads"
			Mess_Aide &= CRLF & "       afin de rendre PRIORITAIRE l'execution du code CpcdosC+."
			Mess_Aide &= CRLF & "       Ce qui a pour effet d'augmenter les performances d'execution, mais"
			Mess_Aide &= CRLF & "       en revanche, peut eventuellement 'figer' l'ecran et autres."
			Mess_Aide &= CRLF & "       jusqu'a la fin de la section critique. (Voir ci-dessous)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /FIN_SECTION_CRITIQUE"
			Mess_Aide &= CRLF & "      Permet de d�bloquer toutes les interruptions et les autres threads"
			Mess_Aide &= CRLF & "       afin de reprendre l'execution NORMALE du code CpcdosC+."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /engine = VM"
			Mess_Aide &= CRLF & "      Executer les fichiers CpcdosC+ avec la machine virtuelle CCPC"
			Mess_Aide &= CRLF & "    ccp/ /engine = LEGACY"
			Mess_Aide &= CRLF & "      Les executer avec l'interpreteur d'origine"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /DISCRETION = 1"
			Mess_Aide &= CRLF & "      Permet d'executer les instruction sans influencer le sablier de la GUI"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /DISCRETION = 0"
			Mess_Aide &= CRLF & "      Permet d'influencer les instruction en enfluencant le sablier de la GUI"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : sys/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to configure CpcdosC+"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /set.level"
			Mess_Aide &= CRLF & "      Allow to configure variable level (privacity level)"
			Mess_Aide &= CRLF & "       Private sub&fonction     --> ccp/ /fix.niveau = 1"
			Mess_Aide &= CRLF & "       Private Application      --> ccp/ /fix.niveau = 2"
			Mess_Aide &= CRLF & "       Public  User             --> ccp/ /fix.niveau = 3"
			Mess_Aide &= CRLF & "       Public  OS               --> ccp/ /fix.niveau = 4"
			Mess_Aide &= CRLF & "       Public  Kernel           --> ccp/ /fix.niveau = 5"
			Mess_Aide &= CRLF & "      And all variable created will be affected by the level configured"
			Mess_Aide &= CRLF & "      So, you can re-define origin level, for not affect others"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /lang"
			Mess_Aide &= CRLF & "      Allow to define system language"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "      Exemples :"
			Mess_Aide &= CRLF & "       Retourn actual language [FR] or [EN]"
			Mess_Aide &= CRLF & "        ccp/ /lang"
			Mess_Aide &= CRLF & "       Define in French language (Langue Francaise)"
			Mess_Aide &= CRLF & "        ccp/ /lang = FR"
			Mess_Aide &= CRLF & "       Define in English language (Langue Anglaise)"
			Mess_Aide &= CRLF & "        ccp/ /lang = EN"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /change:My_Variable"
			Mess_Aide &= CRLF & "     This allow to block current thread and deblock if 'My_Variable'"
			Mess_Aide &= CRLF & "      change the content"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /pause"
			Mess_Aide &= CRLF & "      Allow to pause current thread (Program) for a specified time"
			Mess_Aide &= CRLF & "      in milliseconds"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "     Exemples:"
			Mess_Aide &= CRLF & "      Pause for 500ms"
			Mess_Aide &= CRLF & "       ccp/ /pause 500"
			Mess_Aide &= CRLF & "      Pause for 1 seconds and 200 microseconds"
			Mess_Aide &= CRLF & "       ccp/ /pause 1200"
			Mess_Aide &= CRLF & "      For 25 micro seconds"
			Mess_Aide &= CRLF & "       ccp/ /pause 0.025"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /optimization"
			Mess_Aide &= CRLF & "       Enable optimizing programs, before execution"
			Mess_Aide &= CRLF & "        for check an eventual optimizing"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "     Examples:"
			Mess_Aide &= CRLF & "      Enable optimization"
			Mess_Aide &= CRLF & "       ccp/ /optimization = 1"
			Mess_Aide &= CRLF & "      Disable optimization"
			Mess_Aide &= CRLF & "       ccp/ /optimization = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /test"
			Mess_Aide &= CRLF & "      Allow to test kernel and CPinti core with differents levels"
			Mess_Aide &= CRLF & "      Simple test     : ccp/ /test   ou  ccp/ /test1"
			Mess_Aide &= CRLF & "      Difficult test  : ccp/ /test2"
			Mess_Aide &= CRLF & "      Very hard test  : ccp/ /test3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /begin_critical_section"
			Mess_Aide &= CRLF & "      Allow to blocking all interrupts and threads, to make it"
			Mess_Aide &= CRLF & "       PRIORITY the execution of CpcdosC+ code."
			Mess_Aide &= CRLF & "       This cause betters perforances, but, this can freeze your screen"
			Mess_Aide &= CRLF & "       and others, until the end of critical section (see below)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /end_critical_section"
			Mess_Aide &= CRLF & "      Allow to unblocking all interrupts and threads, in order to"
			Mess_Aide &= CRLF & "       run your CpcdosC+ code normally."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /engine = VM"
			Mess_Aide &= CRLF & "      Run CpcdosC+ files with the CCPC virtual machine"
			Mess_Aide &= CRLF & "    ccp/ /engine = LEGACY"
			Mess_Aide &= CRLF & "      Run them with the original interpreter"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /DISCRETION = 1"
			Mess_Aide &= CRLF & "      Allow to execute instruction without influence hourglass."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    ccp/ /DISCRETION = 0"
			Mess_Aide &= CRLF & "      Allow to influence hourglass when during execution code."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : sys/ "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ===================================================================
	Dim privaciteDefinition as String = ""

	' Moteur des fichiers CpcdosC+ : CCP/ /ENGINE = VM ou CCP/ /ENGINE = LEGACY
	'  Vaut pour les fichiers lances ensuite. Voir CCPC/ARCHITECTURE.md section 10
	IF Instr(UCASE(Param), "/ENGINE") > 0 Then
		Dim Valeur_Moteur as String = Ucase(Ltrim(Rtrim(Mid(Param, Instr(Param, "=") + 1))))
		IF NOT Instr(Param, "=") > 0 Then Valeur_Moteur = ""

		IF Valeur_Moteur = "VM" Then SHELLCCP.MOTEUR_VM = 1
		IF Valeur_Moteur = "LEGACY" Then
			#if CCP_LEGACY = 1
				SHELLCCP.MOTEUR_VM = 0
			#else
				' Noyau construit avec make LEGACY=0
				Valeur_Moteur = "?"
			#endif
		End if
		
		ccpc_k_engine(SHELLCCP.MOTEUR_VM)

		IF Valeur_Moteur = "VM" OR Valeur_Moteur = "LEGACY" OR Valeur_Moteur = "" Then
			IF SHELLCCP.MOTEUR_VM = 1 Then Valeur_Moteur = "VM" Else Valeur_Moteur = "LEGACY"
			DEBUG(Valeur_Moteur, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			Message_erreur = ERRAVT("AVT_051", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". CCP/ /ENGINE = VM | LEGACY", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if

		exit sub
	End if

	' Mode trace CCPC (phase 0) : CCP/ /TRACE = 1 (activer) ou CCP/ /TRACE = 0 (desactiver)
	'  Voir CCPC/LANGAGE.md section 12
	IF Instr(UCASE(Param), "/TRACE") > 0 Then
		Dim Valeur_Trace as String = Ltrim(Rtrim(Mid(Param, Instr(Param, "=") + 1)))
		IF NOT Instr(Param, "=") > 0 Then Valeur_Trace = ""

		IF Valeur_Trace = "1" OR Valeur_Trace = "2" Then
			SHELLCCP.TRACE_ACTIF = Val(Valeur_Trace)
			ccpc_k_trace(SHELLCCP.TRACE_ACTIF)
			SHELLCCP.CCP_Trace("#", "CCPC-TRACE v1", CPCDOS_INSTANCE.get_Date("AAAA-MM-JJ") & " " & CPCDOS_INSTANCE.get_Heure("HH:MM:SS"), "")
			DEBUG("[CpcdosC+] Trace CCPC active -> TRACE.LOG", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		ElseIF Valeur_Trace = "0" Then
			SHELLCCP.CCP_Trace("#", "CCPC-TRACE fin", CPCDOS_INSTANCE.get_Date("AAAA-MM-JJ") & " " & CPCDOS_INSTANCE.get_Heure("HH:MM:SS"), "")
			SHELLCCP.TRACE_ACTIF = 0
			ccpc_k_trace(0)
			DEBUG("[CpcdosC+] Trace CCPC desactivee", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			' Afficher l'etat courant
			DEBUG("[CpcdosC+] TRACE = " & SHELLCCP.TRACE_ACTIF, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if

		exit sub
	End if
					
	' Configurer le niveau de privacite des variables
	IF Instr(UCASE(Param), "/SET.") > 0 OR Instr(UCASE(Param), "/FIX.") > 0 Then
		IF Instr(UCASE(Param), ".LEVEL") > 0 OR Instr(UCASE(Param), ".NIVEAU") > 0 Then 
			IF Instr(UCASE(Param), " = 1") > 0 Then 
				privaciteDefinition = "FIX_NIVEAU1"
			ElseIF Instr(UCASE(Param), " = 2") > 0 Then 
				privaciteDefinition = "FIX_NIVEAU2"
			ElseIF Instr(UCASE(Param), " = 3") > 0 Then 
				privaciteDefinition = "FIX_NIVEAU3"
			ElseIF Instr(UCASE(Param), " = 4") > 0 Then 
				privaciteDefinition = "FIX_NIVEAU4"
			ElseIF Instr(UCASE(Param), " = 5") > 0 Then 
				privaciteDefinition = "FIX_NIVEAU5"
			ElseIF Instr(UCASE(Param), " = ") > 0 Then
				Message_erreur = ERRAVT("AVT_051", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Retour_CMD = "#STOP_ERREUR#"
				exit sub
			End if
			
			' Afficher le niveau en cours
			IF privaciteDefinition = "" Then
				DEBUG(str(NIVEAU_CCP), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			End if

			Retour_CMD = privaciteDefinition
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Definition du niveau de privacite a " & privaciteDefinition, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Private level defined at " & privaciteDefinition, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End If
			End if
			exit sub
		END IF
	End if

	IF Instr(UCASE(Param), "/LANG") > 0 OR Instr(UCASE(Param), "/LANGAGE") > 0 OR Instr(UCASE(Param), "/LANGUAGE") > 0  Then 
		Dim Langgg_tmp 	as String
		
		IF Instr(UCASE(Param), " = FR") > 0 Then CPCDOS_INSTANCE.Utilisateur_Langage = 0 : DEBUG(" [FR] Bienvenue dans la langue Francaise! :-)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR) : exit sub
		IF Instr(UCASE(Param), " = EN") > 0 Then CPCDOS_INSTANCE.Utilisateur_Langage = 1 : DEBUG(" [EN] Welcome to English language! :-)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR) : exit sub
		IF Instr(UCASE(Param), " = ") > 0 Then
			Message_erreur = ERRAVT("AVT_051", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Retour_CMD = "#STOP_ERREUR#"
			exit sub
		End if
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then Langgg_tmp = "FR"
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 1 Then Langgg_tmp = "EN"
		DEBUG(Langgg_tmp, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	END IF

	' Mettre en pause le thread (Peut sauver la vie du kernel)
	IF Instr(UCASE(Param), "/PAUSE") > 0 Then
		Dim positionPause as integer
		Dim ValeurPause as integer = 0
		positionPause = Instr(UCASE(Param), "/PAUSE") + 7
		ValeurPause = val(MID(Param, positionPause)) * 10^3
		if ValeurPause < 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Nombre egale ou inferieur a 0 interdit!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Number equal or greater forbidden!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End If
			exit sub
		End if
		doevents(ValeurPause)
		exit sub
	End if

	' Attendre le changement d'une variable en bloquant le thread
	IF Instr(UCASE(Param), "/CHANGE:") > 0 Then
		Dim PositionCHANGE as integer
		Dim VariableAttendre as string
		Dim VariableContenuAV as string, VariableContenuAP as string

		PositionCHANGE = Instr(UCASE(Param), "/CHANGE:")
		VariableAttendre = MID(Param, PositionCHANGE + 8)
		VariableContenuAV = SHELLCCP.Gest_variables_LIRE(VariableAttendre, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
		VariableContenuAP = VariableContenuAV

		' On bloque le thread tant que FIXQuestion n'est pas null
		while(VariableContenuAP = VariableContenuAV)
			doevents( 52803)
			VariableContenuAP = SHELLCCP.Gest_variables_LIRE(VariableAttendre, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
			if UCASE(VariableContenuAP) = "#NULL" then VariableContenuAP = VariableContenuAV
		Wend
		exit sub
	end if

	' Optimiser le Cc+
	IF Instr(UCASE(Param), "/OPTIMISATION") > 0 OR Instr(UCASE(Param), "/OPTIMIZATION") > 0 Then
		IF Instr(UCASE(Param), " = 0") > 0 Then SHELLCCP.Cpcdos_Optimisation = 0 : exit sub
		IF Instr(UCASE(Param), " = 1") > 0 Then SHELLCCP.Cpcdos_Optimisation = 1 : exit sub
		IF Instr(UCASE(Param), " = 2") > 0 Then SHELLCCP.Cpcdos_Optimisation = 2 : exit sub
		IF Instr(UCASE(Param), " = ") > 0 Then
			Message_erreur = ERRAVT("AVT_051", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Retour_CMD = "#STOP_ERREUR#"
			exit sub
		End if
		DEBUG(Str(SHELLCCP.Cpcdos_Optimisation), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	END IF
	
	IF Instr(UCASE(Param), "/TEST") > 0 Then
		' Tests de Cpcdos CPinti Core
		IF Instr(UCASE(Param), "/TEST2") > 0 Then
			' Test difficile

			DEBUG("Test tres difficile en developpement" & privaciteDefinition, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if

		IF Instr(UCASE(Param), "/TEST3") > 0 Then
			' Test tres hard

			DEBUG("Test tres difficile en developpement" & privaciteDefinition, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if

		' Simple test
		'  Tester en liberant simplement le thread en cours pour executer tous les autres
		doevents(1)
		DEBUG("OK!" & privaciteDefinition, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	End if
	
	IF Instr(UCASE(Param), "/DEBUT_SECTION_CRITIQUE") > 0 OR Instr(UCASE(Param), "/BEGIN_CRITICAL_SECTION") > 0 Then
		' Permet de rendre l'ex�cution d'un morceau de code PRIORITAIRE sans autres interruptions
		SHELLCCP.SECTION_CRITIQUE = TRUE
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Debut de la section critique. Toutes interruptions et threads sont desormais bloques durant l'execution du PID:" & Auth_PID & " TID:" & Auth_TID & " -> [0x" & Hex(Val(Auth_PID & Auth_TID)) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Begining critical section. All interrupts and thread are blocked during execution of PID:" & Auth_PID & " TID:" & Auth_TID & " -> [0x" & Hex(Val(Auth_PID & Auth_TID)) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End If
		
		exit sub
	End if
	
	IF Instr(UCASE(Param), "/FIN_SECTION_CRITIQUE") > 0 OR Instr(UCASE(Param), "/END_CRITICAL_SECTION") > 0 Then
		' Permet de reprendre l'execution normale du code CpcdosC+
		SHELLCCP.SECTION_CRITIQUE = FALSE
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fin de la section critique pour PID:" & Auth_PID & " TID:" & Auth_TID & " -> [0x" & Hex(Val(Auth_PID & Auth_TID)) & "]. Toutes interruptions et threads fonctionnent normalement.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Ending critical section for PID:" & Auth_PID & " TID:" & Auth_TID & " -> [0x" & Hex(Val(Auth_PID & Auth_TID)) & "]. All interrupts and thread are in normal execution.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End If
		
		exit sub
	End if
	
	' Configurer la langue du noyau
	IF Instr(UCASE(Param), "/DISCRETION") > 0 Then
																
		IF Instr(UCASE(Param), " = 0") > 0 Then Retour_CMD = "#DISCRETION:0" : exit sub
		IF Instr(UCASE(Param), " = 1") > 0 Then Retour_CMD = "#DISCRETION:1" : exit sub
		IF Instr(UCASE(Param), " = ") > 0 Then
			Message_erreur = ERRAVT("AVT_051", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Retour_CMD = "#STOP_ERREUR#"
			exit sub
		End if
		exit sub
	END IF

	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[CpcdosC+] Veuillez entrer un parametre disponible. (Tapez AIDE/ CCP/). '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	Else
		DEBUG("[CpcdosC+] Please enter an avaiable parameter. (Type HELP/ CCP/). '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End If
	
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' SYS/
' Commande pour configurer/afficher des Parametres du systeme
Sub _CCP_CMD__.Cmd_Sys() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" sys/                       Configurer/afficher les informations du systeme", _
		             " sys/                       Configure/display system informations")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'SYSteme'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de configurer des Parametres, ou bien afficher"
			Mess_Aide &= CRLF & "   des informations du systeme."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Afficher la memoire libre restante / Utilis�e en octets, Ko, Mo, Go"
			Mess_Aide &= CRLF & "     Afficher la memoire restante en octets"
			Mess_Aide &= CRLF & "      sys/ /mem"
			Mess_Aide &= CRLF & "     Afficher la memoire Utilis�e en octets"
			Mess_Aide &= CRLF & "      sys/ /memu"
			Mess_Aide &= CRLF & "     Afficher la memoire restante en Mo"
			Mess_Aide &= CRLF & "      sys/ /mem mo"
			Mess_Aide &= CRLF & "     Afficher la memoire Utilis�e en Mo"
			Mess_Aide &= CRLF & "      sys/ /memu mo"
			Mess_Aide &= CRLF & "     ... aussi avec Go pour Giga Octets, To pour Tera Octets"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Charger la police d'ecriture"
			Mess_Aide &= CRLF & "     Sys/ /font /load_ttf"
			Mess_Aide &= CRLF & "     sys/ /Font /load_char"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Activer/desactiver le gestionnaire de fonts"
			Mess_Aide &= CRLF & "     Sys/ /font /Enable"
			Mess_Aide &= CRLF & "     Sys/ /font /Disable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    Deboguer le noyau. (Affiche toutes les activites du noyau)"
			Mess_Aide &= CRLF & "      SYS/ /DEBUG {COMn} {/CPINTICORE} {/SERVEUR:TCP} = { 0, 1, 2, 3 }"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "      Exemples :"
			Mess_Aide &= CRLF & "       Affiche les activit�es detaill�es du noyau"
			Mess_Aide &= CRLF & "        sys/ /debug = 1"
			Mess_Aide &= CRLF & "       Enregistre les activit�es detaill�es du noyau dans un fichier DEBUG.LOG"
			Mess_Aide &= CRLF & "        sys/ /debug = 2"
			Mess_Aide &= CRLF & "       Affiche et enregistre les activit�es detaill�es du noyau dans un fichier DEBUG.LOG"
			Mess_Aide &= CRLF & "        sys/ /debug = 3"
			Mess_Aide &= CRLF & "       Stoppe l'affichage des informatons detaill�es"
			Mess_Aide &= CRLF & "        sys/ /debug = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "       Affiche les activit�es detaill�es de CPinti core"
			Mess_Aide &= CRLF & "        sys/ /debug /CPintiCore = 1"
			Mess_Aide &= CRLF & "       Stoppe l'affichage des activit�es detaill�es de CPinti core"
			Mess_Aide &= CRLF & "        sys/ /debug /CPintiCore = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "	   Affiche le menu d'informations systeme CPinti Core"
			Mess_Aide &= CRLF & "        sys/ /debug /menu = 1"
			Mess_Aide &= CRLF & "	   Desactive l'affichage du menu d'informations systeme CPinti Core"
			Mess_Aide &= CRLF & "        sys/ /debug /menu = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "       Active le debogage par le port COM1 avec par defaut (9600,N,8,1)"
			Mess_Aide &= CRLF & "        sys/ /debug /COM1 = 1"
			Mess_Aide &= CRLF & "       IDEM mais de maniere plus precise 9600 baud, pas de parite, 8 bits de data, 1 bit de stop"
			Mess_Aide &= CRLF & "        sys/ /debug /COM1:9600,N,8,1"
			Mess_Aide &= CRLF & "       Desactive le debogage par le port COM1"
			Mess_Aide &= CRLF & "        sys/ /debug /COM1 = 0"
			Mess_Aide &= CRLF & "     --> Vous pouvez utiliser le COM1, COM2, COM3, COM4"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "       Affiche les informations concernant le Serveur TCP"
			Mess_Aide &= CRLF & "        sys/ /debug /Serveur:TCP = 1"
			Mess_Aide &= CRLF & "       Stoppe l'affichage des informations concernant le Serveur TCP"
			Mess_Aide &= CRLF & "        sys/ /debug /Serveur:TCP = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Afficher la resolution CONSOLE ou GRAPHIQUE actuelle"
			Mess_Aide &= CRLF & "    SYS/ /ECRAN"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Changer la resolution d'ecran"
			Mess_Aide &= CRLF & "    Vous pouvez changer la resolution CONSOLE ou GRAPHIQUE"
			Mess_Aide &= CRLF & "    CONSOLE: SYS/ /ECRAN NumeroDuMode"
			Mess_Aide &= CRLF & "     NumeroDuMode:"
			Mess_Aide &= CRLF & "      - 1  : 320x200 (CGA)"
			Mess_Aide &= CRLF & "      - 2  : 640x200 (CGA)"
			Mess_Aide &= CRLF & "      - 7  : 320x200 (EGA)"
			Mess_Aide &= CRLF & "      - 8  : 640x200 (EGA)"
			Mess_Aide &= CRLF & "      - 9  : 640x350 (EGA)"
			Mess_Aide &= CRLF & "      - 11 : 640x480 (VGA)"
			Mess_Aide &= CRLF & "      - 12 : 640x480 (VGA)"
			Mess_Aide &= CRLF & "      - 13 : 320x200 (MCGA)"
			Mess_Aide &= CRLF & "      - 14 : 320x240 (SVGA)"
			Mess_Aide &= CRLF & "      - 15 : 400x300 (SVGA)"
			Mess_Aide &= CRLF & "      - 16 : 512x384 (SVGA)"
			Mess_Aide &= CRLF & "      - 17 : 640x400 (SVGA)"
			Mess_Aide &= CRLF & "      - 18 : 640x480 (SVGA)"
			Mess_Aide &= CRLF & "      - 19 : 800x600 (SVGA)"
			Mess_Aide &= CRLF & "      - 20 : 1024x768 (SVGA)"
			Mess_Aide &= CRLF & "      - 21 : 1280x1024 (SVGA)"
			Mess_Aide &= CRLF & "    GRAPHIC:"
			Mess_Aide &= CRLF & "      Exemple: SYS/ /ECRAN 800x600"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Afficher la liste des resolutions d'ecran compatible"
			Mess_Aide &= CRLF & "    Cette commande doit etre utilisee en precisant une resolution de couleurs 16, 24, 32 bits"
			Mess_Aide &= CRLF & "     Exemples :"
			Mess_Aide &= CRLF & "      Affiche la liste des resolutions disponibles pour 16 bits de couleurs"
			Mess_Aide &= CRLF & "       SYS/ /ECRAN /LISTE 16"
			Mess_Aide &= CRLF & "      Pour 24 bits"
			Mess_Aide &= CRLF & "       SYS/ /ECRAN /LISTE 24"
			Mess_Aide &= CRLF & "      Et pour 32 bits"
			Mess_Aide &= CRLF & "       SYS/ /ECRAN /LISTE 32"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "      Afficher pour le format Listbox"
			Mess_Aide &= CRLF & "       sys/ /ecran /listb 32"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Obtenir le pointeur de l'affichage video"
			Mess_Aide &= CRLF & "     Sys/ /ecran /ptr"
			Mess_Aide &= CRLF & "    ou en hexadecimale"
			Mess_Aide &= CRLF & "     Sys/ /ecran /hexaptr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Afficher le gestionnaire de taches"
			Mess_Aide &= CRLF & "    sys/ /taskmgr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Utiliser une fonction wrapper (Experimentale)"
			Mess_Aide &= CRLF & "    Ceci est reserve aux developpeurs du SDK Cpcdos"
			Mess_Aide &= CRLF & "    Vous devez donc vous munir de votre FunctionID!"
			Mess_Aide &= CRLF & "    Exemples :"
			Mess_Aide &= CRLF & "	  pour la FunctionID 1234 :"
			Mess_Aide &= CRLF & "      SYS/ /WRP 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Recuperer le pointeur d'un tableau ARGB d'un bitmap depuis son handle"
			Mess_Aide &= CRLF & "     sys/ /Bitmap /obtenir /ptrbyhandle"
			Mess_Aide &= CRLF & "   Recuperer le bitmap ID depuis son numero de handle"
			Mess_Aide &= CRLF & "    sys/ /Bitmap /obtenir /idbyhandle"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Mettre a jour la liste des OS presents via OS.LST"
			Mess_Aide &= CRLF & "     sys/ /os /update"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Afficher la liste des OS presents via OS.LST"
			Mess_Aide &= CRLF & "     sys/ /os /liste"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Afficher le nombre d'OS present"
			Mess_Aide &= CRLF & "     sys/ /os /nb"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Switcher l'instant du shell courant sur un autre OS (OS id)"
			Mess_Aide &= CRLF & "     sys/ /os NomDeVotreOS"
			Mess_Aide &= CRLF & "    Ce qui va permettre d'utiliser l'OS id d'un autre OS pour que les"
			Mess_Aide &= CRLF & "     interactions/variables/ev de niveau 3 soient traite par l'OS choisis"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Mettre a jour la liste des formats de fichiers"
			Mess_Aide &= CRLF & "    sys/ /fileformat-update"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Mettre a jour la liste des formats de fichiers personnalisee"
			Mess_Aide &= CRLF & "    sys/ /fileformat-update /votreDossier/VotreConfig.ini"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Charger la liste des icones GUI"
			Mess_Aide &= CRLF & "    sys/ /fileformat-gui-load" 
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Lister les variables en memoire depuis son numero de visibilite"
			Mess_Aide &= CRLF & "     sys/ /listvar 5"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Charger/recharger les propri�t�s du curseur graphique"
			Mess_Aide &= CRLF & "     sys/ /load-cursor-properties"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Charger/recharger les icones des curseurs graphiques"
			Mess_Aide &= CRLF & "     sys/ /load-cursor-gui"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Creer un nouveau processus"
			Mess_Aide &= CRLF & "   Ceci va vous permettre d'executer vos threads et votre code"
			Mess_Aide &= CRLF & "   dans un autre processus que vous venez de creer."
			Mess_Aide &= CRLF & "    sys/ /Processus NomDuProcessus"
			Mess_Aide &= CRLF & "     --> Cette commande renvoi le numero de PID du nouveau processus"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Verifier une nouvelle mise a jour du noyau :"
			Mess_Aide &= CRLF & "   SYS/ /update"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Telecharger une nouvelle version"
			Mess_Aide &= CRLF & "   sys/ /update-get"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Installer la version precedemment telechargee"
			Mess_Aide &= CRLF & "   sys/ /update-install"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Installer ET telecharger la derniere version"
			Mess_Aide &= CRLF & "   sys/ /update-get-install"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Telecharger le release notes :"
			Mess_Aide &= CRLF & "   SYS/ /update-news"
			Mess_Aide &= CRLF & "  Defiler ligne par ligne avec la touche ESPACE et ECHAP"
			Mess_Aide &= CRLF & "   SYS/ /update-news \#pause"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Pour utiliser la branche 'Hot-release' ajouter 'HR' a la fin de la commande"
			Mess_Aide &= CRLF & "   sys/ /update hr"
			Mess_Aide &= CRLF & "   sys/ /update-get hr"
			Mess_Aide &= CRLF & "   sys/ /update-get-install hr"
			Mess_Aide &= CRLF & "  !! Attention ces version sont en phase de developpement donc pas terminees."
			Mess_Aide &= CRLF & "  !! vous etes reponsable de votre machine."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Changer votre Cpcdos network ID (Vous pouvez mettre 'anonymous'):"
			Mess_Aide &= CRLF & "   sys/ /netid = MonPseudo"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Arreter le noyau :"
			Mess_Aide &= CRLF & "   SYS/ /STOPK"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Arreter le systeme :"
			Mess_Aide &= CRLF & "   SYS/ /ARRETER"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Redemarrer le systeme :"
			Mess_Aide &= CRLF & "   SYS/ /REDEMARRER"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Mettre en veille :"
			Mess_Aide &= CRLF & "   SYS/ /VEILLE"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : fix/ , ccp/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'SYStem'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to setup system, or display system informations."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Display free memory / used (bytes, Kb, Mb, Gb)"
			Mess_Aide &= CRLF & "     Display free memory in bytes"
			Mess_Aide &= CRLF & "      sys/ /mem"
			Mess_Aide &= CRLF & "     Display used memory in bytes"
			Mess_Aide &= CRLF & "      sys/ /memu"
			Mess_Aide &= CRLF & "     Display free memory in Mb"
			Mess_Aide &= CRLF & "      sys/ /mem mb"
			Mess_Aide &= CRLF & "     Display used memory in Mb"
			Mess_Aide &= CRLF & "      sys/ /memu mb"
			Mess_Aide &= CRLF & "     ... also with Gb Giga Bytes, To for Tera Bytes."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Change font"
			Mess_Aide &= CRLF & "     Sys/ /font /load_ttf"
			Mess_Aide &= CRLF & "     sys/ /Font /load_char"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Enable/disable font manager"
			Mess_Aide &= CRLF & "     Sys/ /font /Enable"
			Mess_Aide &= CRLF & "     Sys/ /font /Disable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    Debug kernel. (Display all kernel activities)"
			Mess_Aide &= CRLF & "      SYS/ /DEBUG {/CPINTICORE} {/SERVER:NoPort} = { 0, 1, 2, 3 }"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "      Exemples :"
			Mess_Aide &= CRLF & "       Display all detailled kernel activities"
			Mess_Aide &= CRLF & "        sys/ /debug = 1"
			Mess_Aide &= CRLF & "       Write all detailled kernel activities on DEBUG.LOG file"
			Mess_Aide &= CRLF & "        sys/ /debug = 2"
			Mess_Aide &= CRLF & "       Display and Write all detailled kernel activities on DEBUG.LOG file"
			Mess_Aide &= CRLF & "        sys/ /debug = 3"
			Mess_Aide &= CRLF & "       Stop this"
			Mess_Aide &= CRLF & "        sys/ /debug = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "       Display CPinti Core activities"
			Mess_Aide &= CRLF & "        sys/ /debug /CPintiCore = 1"
			Mess_Aide &= CRLF & "       Stop this"
			Mess_Aide &= CRLF & "        sys/ /debug /CPintiCore = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "       Enable COM1 debogger with by default (9600,N,8,1)"
			Mess_Aide &= CRLF & "        sys/ /debug /COM1 = 1"
			Mess_Aide &= CRLF & "       IDEM but more precise infos 9600 bauds, No parity, 8 data bits, 1 stop bit"
			Mess_Aide &= CRLF & "        sys/ /debug /COM1:9600,N,8,1"
			Mess_Aide &= CRLF & "       Disable debugger by COM1"
			Mess_Aide &= CRLF & "        sys/ /debug /COM1 = 0"
			Mess_Aide &= CRLF & "    --> You can use COM1, COM2, COM3, COM4"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "       Display server informations (eg:23)"
			Mess_Aide &= CRLF & "        sys/ /debug /Server:23 = 1"
			Mess_Aide &= CRLF & "       Stop this"
			Mess_Aide &= CRLF & "        sys/ /debug /Server:23 = 0"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Display actually screen resolution CONSOLE or GRAPHIC"
			Mess_Aide &= CRLF & "    SYS/ /SCREEN"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Change screen resolution"
			Mess_Aide &= CRLF & "    You can change in console OR graphic resolution"
			Mess_Aide &= CRLF & "    CONSOLE: SYS/ /SCREEN Number"
			Mess_Aide &= CRLF & "     Number:"
			Mess_Aide &= CRLF & "      - 1  : 320x200 (CGA)"
			Mess_Aide &= CRLF & "      - 2  : 640x200 (CGA)"
			Mess_Aide &= CRLF & "      - 7  : 320x200 (EGA)"
			Mess_Aide &= CRLF & "      - 8  : 640x200 (EGA)"
			Mess_Aide &= CRLF & "      - 9  : 640x350 (EGA)"
			Mess_Aide &= CRLF & "      - 11 : 640x480 (VGA)"
			Mess_Aide &= CRLF & "      - 12 : 640x480 (VGA)"
			Mess_Aide &= CRLF & "      - 13 : 320x200 (MCGA)"
			Mess_Aide &= CRLF & "      - 14 : 320x240 (SVGA)"
			Mess_Aide &= CRLF & "      - 15 : 400x300 (SVGA)"
			Mess_Aide &= CRLF & "      - 16 : 512x384 (SVGA)"
			Mess_Aide &= CRLF & "      - 17 : 640x400 (SVGA)"
			Mess_Aide &= CRLF & "      - 18 : 640x480 (SVGA)"
			Mess_Aide &= CRLF & "      - 19 : 800x600 (SVGA)"
			Mess_Aide &= CRLF & "      - 20 : 1024x768 (SVGA)"
			Mess_Aide &= CRLF & "      - 21 : 1280x1024 (SVGA)"
			Mess_Aide &= CRLF & "    GRAPHIC:"
			Mess_Aide &= CRLF & "      Example: SYS/ /SCREEN 800x600"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Display compatible list screen resolution"
			Mess_Aide &= CRLF & "    This command must contain bit resolution number. 16, 24, 32 bits"
			Mess_Aide &= CRLF & "     Examples :"
			Mess_Aide &= CRLF & "      Display list screen resolution for 16 bits of colors"
			Mess_Aide &= CRLF & "       SYS/ /SCREEN /LIST 16"
			Mess_Aide &= CRLF & "      For 24 bits"
			Mess_Aide &= CRLF & "       SYS/ /SCREEN /LIST 24"
			Mess_Aide &= CRLF & "      And for 32 bits"
			Mess_Aide &= CRLF & "       SYS/ /SCREEN /LIST 32"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "      Display for Listbox format"
			Mess_Aide &= CRLF & "       sys/ /screen /listb 32"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Getting video screen pointer"
			Mess_Aide &= CRLF & "    Sys/ /screen /ptr"
			Mess_Aide &= CRLF & "   or in hexadecimal"
			Mess_Aide &= CRLF & "    Sys/ /screen /hexaptr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Display Task manager"
			Mess_Aide &= CRLF & "    sys/ /taskmgr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Using wrapper function (Experimental)"
			Mess_Aide &= CRLF & "    This is reserved to Cpcdos SDK devlopper"
			Mess_Aide &= CRLF & "    You must have your FunctionID!"
			Mess_Aide &= CRLF & "    Examples :"
			Mess_Aide &= CRLF & "	  For FunctionID '1234' :"
			Mess_Aide &= CRLF & "      SYS/ /WRP 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Get bitmap ARGB array ptr from handle number"
			Mess_Aide &= CRLF & "     sys/ /bitmap /get /ptrbyhandle 123"
			Mess_Aide &= CRLF & "   Getting bitmap ID from handle number"
			Mess_Aide &= CRLF & "     sys/ /bitmap /get /idbyhandle 123"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Update OS list from OS.LST"
			Mess_Aide &= CRLF & "     sys/ /os /update"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Display OS list avaiable"
			Mess_Aide &= CRLF & "     sys/ /os /list"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Display number of OS"
			Mess_Aide &= CRLF & "     sys/ /os /nb"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Update file format list"
			Mess_Aide &= CRLF & "     sys/ /fileformat-update"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Update personalized file format list"
			Mess_Aide &= CRLF & "     sys/ /fileformat-update /yourpath/yourconfig.ini"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Load GUI icon list"
			Mess_Aide &= CRLF & "    sys/ /fileformat-gui-load" 
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   List variables in memory with visibility level"
			Mess_Aide &= CRLF & "     sys/ /listvar 4"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Charger/recharger les propri�t�s du curseur graphique"
			Mess_Aide &= CRLF & "     sys/ /load-cursor-properties"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Charger/recharger les icones des curseurs graphiques"
			Mess_Aide &= CRLF & "     sys/ /load-cursor-gui"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Create a new process"
			Mess_Aide &= CRLF & "   This will able to host your threads, code in another"
			Mess_Aide &= CRLF & "   process that you have created"
			Mess_Aide &= CRLF & "    sys/ /process NameOfYourProcess"
			Mess_Aide &= CRLF & "     --> This command return the new PID number"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Check new kernel update:"
			Mess_Aide &= CRLF & "   SYS/ /update"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Download new last version"
			Mess_Aide &= CRLF & "   sys/ /update-get"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Install downloaded version"
			Mess_Aide &= CRLF & "   sys/ /update-install"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Download AND install the la avaiable version"
			Mess_Aide &= CRLF & "   sys/ /update-get-install"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Download releases notes :"
			Mess_Aide &= CRLF & "   SYS/ /update-news"
			Mess_Aide &= CRLF & "  Display line per line ESPACE et ECHAP"
			Mess_Aide &= CRLF & "   SYS/ /update-news \#pause"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " For use 'Hot-release' version, add 'HR' at the end line."
			Mess_Aide &= CRLF & "   sys/ /update hr"
			Mess_Aide &= CRLF & "   sys/ /update-get hr"
			Mess_Aide &= CRLF & "   sys/ /update-get-install hr"
			Mess_Aide &= CRLF & "  !! Warning, version in test & developpment,"
			Mess_Aide &= CRLF & "  !! Vous are responsible of your machine."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Change your cpcdos network ID (You can put 'anonymous'):"
			Mess_Aide &= CRLF & "   sys/ /netid = MyName"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Stopping kernel :"
			Mess_Aide &= CRLF & "   SYS/ /STOPK"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Shutdown system :"
			Mess_Aide &= CRLF & "   SYS/ /SHUTDOWN"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Restart system :"
			Mess_Aide &= CRLF & "   SYS/ /RESTART    or   SYS/ /REBOOT"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Put in stand-by mode :"
			Mess_Aide &= CRLF & "   SYS/ /STANDBY"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : fix/ , ccp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================

	IF Instr(UCASE(Param), "/LISTVAR") > 0 Then
		Dim Chaine as String
		
		IF Instr(UCASE(Param), "1") > 0 Then
			DEBUG("[KERNEL SHELL] For kernel developpers. Listing raw variables level 1 in memory..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Dim Nom_VAR as ZString ptr
			Dim b as integer = 0
			Dim Taille_VAR as integer = ccpc_k_nth(1, 0, @Nom_VAR)
			while Taille_VAR >= 0
				Chaine = "[Index:" & b & "] level 1 : '" & *Nom_VAR & "' Data size:" & Taille_VAR & "."
				DEBUG(Chaine, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				b = b + 1
				Taille_VAR = ccpc_k_nth(1, b, @Nom_VAR)
			wend
			DEBUG("[KERNEL SHELL] End" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		IF Instr(UCASE(Param), "2") > 0 Then
			DEBUG("[KERNEL SHELL] For kernel developpers. Listing raw variables level 2 in memory..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Dim Nom_VAR as ZString ptr
			Dim b as integer = 0
			Dim Taille_VAR as integer = ccpc_k_nth(2, 0, @Nom_VAR)
			while Taille_VAR >= 0
				Chaine = "[Index:" & b & "] level 2 : '" & *Nom_VAR & "' Data size:" & Taille_VAR & "."
				DEBUG(Chaine, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				b = b + 1
				Taille_VAR = ccpc_k_nth(2, b, @Nom_VAR)
			wend
			DEBUG("[KERNEL SHELL] End" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		IF Instr(UCASE(Param), "3") > 0 Then
			DEBUG("[KERNEL SHELL] For kernel developpers. Listing raw variables level 3 in memory..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Dim Nom_VAR as ZString ptr
			Dim b as integer = 0
			Dim Taille_VAR as integer = ccpc_k_nth(3, 0, @Nom_VAR)
			while Taille_VAR >= 0
				Chaine = "[Index:" & b & "] level 3 : '" & *Nom_VAR & "' Data size:" & Taille_VAR & "."
				DEBUG(Chaine, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				b = b + 1
				Taille_VAR = ccpc_k_nth(3, b, @Nom_VAR)
			wend
			DEBUG("[KERNEL SHELL] End" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		IF Instr(UCASE(Param), "4") > 0 Then
			DEBUG("[KERNEL SHELL] For kernel developpers. Listing raw variables level 4 in memory..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Dim Nom_VAR as ZString ptr
			Dim b as integer = 0
			Dim Taille_VAR as integer = ccpc_k_nth(4, 0, @Nom_VAR)
			while Taille_VAR >= 0
				Chaine = "[Index:" & b & "] level 4 : '" & *Nom_VAR & "' Data size:" & Taille_VAR & "."
				DEBUG(Chaine, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				b = b + 1
				Taille_VAR = ccpc_k_nth(4, b, @Nom_VAR)
			wend
			DEBUG("[KERNEL SHELL] End" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		IF Instr(UCASE(Param), "5") > 0 Then
			DEBUG("[KERNEL SHELL] For kernel developpers. Listing raw variables level 5 in memory..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Dim Nom_VAR as ZString ptr
			Dim b as integer = 0
			Dim Taille_VAR as integer = ccpc_k_nth(5, 0, @Nom_VAR)
			while Taille_VAR >= 0
				Chaine = "[Index:" & b & "] level 5 : '" & *Nom_VAR & "' Data size:" & Taille_VAR & "."
				DEBUG(Chaine, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				b = b + 1
				Taille_VAR = ccpc_k_nth(5, b, @Nom_VAR)
			wend
			DEBUG("[KERNEL SHELL] End" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if

	' Charger les proprietes du curseur graphique
	IF Instr(UCASE(Param), "/LOAD-CURSOR-PROPERTIES") > 0 Then	
		CPCDOS_INSTANCE.SCI_INSTANCE.charger_Curseurs_properties()
		exit sub
	END IF

	' Charger les icones du curseur graphique
	IF Instr(UCASE(Param), "/LOAD-CURSOR-GUI") > 0 Then	
		CPCDOS_INSTANCE.SCI_INSTANCE.charger_Curseurs(Auth_OS+1024)
		exit sub
	End if
	
	IF Instr(UCASE(Param), "/DEBUG") > 0 Then			
		Dim aDBG_DEBUG 				as Integer
		Dim aDBG_DEBUG_SRVTCP 		as Integer
		
		IF Instr(UCASE(Param), "/SERVER") > 0 OR Instr(UCASE(Param), "/SERVEUR") > 0 Then
			aDBG_DEBUG_SRVTCP = -1
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=1") > 0 Then aDBG_DEBUG_SRVTCP = 1
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=0") > 0 Then aDBG_DEBUG_SRVTCP = 0
			' ** Idee : Donner possibilite de preciser le No de port ***
			IF Instr(UCASE(Param), ":TCP") > 0 Then
				' Affichage des activites du serveur TCP
				IF aDBG_DEBUG_SRVTCP = -1 Then
					DEBUG(STR(CPCDOS_INSTANCE.RESEAU_INSTANCE.DBG_DEBUG_SRVTCP(1)), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					For Boucle_tcp_serveur as integer = 1 to 63
						CPCDOS_INSTANCE.RESEAU_INSTANCE.DBG_DEBUG_SRVTCP(Boucle_tcp_serveur) = aDBG_DEBUG_SRVTCP
					Next Boucle_tcp_serveur
				End if
				exit sub
			ELSEIF Instr(UCASE(Param), ":FTP") > 0 Then
				' Affichage des activites du serveur FTP
				DEBUG("Serveur FTP non disponible sur cette version / FTP Server not avaiable on this version", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			ELSEIF Instr(UCASE(Param), ":HTTP") > 0 Then
				' Affichage des activites du serveur FTP
				DEBUG("Serveur HTTP non disponible sur cette version / HTTP Server not avaiable on this version", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			END IF
			Message_erreur = ERRAVT("ERR_007", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Erreur ERR_007 " & Message_erreur & ". Specifier un protocole.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Error ERR_007" & Message_erreur & ". Protocol name is missing.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
		

'---------------------------------------------- Test_ecran_console --------------------------------------
		IF Instr(UCASE(Param), "/COM") > 0 Then
			Dim NomPort 	as String
			Dim IndexCom 	as Long
			
			
			' Initialiser la config des ports en memoire
			IF Instr(UCASE(Param), "/INIT") > 0 Then 
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[SERIE/RS232] Initilisation de la configuration des ports COM... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[SERIE/RS232] Initialization COM port configuration... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				End if
				
				' Incrire en memoire la configuration
				For Boucle as integer = 1 to 4
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_Connecte 		= FALSE
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM 					= "COM" & Boucle
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_baud		 		= Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.BAUD[" & Boucle & "]", 5, _CLE_))
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_parity			= UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.PARITY[" & Boucle & "]", 5, _CLE_))
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_bit_data	 		= Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.BIT_DATA[" & Boucle & "]", 5, _CLE_))
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_bit_stop	 		= Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.BIT_STOP[" & Boucle & "]", 5, _CLE_))
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_KeyID		 	= 0
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_IRQ				= UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.IRQ[" & Boucle & "]", 5, _CLE_))
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_IO				= CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.IO[" & Boucle & "]", 5, _CLE_)
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(Boucle).Port_COM_TAG				= Ucase(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.TAG[" & Boucle & "]", 5, _CLE_))
				Next Boucle
				
				
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[OK]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[OK]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				End if
			End if
			
			IF Instr(UCASE(Param), "/COM1") > 0 Then NomPort = "COM1" : IndexCom = 1
			IF Instr(UCASE(Param), "/COM2") > 0 Then NomPort = "COM2" : IndexCom = 2
			IF Instr(UCASE(Param), "/COM3") > 0 Then NomPort = "COM3" : IndexCom = 3
			IF Instr(UCASE(Param), "/COM4") > 0 Then NomPort = "COM4" : IndexCom = 4
			
			
			IF NomPort = "" Then
				' Checker la liste des port COM
				For Boucle as integer = 1 to 8
					if NOT CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_IRQ = "" Then
						Dim Est_Ouvert as String = "closed"
						
						' Si c'est connecte
						if CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_Connecte = TRUE Then Est_Ouvert = "Opened by KeyID " & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_KeyID
						
						' Afficher la liste des ports COM
						DEBUG(Boucle & " : " & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM _
								& " Baud:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_baud _
								& " data:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_bit_data _
								& " stop:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_bit_stop _
								& " parity:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_parity _
								& " IO:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_IO _
								& " IRQ:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_IRQ _
								& " " & Est_Ouvert _
								& " '" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(boucle).Port_COM_TAG & "'"_
								, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.Log, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				Next Boucle
				exit sub
			Else
				' Fermer un port com
				IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=0") > 0 Then
				
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[SERIE/RS232] Fermeture du port '" & NomPort & "' ..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[SERIE/RS232] Closing port '" & NomPort & "' ... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
					
					' Verifier si le port est ouvert
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_Connecte 	= TRUE Then
					
						' Si le port est ouvert, alors on reset le tout
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_Connecte 		= FALSE
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_baud		 	= 0
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_parity			= ""
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_bit_data	 	= 0
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_bit_stop	 	= 0
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_KeyID		 	= 0
						
						' Et on ferme le port
						Close #IndexCom
						
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[OK] Port '" & NomPort & "' ferme !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							Else
								DEBUG("[OK] Port '" & NomPort & "' closed !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							End if
						END IF
					Else
						' Avertissement, port deja ferme
						Message_erreur = ERRAVT("AVT_075", 0)
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[ERREUR] : " & Message_erreur & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						Else
							DEBUG("[ERROR] : " & Message_erreur & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
					End if
				ElseIF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=1") > 0 OR Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=2") > 0 Then
					' Ouvrir le port avec les parametres par defauts
					
					IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=1") > 0 Then
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[SERIE/RS232] Ouverture du port '" & NomPort & "' en mode lecture ... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							Else
								DEBUG("[SERIE/RS232] Opening port '" & NomPort & "' in reading mode... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							End if
						END IF
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_ecriture = FALSE
					Else
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[SERIE/RS232] Ouverture du port '" & NomPort & "' in reading and writing mode... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							Else
								DEBUG("[SERIE/RS232] Opening port '" & NomPort & "' in reading and writing mode... ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							End if
						END IF
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_ecriture = TRUE
					End if
					
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_Connecte 	= FALSE Then
						Dim Resultat as long
						Dim com_BAUD 		as integer = Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.BAUD[" & IndexCom & "]", 5, _CLE_))
						Dim com_BIT_DATA 	as integer = Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.BIT_DATA[" & IndexCom & "]", 5, _CLE_))
						Dim com_BIT_STOP 	as integer = Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.BIT_STOP[" & IndexCom & "]", 5, _CLE_))
						Dim com_KEYID 		as double = 1 '_CLE_ 1:DEBOGGEUR
						Dim com_TAG			as String = UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.TAG[" & IndexCom & "]", 5, _CLE_))
						Dim com_PARITY 		as String = UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.COM.PARITY[" & IndexCom & "]", 5, _CLE_))

						' Si le port est ferme alors on reconfigure le tout
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_Connecte	= TRUE
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_baud	 	= com_BAUD
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_parity 	= com_PARITY
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_bit_data 	= com_BIT_DATA
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_bit_stop 	= com_BIT_STOP
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_KeyID 		= com_KEYID
						

						' Ouverture du port COM
						Resultat = Open Com(NomPort & ":" & com_BAUD & "," & com_PARITY & "," & com_BIT_DATA & "," & com_BIT_STOP, as #IndexCom)
						
						' Ouverture impossible
						if Resultat = 0 Then
							IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
								IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
									DEBUG("[OK]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
								Else
									DEBUG("[OK]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
								End if
							END IF
						Else
							Message_erreur = ERRAVT("AVT_076", 0)
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[ERREUR] : " & Message_erreur & ". Numero d'erreur : " & Resultat & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							Else
								DEBUG("[ERROR] : " & Message_erreur & ". Error number  " & Resultat & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							End if
							CPCDOS_INSTANCE.SYSTEME_INSTANCE.COM_INSTANCE(IndexCom).Port_COM_Connecte = FALSE
						End if
					Else
						' Avertissment port deja ouvert
						Message_erreur = ERRAVT("AVT_074", 0)
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[ERREUR] : " & Message_erreur & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						Else
							DEBUG("[ERROR] : " & Message_erreur & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
					End if
				End if
			End if ' COM1, COM2, COM3, COM4
		End if ' /COM

		IF Instr(UCASE(Param), "/MENU") > 0 Then
			Dim aCPinti_MENU as boolean = CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_MENU
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=1") > 0 Then CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_MENU = TRUE
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=0") > 0 Then CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_MENU = FALSE
			IF CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = -1 then ' Si on met rien alors on affiche la valeur en cours
				CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_MENU = aCPinti_MENU
				DEBUG(str(CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_MENU), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
		IF Instr(UCASE(Param), "/CPINTICORE") > 0 Then
			Dim aCPinti_DebugMode as integer = CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode
			CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = -1
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=2") > 0 Then CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 2' : Screen 0
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=1") > 0 Then CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 1' : Screen 0
			IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=0") > 0 Then CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 0' : Test_ecran_console(1)
			IF CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = -1 then
				CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = aCPinti_DebugMode
				DEBUG(str(CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			else
				if CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 2 then ' Mode CPinti Core sans avoir le debug!
					CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 2
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_CPINTI_DEBUG(0)
				else
					CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_CPINTI_DEBUG(1)
				end if
			End if
			IF CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 1 Then
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_CPINTI_DEBUG(1)
				If CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
					DEBUG(" --> Mode debogeur 'CPinti Core' active", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				else
					DEBUG(" --> 'CPinti core' debogger mode enabled", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			Elseif CPCDOS_INSTANCE.CONSOLE_INSTANCE.CPinti_DebugMode = 0 then
				' CPCDOS_INSTANCE.NOGUI = FALSE
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_CPINTI_DEBUG(0)
				If CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
					DEBUG(" --> Mode debogeur 'CPinti Core' desactive", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				else
					DEBUG(" --> 'CPinti core' debogger mode disable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			End if
			exit sub
		END IF
		
		Dim aDebugMode as integer = CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG()
		CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(-1)
		IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=0") > 0 Then CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(0)
		IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=1") > 0 Then CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(1)
		IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=2") > 0 Then CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(2)
		IF Instr(UCASE(CPCDOS_INSTANCE.remplacer_Caractere(Param, " ", "")), "=3") > 0 Then CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(3)
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() = -1 then
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(aDebugMode)
			DEBUG(str(CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG()), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		exit sub
	END IF
	
	IF Instr(UCASE(Param), "/BITMAP") > 0 Then
	
		IF Instr(UCASE(Param), "/GC") > 0 OR Instr(UCASE(Param), "/GARBAGECOLLECTOR") > 0 Then
			
			' Rechercher les bitmaps non r�f�rences en memoire
			Dim Resultat as String = CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.GarbageCollector()
			
			IF NOT Resultat = "" Then
				DEBUG("[OK] -> " & Resultat, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		
		ElseIF Instr(UCASE(Param), "/RECHARGER") > 0 OR Instr(UCASE(Param), "/RELOAD") > 0 Then
		
			' Recharger les bitmap depuis les flags "FILE"
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Auto_Reload_FILE() = TRUE Then
				DEBUG("OK", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("ERROR", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		
		ElseIf Instr(UCASE(Param), "/LIST") > 0 OR Instr(UCASE(Param), "/LISTE") > 0 Then
			
			' Lister les bitmap en memoire (id, handle, nom, offset...)
			DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_Liste(), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

		ElseIF Instr(UCASE(Param), "/TAILLE") > 0 OR Instr(UCASE(Param), "/SIZE") > 0 Then
		
			' Recuperer la taille total de la memoire BITMAP
			DEBUG(str(CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_Taille()), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		ElseIF Instr(UCASE(Param), "/OBTENIR") > 0 OR Instr(UCASE(Param), "/GET") > 0 Then
			If Instr(UCASE(Param), "/PTRBYHANDLE") > 0 Then
				Dim NumeroHandle as integer = Val(Mid(Param, instr(Ucase(Param), "/PTRBYHANDLE") + 13))
				DEBUG("0x" & hex(CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_ptr_by_Handle(NumeroHandle), 8), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			ElseIf Instr(UCASE(Param), "/IDBYHANDLE") > 0 Then
				Dim NumeroHandle as integer = Val(Mid(Param, instr(Ucase(Param), "/IDBYHANDLE") + 12))
				DEBUG(str(CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_id_by_Handle(NumeroHandle)), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		Else
			' Autrement, simplement afficher le nombre de bitmap en memoire
			DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Recuperer_BITMAP_Nombre() & " bitmap(s)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
	

	

	Dim PosParam1 as integer = 0
	' Changer la police d'ecriture du systeme
	IF Instr(UCASE(Param), "/FONT") > 0 Then

		IF Instr(UCASE(Param), "/WRITE") > 0 Then
			Dim write_font as string = CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.general_font

			if len(write_font) = 0 Then
				if CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.fonts_number >= 0 Then
					write_font = CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.font_name(0)
				End if
			End if

			if len(write_font) > 0 Then
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Ecrire_ecran_font(0, "[FONT TEST] " & write_font, 8, write_font, 10, 10, 255, 255, 255)
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.Memoire_MAP.Ecrire_ecran_font(0, "The quick brown fox 1234567890", 8, write_font, 10, 30, 255, 255, 255)
			Else
				DEBUG("sys/ /font /write : no loaded font available (load_cfg/load_map).", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		End if

		' Convertir les fichiers TTF en PNG		
		IF Instr(UCASE(Param), "/LOAD_TTF") > 0 Then
			if CPCDOS_INSTANCE.SYSTEME_INSTANCE.Convert_TTF_to_PNG() = true Then
				
			else
				
			End if

			
		End if
		
		' Charger les bitmap
		IF Instr(UCASE(Param), "/LOAD_CFG") > 0 Then
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.Load_TTF_config()
		End if

		IF Instr(UCASE(Param), "/LOAD_MAP") > 0 Then
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.Load_TTF_Map()
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.is_loaded = true
		End if
		
		' Activer la police d'ecriture
		IF Instr(UCASE(Param), "/ENABLE") > 0 Then
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.enable = true

			IF Instr(UCASE(Param), "/ALL:") > 0 Then
				Dim police as string = Mid(Param, Instr(UCASE(Param), "/ALL:") + 5)


				' Check if font exist
				for verif as integer = 0 to CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.fonts_number

					if ucase(CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.font_name(verif)) = ucase(police) Then

						' If exist, put this font
						CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.general_font = ucase(CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.font_name(verif))

					end if
				next verif
			End if
		End if

		' Desactiver la police d'ecriture
		IF Instr(UCASE(Param), "/DISABLE") > 0 Then
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.enable = false
		End if

		
	END IF


	IF Instr(UCASE(Param), "/MEM") > 0 Then
		' Afficher la memoire RAM
		Dim Memoire_DISPO 			as Integer = -1
		Dim MemAPrendre 			as Integer
		
		MemAPrendre = 0
		' Afficher la memoire utilise
		IF Instr(UCASE(Param), "/MEMU") > 0 Then MemAPrendre = 1
		IF Instr(UCASE(Param), "KB") > 0 OR Instr(UCASE(Param), "KO") > 0 Then 
			IF MemAPrendre = 0 THEN
				Memoire_DISPO = (_Memoire_actuel/1024) ' Kilo-octets
			ELSE
				Memoire_DISPO = (_Memoire__krnl_occupe/1024) ' Kilo-octets
			END IF
		END IF
		IF Instr(UCASE(Param), "MB") > 0 OR Instr(UCASE(Param), "MO") > 0 Then
			IF MemAPrendre = 0 THEN
				Memoire_DISPO = (_Memoire_actuel/1024^2) ' Mega-octets
			ELSE
				Memoire_DISPO = (_Memoire__krnl_occupe/1024^2) ' Mega-octets
			END IF
		END IF
		IF Instr(UCASE(Param), "GB") > 0 OR Instr(UCASE(Param), "GO") > 0 Then
			IF MemAPrendre = 0 THEN
				Memoire_DISPO = (_Memoire_actuel/1024^3) ' Giga-octets
			ELSE
				Memoire_DISPO = (_Memoire__krnl_occupe/1024^3) ' Mega-octets
			END IF
		END IF
		IF Instr(UCASE(Param), "TB") > 0 OR Instr(UCASE(Param), "TO") > 0 Then ' Non mais t'as trop cru!
			IF MemAPrendre = 0 THEN
				Memoire_DISPO = (_Memoire_actuel/1024^4) ' Tera-octets
			ELSE
				Memoire_DISPO = (_Memoire__krnl_occupe/1024^4) ' Mega-octets
			END IF
		END IF
		IF Memoire_DISPO = -1 then
			IF MemAPrendre = 0 THEN
				Memoire_DISPO = _Memoire_actuel ' Octets
			ELSE
				Memoire_DISPO = _Memoire__krnl_occupe ' Octets
			END IF
		END IF

		IF Memoire_DISPO > -1 Then
			IF Memoire_DISPO < 1 Then
				DEBUG("1<", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG(str(Memoire_DISPO), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if

		ELSE
			Message_erreur = ERRAVT("ERR_011", 0) ' erreur fatale
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". Impossible de lire la memoire RAM, veuillez redemarrer votre machine!!.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". Problem to access in RAM memory, you must restart your machine!!.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			END IF
		END IF
	END IF
	
	' Executer une FunctionID wrapped
	IF Instr(UCASE(Param), "/WRP") > 0 Then
		Dim FunctionID_INT as integer
		Dim FunctionID_RET as integer
		Dim FunctionID_POS as integer
		Dim FunctionID_STR as string
		
		FunctionID_POS = Instr(UCASE(Param), "/WRP")
		FunctionID_STR = Mid(Param, FunctionID_POS + 5)
		FunctionID_INT = val(FunctionID_STR)
		IF FunctionID_INT < 1 then 
			Message_erreur = ERRAVT("AVT_062", 0) ' Vous devez specifier un numero ID superieur a 0
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			END IF
			exit sub
		else
			' Pas oublier le doevents!
			Dim ARG_1 as String 	= SHELLCCP.CCP_Lire_Variable("SYS.WRP(" & FunctionID_INT & ").1", 3, _CLE_)
			Dim ARG_2 as Integer 	= val(SHELLCCP.CCP_Lire_Variable("SYS.WRP(" & FunctionID_INT & ").2", 3, _CLE_))
			
			Dim str_arg3 as string = SHELLCCP.CCP_Lire_Variable("SYS.WRP(" & FunctionID_INT & ").3", 3, _CLE_)
			Dim str_arg4 as string = SHELLCCP.CCP_Lire_Variable("SYS.WRP(" & FunctionID_INT & ").4", 3, _CLE_)
			Dim str_arg5 as string = SHELLCCP.CCP_Lire_Variable("SYS.WRP(" & FunctionID_INT & ").5", 3, _CLE_)
			
			Dim ARG_3 as any ptr 	= cast(ZString ptr, strptr(str_arg3))
			Dim ARG_4 as any ptr 	= cast(ZString ptr, strptr(str_arg4))
			Dim ARG_5 as any ptr 	= cast(ZString ptr, strptr(str_arg5))
			
			FunctionID_RET = Exec_WRAPPER(FunctionID_INT, _CLE_, ARG_1, ARG_2, ARG_3, ARG_4, ARG_5)

			
			IF FunctionID_RET = -1 then
				Message_erreur = ERRAVT("AVT_063", 0) ' FunctionID non disponible
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				END IF
				exit sub
			END IF
		End if
	end if

	' Executer le gestionnaire de taches 
	IF Instr(UCASE(Param), "/TASKMGR") > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
			DEBUG("[CpcdosC+] Execution du gestionnaire de taches.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[CpcdosC+] Launching task manager.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		END IF
		SHELLCCP.CpcdosCP_SHELL("/F:display_taskmgr()", _CLE_, 3, Param_1, Param_2) 
	End if
	
'------------------------------- ECRAN --------------------------------
	' Gerer l'ecran
	IF Instr(UCASE(Param), "/ECRAN") > 0 OR Instr(UCASE(Param), "/SCREEN") > 0 Then
		IF Instr(UCASE(Param), "/PTR") > 0 Then 
			DEBUG(str(CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_EcranPTR()), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		ElseIF Instr(UCASE(Param), "/HEXAPTR") > 0 Then 
			DEBUG("0x" & Hex(CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_EcranPTR(), 8), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		END IF
		' Lister les resolutions compatibles
		IF Instr(UCASE(Param), "/LISTE ") > 0 OR Instr(UCASE(Param), "/LIST ") > 0 Then
			IF Instr(UCASE(Param), " 16") > 0 Then DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.liste_Resolution(16), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			IF Instr(UCASE(Param), " 24") > 0 Then DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.liste_Resolution(24), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			IF Instr(UCASE(Param), " 32") > 0 Then DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.liste_Resolution(32), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		' Lister les resolutions compatibles pour listbox (avec ; comme separateur)
		IF Instr(UCASE(Param), "/LISTB ") > 0 Then
			IF Instr(UCASE(Param), " 16") > 0 Then DEBUG(CPCDOS_INSTANCE.remplacer_Caractere(CPCDOS_INSTANCE.SYSTEME_INSTANCE.liste_Resolution(16), " ", ";"), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			IF Instr(UCASE(Param), " 24") > 0 Then DEBUG(CPCDOS_INSTANCE.remplacer_Caractere(CPCDOS_INSTANCE.SYSTEME_INSTANCE.liste_Resolution(24), " ", ";"), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			IF Instr(UCASE(Param), " 32") > 0 Then DEBUG(CPCDOS_INSTANCE.remplacer_Caractere(CPCDOS_INSTANCE.SYSTEME_INSTANCE.liste_Resolution(32), " ", ";"), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		
		' Tester une resolution + couleur
		IF Instr(UCASE(Param), "/TEST ") > 0 Then
			Dim PosTestres as integer = Instr(UCASE(Param), "/TEST ")
			Dim CouleurPos as integer = InstrREV(UCASE(Param), "X")
			Dim Couleur as string = MID(Param, CouleurPos + 1)
			Dim Resolution as String = MID(Param, PosTestres + 6, (CouleurPos) - (PosTestres + 6))
			
			' Couleur mal specifie
			IF val(Couleur) > 32 OR val(Couleur) < 16 then 
				Message_erreur = ERRAVT("AVT_058", 0)
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
					DEBUG("[CpcdosC+] " & Message_erreur & ". Exemple: SYS/ /ECRAN /TEST 1024x768x16. " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] " & Message_erreur & ". Example: SYS/ /SCREEN /TEST 1024x768x16. " & CHR(34) & Commande & CHR(34) & ". ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				END IF
			End if
			DEBUG(str(CPCDOS_INSTANCE.SYSTEME_INSTANCE.test_Resolution(Resolution, val(Couleur))), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		
		

		IF Instr(UCASE(Param), "/ECRAN") > 0 Then Param = MID(Param, Instr(UCASE(Param), "/ECRAN") + 6)
		IF Instr(UCASE(Param), "/SCREEN") > 0 Then Param = MID(Param, Instr(UCASE(Param), "/SCREEN") + 7)

		
		Param = RTRIM(LTRIM(LTRIM(Param), CHR(09)))
		
		' CHANGER ou AFFICHER une resolution
		IF Param = "" Then
			' Afficher la resolution actuelle 
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = FALSE Then
				' En console
				DEBUG(Str(CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_ResolutionMode()), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				' En graphique
				DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_Resolution_XY(), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		Else
			' Changer la resolution

			' Mode graphique
			IF Instr(Ucase(Param), "X") > 0 Then
			
				Dim var_SCR_BIT as integer 	= Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("SCR_BIT", 4, _CLE_))
			
				CPCDOS_INSTANCE.SCI_INSTANCE.Initialiser_ECRAN(Param, var_SCR_BIT)
			
			' Mode console 
			ElseIF NOT Val(Param) = 0 OR STR(Param) = "0" Then
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_Resolution(Val(Param))
			Else
				' Afficher tout de meme la resolution actuelle 
				DEBUG(CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_Resolution_XY(), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
		End if				
	End if
	
'-------------------------------


	' Afficher ou configurer les parametres de l'OS
	
	IF Instr(UCASE(Param), "/WITHOUTOS") > 0 OR Instr(UCASE(Param), "/SANSOS") > 0 Then
		Dim NumeroOS as integer = CPCDOS_INSTANCE._MAX_NOMBRE_OS
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Switch vers un without OS [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Switching to without OS [OS:" & NumeroOS & " Parent ID 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		Retour_CMD = "SWITCH:OS_ID=#WITHOUT-SANSOS#"
		
		exit sub
	End if
	
	IF Instr(UCASE(Param), "/OS") > 0 Then
		Dim UtiliseParametre as boolean = false
		
		' Mettre a jout la liste des OS present dans le fichier OS.LST
		IF Instr(UCASE(Param), "/UPDATE") > 0 Then
			CPCDOS_INSTANCE.update_OS_LISTE()
			UtiliseParametre = true
		End if
		
		' Lister les OS presents
		IF Instr(UCASE(Param), "/LIST") > 0 OR Instr(UCASE(Param), " /LISTE") > 0 Then
			DEBUG(CPCDOS_INSTANCE.get_OSPresent(), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			UtiliseParametre = true
		End IF
		
		' Compter le nombre d'OS presents
		IF Instr(UCASE(Param), "/NB") > 0 Then
			DEBUG(str(CPCDOS_INSTANCE.get_NombreOSPresent()), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			UtiliseParametre = true
		End IF
		
		' Switcher l'OS id
		if UtiliseParametre = False Then
			IF Mid(Param, Instr(Ucase(Param), "/OS") + 4) <> "" Then
				Dim tmpNomOS as String = Ucase(Ltrim(Rtrim(Mid(Param, Instr(Ucase(Param), "/OS") + 4))))
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Switch de l'OS id vers " & tmpNomOS & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] OS id switch to " & tmpNomOS & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				Retour_CMD = "SWITCH:OS_ID=" & tmpNomOS
				UtiliseParametre = true
			End IF 
		End if
		
		if UtiliseParametre = false then
			
			Dim NomOSPresent as String = CPCDOS_INSTANCE.get_OSPresent(CPCDOS_INSTANCE.SCI_INSTANCE.get_OSid())
			
			IF NomOSPresent = "" OR NomOSPresent = "<null>" Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("Aucun OS charge", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("Nothing OS loaded", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			Else
				DEBUG(NomOSPresent & " OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.get_OSid(), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		End if
		exit sub
	End if
	
	IF Instr(UCASE(Param), "/STOPK") > 0 Then
		Dim NombreProcessus as uinteger = cpinti.gestionnaire_tache.cpinti_get_nombre_processus()
		Dim NombreThread as uinteger = cpinti.gestionnaire_tache.cpinti_get_nombre_threads()
		
		' CpcdosCP_SHELL("SYS/ /DEBUG = 1", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		SHELLCCP.CpcdosCP_SHELL("SYS/ /DEBUG /CPINTICORE = 1", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		SHELLCCP.CpcdosCP_SHELL("SYS/ /ECRAN 0", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		doevents(10000)
		
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CPCDOSC+] Arret du noyau en cours ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CPCDOSC+] Stopping kernel in progress...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		doevents(500000)
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CPCDOSC+] Fermeture de tous les processus (" & NombreProcessus & ") et thread(s) (" & NombreThread & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CPCDOSC+] Closing all process (" & NombreProcessus & ") and thread(s) (" & NombreThread & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		For Boucle as uinteger = 0 to NombreProcessus - 1
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[SHELL] Fermeture " & Boucle & "/" & NombreProcessus, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[SHELL] Closing " & Boucle & "/" & NombreProcessus, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			SHELLCCP.CpcdosCP_SHELL("FERMER/ /PID:" & NombreProcessus - Boucle, _CLE_, 5, Param_1, Param_2)
			
		Next Boucle
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CPCDOSC+] Tous les signaux d'arret ont ete envoyes a tous les processus & threads !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			DEBUG("[CPCDOSC+] Attente de la fin de fermeture (2 secondes)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CPCDOSC+] All stopping signal has been sent to all process and thread !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			DEBUG("[CPCDOSC+] Waiting ending closing (2 seconds)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		doevents(3000000) ' 3 Secondes d'attente
	End if
	
	IF Instr(UCASE(Param), "/VERSION") > 0 Then
		DEBUG(_VER_NET_BUILD, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End if
	
	IF Instr(UCASE(Param), "/NETID") > 0 Then
		' Modifier le Net ID
		Dim NetID as String = Mid(Param, Instr(UCASE(Param), "/NETID") + len("/NETID "))
		
		if NetID = "" then
			dim NetID_ID as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_)
			dim Final_NetID as string = NetID_ID & "_" & Mid(CPCDOS_INSTANCE.UNIQUE, 1, Len(CPCDOS_INSTANCE.UNIQUE) - IIf(Len(CPCDOS_INSTANCE.UNIQUE) >= 3, 3, 0)) 
			DEBUG("--> CURRENT SERVER NET ID : '" & Final_NetID & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		
		' 12 Caracteres MAX !
		NetID = Mid(NetID, 1, 12)
		
		' Filtrer pour eviter les erreur HTTP
		NetID = Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(NetID, CHR(09)), CR), LF)), CHR(09)))
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "[", "")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "]", "")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, " ", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, ":", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "/", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "\", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "#", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "&", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, ";", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, ",", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "!", "_")
		NetID = CPCDOS_INSTANCE.remplacer_Caractere(NetID, "=", "_")
		
		if NetID = "" then
			dim Net_ID as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_)
			dim Final_NetID as string = Net_ID & "_" & Mid(CPCDOS_INSTANCE.UNIQUE, 1, Len(CPCDOS_INSTANCE.UNIQUE) - IIf(Len(CPCDOS_INSTANCE.UNIQUE) >= 3, 3, 0)) 
			DEBUG("--> CURRENT SERVER NET ID : '" & Final_NetID & "' saved!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		
		' Redefinir la variable
		SHELLCCP.CpcdosCP_SHELL("SET/ CPC_SYS.NET.ID = [" & NetID & "]", _CLE_, 5, Param_1, Param_2)
		
		' Ecrire dans le fichier config
		CPCDOS_INSTANCE.Ecrire_fichier_complet("KRNL\CONFIG\ENV_NET\NET_ID.CPC", "CCP/ /SET.LEVEL = 5" & CRLF & "SET/ CPC_SYS.NET.ID = [" & NetID & "]" & CRLF & CRLF, 0)
		
		' On relit tout
		dim Username as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_)
		dim Final_NetID as string = Username & "_" & Mid(CPCDOS_INSTANCE.UNIQUE, 1, Len(CPCDOS_INSTANCE.UNIQUE) - IIf(Len(CPCDOS_INSTANCE.UNIQUE) >= 3, 3, 0)) 
		
		
		' Et on affiche le resultat
		DEBUG("--> NEW SERVER NET ID : '" & Final_NetID & "' saved!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	End if

	' Mettre a jour la liste des extensions de fichiers
	IF Instr(UCASE(Param), "/FILEFORMAT-UPDATE") > 0 Then
		param = Mid(Param, Instr(Param, "/FILEFORMAT-UPDATE") + Len("/FILEFORMAT-UPDATE")+2)
		if len(param) < 5 Then
			' Si pas de parametres on load le fichier par defaut
			CPCDOS_INSTANCE.Load_list_format(SHELLCCP.Recherche_Fonction_Var("CPC.REP.KRNL", _CLE_) & "\CONFIG\FORMATS.INI")
		else
			CPCDOS_INSTANCE.Load_list_format(param)
		End if
		exit sub
	End if
	
	IF Instr(UCASE(Param), "/FILEFORMAT-GUI-LOAD") > 0 Then
		' Charger les icones
		CPCDOS_INSTANCE.SCI_INSTANCE.FILE_FORMAT_load_icons()

		
		exit sub
	End if
	
	
	' Mettre a jour le noyau
	IF Instr(UCASE(Param), "/UPDATE") > 0 Then
		Dim telecharger_HotRelease as boolean = false
		
		if Instr(UCASE(Param), "HR") > 0 Then telecharger_HotRelease = true
		
		Dim Download_flag 			as boolean = false
		Dim Install_flag 			as boolean = false
		Dim Download_Releases_news 	as boolean = false
		Dim Download_AND_Install 	as boolean = false
		Dim Versions_Identiques 	as boolean = false
		dim Old_RetourVAR 			as String = RetourVAR
		Dim URL_ZIP 				as String = ""
		Dim Texte_ReleaseNote 		as String = ""
		
		if Instr(UCASE(Param), "/UPDATE-NEWS") > 0 Then Download_Releases_news = true : RetourVAR = ""
		if Instr(UCASE(Param), "/UPDATE-GET") > 0 Then Download_flag = true
		if Instr(UCASE(Param), "/UPDATE-INSTALL") > 0 Then Install_flag = true
		if Instr(UCASE(Param), "/UPDATE-GET-INSTALL") > 0 Then Download_AND_Install = true

		DEBUG("[UPDATE] Current LOCAL version  '" & _VER_NET_BUILD & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		
		
		
		Dim Serveur_depot as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.UPDATE.SERVER", 3, _CLE_)
		Dim TEMP_NET as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_TEMP.NET", 3, _CLE_)
		
		if len(Serveur_depot) < 2 then
			Serveur_depot = "deposit.cpcdos.net"
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CPCDOSC+] Variable %CPC_SYS.NET.UPDATE.SERVER% niveau 3 non definit. Utilisation du serveur par defaut.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CPCDOSC+] Variable %CPC_SYS.NET.UPDATE.SERVER% level 3 not defined. Using defaut server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		end if
		
		if Download_Releases_news = true then
			' telecharger et afficher la release notes de la derniere version
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 1", _CLE_, 2, 0, RetourVAR)
			if telecharger_HotRelease = true Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Telechargement de la release notes de la derniere version hot-release du noyau depuis le serveur '" & Serveur_depot & "'...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Checking last release note of hot-release kernel updates from '" & Serveur_depot & "' server ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			else
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Telechargement de la release notes de la derniere version du noyau depuis le serveur '" & Serveur_depot & "'...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Checking last release note of hot-release kernel updates from '" & Serveur_depot & "' server ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			End if
			
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)
			
			' SUPPRIMER LE FICHIER
			CPCDOS_INSTANCE.Supprimer_Fichier(TEMP_NET & "\" & Serveur_depot & "\update.php", false, 0)
			
			doevents(10000)
			
			dim pseudo_ID as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_)
			dim Final_NetID as string = pseudo_ID & "_" & Mid(CPCDOS_INSTANCE.UNIQUE, 1, Len(CPCDOS_INSTANCE.UNIQUE) - IIf(Len(CPCDOS_INSTANCE.UNIQUE) >= 3, 3, 0)) 
			
			' Chercher une mise a jour disponible
			if telecharger_HotRelease = true Then ' & "&id=" & CPCDOS_INSTANCE.UNIQUE
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("download/ http://" & Serveur_depot & "/update.php?command=hotnews&id=" & Final_NetID, _CLE_, 2, 0, RetourVAR)
			Else
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("download/ http://" & Serveur_depot & "/update.php?command=news&id=" & Final_NetID, _CLE_, 2, 0, RetourVAR)
			End if

			doevents(1000000)
			
			
			' Recuperer l'URL du ZIP
			Texte_ReleaseNote = CPCDOS_INSTANCE.Lire_fichier_complet(TEMP_NET & "\" & Serveur_depot & "\update.php")
			
			if len(Texte_ReleaseNote) < 100 then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, unable to check server info.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			end if
			
			RetourVAR = Old_RetourVAR
			DEBUG(Texte_ReleaseNote, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

			exit sub
		End if
		
		' Recherche ET / OU telechargement du ZIP. Install_flag uniquement si le ZIP est dans le dossier
		if Install_flag = false OR Download_AND_Install = true then
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 1", _CLE_, 2, 0, RetourVAR)
			
			if telecharger_HotRelease = true Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Recherche d'une mise a jour hot-release du noyau depuis le serveur '" & Serveur_depot & "'...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Checking hot-release kernel updates from '" & Serveur_depot & "' server ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			else
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Recherche d'une mise a jour publique du noyau depuis le serveur '" & Serveur_depot & "'...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Checking public kernel updates from '" & Serveur_depot & "' server ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			End if
			  
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)
			
			' SUPPRIMER LE FICHIER
			CPCDOS_INSTANCE.Supprimer_Fichier(TEMP_NET & "\" & Serveur_depot & "\update.php", false, 0)
			
			doevents(10000)
			
			dim pseudo_ID as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_)
			dim Final_NetID as string = pseudo_ID & "_" & Mid(CPCDOS_INSTANCE.UNIQUE, 1, Len(CPCDOS_INSTANCE.UNIQUE) - IIf(Len(CPCDOS_INSTANCE.UNIQUE) >= 3, 3, 0)) 
			
			' Chercher une mise a jour disponible
			if telecharger_HotRelease = true Then ' & "&id=" & CPCDOS_INSTANCE.UNIQUE
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("download/ http://" & Serveur_depot & "/update.php?command=hotupdate&older=" & _VER_NET_BUILD & "&id=" & Final_NetID, _CLE_, 2, 0, RetourVAR)
			Else
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("download/ http://" & Serveur_depot & "/update.php?command=update&older=" & _VER_NET_BUILD & "&id=" & Final_NetID, _CLE_, 2, 0, RetourVAR)
			End if

			doevents(1000000)

			If CPCDOS_INSTANCE.Fichier_Existe(TEMP_NET & "\" & Serveur_depot & "\update.php") = false Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur, le fichier de reponse du serveur est introuvable.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, server response file is missing.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			End if
			
			' Recuperer l'URL du ZIP
			URL_ZIP = CPCDOS_INSTANCE.Lire_fichier_complet(TEMP_NET & "\" & Serveur_depot & "\update.php")
			
			' Filtrer les parasites!
			URL_ZIP = Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(URL_ZIP, CHR(09)), CR), LF)), CHR(09)))
			
			if len(URL_ZIP) < 6 then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, unable to check server info.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			end if
			
			if instr(ucase(URL_ZIP), "HTTP://") > 0 AND instr(URL_ZIP, ".ZIP") Then
				
				Dim NomFichierZIP as String = Ucase(Mid(URL_ZIP, InstrREV(URL_ZIP, "/") + 1))
				
				Dim NouvelleUpdate as String = Mid(NomFichierZIP, 1, InstrREV(NomFichierZIP, ".ZIP") - 1)
				
				DEBUG("[UPDATE] Current SERVER version '" & NouvelleUpdate & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				
				if Mid(NouvelleUpdate, 1, Instr(NouvelleUpdate, "_") - 1) > Mid(_VER_NET_BUILD, 1, Instr(_VER_NET_BUILD, "_") - 1) Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Une nouvelle mise a jour est disponible!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)	
					Else
						DEBUG("[UPDATE] New update is avaiable!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
					
					if telecharger_HotRelease = true Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] Avertissement, il s'agit d'une version 'hot-release', une version de test non terminee. Vous resterez responsable en cas de problemes.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)	
						Else
							DEBUG("[UPDATE] Warning, this is a 'hot-release' version, an unfinished test version. You will remain responsible in the event of a problem.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
					End if
					
					Versions_Identiques = false
				elseif Mid(NouvelleUpdate, 1, Instr(NouvelleUpdate, "_") - 1) = Mid(_VER_NET_BUILD, 1, Instr(_VER_NET_BUILD, "_") - 1) Then
					Versions_Identiques = true
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Vous avez la derniere version du noyau.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)	
					Else
						DEBUG("[UPDATE] You have the last kernel version.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				elseif Mid(NouvelleUpdate, 1, Instr(NouvelleUpdate, "_") - 1) < Mid(_VER_NET_BUILD, 1, Instr(_VER_NET_BUILD, "_") - 1) Then
					Versions_Identiques = true
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Vous avez une version plus recente du noyau que celle du serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)	
					Else
						DEBUG("[UPDATE] You have a more recent version of the kernel than that of the server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				else
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Nous n'avons pas pu comparer la version du noyau avec celle du serveur." & CRLF & "Il est possible qu'il s'agisse d'une version Cpcdos non-officielle.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)	
					Else
						DEBUG("[UPDATE] We could not compare the kernel version with server." & CRLF & "It is possible that this is an unofficial Cpcdos version.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
			else
				
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur impossible d'obtenir les informations de mise a jour.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, unable to check update info.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			End if
			
			' Si on veut telecharger ET installer
			if Download_AND_Install = true then 
				Download_flag = true
				Install_flag = true
			end if
			
		End if ' Install_flag  false
		
		' Telecharger l'update ZIP
		if Download_flag = true Then
		
			If CPCDOS_INSTANCE.Fichier_Existe(TEMP_NET & "\" & Serveur_depot & "\update.php") = false Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur, le fichier de reponse du serveur est introuvable.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, server response file is missing.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			End if

			' Recuperer l'URL du ZIP
			URL_ZIP = CPCDOS_INSTANCE.Lire_fichier_complet(TEMP_NET & "\" & Serveur_depot & "\update.php")
			
			' Filtrer les parasites!
			URL_ZIP = Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(URL_ZIP, CHR(09)), CR), LF)), CHR(09)))
			
			if len(URL_ZIP) < 6 then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, unable to check server info.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			end if
			
			if instr(ucase(URL_ZIP), "HTTP://") > 0 AND instr(URL_ZIP, ".ZIP") Then
		
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 1", _CLE_, 2, 0, RetourVAR)
				
				Dim NomFichierZIP as String = Mid(URL_ZIP, InstrREV(URL_ZIP, "/") + 1)
				Dim PathZIP as String = Serveur_depot & "\" & Mid(URL_ZIP, Instr(URL_ZIP, Serveur_depot) + Len(Serveur_depot) + 1)
				Dim DossierZIP as String = Mid(PathZIP, 1, InstrREV(PathZIP, "/") - 1)
				
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Telechargement en cours [" & URL_ZIP & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				else
					DEBUG("[UPDATE] Downloading in progress [" & URL_ZIP & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)

				dim var_progression 	as integer = 0
				dim var_size 			as integer = 0
				dim var_speed 			as integer = 0
				dim var_socket 			as integer = 0
				dim progression_precedente as integer = -1
				dim attente_sans_progression as integer = 0
				
				' Creer les variables niveau 2
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("set/ VAR_Progress = 0"	, _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("set/ VAR_Speed = 0"		, _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("set/ VAR_Bytes = 0"		, _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("set/ VAR_Socket = 0"		, _CLE_, 2, 0, RetourVAR)
				
				' Telecharger le ZIP
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("download/ " & URL_ZIP & " /Progression:VAR_Progress /BytesBySec:VAR_Speed /Bytes:VAR_Bytes /socket:VAR_Socket", _CLE_, 2, 0, RetourVAR)

				
				DEBUG("[UPDATE] 'C' --> STOP", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				
				Dim Touche_inkey as String = ""
				' Attendre 1 ms
				' doevents(1000)

				' Attendre jusqu'a 100%
				while var_progression < 100
					
					Touche_inkey = Inkey
					
					if ucase(Touche_inkey) = "C" Then
						CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("client/ /send:" & var_socket & " #STOP", _CLE_, 2, 0, RetourVAR)
						
						DEBUG("", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] Telechargement annule", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						else
							DEBUG("[UPDATE] Downloading stopped", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
						
						' Attendre 10 ms
						doevents(100000)
						
						exit sub
					End if
					' Recuperer les statistiques
					var_progression 	= val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("VAR_Progress", 2, _CLE_))
					var_size 			= val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("VAR_Bytes", 2, _CLE_))
					var_speed 			= val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("VAR_Speed", 2, _CLE_))
					var_socket 			= val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("VAR_Socket", 2, _CLE_))

					if var_progression = progression_precedente Then
						attente_sans_progression += 1
					Else
						progression_precedente = var_progression
						attente_sans_progression = 0
					End if

					if attente_sans_progression > 120 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] Telechargement bloque ou trop long, annulation.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						Else
							DEBUG("[UPDATE] Download stalled or too long, cancelling.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if

						if var_socket > 0 Then
							CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("client/ /send:" & var_socket & " #STOP", _CLE_, 2, 0, RetourVAR)
						End if

						exit sub
					End if
					
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, RetourVAR)
				
					DEBUG("[UPDATE] " & NomFichierZIP & " --> " & var_progression & "% ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					
					if cint(var_speed) < CPCDOS_INSTANCE._KILO_OCTETS Then
						DEBUG("(" & cint(var_speed) & " bytes/sec)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					elseif cint(var_speed) < CPCDOS_INSTANCE._MEGA_OCTETS Then
						DEBUG("(" & cint(var_speed/CPCDOS_INSTANCE._KILO_OCTETS) & " kb/sec)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					elseif cint(var_speed) < CPCDOS_INSTANCE._GIGA_OCTETS Then
						DEBUG("(" & cint(var_speed/CPCDOS_INSTANCE._MEGA_OCTETS) & " mb/sec)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					end if
					
					if cint(var_size) < CPCDOS_INSTANCE._KILO_OCTETS Then
						DEBUG(" - " & cint(var_size) & " bytes downloaded.     ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					elseif cint(var_size) < CPCDOS_INSTANCE._MEGA_OCTETS Then
						DEBUG(" - " & cint(var_size/CPCDOS_INSTANCE._KILO_OCTETS) & " kb downloaded.     ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					elseif	 cint(var_size) < CPCDOS_INSTANCE._GIGA_OCTETS Then
						DEBUG(" - " & cint(var_size/CPCDOS_INSTANCE._MEGA_OCTETS) & " mb downloaded.     ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					end if
					
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)
					
					locate CsrLin, 1
					
					' Attendre 1 sec
					doevents(500000)
				wend
				
				DEBUG("", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				
				If CPCDOS_INSTANCE.Fichier_Existe(TEMP_NET & "\" & PathZIP) = false Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Erreur, le package telecharge est introuvable.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[UPDATE] Error, downloaded package is missing.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
					exit sub
				End if

				' Tester la taille du fichier
				if CPCDOS_INSTANCE.Taille_Fichier(TEMP_NET & "\" & PathZIP) < 1024 Then
					Dim Contenufichier as String = CPCDOS_INSTANCE.Lire_fichier_complet(TEMP_NET & "\" & PathZIP)
					
					
					if Instr(Contenufichier, "301") > 0 OR Instr(Contenufichier, "302") > 0 Then 							
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] ERREUR 301/302 : Redirection non supporte.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						else
							DEBUG("[UPDATE] 301/302 ERROR : Redirection not supported.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
						
						exit sub
					End if
					
					if Instr(Contenufichier, "400") > 0 Then 							
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] ERREUR 400 : Syntaxe de la requette est erronee.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						else
							DEBUG("[UPDATE] 400 ERROR : Wrong request syntax.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
						
						exit sub
					End if
					
					if Instr(Contenufichier, "401") > 0 OR Instr(Contenufichier, "403") > 0 Then 							
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] ERREUR 403 : Acces refuse !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						else
							DEBUG("[UPDATE] 403 ERROR : Access denied !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
						
						exit sub
					End if
					
					if Instr(Contenufichier, "404") > 0 Then 							
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] ERREUR 404 : Fichier introuvable sur le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						else
							DEBUG("[UPDATE] 404 ERROR : File is missing.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
						
						exit sub
					End if
					
					if Instr(Contenufichier, "500") > 0 OR Instr(Contenufichier, "503") > 0 Then 							
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[UPDATE] ERREUR 500/503 : Erreur serveur", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						else
							DEBUG("[UPDATE] 500/503 ERROR : Server error.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End if
						
						exit sub
					End if	
					
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] ERREUR : Impossible de telecharger" & CRLF & Contenufichier, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					else
						DEBUG("[UPDATE] ERROR : Unable to update " & CRLF & Contenufichier, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if

					exit sub
					
				End if
				
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, RetourVAR)
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Telechargement termine !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				else
					DEBUG("[UPDATE] Downloading ok !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
				CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)
				
				DEBUG("[UPDATE] Package '" & TEMP_NET & "\" & PathZIP & "' [OK]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

			else
				
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur impossible d'obtenir les informations de mise a jour.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, unable to check update info.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			End if
			
			
		elseif Install_flag = false AND Versions_Identiques = false then
			' Si la commande n'installe pas et que la recheche dit que la version est differente, proposer la commande pour l'installer
			
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[UPDATE] Utilisez '/update-get' pour telecharger la mise a jour.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			else
				DEBUG("[UPDATE] Please use '/update-get' to download update.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
		
		' Installer le ZIP
		if Install_flag = true Then
		
			If CPCDOS_INSTANCE.Fichier_Existe(TEMP_NET & "\" & Serveur_depot & "\update.php") = false Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur, le fichier de reponse du serveur est introuvable.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, server response file is missing.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			End if

			' Recuperer l'URL du ZIP
			URL_ZIP = CPCDOS_INSTANCE.Lire_fichier_complet(TEMP_NET & "\" & Serveur_depot & "\update.php")
			
			' Filtrer les parasites!
			URL_ZIP = Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(URL_ZIP, CHR(09)), CR), LF)), CHR(09)))
			
			if len(URL_ZIP) < 6 then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[UPDATE] Erreur impossible d'obtenir les informations du serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[UPDATE] Error, unable to check server info.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			end if
			
			if instr(ucase(URL_ZIP), "HTTP://") > 0 AND instr(URL_ZIP, ".ZIP") Then

				Dim NomFichierZIP as String = Mid(URL_ZIP, InstrREV(URL_ZIP, "/") + 1)
				Dim PathZIP as String = Serveur_depot & "\" & Mid(URL_ZIP, Instr(URL_ZIP, Serveur_depot) + Len(Serveur_depot) + 1)
				Dim DossierZIP as String = Mid(PathZIP, 1, InstrREV(PathZIP, "/") - 1)

				
				Dim Fichier_Existant as boolean = CPCDOS_INSTANCE.Fichier_Existe(TEMP_NET & "\" & PathZIP)
				
				If Fichier_Existant = true Then 
				
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, RetourVAR)
					
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Extraction du package en cours [" & TEMP_NET & "\" & PathZIP & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					else
						DEBUG("[UPDATE] Extracting package in progress [" & TEMP_NET & "\" & PathZIP & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)
					
					' Attendre 1 sec
					doevents(1000000)
												
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("decompress/ " & TEMP_NET & "\" & PathZIP & " .", _CLE_, 2, 0, RetourVAR)
					
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 15", _CLE_, 2, 0, RetourVAR)
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 2", _CLE_, 2, 0, RetourVAR)
					
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Installation terminee !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					else
						DEBUG("[UPDATE] Installation OK !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
					
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorf/ 7", _CLE_, 2, 0, RetourVAR)
					CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("colorb/ 0", _CLE_, 2, 0, RetourVAR)
					
					' Remettre le Pseudo ID
					SHELLCCP.CpcdosCP_SHELL("SYS/ /NETID " & CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_SYS.NET.ID", 5, _CLE_), _CLE_, 5, Param_1, Param_2)
					
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Veuillez redemarrer votre PC", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					else
						DEBUG("[UPDATE] Please to restart your PC", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				Else
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[UPDATE] Erreur, package ZIP non trouve. Veuillez relancer le telechargement", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[UPDATE] Error, ZIP package not found Please re-launch downloading", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
					exit sub
				End if
			End if
		elseif Versions_Identiques = false then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[UPDATE] Utilisez /update-install pour installer la mise a jour.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			else
				DEBUG("[UPDATE] Please use /update-install to install update.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Surbrille, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
	End if
	
	IF Instr(UCASE(Param), "/ARRETER") > 0 OR Instr(UCASE(Param), "/SHUTDOWN") > 0 Then
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CPCDOSC+] Demande d'arret du systeme ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CPCDOSC+] Asking for shutdown system ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		cpinti.gestionnaire_tache._exit()
		
		CX_APM_MODE = CPCDOS_INSTANCE.SYSTEME_INSTANCE.InterfaceAPM.CX_Shutdown
		SHELLCCP.CpcdosCP_SHELL("SYS/ /STOPK", _CLE_, 5, Param_1, Param_2)
	ElseIF Instr(UCASE(Param), "/STANDBY") > 0 OR Instr(UCASE(Param), "/VEILLE") > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CPCDOSC+] Demande de mise en veille du systeme ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CPCDOSC+] Asking for standby mode the system ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		
		CPCDOS_INSTANCE.SYSTEME_INSTANCE.InterfaceAPM.signal_systeme(CPCDOS_INSTANCE.SYSTEME_INSTANCE.InterfaceAPM.CX_StandbyMode)
	ElseIF Instr(UCASE(Param), "/REBOOT") > 0 OR Instr(UCASE(Param), "/RESTART") > 0 OR Instr(UCASE(Param), "/REDEMARRER") > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CPCDOSC+] Demande de redemarrage du systeme ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CPCDOSC+] Asking for restarting the system ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		cpinti.gestionnaire_tache._exit()
		
		CX_APM_MODE = CPCDOS_INSTANCE.SYSTEME_INSTANCE.InterfaceAPM.Restart
		SHELLCCP.CpcdosCP_SHELL("SYS/ /STOPK", _CLE_, 5, Param_1, Param_2)
	END IF
	
'-------------------------------

	' Creer un nouveau processus
	
	IF Instr(UCASE(Param), "/PROCESS") > 0 OR Instr(UCASE(Param), "/PROCESSUS") > 0 Then
		Dim NomProcessus as String
		Dim NumeroPID as integer
		
		' Lister la liste des processus & threads
		IF Instr(UCASE(Param), "/LIST") > 0 Then
			IF Instr(UCASE(Param), "/ARRAY") > 0 Then
				Dim NomVariable as String = Mid(Param, Instr(UCASE(Param), "/ARRAY") + 7)
				Dim ListeProcessus as String
				
				IF Instr(UCASE(Param), "/INDEX") > 0 Then
					ListeProcessus = CPCDOS_INSTANCE.get_List_PID(4)
				Else
					ListeProcessus = CPCDOS_INSTANCE.get_List_Processus(4)
				End if

				for index as integer = 0 to CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAX_PROCESSUS
					if instr(ListeProcessus, ";") > 0 Then
						' Recuperer l'item
						dim item as String = Mid(ListeProcessus, 1, Instr(ListeProcessus, ";") - 1)

						' Cuter apres le ;
						ListeProcessus = Mid(ListeProcessus, Instr(ListeProcessus, ";") + 1)

						' Creer le tableau (avec [index] pour compatibilite acces dynamique %var[idx]%)
						SHELLCCP.CpcdosCP_SHELL("SET/ " & NomVariable & "[" & index & "] = " & item, _CLE_, NIVEAU_CCP, Param_1, Param_2) 
					Else
						dim item as String = ListeProcessus

						SHELLCCP.CpcdosCP_SHELL("SET/ " & NomVariable & "[" & index & "] = " & item, _CLE_, NIVEAU_CCP, Param_1, Param_2) 

						exit for
					End if

				Next index

			

			elseif Instr(UCASE(Param), "/LISTB") > 0 Then
				' ListBox mode
				if Instr(UCASE(Param), "/ICON") > 0 Then
					' Get icon path
					DEBUG(CPCDOS_INSTANCE.get_List_Processus_icon(4), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				ElseIF Instr(UCASE(Param), "/NAMEONLY") > 0 Then
					DEBUG(CPCDOS_INSTANCE.get_List_Processus(4), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG(CPCDOS_INSTANCE.get_List_Processus(6), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			Else
				' Liste en CRLF
				IF Instr(UCASE(Param), "/NAMEONLY") > 0 Then
					DEBUG(CPCDOS_INSTANCE.get_List_Processus(0), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG(CPCDOS_INSTANCE.get_List_Processus(2), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			End if

		else


			IF Instr(UCASE(Param), "/PROCESSUS") > 0 Then
				NomProcessus = Mid(Param, Instr(UCASE(Param), "/PROCESSUS") + 11)
			ElseIF Instr(UCASE(Param), "/PROCESS") > 0 Then
				NomProcessus = Mid(Param, Instr(UCASE(Param), "/PROCESS") + 9)
			End if
			
			' Reformater le nom du processus
			NomProcessus = Mid(CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(NomProcessus, CHR(09)), CR), LF)), CHR(09))), TRUE, TRUE, FALSE), 1, 16)

			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Demande creation d'un nouveau processus '" & NomProcessus & "' (KernelID:" & Auth_Kernel & " OSID:" & Auth_OS & " UserID:" & Auth_Utilisateur & ") ...", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Asking creation new process  '" & NomProcessus & "' (KernelID:" & Auth_Kernel & " OSID:" & Auth_OS & " UserID:" & Auth_Utilisateur & ") ...", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			END IF

			' Verifier s'il existe deja
			dim test_existing_pid as integer = CPCDOS_INSTANCE.get_pid_by_name_process(NomProcessus)

			if test_existing_pid > 0 Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Le processus existe deja (" & test_existing_pid & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Le processus existe deja (" & test_existing_pid & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				END IF

				NumeroPID = test_existing_pid

			Else
			

			
				Dim INSTANCE_STRUCT_PROCES as _STRUCT_PROCESSUS_Cpcdos_OSx__
				
				' Remplir la structure
				INSTANCE_STRUCT_PROCES.Nom 				= NomProcessus			' Nom du processus
				INSTANCE_STRUCT_PROCES.PROC_ID_PARENT	= Auth_PID				' PID du processus parent (qui l'a cree)
				INSTANCE_STRUCT_PROCES.THREAD_ID_PARENT	= Auth_TID				' TID du thread parent (qui l'a cree)
				INSTANCE_STRUCT_PROCES.OS_ID			= Auth_OS				' ID de l'OS
				INSTANCE_STRUCT_PROCES.USER_ID			= Auth_Utilisateur		' ID de l'user
		
				' Creer le processus
				NumeroPID = CPCDOS_INSTANCE.Creer_processus(INSTANCE_STRUCT_PROCES)

				
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Le nouveau processus '" & NomProcessus & "' est en execution avec 0 threads (KernelID:" & Auth_Kernel & " OSID:" & Auth_OS & " UserID:" & Auth_Utilisateur & " PID:" & NumeroPID & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] New process '" & NomProcessus & "' is in execution with 0 threads (KernelID:" & Auth_Kernel & " OSID:" & Auth_OS & " UserID:" & Auth_Utilisateur & " PID:" & NumeroPID & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				END IF

			End if
			
			' Retourner le nouveau numero de PID
			DEBUG("" & NumeroPID, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			
		End if
	End if

	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' DEMARRER/  START/
' Commande pour demarrer un OS
Sub _CCP_CMD__.Cmd_Demarrer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" demarrer/                  Demarrer le ou les systeme(s) d'exploitation installe(s)", _
		             " start/                     Starting installed operating system(s)")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'DEMARRER'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'entamer la premiere etape de demarrage d'un OS."
			Mess_Aide &= CRLF & "   Les procedures de demarrage se different entre les OS."
			Mess_Aide &= CRLF & "   Le loader execute en premier est le fichier 'OS/OS.CPC'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Il est possible de preciser le nom de l'OS si il y a plus d'un installe."
			Mess_Aide &= CRLF & "   Si le nom est pas precise, Cpcdos demarrera le premier de la liste 'OS.LST'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Demarrer/"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Demarrer/ MonOS"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'START'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to launch the fist step for starting OS."
			Mess_Aide &= CRLF & "   Starting process are different beetween OS."
			Mess_Aide &= CRLF & "   The loader launch in first the file 'OS/OS.CPC'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   It's possible to define OS name to start if there are more that 1 installed."
			Mess_Aide &= CRLF & "   If the name is not defined, Cpcdos will start the first of the list 'OS.LST'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Start/"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Start/ MyOS"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Tester la presence d'au moins 1 OS !
	if CPCDOS_INSTANCE.get_NombreOSPresent <= 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Aucun systeme d'exploitation present.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Operating system not found.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	
	else
		' Il y a au moins 1 OS present, on demarre le premier
		
		Dim NumeroOS 	as integer = 0
		Dim Retour 		as String
		Dim NomOS 		as String 
		Dim PathOS 		as String
		
		
		Param = Ltrim(Rtrim(Rtrim(Ltrim(Param)), chr(09)), chr(09))
		
		' Tester la presence de L'OS
		IF LEN(Param) > 0 Then
			' Il y a un nom d'OS precise
			NumeroOS = CPCDOS_INSTANCE.test_OSPresent(Param)
			
		Else
			' Si aucun nom precise, alors on recupere le PREMIER OS
			NumeroOS = 0
		End if
							
		' Si l'OS indique est non present
		if NumeroOS < 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Systeme d'exploitation '" & Param & "' non present.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Operating system '" & Param & "' not found.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
		
		' Recuperer les informations de l'OS
		Retour = CPCDOS_INSTANCE.get_OSPresent(NumeroOS)
		
		' Recuperer le nom de l'OS
		NomOS = MID(Retour, 1, instr(Retour, "PATH:") - 2)
		
		' Et son Path
		PathOS = MID(Retour, instr(Retour, "PATH:") + 5)
		

		Scope
			
			CPCDOS_INSTANCE.SCI_INSTANCE.set_NombreOSenCours(CPCDOS_INSTANCE.SCI_INSTANCE.get_NombreOSenCours() + 1)
			
			doevents(_PAUSE_CRT + 200) ' Pause CRT CPinticore
		
			' On genere une nouvelle cle mais avec NumeroOS ce  va permettre par la 
			'  suite de separer les espaces memoires par OS
			_CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, NumeroOS, Auth_Utilisateur, Auth_PID, Auth_TID)
			
			CPCDOS_INSTANCE.SCI_INSTANCE.set_OSid(NumeroOS)
		
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Demarrage du systeme d'exploitation '" & NomOS & "' [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Starting operating system '" & NomOS & "' [OS:" & NumeroOS & " Parent ID 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if

			Retour_CMD = "SWITCH:OS_ID=" & NomOS
			
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("exe/ " & PathOS & "\OS.CPC", _CLE_, 5, 330, RetourVAR)
			
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Le systeme d'exploitation '" & NomOS & "' finit de demarrer ! [ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Operating system '" & NomOS & "' finished loading ! [Parent ID 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		End scope
		
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' LOGIN/
' Commande pour se loger, creer, parametrer les comptes
Sub _CCP_CMD__.Cmd_Login() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" Login/                     Ouvrir, creer, modifier un compte utilisateur", _
		             " Login/                     Open, create, modify an user account")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de gerer les compte utilisateurs de Cpcdos"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   * Les droits administrateur vous permet d'acces total du systeme, des commande et des autres comptes"
			Mess_Aide &= CRLF & "   * Les droits standard vous permet l'acces assez etendu sur le systeme a l'exception de certains"
			Mess_Aide &= CRLF & "     parametres.."
			Mess_Aide &= CRLF & "   * Les droits limit�s ne permet que d'executer les application et parametres, impos�s par l'administrateur"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Si une action requiert les droits Administrateur, vous serez invit� a entrer le mot de passe Admin"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples :"
			Mess_Aide &= CRLF & "   Se connecter tant que 'admin' (Sans mot de passe)"
			Mess_Aide &= CRLF & "    Login/ admin"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Se connecter tant que 'admin' (Avec mot de passe)"
			Mess_Aide &= CRLF & "    Login/ admin MonMotDePasse123"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Se deconnecter d'un compte ouvert"
			Mess_Aide &= CRLF & "    Login/ /fermer   ou   Login/ /deconnexion"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Verrouiller la session ouverte"
			Mess_Aide &= CRLF & "    Login/ /Verrouiller"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   (Previleges administrateur necessaire pour tout ce qui est en dessous)"
			Mess_Aide &= CRLF & "   Creer un compte utilisateur standard et sans mot de passe"
			Mess_Aide &= CRLF & "    Login/ /creer Florian    ou    Login/ /creer /std Florian"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Creer un compte utilisateur standard et avec mot de passe"
			Mess_Aide &= CRLF & "    Login/ /creer Florian MotDePasse123    ou    Login/ /creer /std Florian MotDePasse123"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Creer un compte utilisateur administrateur"
			Mess_Aide &= CRLF & "    Login/ /creer /admin Thomas"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Creer un compte utilisateur limit�"
			Mess_Aide &= CRLF & "    Login/ /creer /lim Thomas"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to manage user accounts"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   * Administrator privileges allow you to access in system without restrictions."
			Mess_Aide &= CRLF & "   * Standard privileges allow you to access in system with some restrictions."
			Mess_Aide &= CRLF & "   * Limited privileges allow you to access in imposed application by Administrator"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   If an action want more privilege, you will be invited to type Admin password"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Examples :"
			Mess_Aide &= CRLF & "   Login as admin' (Without password)"
			Mess_Aide &= CRLF & "    Login/ admin"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Login as 'admin' (With password)"
			Mess_Aide &= CRLF & "    Login/ admin MyPassword123"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Login as 'toto' (With password)"
			Mess_Aide &= CRLF & "    Login/ toto MyPassword123"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Logout"
			Mess_Aide &= CRLF & "    Login/ /close   or   Login/ /logout"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Lock opened session"
			Mess_Aide &= CRLF & "    Login/ /lock"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   (Administrator privileges is expected for this commands)"
			Mess_Aide &= CRLF & "   Creer un compte utilisateur standard et sans mot de passe"
			Mess_Aide &= CRLF & "    Login/ /create Florian    ou    Login/ /create /std Florian"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Create a standard accound (With password)"
			Mess_Aide &= CRLF & "    Login/ /create Florian MyPassword123    ou    Login/ /create /std Florian MyPassword123"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Create a admin account"
			Mess_Aide &= CRLF & "    Login/ /creer /admin Thomas"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Create a limited account"
			Mess_Aide &= CRLF & "    Login/ /creer /lim Thomas"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	Debug(" La commande LOGIN/ n'est pas disponible, je sais que c'est pressant autant quand t-on a envie d'aller pisser, mais .. patience mon p'tit Cpcdosien! ;-)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' CMD/
' Commande pour executer une commande avec ou sans Parametres
Sub _CCP_CMD__.Cmd_Cmd() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" cmd/                       Executer une commande CpcdosC+ avec ou sans Parametres", _
		             " cmd/                       Launch CpcdosC+ command with or without Parameters")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'executer une commande CpcdosC+"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Elle est capable d'executer une commande dans un autre thread independant"
			Mess_Aide &= CRLF & "   ou un processus"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Parametres disponibles :"
			Mess_Aide &= CRLF & "   /thread       : Execute la commande dans un nouveau thread independant"
			Mess_Aide &= CRLF & "   /thread[MAX]  : Idem, mais avec une priorit�e MAXimale"
			Mess_Aide &= CRLF & "   /thread[ST+]  : Idem, mais avec une priorit�e superieur au STanDard"
			Mess_Aide &= CRLF & "   /thread[STD]  : Idem, mais avec une priorit�e STanDard (Meme effet que /thread)"
			Mess_Aide &= CRLF & "   /thread[MI+]  : Idem, mais avec une priorit�e superieur au MINimale"
			Mess_Aide &= CRLF & "   /thread[MIN]  : Idem, mais avec une priorit�e MINimale"
			Mess_Aide &= CRLF & "   /pid:123		 : Execute l'instruction dans le PID numero '123'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   cmd/ txt/ coucou!"
			Mess_Aide &= CRLF & "   cmd/ exe/ MonProgramme"
			Mess_Aide &= CRLF & "   cmd/ ping/ www.google.fr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Meme exemple un autre thread :"
			Mess_Aide &= CRLF & "   cmd/ /thread txt/ coucou!"
			Mess_Aide &= CRLF & "   cmd/ /thread exe/ MonProgramme"
			Mess_Aide &= CRLF & "   cmd/ /thread Ping/ www.google.fr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Meme exemple mais avec une priorit�e :"
			Mess_Aide &= CRLF & "   cmd/ /thread[MIN] txt/ coucou!"
			Mess_Aide &= CRLF & "   cmd/ /thread[STD] exe/ MonProgramme"
			Mess_Aide &= CRLF & "   cmd/ /thread[MAX] Ping/ www.google.fr"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Executer le thread du serveur dans un autre processus"
			Mess_Aide &= CRLF & "   existant (Exemple avec 123)"
			Mess_Aide &= CRLF & "   cmd/ /pid:123 serveur/ /tcp:2316"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Executer l'armorceur de l'OS dans un autre processus"
			Mess_Aide &= CRLF & "   cmd/ /pid:123 DEMARRER/"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Executer un fichier executable dans un autre processus"
			Mess_Aide &= CRLF & "   cmd/ /pid:123 exe/ MonFichier.cpc"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : exe/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to launch a CpcdosC+ command"
			Mess_Aide &= CRLF & "   This is able to launch in another threads or process"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Parametres disponibles :"
			Mess_Aide &= CRLF & "   /thread       : Launch command in another thread"
			Mess_Aide &= CRLF & "   /thread[MAX]  : Idem, but with MAXimal priority"
			Mess_Aide &= CRLF & "   /thread[ST+]  : Idem, but with more that STanDard priority"
			Mess_Aide &= CRLF & "   /thread[STD]  : Idem, but with STanDard priority (Same effect that /thread)"
			Mess_Aide &= CRLF & "   /thread[MI+]  : Idem, but with more that MINimal priority"
			Mess_Aide &= CRLF & "   /thread[MIN]  : Idem, but with MINimal priority"
			Mess_Aide &= CRLF & "   /pid:123		 : Execute instructions from the '123' process"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :"
			Mess_Aide &= CRLF & "   cmd/ txt/ Hello!"
			Mess_Aide &= CRLF & "   cmd/ exe/ MyProgramme"
			Mess_Aide &= CRLF & "   cmd/ ping/ www.google.com"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Same example in another thread :"
			Mess_Aide &= CRLF & "   cmd/ /thread txt/ Hello!"
			Mess_Aide &= CRLF & "   cmd/ /thread exe/ MyProgramme"
			Mess_Aide &= CRLF & "   cmd/ /thread Ping/ www.google.com"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Same example but with priority :"
			Mess_Aide &= CRLF & "   cmd/ /thread[MIN] txt/ Hello!"
			Mess_Aide &= CRLF & "   cmd/ /thread[STD] exe/ MyProgramme"
			Mess_Aide &= CRLF & "   cmd/ /thread[MAX] Ping/ www.google.com"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Execute server thread in another existing process (Example with 123)"
			Mess_Aide &= CRLF & "   cmd/ /pid:123 server/ /tcp:2316"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Execute OS loader from another process"
			Mess_Aide &= CRLF & "   cmd/ /pid:123 Start/"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Execute executable file from another process"
			Mess_Aide &= CRLF & "   cmd/ /pid:123 exe/ MyFile.cpc"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : exe/ "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ===================================================================
	Dim PosParam1				as Integer
	Dim PosParam2				as Integer
	Dim PosParam3				as Integer
	Dim PosParam4				as Integer
	Dim PosParam5				as Integer
	Dim PosParam6				as Integer
	Dim Thread_MaxStdMin		as Integer

	Dim KEY_ByPrevioudPID		as double = 0
	
	Dim NumeroPID_cmd 		as integer = 0
	Dim NomProcessus_cmd 	as String = ""
	IF Instr(UCASE(Param), "/PID") > 0 Then
		NumeroPID_cmd = VAL(Mid(Param, instr(Ucase(Param), "/PID") + 5))
		Param = Mid(Param, 1, instr(Ucase(Param), "/PID") - 1) & Mid(Param, instr(Instr(ucase(Param), "/PID"), Param, " ") + 1)
		
		KEY_ByPrevioudPID = _CLE_
		' Redonner et regenerer les nouvelle infos du nouveau processus
		Auth_PID = NumeroPID_cmd
		_CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
		
	End if
	
	IF NumeroPID_cmd > 0 Then
		NomProcessus_cmd = CPCDOS_INSTANCE.get_Nom_Processus(NumeroPID_cmd)
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Definition du processus cible sur '" & NomPRocessus_cmd & "' PID:" & NumeroPID_cmd, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Definition host process on '" & NomPRocessus_cmd & "' PID:" & NumeroPID_cmd, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
	End if
	
	PosParam1 = Instr(UCASE(Param), "/THREAD ")	  ' 0
	PosParam2 = Instr(UCASE(Param), "/THREAD[MIN] ") ' 1
	PosParam3 = Instr(UCASE(Param), "/THREAD[MI+] ") ' 1
	PosParam4 = Instr(UCASE(Param), "/THREAD[STD] ") ' 2
	PosParam5 = Instr(UCASE(Param), "/THREAD[ST+] ") ' 2
	PosParam6 = Instr(UCASE(Param), "/THREAD[MAX] ") ' 3

	IF PosParam1 > 0 Then
		Param = MID(Param, PosParam1 + 8)
		Thread_MaxStdMin = 2 ' Standard
	ElseIf PosParam2 > 0 Then
		Param = MID(Param, PosParam2 + 13)
		Thread_MaxStdMin = 1 ' Minimum
	ElseIf PosParam3 > 0 Then
		Param = MID(Param, PosParam3 + 13)
		Thread_MaxStdMin = 2 ' Minimum +
	ElseIf PosParam4 > 0 Then
		Param = MID(Param, PosParam4 + 13)
		Thread_MaxStdMin = 3 ' Standard
	ElseIf PosParam5 > 0 Then
		Param = MID(Param, PosParam4 + 13)
		Thread_MaxStdMin = 4 ' Standard+
	ElseIf PosParam6 > 0 Then
		Param = MID(Param, PosParam4 + 13)
		Thread_MaxStdMin = 5 ' Maximum
	Else
		Thread_MaxStdMin = 0 ' pas de thread

	End if

	
	' Verifier s'il y a une execution interactive d'une fonction
	'  Car si elle est executee dans un autre thread il ne trouvera jamais la fonction
	'  Du coup il faut re-preciser le fichier source
	IF Instr(UCASE(Param), "/F:") > 0 AND Instr(UCASE(Param), "(") > Instr(UCASE(Param), "/F:") AND Instr(UCASE(Param), ")") > Instr(UCASE(Param), "(") Then 
		Dim NomFichier_correction as string

		
		if KEY_ByPrevioudPID > 0 then
			' Si on a utilise /PID /THREAD
			NomFichier_correction = UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("_EXE_PATH_", 2, KEY_ByPrevioudPID))
		Else
			' Si on a utilise uniquement /THREAD
			NomFichier_correction = UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("_EXE_PATH_", 2, _CLE_))
		End if

		Param = "EXE/ " & NomFichier_correction & " /FN:" & mid(Param, instr(Param, "/F:") + 3) & ") ->"
		Param = MID(Param, 1, Instr(Param, ") ->") - 1) & "->" & _CLE_
		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Fonction detectee! Correction des arguments d'entres : " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Function detected! Entry arguments correction : " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		
	End if
	
	IF Thread_MaxStdMin = 0 Then ' Execution normal, sur le meme thread
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] DEBUT Execution interactive de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] BEGIN Interactive command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		' Execution de la commande
		SHELLCCP.CpcdosCP_SHELL(Param, _CLE_, NIVEAU_CCP, Param_1, Param_2)
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] FIN de l'execution interactive de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] END interactive command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		exit sub
	End if
	IF Thread_MaxStdMin > 0 Then
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("Kernel > Creation d'un processus d'execution asynchrome CCP...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("Kernel > Creating asynchrome execution CCP process...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if

		' Si > 0 Alors c'est qu'on doit creer un nouveau thread
		SCOPE

			Dim TidRetour as uinteger
			' Creer une instance de _STRUCT_THREAD_Cpcdos_OSx__, remplir le donnees
			Dim INSTANCE_STRUCT_THREAD as _STRUCT_THREAD_Cpcdos_OSx__
			INSTANCE_STRUCT_THREAD.Nom 		= "_CPCDOSCP_ASYNC_"  & _CLE_ & "~" & CPCDOS_INSTANCE.get_id_PID(_CLE_)
			INSTANCE_STRUCT_THREAD.Fonction = cast(any ptr, @Shell_THREAD) 		' PTR
			INSTANCE_STRUCT_THREAD.PROC_ID 	= Auth_PID							' PID uint
			INSTANCE_STRUCT_THREAD.OS_ID	= Auth_OS							' ID de l'OS
			INSTANCE_STRUCT_THREAD.USER_ID	= Auth_Utilisateur					' ID de l'user
			INSTANCE_STRUCT_THREAD.KERNEL_ID= Auth_Kernel						' ID du kernel
			
			' Deep copy des String pour eviter use-after-free (le descripteur
			' FreeBASIC pointe vers les donnees de Param qui seront liberees
			' a la sortie de CpcdosCP_SHELL)
			INSTANCE_STRUCT_THREAD.ARG_1 = callocate(1, sizeof(String))
			*cast(String ptr, INSTANCE_STRUCT_THREAD.ARG_1) = Param
			INSTANCE_STRUCT_THREAD.ARG_2 = NULL ' CLE
			INSTANCE_STRUCT_THREAD.ARG_3 = cast(any ptr, NIVEAU_CCP)
			INSTANCE_STRUCT_THREAD.ARG_4 = cast(any ptr, Param_1)
			INSTANCE_STRUCT_THREAD.ARG_5 = callocate(1, sizeof(String))
			*cast(String ptr, INSTANCE_STRUCT_THREAD.ARG_5) = Param_2

			
			'' 25-01-2017 A FAIRE : Gerer les priorites
			If Thread_MaxStdMin = 1 Then ' Execution dans un thread de priorite minimale
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] DEBUT Execution multi-thread de priorit�e minimale de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] BEGIN Minimal priority multi-thread command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_TRES_FAIBLE
				
				' on cree le nouveau thread
				TidRetour = CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)

			ElseIf Thread_MaxStdMin = 2 Then ' Execution dans un thread de priorite minimale+
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] DEBUT Execution multi-thread de priorit�e normale de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] BEGIN Normal priority multi-thread command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_FAIBLE
				
				' on cree le nouveau thread
				TidRetour = CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)

			ElseIf Thread_MaxStdMin = 3 Then ' Execution dans un thread de priorite normale
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] DEBUT Execution multi-thread de priorit�e normale de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] BEGIN Normal priority multi-thread command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_MOYENNE
				
				' on cree le nouveau thread
				TidRetour = CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)
			
			ElseIf Thread_MaxStdMin = 4 Then ' Execution dans un thread de priorite normale
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] DEBUT Execution multi-thread de priorit�e normale de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] BEGIN Normal priority multi-thread command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_MOYENNE
				
				' on cree le nouveau thread
				TidRetour = CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)

			ElseIf Thread_MaxStdMin = 5 Then ' Execution dans un thread de priorite normale+
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] DEBUT Execution multi-thread de haute priorit�e de la commande " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] BEGIN Hight priority multi-thread command execution ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_ASSEZ_HAUTE
				
				TidRetour = CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)
			End if
			
			if TidRetour > 0 Then
				' on cree le nouveau thread
				
				
				DEBUG("" & TidRetour, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Validation, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			Else
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] ERREUR TID nulle, le thread '" & INSTANCE_STRUCT_THREAD.Nom & "' n'a pas pu etre cree", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] ERROR TID is null, thread '" & INSTANCE_STRUCT_THREAD.Nom & "' can't be created ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
			End if
		END SCOPE
	End if
		
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' DOS/
' Commande pour executer une application DOS
Sub _CCP_CMD__.Cmd_Dos() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" dos/                       Lancer un fichier/une commande DOS", _
		             " dos/                       Launch a DOS file/Command")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'executer un fichier ou une commande DOS"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   DOS/ EDIT.COM"
			Mess_Aide &= CRLF & "   DOS/ Echo Coucou"
			Mess_Aide &= CRLF & "   DOS/ MonProg.bat"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to launch a DOS command or file."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Simple example:"
			Mess_Aide &= CRLF & "   DOS/ EDIT.COM"
			Mess_Aide &= CRLF & "   DOS/ Echo Coucou"
			Mess_Aide &= CRLF & "   DOS/ MonProg.bat"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ===================================================================

	SHELLCCP.CpcdosCP_SHELL("/F:Before_DOS()", _CLE_, NIVEAU_CCP, Param_1, Param_2)
	SHELL(Param)
	SHELLCCP.CpcdosCP_SHELL("/F:After_DOS()", _CLE_, NIVEAU_CCP, Param_1, Param_2)

	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

