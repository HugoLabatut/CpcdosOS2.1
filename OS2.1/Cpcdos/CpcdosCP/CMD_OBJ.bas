' Commandes CpcdosC+ : Objets graphiques
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Objets graphiques

' ===============================================================
' IUG/  GUI/
' Commande pour executer l'IUG
Sub _CCP_CMD__.Cmd_IUG() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" iug/                       Executer l'interface graphique de Cpcdos", _
		             " gui/                       Launch cpcdos graphic user interface")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Interface Utilisateur Graphique'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'executer l'interface graphique de Cpcdos"
			Mess_Aide &= CRLF & "    et d'arreter l'animation du boot screen"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   iug/"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Afficher l'IUG d'un autre OS en execution. Exemple 'Toto'" 
			Mess_Aide &= CRLF & "   iug/ /OS:Toto"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Afficher l'IUG sans OS (Sans OS, celle du noyau)"
			Mess_Aide &= CRLF & "   iug/ /SANSOS"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Reduire la GUI (Ouvrir la console)"
			Mess_Aide &= CRLF & "   iug/ /LC      ou      /CONSOLE"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Ouvrir la console graphique"
			Mess_Aide &= CRLF & "   iug/ /LC+     or      /CONSOLE+"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Afficher la black liste des fonction d'evenements introuvables"
			Mess_Aide &= CRLF & "   iug/ /display-blacklist-events"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Remettre a zero la black liste des fonction d'evenements introuvables"
			Mess_Aide &= CRLF & "   iug/ /reset-blacklist-events"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Blitter le flux aussi pour les pictures box!"
			Mess_Aide &= CRLF & "    iug/ /MULTI-PICTUREBOX"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Graphic User Interface'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to launch graphic interface"
			Mess_Aide &= CRLF & "    And stop boot screen"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   gui/"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Display the GUI from another OS in execution. Example with 'Toto'" 
			Mess_Aide &= CRLF & "   gui/ /OS:Toto"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Reduce GUI (Open console)"
			Mess_Aide &= CRLF & "   gui/ /LC     or    /CONSOLE"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Open GUI console"
			Mess_Aide &= CRLF & "   gui/ /LC+    or    /CONSOLE+"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Display black list functions events not found"
			Mess_Aide &= CRLF & "   gui/ /display-blacklist-events"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Back to zero, black list functions events not found"
			Mess_Aide &= CRLF & "   gui/ /reset-blacklist-events"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Display the without OS GUI (the blank kernel gui)"
			Mess_Aide &= CRLF & "   gui/ /WITHOUTOS"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "   Blitting flux for all picturebox"
			Mess_Aide &= CRLF & "    gui/ /MULTI-PICTUREBOX"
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
	Dim NumeroOS as Integer = Auth_OS
	
	if CPCDOS_INSTANCE.Thread_BootScreen > 0 Then
		CPCDOS_INSTANCE.Fermer_Thread(CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAIN_PROCESSUS, CPCDOS_INSTANCE.Thread_BootScreen, false)
		CPCDOS_INSTANCE.Thread_BootScreen = 0
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fermeture du thread 'Thread_bootscreen' ...", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[CpcdosC+] Closing thread 'Thread_bootscreen' ...", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
	
		' Attendre fermeture thread
		doevents(500000)
	End if
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Execution de l'interface graphique (OSid:" & NumeroOS & ") ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Launching graphic interface (OSid:" & NumeroOS & ") ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF

	
	
	IF instr(ucase(Param), "/MULTI-PICTUREBOX") > 0 Then
		CPCDOS_INSTANCE.SCI_INSTANCE.MULTI_PICTUREBOX = 1
	else
		CPCDOS_INSTANCE.SCI_INSTANCE.MULTI_PICTUREBOX = 0
	End if

	' Sans OS
	IF instr(ucase(Param), "/WITHOUTOS") > 0 OR instr(ucase(Param), "/SANSOS") > 0 Then
		
		DEBUG("Without OS !!!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		
		NumeroOS = CPCDOS_INSTANCE._MAX_NOMBRE_OS
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Lancement de la GUI sans OS [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Starting without OS GUI [OS:" & NumeroOS & " Parent ID 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		
		_CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, NumeroOS, Auth_Utilisateur, Auth_PID, Auth_TID)
		
	End if
	
	' Line Commande / Ligne de Commandes
	IF instr(ucase(Param), "/LC+") > 0 OR instr(ucase(Param), "/CONSOLE+") > 0 Then
		Param = ""
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Ouverture d'une console GUI", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Opening GUI console", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("exe/ " & CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("CPC_GUI.CONSOLE", 4, _CLE_), _CLE_, NIVEAU_CCP, Param_1, Param_2)
		
		exit sub
	End if
	
	IF instr(ucase(Param), "/LC") > 0 OR instr(ucase(Param), "/CONSOLE") > 0 Then
		Dim SCR_MODE as integer
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Passage en mode Lignes de Commandes...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Going to Console mode...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	
		SCR_MODE = Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("SCR_MODE", 4, _CLE_))

		' Resolution en mode console
		CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_Resolution(SCR_MODE)
		exit sub
	End if
	
	if instr(ucase(Param), "/DISPLAY-BLACKLIST-EVENTS") > 0 Then
		' Reset la black list des evenements not found
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Liste des fonction evenements graphiques introuvables :", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] List of not found graphic event functions :", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		dim List_noire as string = CPCDOS_INSTANCE.SCI_INSTANCE.Event_Liste_Noire
		dim fonction as string = ""
		For b as integer = 1 to 128
			fonction = Mid(List_noire, 1, instr(List_noire, ";") - 1)
			List_noire = Mid(List_noire, instr(List_noire, ";") + 1)
			DEBUG(" [" & b &"] " & fonction, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			if len(List_noire) < 5 Then exit for
		next b
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fin de la liste", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] End of list", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		exit sub
	End if
	
	if instr(ucase(Param), "/RESET-BLACKLIST-EVENTS") > 0 Then
		' Reset la black list des evenements not found
		
		CPCDOS_INSTANCE.SCI_INSTANCE.Event_Liste_Noire = ""
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Liste noire des evenements introuvables a ete videe", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Events black list has been emptied.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		exit sub
	End if

	IF instr(ucase(Param), "/IMGUI") > 0 Then
		CPCDOS_INSTANCE.SCI_INSTANCE.IMGUI_mode = true
	end if

	
	IF instr(ucase(Param), "/OS") > 0 Then
		Dim NomOS as String = Mid(Ucase(Param), instr(ucase(Param), "/OS") + 4)

		IF NOT NomOS = "" Then
			NomOS = Ltrim(Rtrim(Rtrim(Ltrim(NomOS)), chr(09)), chr(09))
			NumeroOS = CPCDOS_INSTANCE.test_OSPresent(ucase(NomOS))
		

			IF NumeroOS <> -1 Then
			
				_CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, NumeroOS, Auth_Utilisateur, Auth_PID, Auth_TID)

				
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Demarrage de la GUI de '" & NomOS & "' [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Starting '" & NomOS & "' GUI [OS:" & NumeroOS & " Parent ID 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				
			End if
		Else
			Message_erreur = ERRAVT("ERR_049", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". Nom d'OS non specifie depuis l'argument '/OS'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". No OS name specified from '/OS' argument", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
	Else
		
		NumeroOS = Auth_OS
		
		IF CPCDOS_INSTANCE.SCI_INSTANCE.get_NombreOSenCours() > 1 Then
			' S'il y a plusieurs OS, et que le nom n'a pas ete specifie, alors on prend la cle courant

			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] " & CPCDOS_INSTANCE.SCI_INSTANCE.get_NombreOSenCours() & " OS en cours, lancement de la GUI de l'OS courant [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] " & CPCDOS_INSTANCE.SCI_INSTANCE.get_NombreOSenCours() & " OS in execution, starting current OS GUI [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		Else
			_CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, NumeroOS, Auth_Utilisateur, Auth_PID, Auth_TID)
			
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Aucun OS en cours, lancement de la GUI vide [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] No OS in execution, starting empty OS GUI [OS:" & NumeroOS & " Parent ID 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		End if
	End if
	
	
	
	DEBUG("[CpcdosC+] [OS:" & NumeroOS & " ID parent 0x" & HEX(_CLE_, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	
	if NumeroOS < 0 Then
		Message_erreur = ERRAVT("ERR_049", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". Nom d'OS non existant depuis l'argument '/OS'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". No existing OS name specified from '/OS' argument", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	else
	
		if CPCDOS_INSTANCE.SCI_INSTANCE.IMGUI_mode = true Then
			if CPCDOS_INSTANCE.SCI_INSTANCE.Initialiser_GUI__ImGUI(0, RetourVAR, _CLE_) = 1 then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Interface graphique ImGUI initialise!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] ImGUI graphic interface initialised!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			else

				Message_erreur = ERRAVT("ERR_049", 0)
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". Erreur d'initialisation de ImGUI", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". Unable to initialise the ImGUI", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			End if
		else

			if CPCDOS_INSTANCE.SCI_INSTANCE.Initialiser_GUI(0, RetourVAR, _CLE_) = 1 then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Interface graphique initialise!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Graphic interface initialised!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
				
				
			else
				Message_erreur = ERRAVT("ERR_049", 0)
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". Erreur d'initialisation de l'IUG", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] ERR_049: " & Message_erreur & ". Unable to initialise the GUI", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			end if
		End if
	End if ' Si numero OS < 0

	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' CREER/  CREATE/
Sub _CCP_CMD__.Cmd_Creer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> creer/             Creer une fenetre ou un objet initialise", _
		             "  GUI -> create/            Create initialised window or object")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'CREER/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement avant la fin de l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de creer votre fenetre ou votre objet." 
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Ne peut etre utilise apres un 'FIN/', elle doit imperativement etre utilisee"
			Mess_Aide &= CRLF & "   pendant l'initialisation des proprietes."
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'CREATE/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to create"
			Mess_Aide &= CRLF & "    your initialised window or object."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Can't be used after 'END/'. Her must be used during properties initialization."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Seeing 'window/' command"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , textbox/ , textbloc/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	IF Instr(Param, "/#RENVOIDEBUG:") > 0 Then 
		DEBUG(MID(Param, Instr(Param, "/#RENVOIDEBUG:") + 14), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	Else
		Retour_CMD = "IUG:CREER!"
	End if
	
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' FENETRE/  WINDOW/
' Commande pour creer une fenetre
Sub _CCP_CMD__.Cmd_Fenetre() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" fenetre/                   Cree ou gere une nouvelle instance d'une fenetre graphique", _
		             " window/                    Create or manage new graphic")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Fenetre'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer une fenetre graphique sur l'IUG"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Agrandir la fenetre"
			Mess_Aide &= CRLF & "   fenetre/ /sizeup Ma_Fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Retrecir la fenetre"
			Mess_Aide &= CRLF & "   fenetre/ /sizedown Ma_Fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Reduire la fenetre"
			Mess_Aide &= CRLF & "   fenetre/ /reduct Ma_Fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Fenetre/ Ma_Fenetre"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "" & CHR(34)
			Mess_Aide &= CRLF & "   		.Titre			= " & CHR(34) & "Ma premiere fenetre" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "200" & CHR(34)
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "150" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres			= " & CHR(34) & "1" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFenetre	= " & CHR(34) & "200,150,250" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurTitre 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Icone			= " & CHR(34) & "C:\dossier\icone.png" & CHR(34)
			Mess_Aide &= CRLF & "   		.ImgTitre		= " & CHR(34) & "C:\dossier\BarreDeTitre.png" & CHR(34)
			Mess_Aide &= CRLF & "   		 Creer/"
			Mess_Aide &= CRLF & "   Fin/ fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : Textebloc/ , Bouton/ , Imagebox/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Window'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new window instance"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Size up window"
			Mess_Aide &= CRLF & "   window/ /sizeup My_window"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Sizedown window"
			Mess_Aide &= CRLF & "   window/ /sizedown My_window"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Reduct window"
			Mess_Aide &= CRLF & "   window/ /reduct My_window"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Window/ My_window"
			' Mess_Aide &= CRLF & "   		PID				= " & CHR(34) & "" & CHR(34)
			Mess_Aide &= CRLF & "   		.Title			= " & CHR(34) & "My first window!" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "200" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "150" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters			= " & CHR(34) & "1" & CHR(34)
			Mess_Aide &= CRLF & "   		.WindowColor		= " & CHR(34) & "200,150,250" & CHR(34)
			Mess_Aide &= CRLF & "   		.TitleColor 		= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Icon			= " & CHR(34) & "C:\directory\icon.png" & CHR(34)
			Mess_Aide &= CRLF & "   		.TitleImg		= " & CHR(34) & "C:\directory\TitleIMG.png" & CHR(34)
			Mess_Aide &= CRLF & "   		Create/"
			Mess_Aide &= CRLF & "   End/ Window"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : Button/ , Picturebox/ , Textblock/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomFenetre as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	' Agrandir la fenetre
	IF INSTR(UCASE(NomFenetre), "/SIZEUP") > 0 Then
		NomFenetre = ucase(MID(NomFenetre, INSTR(UCASE(NomFenetre), "/SIZEUP") + 8))

		for INDEX_FENETRE as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_FENETRE

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom) = NomFenetre Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					CPCDOS_INSTANCE.SCI_INSTANCE.Sizing_window_button(true, index_fenetre)	

					exit for
				end if
			End if
		Next INDEX_FENETRE

	ElseIF INSTR(UCASE(NomFenetre), "/SIZEDOWN") > 0 Then
		NomFenetre = ucase(MID(NomFenetre, INSTR(UCASE(NomFenetre), "/SIZEDOWN") + 10))

		for INDEX_FENETRE as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_FENETRE

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom) = NomFenetre Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					CPCDOS_INSTANCE.SCI_INSTANCE.Sizing_window_button(false, index_fenetre)	

					exit for
				end if
			End if
		Next INDEX_FENETRE
	ElseIF INSTR(UCASE(NomFenetre), "/RESTAURE") > 0 Then
		NomFenetre = ucase(MID(NomFenetre, INSTR(UCASE(NomFenetre), "/RESTAURE") + 10))

		for INDEX_FENETRE as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_FENETRE

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom) = NomFenetre Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 

					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[SCI] Restauration de la fenetre (" & INDEX_FENETRE & ") " & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, CPCDOS_INSTANCE.SCI_INSTANCE.RetourVAR)
					else
						DEBUG("[SCI] Window restauration (" & INDEX_FENETRE & ") " & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, CPCDOS_INSTANCE.SCI_INSTANCE.RetourVAR)
					End if

					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).PROP_TYPE.Reduit = true
					CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, 0)

				end if
			End if
		next INDEX_FENETRE
	ElseIF INSTR(UCASE(NomFenetre), "/REDUCT") > 0 Then

		NomFenetre = ucase(MID(NomFenetre, INSTR(UCASE(NomFenetre), "/REDUCT") + 8))
			
		for INDEX_FENETRE as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_FENETRE

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom) = NomFenetre Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
			
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[SCI] Reduction de la fenetre (" & INDEX_FENETRE & ") " & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, CPCDOS_INSTANCE.SCI_INSTANCE.RetourVAR)
					else
						DEBUG("[SCI] Window minimization (" & INDEX_FENETRE & ") " & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).Identification_Objet.Nom, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, CPCDOS_INSTANCE.SCI_INSTANCE.RetourVAR)
					End if

					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_FENETRE).PROP_TYPE.Reduit = false
					CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, 0)
				End if
			End if
		Next INDEX_FENETRE
	
	ElseIF INSTR(UCASE(NomFenetre), "/MODIF") > 0 Then
		NomFenetre = MID(NomFenetre, INSTR(UCASE(NomFenetre), "/MODIF") + 7) & "~MODIF#"
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'une fenetre '" & NomFenetre & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Window edition mode '" & NomFenetre & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		Retour_CMD = "IUG:FENETRE_NOM=" & NomFenetre
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'une fenetre '" & NomFenetre & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating window '" & NomFenetre & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		Retour_CMD = "IUG:FENETRE_NOM=" & NomFenetre
	End if
	
	
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' IMAGEBOX/  PICTUREBOX/
' Commande pour creer une picturebox
Sub _CCP_CMD__.Cmd_Imagebox() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" image/                     Cree une nouvelle instance d'une picturebox", _
		             " picturebox/                Create new picturebox instance")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'ImageBox'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer une imagebox dans un No de handle d'une fenetre existante"
			Mess_Aide &= CRLF & "    exemple avec 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   A savoir qu'en general, le numero de handle (Numero d'objet) d'une fenetre est genere pendant"
			Mess_Aide &= CRLF & "    l'execution de la commande 'creer/'. Si vous utilisez le numero d'un PID d'une fenetre, votre"
			Mess_Aide &= CRLF & "    objet graphique sera heberge a l'interieur, et l'emplacement X et Y sera relatif au"
			Mess_Aide &= CRLF & "     conteneur de la fenetre."
			Mess_Aide &= CRLF & "   Si vous utilisez le PID d'un processus qui n'a pas de fenetre (Un processus non GUI) votre objet sera"
			Mess_Aide &= CRLF & "    quand meme cree, et fonctionnel, mais graphiquement parlant, il ne sera pas visible."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   ImageBox/ Mon_Picture_box"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "200" & CHR(34)
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "150" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres 				= " & CHR(34) & "1" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\dossier\chien.png" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ ImageBox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Parametre .Parametres :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Defaut) affichage normale"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Permet de definir la taille X, Y du picturebox selon la taille de l'image source"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Permet de re-dimentionner la taille d'une image selon les dimentions X, Y du picturebox"
			Mess_Aide &= CRLF
			
			Mess_Aide &= CRLF & "  Voir aussi : Fenetre/ , Bouton/ , Textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'PictureBox'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new picturebox instance in existing window handle (eg:123456789)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Picturebox/ My_picture_box"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "1" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "040,150,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\directory\dog.png" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ Picturebox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " .Parameters :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Default) normal displaying"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Allow to define X, Y size with source image"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : Window/ , Button/ , Textblock/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomImageBox as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomImageBox), "/MODIF") > 0 Then
		NomImageBox = MID(NomImageBox, INSTR(UCASE(NomImageBox), "/MODIF") + 7) & "~MODIF#"
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'une picturebox '" & NomImageBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Picturebox edition mode '" & NomImageBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'une picturebox '" & NomImageBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating picturebox '" & NomImageBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
	
	

	Retour_CMD = "IUG:PICTUREBOX_NOM=" & NomImageBox
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' BOUTON/  BUTTON/
' Commande pour creer un bouton
Sub _CCP_CMD__.Cmd_Bouton() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" bouton/                    Creer une nouvelle instance d'un bouton.", _
		             " button/                    Create new button instance.")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Bouton'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer un bouton graphique dans un No de handle d'une fenetre existante"
			Mess_Aide &= CRLF & "    exemple avec 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Bouton/ Mon_Bouton"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Clique moi" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres			= " & CHR(34) & "IMGAUTO:2" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "20" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "60" & CHR(34)
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\dossier\image_bouton.png" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ Bouton"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Parametre .Parametres :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Defaut) affichage normale"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Permet de definir la taille X, Y du bouton selon la taille de l'image source"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Permet de re-dimentionner la taille d'une image selon les dimentions X, Y du bouton"
			Mess_Aide &= CRLF
			' Mess_Aide &= CRLF & "  "
			
			Mess_Aide &= CRLF & "  Voir aussi : Imagebox/ , fenetre/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Button'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new button instance in existing window handle (eg:12345)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Button/ My_picture_box"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.text				= " & CHR(34) & "Click me!" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "20" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "60" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "IMGAUTO:2" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\directory\button_image.png" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ Button"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " .Parameters :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Default) normal displaying"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Allow to define X, Y size with source image"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , window/ , textblock/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomBouton as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomBouton), "/MODIF") > 0 Then
		NomBouton = MID(NomBouton, INSTR(UCASE(NomBouton), "/MODIF") + 7) & "~MODIF#"

		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'un bouton '" & NomBouton & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Button edition mode '" & NomBouton & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'un bouton '" & NomBouton & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating button '" & NomBouton & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
		

	Retour_CMD = "IUG:BOUTON_NOM=" & NomBouton
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' TEXTEBLOC/  TEXTBLOCK/
' Commande pour creer un textebloc
Sub _CCP_CMD__.Cmd_Textebloc() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" textebloc/                 Creer une nouvelle instance d'un bloc de texte.", _
		             " textblock/                 Create new textblock instance.")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'TexteBloc'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer graphiquement un bloc de texte pour les applications"
			Mess_Aide &= CRLF & "    exemple avec un pid de 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   TexteBloc/ Mon_Texte"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Bonjour, voici mon texte%CPC.CRLF%Et hop un retour a la ligne!" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres			= " & CHR(34) & "IMGAUTO:1" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "0" & CHR(34) & "  --> Taille X geree par IMGAUTO:1"
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "0" & CHR(34) & "  --> Taille Y geree par IMGAUTO:1"
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ TexteBloc"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Parametre .Parametres :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Defaut) affichage normale, et coupe le texte si plus grand que TX et TY"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Permet de definir la taille X, Y du Textebloc selon la taille de l'image source"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Permet de re-dimentionner 'non-vectoriellement' la taille du texte selon les dimentions X, Y du textebloc"
			Mess_Aide &= CRLF & "  BORD:0	 = (Par defaut) affiche pas de bordure autour"
			Mess_Aide &= CRLF & "  BORD:1	 = Affiche une bordure noire"
			Mess_Aide &= CRLF & "  BORD:2	 = Affiche le textebloc avec un effet 3D"
			Mess_Aide &= CRLF
			
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , bouton/ , fenetre/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Textblock'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new textblock instance in existing window handle (eg:12345)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Textblock/ My_Text"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Bonjour, voici mon texte%CPC.CRLF%Et hop un retour a la ligne!" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "20" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "0" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "0" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "IMGAUTO:1" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ Textblock"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " .Parameters :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Default) normal displaying"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Allow to define X, Y size with source image"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size."
			Mess_Aide &= CRLF & "  BORD:0	 = (Default) no border"
			Mess_Aide &= CRLF & "  BORD:1	 = Display black border"
			Mess_Aide &= CRLF & "  BORD:2	 = Display textblock with 3D effect"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , bouton/ , window/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomTextebloc as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomTextebloc), "/MODIF") > 0 Then
		NomTextebloc = MID(NomTextebloc, INSTR(UCASE(NomTextebloc), "/MODIF") + 7) & "~MODIF#"

		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'un TexteBloc '" & NomTextebloc & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] TextBlock edition mode '" & NomTextebloc & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'un TexteBloc '" & NomTextebloc & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating TextBlock '" & NomTextebloc & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
	
	Retour_CMD = "IUG:TEXTEBLOC_NOM=" & NomTextebloc
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' TEXTEBOX/  TEXTBOX/
' Commande pour creer un textebox
Sub _CCP_CMD__.Cmd_Textebox() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" textebox/                  Creer une nouvelle instance d'un bloc de texte editable.", _
		             " textbox/                   Create new editable text box instance.")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'TexteBloc'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer graphiquement un bloc de texte pour les applications"
			Mess_Aide &= CRLF & "    exemple avec un handle de 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Obtenir le texte du textebox"
			Mess_Aide &= CRLF & "   Textbox/ /text My_Textbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Focus le textbox"
			Mess_Aide &= CRLF & "   Textbox/ /focus My_Textbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   TexteBox/ Mon_TexteBox"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Je suis une zone de texte editable" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "0" & CHR(34) & "  --> Taille X geree par IMGAUTO:1"
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "0" & CHR(34) & "  --> Taille Y geree par IMGAUTO:1"
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ Textebox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Parametre .Parametres :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Defaut) affichage normale, et coupe le texte si plus grand que TX et TY"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Permet de definir la taille X, Y du Textebloc selon la taille de l'image source"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Permet de re-dimentionner 'non-vectoriellement' la taille du texte selon les dimentions X, Y du textebloc"
			Mess_Aide &= CRLF & "  BORD:0	 = Affiche pas de bordure autour"
			Mess_Aide &= CRLF & "  BORD:1	 = Affiche une bordure noire"
			Mess_Aide &= CRLF & "  BORD:2	 = (Par defaut) Affiche le textebloc avec un effet 3D"
			Mess_Aide &= CRLF
			
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , bouton/ , fenetre/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Textblock'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new editable text area in existing window handle (eg:12345)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Getting textbox text"
			Mess_Aide &= CRLF & "   Textbox/ /text My_Textbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Textbox focus"
			Mess_Aide &= CRLF & "   Textbox/ /focus My_Textbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :"
			Mess_Aide &= CRLF & "   Textbox/ My_Textbox"
			Mess_Aide &= CRLF & "   		.Handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "My editable text area" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "20" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "0" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "0" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "IMGAUTO:1" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ Textbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " .Parameters :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Default) normal displaying"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Allow to define X, Y size with source image"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Allow to re-size image with X, Y picturebox size."
			Mess_Aide &= CRLF & "  BORD:0	 = No border"
			Mess_Aide &= CRLF & "  BORD:1	 = Display black border"
			Mess_Aide &= CRLF & "  BORD:2	 = (Default) Display textblock with 3D effect"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , bouton/ , window/ textbloc/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomTextebox as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	' Afficher le texte du textbox
	IF INSTR(UCASE(NomTextebox), "/FOCUS") > 0 Then
		NomTextebox = ucase(MID(NomTextebox, INSTR(UCASE(NomTextebox), "/FOCUS") + 7))
		
		for INDEX_Textbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom) = NomTextebox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					' Display !

					DEBUG("[CpcdosC+] FOCUS Textbox(" & INDEX_Textbox & ") '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom & " KeyID " & _cle_win_Auth_Kernel, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					
					dim _INDEX_FENETRE_ as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Index_FNT_PARENT
					
					' On indique qu'on FOCUS un Textbox
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).OBJET_FOCUS_TYPE = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TextBox
					
					' Avec son index
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).OBJET_FOCUS_INDEX = INDEX_Textbox

					' Derni�re position
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.UserEdit_Pos = Len(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte)
				

					
					exit for
				end if
			End if
		Next INDEX_Textbox
	' Afficher le texte du textbox
	ElseIF INSTR(UCASE(NomTextebox), "/TEXT") > 0 Then
		NomTextebox = ucase(MID(NomTextebox, INSTR(UCASE(NomTextebox), "/TEXT") + 6))
		
		for INDEX_Textbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom) = NomTextebox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					' Display !
					DEBUG(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				
					exit for
				end if
			End if
		Next INDEX_Textbox

	ElseIF INSTR(UCASE(NomTextebox), "/MODIF") > 0 Then
		NomTextebox = MID(NomTextebox, INSTR(UCASE(NomTextebox), "/MODIF") + 7) & "~MODIF#"

		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'un TexteBox '" & NomTextebox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] TextBox edition mode '" & NomTextebox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		Retour_CMD = "IUG:TEXTEBOX_NOM=" & NomTextebox
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'un TexteBox '" & NomTextebox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating TextBox '" & NomTextebox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		Retour_CMD = "IUG:TEXTEBOX_NOM=" & NomTextebox
	End if
	
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' BARREPROGRESSION/  PROGRESSBAR/
' Commande pour creer une barre de progression
Sub _CCP_CMD__.Cmd_Barreprogression() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" BarreProgresson/           Cree une nouvelle instance d'une barre de progression", _
		             " ProgressBar/               Create new progress bar instance")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'BarreProgression'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer une barre de progression dans un No de handle d'une fenetre existante"
			Mess_Aide &= CRLF & "    exemple avec 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   A savoir qu'en general, le numero de handle (Numero d'objet) d'une fenetre est genere pendant"
			Mess_Aide &= CRLF & "    l'execution de la commande 'creer/'. Si vous utilisez le numero d'un handle d'une fenetre, votre"
			Mess_Aide &= CRLF & "    objet graphique sera heberge a l'interieur, et l'emplacement X et Y sera relatif au"
			Mess_Aide &= CRLF & "     conteneur de la fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   BarreProgression/ MaBarreDeProgression"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "400" & CHR(34)
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres			= " & CHR(34) & "IMGAUTO:2" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "imagebar.png" & CHR(34)
			Mess_Aide &= CRLF & "   		.Valeur				= " & CHR(34) & "40" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Progression a 40%" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ MaBarreDeProgression"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Parametre .Parametres :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = aucun etirement durant la progression (Il faut que l'image soit deja grande)"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Permet de definir la taille X, Y de la barre selon la taille de l'image source"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = (Defaut) permet d'etirer l'image de la barre selon la progression"
			Mess_Aide &= CRLF
			
			Mess_Aide &= CRLF & "  Voir aussi : Fenetre/ , Bouton/ , Textebloc/ , textebox/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'ProgressBar'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new progress bar instance in existing window handle (eg:123456789)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   ProgressBar/ MyProgressBar"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "400" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "30" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "IMGAUTO:2" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "040,150,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Value				= " & CHR(34) & "40" & CHR(34)
			Mess_Aide &= CRLF & "   		.Text				= " & CHR(34) & "Progression 40%" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "barimage.png" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ ProgressBar"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " .Parameters :"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = (Default) No stretching during progression"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Allow to define X, Y object size with source image"
			Mess_Aide &= CRLF & "  IMGAUTO:2  = Allow to stretching source image during progression"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : Window/ , Button/ , Textblock/ , textbox/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomProgressBar as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomProgressBar), "/MODIF") > 0 Then
		NomProgressBar = MID(NomProgressBar, INSTR(UCASE(NomProgressBar), "/MODIF") + 7) & "~MODIF#"
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'une barre de progression '" & NomProgressBar & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Progress bar edition mode '" & NomProgressBar & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'une barre de progression '" & NomProgressBar & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating progress bar '" & NomProgressBar & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if

	Retour_CMD = "IUG:PROGRESSBAR_NOM=" & NomProgressBar
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' CHECKBOX/
' Commande pour creer un checkbox
Sub _CCP_CMD__.Cmd_Checkbox() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" checkbox/                  Cree une nouvelle instance d'une boite cochable", _
		             " checkbox/                  Create new check box instance")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'CheckBox'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer une boite cochable dans un No de handle d'une fenetre existante"
			Mess_Aide &= CRLF & "    exemple avec 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   A savoir qu'en general, le numero de handle (Numero d'objet) d'une fenetre est genere pendant"
			Mess_Aide &= CRLF & "    l'execution de la commande 'creer/'. Si vous utilisez le numero d'un handle d'une fenetre, votre"
			Mess_Aide &= CRLF & "    objet graphique sera heberge a l'interieur, et l'emplacement X et Y sera relatif au"
			Mess_Aide &= CRLF & "     conteneur de la fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   CheckBox/ MonCheckbox"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres 		= " & CHR(34) & "COL:0 IMGAUTO:1" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "0" & CHR(34) & "    gere via 'IMGAUTO:1'"
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "0" & CHR(34) & "    gere via 'IMGAUTO:1'"
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Valeur				= " & CHR(34) & "0" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Cochez-moi !" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ CheckBox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Parametre .Parametres :"
			Mess_Aide &= CRLF & "  COL:0     = (Par defaut) Ne dessine pas la couleur de fond"
			Mess_Aide &= CRLF & "  COL:1     = Dessine pas la couleur de fond depuis la propriete '.CouleurFond'"
			Mess_Aide &= CRLF & "  IMGAUTO:0 = Dimentions gere par .TX et .TY"
			Mess_Aide &= CRLF & "  IMGAUTO:1 = (By default) Dimentions gere par la taille du texte '.Texte'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : Fenetre/ , Bouton/ , Textebloc/ , textebox/ , BarreProgression/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'ProgressBar'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new check box instance in existing window handle (eg:123456789)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   CheckBox/ MyCheckbox"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "COL:0 IMGAUTO:1" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "0" & CHR(34) & "    -> managed by 'IMGAUTO:1'"
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "0" & CHR(34) & "    -> managed by 'IMGAUTO:1'"
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "040,150,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Value				= " & CHR(34) & "0" & CHR(34)
			Mess_Aide &= CRLF & "   		.Text				= " & CHR(34) & "Check me!" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ CheckBox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " .Parameters :"
			Mess_Aide &= CRLF & "  COL:0     = (By default) No drawing back color"
			Mess_Aide &= CRLF & "  COL:1     = Draw the back color from '.BackColor' property"
			Mess_Aide &= CRLF & "  IMGAUTO:0  = Use TX and TY dimentions"
			Mess_Aide &= CRLF & "  IMGAUTO:1  = Use the text length"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : Window/ , Button/ , Textblock/ , textbox/ , ProgressBar/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomCheckBox as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomCheckBox), "/MODIF") > 0 Then
		NomCheckBox = MID(NomCheckBox, INSTR(UCASE(NomCheckBox), "/MODIF") + 7) & "~MODIF#"
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'un checkbox '" & NomCheckBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Checkbox edition mode '" & NomCheckBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'une checkbox '" & NomCheckBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating checkbox '" & NomCheckBox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if

	Retour_CMD = "IUG:CHECKBOX_NOM=" & NomCheckBox
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' EXPLORER/
' Commande pour creer un explorateur de fichiers
Sub _CCP_CMD__.Cmd_Explorer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" explorer/                  Creer une nouvelle instance d'un explorateur", _
		             " explorer/                  Create new explorer instance.")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Explorer'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer un explorateur de fichiers dans un No de handle d'une fenetre existante"
			Mess_Aide &= CRLF & "    exemple avec 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Explorer/ my_explorer"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "C:\dossier" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres			= " & CHR(34) & "" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "80" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "255,255,255" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\dossier\background.png" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ explorer"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : Imagebox/ , fenetre/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Explorer'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create new file explorer instance in existing window handle (eg:12345)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Explorer/ my_explorer"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.text				= " & CHR(34) & "c:\folder" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "80" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\folder\background.png" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ Explorer"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , window/ , textblock/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomExplorer as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomExplorer), "/MODIF") > 0 Then
		NomExplorer = MID(NomExplorer, INSTR(UCASE(NomExplorer), "/MODIF") + 7) & "~MODIF#"

		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'un explorer '" & NomExplorer & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Explorer edition mode '" & NomExplorer & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'un explorer '" & NomExplorer & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating explorer '" & NomExplorer & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
		

	Retour_CMD = "IUG:EXPLORER_NOM=" & NomExplorer
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' LISTBOX/
' Commande pour creer un explorateur de fichiers
Sub _CCP_CMD__.Cmd_Listbox() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" listbox/                  Creer une nouvelle instance d'une listbox", _
		             " listbox/                  Create new listbox instance.")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Listbox'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer un listbox dans un No de handle d'une fenetre existante"
			Mess_Aide &= CRLF & "    exemple avec 12345"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Obtenir le nom de l'item selectionne"
			Mess_Aide &= CRLF & "   listbox/ /selected_name my_listbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Obtenir l'index de l'item selectionne"
			Mess_Aide &= CRLF & "   listbox/ /selected_index my_listbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   listbox/ my_listbox"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.Texte				= " & CHR(34) & "Item1;Item2" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parametres			= " & CHR(34) & "" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.TX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.TY 				= " & CHR(34) & "80" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurTexte	 	= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.CouleurFond		= " & CHR(34) & "255,255,255" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\dossier\background.png" & CHR(34)
			Mess_Aide &= CRLF & "        Creer/"
			Mess_Aide &= CRLF & "   Fin/ listbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : Imagebox/ , fenetre/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Listbox'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create listbox instance in existing window handle (eg:12345)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Getting selected item name"
			Mess_Aide &= CRLF & "   listbox/ /selected_name My_listbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Getting selected item index"
			Mess_Aide &= CRLF & "   listbox/ /selected_index My_listbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   listbox/ my_listbox"
			Mess_Aide &= CRLF & "   		.handle				= " & CHR(34) & "12345" & CHR(34)
			Mess_Aide &= CRLF & "   		.text				= " & CHR(34) & "item 1;item2" & CHR(34)
			Mess_Aide &= CRLF & "   		.PX 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.PY 				= " & CHR(34) & "10" & CHR(34)
			Mess_Aide &= CRLF & "   		.SX 				= " & CHR(34) & "100" & CHR(34)
			Mess_Aide &= CRLF & "   		.SY 				= " & CHR(34) & "80" & CHR(34)
			Mess_Aide &= CRLF & "   		.Parameters 		= " & CHR(34) & "" & CHR(34)
			Mess_Aide &= CRLF & "   		.TextColor 			= " & CHR(34) & "000,000,000" & CHR(34)
			Mess_Aide &= CRLF & "   		.BackColor			= " & CHR(34) & "220,220,220" & CHR(34)
			Mess_Aide &= CRLF & "   		.Image				= " & CHR(34) & "C:\folder\background.png" & CHR(34)
			Mess_Aide &= CRLF & "        Create/"
			Mess_Aide &= CRLF & "   End/ listbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , window/ , textblock/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Enlever les espaces et mettre tout en majuscules
	Dim NomListbox as string = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF INSTR(UCASE(NomListbox), "/SELECTED_INDEX") > 0 Then
		NomListbox = ucase(MID(NomListbox, INSTR(UCASE(NomListbox), "/SELECTED_INDEX") + 16))
		
		for INDEX_listbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_LISTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(INDEX_listbox).Identification_Objet.Nom) = NomListbox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_listbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_listbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_listbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 

					' Afficher l'index de l'item
					DEBUG(str(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(INDEX_listbox).SELECTIONNE_index - 1), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit for

				end if
			End if
		Next INDEX_listbox
	Elseif INSTR(UCASE(NomListbox), "/SELECTED_NAME") > 0 Then
		NomListbox = ucase(MID(NomListbox, INSTR(UCASE(NomListbox), "/SELECTED_NAME") + 15))
		
		for INDEX_listbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_LISTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(INDEX_listbox).Identification_Objet.Nom) = NomListbox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_listbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_listbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_listbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 

					' Afficher le nom de l'item
					DEBUG(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(INDEX_listbox).SELECTIONNE_str, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit for

				end if
			End if
		Next INDEX_listbox

	elseif INSTR(UCASE(NomListbox), "/MODIF") > 0 Then
		NomListbox = MID(NomListbox, INSTR(UCASE(NomListbox), "/MODIF") + 7) & "~MODIF#"

		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Mode edition d'un listbox '" & NomListbox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Listbox edition mode '" & NomListbox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'un listbox '" & NomListbox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating listbox '" & NomListbox & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
		

	Retour_CMD = "IUG:LISTBOX_NOM=" & NomListbox
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' ACTUALISER/  REFRESH/
' Commande pour rafraichir un objet ou une fenetre
Sub _CCP_CMD__.Cmd_Actualiser() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" actualiser/                Actualise un objet, une fenetre graphique ou l'arriere plan", _
		             " refresh/                   Refresh an GUI object, window or background")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Actualiser'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'actualiser graphiquement un objet contenu dans une fenetre"
			Mess_Aide &= CRLF & "    ou bien la fenetre elle meme avec tous ses objets, ou l'arriere plan de l'interface."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Cette commande est utile dans le cas d'une modification mineure sur un objet"
			Mess_Aide &= CRLF & "    ou l'arriere plan graphique. Ou bien pour combler d'eventuels problemes."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :" 
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser une fenetre via son nom de propriete"
			Mess_Aide &= CRLF & "     actualiser/ ma_fenetre"
			Mess_Aide &= CRLF & "   ou via son numero de handle"
			Mess_Aide &= CRLF & "'    actualiser/ /handle 01234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser un objet graphique via son nom."
			Mess_Aide &= CRLF & "     /!\ Seulement si la commande se trouve dans le meme TID/PID"
			Mess_Aide &= CRLF & "     actualiser/ Mon_textebox"
			Mess_Aide &= CRLF & "   Sinon, il faut actualiser l'objet depuis son numero d'handle"
			Mess_Aide &= CRLF & "     actualiser/ /handle 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser TOUTES les fenetres"
			Mess_Aide &= CRLF & "     actualiser/ /fenetre"
			Mess_Aide &= CRLF & "   ou"
			Mess_Aide &= CRLF & "     actualiser/ /fenetres"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser uniquement les fenetres NON FOCUS (En arriere plan)"
			Mess_Aide &= CRLF & "     actualiser/ /fenetre /nonfocus "
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser uniquement la fenetre FOCUS (Au premier plan)"
			Mess_Aide &= CRLF & "     actualiser/ /fenetre /focus"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser l'image de fond"
			Mess_Aide &= CRLF & "     actualiser/ /image"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Actualiser absolument tout!"
			Mess_Aide &= CRLF & "     actualiser/ /tout"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : fermer/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Refresh'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to refresh graphically an object in a window, or window, or"
			Mess_Aide &= CRLF & "    background interface"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   This command is useful in the case monor modification on gui object"
			Mess_Aide &= CRLF & "    or graphic background. Or .. patch eventual problem."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :" 
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh window from property name"
			Mess_Aide &= CRLF & "     refresh/ my_window"
			Mess_Aide &= CRLF & "   or from his handle number"
			Mess_Aide &= CRLF & "'    refresh/ /handle 01234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh graphic object from his name"
			Mess_Aide &= CRLF & "     /!\ Seulement si la commande se trouve dans le meme TID/PID"
			Mess_Aide &= CRLF & "     refresh/ My_Textbox"
			Mess_Aide &= CRLF & "   Otherwise, you must to use his handle number."
			Mess_Aide &= CRLF & "     refresh/ /handle 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh ALL windows"
			Mess_Aide &= CRLF & "     refresh/ /window"
			Mess_Aide &= CRLF & "   or"
			Mess_Aide &= CRLF & "     refresh/ /windows"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh only NO FOCUS windows (in the background)"
			Mess_Aide &= CRLF & "     refresh/ /window /nofocus "
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh only FOCUS windows (in foreground)"
			Mess_Aide &= CRLF & "     refresh/ /window /focus"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh background image (wallpaper)"
			Mess_Aide &= CRLF & "     refresh/ /image"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Refresh ALL !"
			Mess_Aide &= CRLF & "     refresh/ /all"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : close/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	Dim TypeOjetNOM		as String
	Dim Numero_INDEX	as integer = 0
	Dim TypeObjet		as integer = 0
	DIM Numero_Handle 	as integer = 0

	
	Dim PosNUMhandle as integer = instr(UCASE(Param), "/HANDLE") ' Handle
	Dim PosFenetre as integer = instr(UCASE(Param), "/FENETRE") ' Fenetres
	Dim PosWindow as integer = instr(UCASE(Param), "/WINDOW") ' Fenetres
	Dim PosFocus as integer = instr(UCASE(Param), "/FOCUS") ' Fenetre focus
	Dim PosNonFocus as integer = instr(UCASE(Param), "/NONFOCUS") ' Fenetres non focus
	Dim PosNoFocus as integer = instr(UCASE(Param), "/NOFOCUS") ' Fenetres non focus
	Dim PosImage as integer = instr(UCASE(Param), "/IMAGE") ' Wallpaper
	Dim PosTOUT as integer = instr(UCASE(Param), "/TOUT") ' TOUT
	Dim PosALL as integer = instr(UCASE(Param), "/ALL") ' TOUT
	
	if PosFenetre > 0 OR PosWindow > 0 Then
		if PosFocus > 0 Then ' Actualiser uniquement la fenetre focus
			' Recuperer l'index de la fenetre focus actuel
			Numero_INDEX = CPCDOS_INSTANCE.SCI_INSTANCE.Fenetre_FOCUS(0)
			TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre
			
		elseif PosNonFocus > 0 OR PosNoFocus Then
			' Actualiser tout sauf celui focus
			Numero_INDEX =  CPCDOS_INSTANCE.SCI_INSTANCE.Fenetre_FOCUS(0) 
			TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TOUT
			
		Else
			' Actualiser toutes les fenetres
			
			Numero_INDEX = 99999
			TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre
		End if
	ElseIF PosImage > 0 Then 
		' Actualiser l'arriere plan
		
		Numero_INDEX = 99999
		TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Wallpaper
	
	ElseIF PosTOUT > 0 OR PosALL > 0 Then 
		' Actualiser absolument Tout
		
		Numero_INDEX = 99999
		TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TOUT


	' ===== Numero Handle =====
	ElseIF PosNumHandle > 0 Then ' Numero de handle
		IF Instr(Ucase(Param), "0X") > 0 Then
			' Nombre hexadecimal
			Numero_Handle = Val("&h" & MID(Param, PosNumHandle + 8))
		else
			' Nombre decimal
			Numero_Handle = Val(MID(Param, PosNumHandle + 8))
		End if
	End if
	

	If Numero_Handle > 0 Then
		' Supprimer l'objet correspondant au handle
		
		TypeObjet = 0
		
		' Chercher les fenetres
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_FENETRE
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet.Handle = Numero_Handle Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		
		if TypeObjet = 0 Then
		
			' Chercher les boutons
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_BOUTON
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les picturebox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PICTUREBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PICTUREBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les textbloc
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBLOCK
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBLOCK
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les TextBox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les checkbox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_CHECKBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CHECKBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les Progressbar
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PROGRESSBAR
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PROGRESSBAR
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		End if
		
		
		if TypeObjet = 0 Then
		
			' Chercher les Explorer
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_EXPLORER
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if

		if TypeObjet = 0 Then
		
			' Chercher les listbox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_Listbox
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Listbox
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
	
	Else

		IF NOT Param = "" Then
			Dim Trouve as boolean = false

			' Si les parametres ont quelque chose on cherche par le nom
			
			' Nettoyer
			Param = Ucase(RTRIM(RTRIM(LTRIM(LTRIM(Param, chr(09))), chr(09))))
			
			' Chercher les fenetres
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_FENETRE
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet.Nom = Param Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre
					
					' Et son numero d'index
					Numero_INDEX = boucle

					Trouve = true

					
					exit for
				End if
			Next boucle
			
		
		
			if Trouve = false Then
				' Chercher les boutons
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_BOUTON
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if Trouve = false Then
				' Chercher les picturebox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PICTUREBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PICTUREBOX
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if Trouve = false Then
				' Chercher les textbloc
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBLOCK
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBLOCK
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if Trouve = false Then
				' Chercher les TextBox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBOX
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if Trouve = false Then
				' Chercher les checkbox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_CHECKBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CHECKBOX
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if Trouve = false Then
				' Chercher les Progressbar
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PROGRESSBAR
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PROGRESSBAR
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
			
			if Trouve = false Then
				' Chercher les explorer
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_EXPLORER
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if

			if Trouve = false Then
				' Chercher les listbox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_LISTBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Listbox
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if

		Else
		
			' L'utilisateur n'a rien indique
			Message_erreur = ERRAVT("AVT_078", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] AVT_078 : " & Message_erreur & ". Veuillez indiquer un nom ou un parametre.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] AVT_078 : " & Message_erreur & ". Please put name or parameter.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
			exit sub
		End if
	End if
	
	' Si on a trouve quelque chose
	if Numero_INDEX > 0 Then


		IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE Then

			If TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TOUT Then
				' Si l'interface graphique est executee


				IF Numero_INDEX = 99999 Then
					' Actualiser absolument TOUT !
					Flip 3, 2 ' + Ajouter desktop background si possible

					CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, 0)
					
				Else
					' Actualiser TOUT SAUF UNE fenetre
					CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(2, Numero_INDEX)
				End if
			
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.WALLPAPER Then
				' Actualiser l'arriere plan
				CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(3, 0)
				
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre Then
				' Si l'interface graphique est executee
				IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE Then
				
				
					IF Numero_INDEX = 99999 Then
						' Actualiser TOUTES les fenetres
						
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[CpcdosC+] Actualisation graphique de toutes les fenetres ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							Else
								DEBUG("[CpcdosC+] Refreshing all graphic window ...'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							End if
						End if

						CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, Numero_INDEX)
					Else
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[CpcdosC+] Actualisation graphique de la fenetre '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							Else
								DEBUG("[CpcdosC+] Refreshing window graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							End if
						End if
						
						' Actualiser une fenetre
						CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, Numero_INDEX)
					End if
				End if
				
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique du bouton '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing button graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_Bouton(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)

			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PictureBox Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique de l'imagebox '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing picturebox graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_Picturebox(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)
				
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TextBlock Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique du textbloc '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing textbloc graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_TextBlock(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)
			
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TextBox Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique du textebox '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing textbox graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_TextBox(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)
			
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.ProgressBar Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique de la barre de progression '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing progressbar graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_ProgressBar(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)
			
			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CheckBox Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique du checkbox '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing checkbox graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_CheckBox(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)

			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique du explorer '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing explorer graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_Explorer(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)

			ElseIf TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.ListBox Then
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Actualisation graphique du listbox '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Refreshing listbox graphic '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Nom & "' [OSID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.OS_id & " PID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.PID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Proc_PARENT & "' TID:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.TID_PARENT & " '" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Thread_PARENT & " HANDLE:" & CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Handle & " INDEX:" & Numero_INDEX & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				' Actualiser l'objet avec son index et la fenetre dont le numero d'index est dans ses proprietes
				CPCDOS_INSTANCE.SCI_INSTANCE.Creer_Listbox(Numero_INDEX, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(Numero_INDEX).Identification_Objet.Index_FNT_PARENT)
			End if
			
		End if
	Else
		' Si on n'a pas trouve quelque chose
		Message_erreur = ERRAVT("AVT_077", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_077 : " & Message_erreur & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_077 : " & Message_erreur & ". ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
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
' FERMER/  CLOSE/
' Commande de fermeture d'un processus
Sub _CCP_CMD__.Cmd_Fermer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" fermer/                    Fermer un processus thread ou un objet", _
		             " close/                     Kill a process, thread or an object")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de fermer un ou plusieurs processuss sp�cifi�s par son nom ou par son PID"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Fermeture basique. Ferme tous les processus ayant le meme nom"
			Mess_Aide &= CRLF & "    Fermer/ MA_FENETRE"
			Mess_Aide &= CRLF & "    Fermer/ APP1"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Fermeture du processus par numero PID"
			Mess_Aide &= CRLF & "    Fermer/ /PID 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Femeture par le handle�"
			Mess_Aide &= CRLF & "    Fermer/ /handle 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Fermeture du processus/handle par CleID"
			Mess_Aide &= CRLF & "    FERMER/ /CleID 123456789"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : exe/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to kill one or many process specified by his name or by his PID"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Simple killing. Close all processus with the same name"
			Mess_Aide &= CRLF & "    Close/ MY_WINDOW"
			Mess_Aide &= CRLF & "    Close/ APP1"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Killing process by PID number"
			Mess_Aide &= CRLF & "    Close/ /PID 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Killing by handle number"
			Mess_Aide &= CRLF & "    Close/ /handle 1234"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Killing process/handle by KeyID"
			Mess_Aide &= CRLF & "    Close/ /KeyID 123456789"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : exe/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	Dim TypeOjetNOM		as String
	Dim Numero_INDEX	as integer = 0
	Dim TypeObjet		as integer = 0
	DIM Numero_KeyID 	as Double = 0
	DIM Numero_PID 		as integer = 0
	DIM Numero_TID 		as integer = 0
	DIM Numero_Handle 	as integer = 0
	
	Dim PosNUMcle	as integer = instr(UCASE(Param), "/CLEID") ' CleID (Decimal ou 0x hexa)
	Dim PosNUMKey	as integer = instr(UCASE(Param), "/KEYID") ' CleID (Decimal ou 0x hexa)
	Dim PosNUMCleB	as integer = instr(UCASE(Param), "/CLEIDB") ' CleID (Binaire)
	Dim PosNUMKeyB	as integer = instr(UCASE(Param), "/KEYIDB") ' CleID (Binaire)
	
	Dim PosNUMPid 	as integer = instr(UCASE(Param), "/PID") ' Procesus (Decimal ou 0x hexa)
	
	Dim PosNumTID 	as integer = instr(UCASE(Param), "/TID") ' Thread (Decimal ou 0x hexa)
	
	Dim PosNUMhandle as integer = instr(UCASE(Param), "/HANDLE") ' Handle
	
	' ===== Numero CleID =====
	IF PosNUMCle > 0 Then ' Numero de CleID
		Numero_KeyID = Val(MID(Param, PosNUMcle + 6))
		
	ElseIF PosNUMCle > 0 Then ' Numero de KeyID
		Numero_KeyID = Val(MID(Param, PosNUMcle + 6))
		
	ElseIF PosNUMCleB > 0 Then ' Numero de CleID binaire
		Numero_KeyID = Val(MID(Param, PosNUMCleB + 7))
		
	ElseIF PosNUMKeyB > 0 Then ' Numero de KeyID binaire
		Numero_KeyID = Val(MID(Param, PosNUMKeyB + 7))
	End if
	
	' ===== Numero Processus  =====
	IF PosNUMPid > 0 Then ' Numero de Processus
		IF Instr(Ucase(Param), "0X") > 0 Then
			' Nombre hexadecimal
			Numero_PID = Val("&h" & MID(Param, PosNUMPid + 5))
		else
			' Nombre decimal
			Numero_PID = Val(MID(Param, PosNUMPid + 5))
		End if
	End if
	
	' ===== Numero Thread =====
	IF PosNumTID > 0 Then ' Numero de Thread
		IF Instr(Ucase(Param), "0X") > 0 Then
			' Nombre hexadecimal
			Numero_TID = Val("&h" & MID(Param, PosNumTID + 5))
		else
			' Nombre decimal
			Numero_TID = Val(MID(Param, PosNumTID + 5))
		End if
	End if
		
	' ===== Numero Handle =====
	IF PosNumHandle > 0 Then ' Numero de handle
		IF Instr(Ucase(Param), "0X") > 0 Then
			' Nombre hexadecimal
			Numero_Handle = Val("&h" & MID(Param, PosNumHandle + 8))
		else
			' Nombre decimal
			Numero_Handle = Val(MID(Param, PosNumHandle + 8))
		End if
	End if
		
	' === On recupere le numero d'index et le type d'objet/instance ===
	IF Numero_KeyID > 0 Then
	
		' Chercher les fenetres
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_FENETRE
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre

				' Si cest un desktop
				if CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = boucle Then
					CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = 0
				End if

				' Si c'est une taskbar
				if CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = boucle Then
					CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = 0
				end if

				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		' Chercher les boutons
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_BOUTON
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		' Chercher les picturebox
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PICTUREBOX
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PICTUREBOX
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		' Chercher les textbloc
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBLOCK
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBLOCK
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		

		' Chercher les TextBox
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBOX
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		' Chercher les checkbox
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_CHECKBOX
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CHECKBOX
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		' Chercher les Progressbar
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PROGRESSBAR
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PROGRESSBAR
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		' Chercher les explorer
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_EXPLORER
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle

		' Chercher les listbox
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_LISTBOX
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet._CLE_ = Numero_KeyID Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.ListBox
				
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
	ElseIf Numero_PID > 0 Then
		' Supprimer un processus (Et tout ses threads)
		
		Dim NomPID as String = CPCDOS_INSTANCE.get_Nom_Processus(Numero_PID)

		' Detecter la presence d'objets graphiques
		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Recherche et suppression des objets graphiques (si present) ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Search and deleting graphic objects (If present) ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		End if
		
		scope
			Dim NombreObjetSuppreime as integer = 0
			' Chercher les fenetres
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_FENETRE - 1 ' correction : Ajout du "-1" le 08/03/2019
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet.PID_PARENT = Numero_PID Then ' UN BUG ICI
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre
					
					' Si cest un desktop
					if CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = boucle Then
						CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = 0
					End if

					' Si c'est une taskbar
					if CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = boucle Then
						CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = 0
					end if

					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
				End if
			Next boucle
			
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI___OBJS - 1 ' correction : Ajout du "-1" le 08/03/2019
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)

				End if
			
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PICTUREBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
				End if
			
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBLOCK
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
				End if
				
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
				End if
				
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CheckBox
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
				End if
				
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.ProgressBar
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
				End if
				
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)

				End if

				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet.PID_PARENT > 0 AND CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet.PID_PARENT = Numero_PID Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.ListBox
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					NombreObjetSuppreime = NombreObjetSuppreime + 1
					
					' Supprimer l'objet concerne
					CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)

				End if
				
			Next boucle
			
			
			
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				If NombreObjetSuppreime > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Suppression de " & NombreObjetSuppreime & "  terminee", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Deleting " & NombreObjetSuppreime & " terminated", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				Else
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Aucun objets graphiques associes", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] No graphic object associed", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				End if
			End if
		
			If NombreObjetSuppreime > 0 Then
				' Si l'interface graphique est executee
				IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE Then
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Actualisation graphique", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Graphic actualisation", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					End if
					' Et actualiser l'interface graphique
					CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, 0)
				End if
			End if
		
		End scope
		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Demande d'arret du processus " & NomPID & " (PID:" & Numero_PID & ") et de ses threads associes ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Asking killing process " & NomPID & " (PID:" & Numero_PID & ") and his associed threads ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		End if
		
		CPCDOS_INSTANCE.Fermer_processus(Numero_PID)
		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Arret du processus " & NomPID & " (PID:" & Numero_PID & ") Envoye !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Killing process " & NomPID & " (PID:" & Numero_PID & ") Sent!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		End if
		
		exit sub
		
	ElseIf Numero_TID > 0 Then 
		' supprimer un thread
		
		Dim NomTID as String = CPCDOS_INSTANCE.get_Nom_Thread(Numero_TID)
		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Demande d'arret du thread '" & NomTiD & "' (PID:" & Auth_PID & " TID:" & Numero_TID & ") et de ses threads associes ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Asking killing thread '" & NomTiD & "' (PID:" & Auth_PID & "TID:" & Numero_TID & ") and his associed threads) ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		End if
		' On ne pourra supprimer le thread UNIQUEMENT du processus
		'  l'appelant ahah (Petite securite)
		CPCDOS_INSTANCE.Fermer_thread(Auth_PID, Numero_TID, false)
		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Demande d'arret du thread " & NomTID & " (PID:" & Auth_PID & " TID:" & Numero_TID & ") et de ses threads associes Envoye !", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Asking killing thread " & NomTID & " (PID:" & Auth_PID & " TID:" & Numero_TID & ") and his associed threads) Sent!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		End if
		
		exit sub
	
	ElseIf Numero_Handle > 0 Then
		' Supprimer l'objet correspondant au handle
		
		TypeObjet = 0
		
		' Chercher les fenetres
		For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_FENETRE
			if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet.Handle = Numero_Handle Then
			
				' Indiquer que c'est une fenetre qu'on veut supprimer
				TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre

				' Si c'est une fen�tre desktop, on delete!
				if CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = boucle Then
					CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = 0
				End if

				' Si c'est une taskbar
				if CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = boucle Then
					CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = 0
				end if
			
				' Et son numero d'index
				Numero_INDEX = boucle
				
				exit for
			End if
		Next boucle
		
		
		if TypeObjet = 0 Then
		
			' Chercher les boutons
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_BOUTON
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les picturebox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PICTUREBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PICTUREBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les textbloc
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBLOCK
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBLOCK
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les TextBox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les checkbox
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_CHECKBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CHECKBOX
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		End if
		
		
		if TypeObjet = 0 Then
			' Chercher les Progressbar
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PROGRESSBAR
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PROGRESSBAR
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		End if
		
		if TypeObjet = 0 Then
		
			' Chercher les boutons
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_EXPLORER
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if

		if TypeObjet = 0 Then
		
			' Chercher les boutons
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_LISTBOX
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet.Handle = Numero_Handle Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Listbox
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
		
		End if
		
	
	Else
		IF NOT Param = "" Then
			
			TypeObjet = 0
			' Si les parametres ont quelque chose on cherche par le nom
			
			' Nettoyer
			Param = Ucase(RTRIM(RTRIM(LTRIM(LTRIM(Param, chr(09))), chr(09))))
			
			' Chercher les fenetres
			For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_FENETRE
				if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(boucle).Identification_Objet.Nom = Param Then
				
					' Indiquer que c'est une fenetre qu'on veut supprimer
					TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Fenetre

					' Si c'est une fen�tre desktop, on delete!
					if CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = boucle Then
						CPCDOS_INSTANCE.SCI_INSTANCE.DESKTOPMODE_Index_Fenetre = 0
					End if

					' Si c'est une taskbar
					if CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = boucle Then
					 	CPCDOS_INSTANCE.SCI_INSTANCE.TaskBar_List_win = 0
					end if
					
					' Et son numero d'index
					Numero_INDEX = boucle
					
					exit for
				End if
			Next boucle
			
		
		
			if TypeObjet = 0 Then
				' Chercher les boutons
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_BOUTON
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__BOUTON(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Bouton
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if TypeObjet = 0 Then
				' Chercher les picturebox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PICTUREBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PICTUREBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PICTUREBOX
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if TypeObjet = 0 Then
				' Chercher les textbloc
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBLOCK
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBLOCK(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBLOCK
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if TypeObjet = 0 Then
				' Chercher les TextBox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.TEXTBOX
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if TypeObjet = 0 Then
				' Chercher les checkbox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_CHECKBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__CHECKBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.CHECKBOX
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		
		
			if TypeObjet = 0 Then
				' Chercher les Progressbar
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_PROGRESSBAR
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__PROGRESSBAR(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PROGRESSBAR
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
			
			if TypeObjet = 0 Then
				' Chercher les explorer
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_EXPLORER
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__EXPLORER(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Explorer
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if

			if TypeObjet = 0 Then
				' Chercher les listbox
				For boucle as integer = 1 to CPCDOS_INSTANCE._MAX_GUI_LISTBOX
					if CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__LISTBOX(boucle).Identification_Objet.Nom = Param Then
					
						' Indiquer que c'est une fenetre qu'on veut supprimer
						TypeObjet = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.Listbox
						
						' Et son numero d'index
						Numero_INDEX = boucle
						
						exit for
					End if
				Next boucle
			End if
		Else
		
			' L'utilisateur n'a rien indique
			Message_erreur = ERRAVT("AVT_078", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] AVT_078 : " & Message_erreur & ". Veuillez indiquer un nom ou un parametre.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] AVT_078 : " & Message_erreur & ". Please put name or parameter.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
			exit sub
		End if
	End if
	
	' Si on a trouve quelque chose
	if Numero_INDEX > 0 Then
	
	
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Suppression ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Deleting  ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		End if
		
		' Supprimer l'objet concerne
		CPCDOS_INSTANCE.SCI_INSTANCE.CPC__GUI_SUPPRIMER_obj(TypeObjet, Numero_INDEX)
		
		' Si l'interface graphique est executee
		IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE Then
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Actualisation graphique ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Graphic actualisation", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			End if
			' Et actualiser l'interface graphique
			CPCDOS_INSTANCE.SCI_INSTANCE.ActualiserGUI(0, 0)
		End if
	
	Else
		' Si on n'a pas trouve quelque chose
		Message_erreur = ERRAVT("AVT_077", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_077 : " & Message_erreur & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_077 : " & Message_erreur & ". ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	End if
'--------------------------- Fermer_Processus_par_PID(NumPID_2) --------------------------------------------
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

