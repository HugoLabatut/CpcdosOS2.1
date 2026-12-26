' Commandes CpcdosC+ : Console et messages
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Console et messages

' ===============================================================
' AIDE/  HELP/
' Commande d'aide permettant d'afficher l'aide d'une commande
Sub _CCP_CMD__.Cmd_Aide() : On local Error Goto Intercept_Error
	Dim Mess_Debug 	as String
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	
	' ====================================================================
	
	Mess_Debug	= ""
	IF Param = "" then
		AfficherAide = 1 ' Lister
	else
		IF Param = " " then
			AfficherAide = 1 ' Lister
		ELSE
			AfficherAide = 2 ' Aide de la commande
			Commande = Ltrim(Ltrim(Rtrim(Rtrim(Rtrim(Rtrim(Param), chr(10)), chr(13)), chr(09))), CHR(09))
		END IF
	END IF
	If AfficherAide = 1 Then
		If Instr(UCase(Param_2), "#GUI_TXTBOX:") > 0 Then Aide_Retour = Param_2
	End If
	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
		IF AfficherAide = 1 THEN
			Mess_Debug = "** Liste des commandes disponibles **"
		Else
			Mess_Debug = "** Aide pour la commande " & Commande & " **"
			OnCherche = Commande
		END IF
	ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 then
		IF AfficherAide = 1 THEN
			Mess_Debug = "** Available commands list **"
		Else
			Mess_Debug = "** Help for " & Commande & " command **"
			OnCherche = Commande
		END IF
	END IF
	DEBUG(Mess_Debug, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
	' ====================================================================

	' La suite revient a la commande demandee, ou a toutes
	Fini = 0

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' REM/
' Commentaire
Sub _CCP_CMD__.Cmd_Rem() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" rem/                       Ecrire un commentaire dans le code", _
		             " rem/                       Write a comment in code")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'REMarque'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande n'a aucun effet, vous pouvez mettre autant de conneries"
			Mess_Aide &= CRLF & "   que vous-voulez!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   rem/ La ligne en dessou permet d'effacer l'ecran"
			Mess_Aide &= CRLF & "   ' Ceci fonctionne aussi"
			Mess_Aide &= CRLF & "   // Mais egalement ceci!"
			Mess_Aide &= CRLF & "   cls/"
			Mess_Aide &= CRLF & "   rem/ Bah voila c'est efface!"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'REMark'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command hasn't effect, you can put all!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   rem/ We will clean screen"
			Mess_Aide &= CRLF & "   ' This works also"
			Mess_Aide &= CRLF & "   // But also this!"
			Mess_Aide &= CRLF & "   cls/"
			Mess_Aide &= CRLF & "   txt/ Screen was cleaned"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	' Tester la syntaxe
	testCMD	= SHELLCCP.CCP_Verifier_Syntaxe(Commande, CommPosition)
	IF testCMD > 10 Then exit sub

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' CLS/
' Commande d'effacement de l'ecran
Sub _CCP_CMD__.Cmd_Cls() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" cls/                       Effacer l'�cran console LC", _
		             " cls/                       Clear LC console screen")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'CLear Screen'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'�ffacer l'�cran de la console LC"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   txt/ Ce texte va disparaitre"
			Mess_Aide &= CRLF & "   cls/"
			Mess_Aide &= CRLF & "   txt/ Le texte a disparu"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , couleurf/ , couleurp/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'CLear Screen'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to clear LC console screen"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    LC:[FR] Ligne de Commandes [EN] Commands line (no GUI)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   txt/ This text will be deleted"
			Mess_Aide &= CRLF & "   cls/"
			Mess_Aide &= CRLF & "   txt/ Text has been deleted"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , couleurf/ , couleurp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub

	' ====================================================================
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Effacement de l'ecran", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Cleaning screen", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF
	
	
	DIM Trame_GUI_TXTBOX as String = "#GUI_TXTBOX:" ' Textebox --> Console graphique
	
	' Effacer le textebox si c'est lui qui a fait la demande
	if Instr(Param_2, Trame_GUI_TXTBOX) > 0 Then
		Dim Index_txtbox as integer = Val(Mid(Param_2, Instr(Param_2, Trame_GUI_TXTBOX) + Len(Trame_GUI_TXTBOX)))
		CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Index_txtbox).Texte = ""
		' Reset Terminal_InputStart si mode terminal
		CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Index_txtbox).Terminal_InputStart = 0
		CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(Index_txtbox).PROP_TYPE.UserEdit_Pos = 0
	else
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.Curseur_Affiche = false
		cls 0
	End if
	
	' ====================================================================

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' TXT/
' Commande pour afficher du texte a l'ecran
Sub _CCP_CMD__.Cmd_Txt() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" txt/                       Ecrire du texte", _
		             " txt/                       Write text")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'TeXTe'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'afficher du texte sur la console LC"
			Mess_Aide &= CRLF & "   ou sur une sortie redirig�e " & CHR(34) & "@#Ma_Variable" & CHR(34) & " ou " & CHR(34) & "@$Mon_Fichier.abc" & CHR(34) & CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   txt/ Hello world!"
			Mess_Aide &= CRLF & "   @#Toto txt/ Hello tata!"
			Mess_Aide &= CRLF & "   txt/ %toto%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   txt/ Salut/#R"
			Mess_Aide &= CRLF & "   txt/  Humain /#R"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Sortie :"
			Mess_Aide &= CRLF & "   Hello world!"
			Mess_Aide &= CRLF & "   Salut Humain"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Remarque: Utilisez \#PAUSE a la fin de ligne pour defiler le texte"
			Mess_Aide &= CRLF & "            avec une touche. Et ECHAP pour tout afficher."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : fix/ , couleurf/ , couleurp/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'TeXT'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to display text on LC console"
			Mess_Aide &= CRLF & "   or in an directed ouput " & CHR(34) & "@#Ma_Variable" & CHR(34) & " ou " & CHR(34) & "@$Mon_Fichier.abc" & CHR(34) & CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "    LC:[FR] Ligne de Commandes [EN] Commands line (no GUI)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   txt/ Hello world!"
			Mess_Aide &= CRLF & "   @#Toto txt/ Hello tata!"
			Mess_Aide &= CRLF & "   txt/ %toto%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   txt/ Hi/#R"
			Mess_Aide &= CRLF & "   txt/  Human /#R"
			Mess_Aide &= CRLF & "  Results :"
			Mess_Aide &= CRLF & "   Hello world!"
			Mess_Aide &= CRLF & "   Hello world!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : fix/ , couleurf/ , couleurp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	Dim TXT_CRLF				as Integer
	Dim TXT_Date				as Integer
	Dim TXT_Couleur				as Integer
	
	TXT_CRLF 	= CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF
	TXT_Date 	= CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate
	TXT_Couleur = CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal

	IF Instr(UCASE(Param), "/#ENCRYPT") > 0 Then
		Param = MID(Param, 1, Instr(UCASE(Param), "/#ENCRYPT") - 1) 

		' Encrypt message
		Param = CPCDOS_INSTANCE.encrypt_message(Param)
	End if

	IF Instr(UCASE(Param), "/#R") > 0 Then
		Param = MID(Param, 1, Instr(UCASE(Param), "/#R") - 1) ' /#R pour que le texte reste sur la ligne
		TXT_CRLF = CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF
	End if
	IF Instr(UCASE(Param), "/#DEBUG") > 0 Then
		Param = MID(Param, 1, Instr(UCASE(Param), "/#DEBUG") - 1) ' /#DEBUG pour obtenir les info de debuggage
		TXT_Date = CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate
	End if
	' Recuperer les Parametres

	DEBUG(Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, TXT_Couleur, 0, TXT_CRLF, TXT_Date, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' POS/  LOC/
' Commande de positionnement
Sub _CCP_CMD__.Cmd_Pos() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" pos/                       Positionne ou recupere le curseur console ou GUI", _
		             " loc/                       Locate or get GUI or console cursor")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'POSitionner'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'afficher ou changer de place le curseur console en X / Y"
			Mess_Aide &= CRLF & "    ou votre curseur graphique quand elle est executee."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   pos/ x:10"
			Mess_Aide &= CRLF & "   txt/ Coucou"
			Mess_Aide &= CRLF & "   pos/ y:5"
			Mess_Aide &= CRLF & "   txt/ Coucou"
			Mess_Aide &= CRLF & "   pos/ x:20 y:10"
			Mess_Aide &= CRLF & "   txt/ Hello!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Afficher les valeurs :"
			Mess_Aide &= CRLF & "   pos/"
			Mess_Aide &= CRLF & "   pos/ x"
			Mess_Aide &= CRLF & "   pos/ y"
			Mess_Aide &= CRLF & "   pos/ x y"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , couleurf/ , couleurp/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'LOCate'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow locate your console cursor (x / y)"
			Mess_Aide &= CRLF & "    or your GUI console when it in execution."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   pos/ x:10"
			Mess_Aide &= CRLF & "   txt/ Hello"
			Mess_Aide &= CRLF & "   pos/ y:5"
			Mess_Aide &= CRLF & "   txt/ hello"
			Mess_Aide &= CRLF & "   pos/ x:20 y:10"
			Mess_Aide &= CRLF & "   txt/ Hello!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , couleurf/ , couleurp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================

	Dim PosDEFINIR_X as integer
	Dim PosDEFINIR_Y as integer

	Dim PosOBTENIR_X as integer
	Dim PosOBTENIR_Y as integer

	Dim PosFINAL_X as integer
	Dim PosFINAL_Y as integer
	
	Dim as integer Pos_X, Pos_Y, Scroll_Weel, TypeClic, clip 
	
	if Param = "" Then
		IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
			CPCDOS_INSTANCE.SYSTEME_INSTANCE.cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, Clip)
			
			DEBUG("X:" & Pos_X & " Y:" & Pos_Y, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		else
			DEBUG("X:" & POS(0) & " Y:" & CSRLIN - 1, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		exit sub
	End if
	

	PosDEFINIR_X = instr(UCASE(Param), "X:")
	PosDEFINIR_Y = instr(UCASE(Param), "Y:")

	if PosDEFINIR_X > 0 then ' Si X Present
		if PosDEFINIR_Y > 0 then ' Si Y present
			IF PosDEFINIR_Y > PosDEFINIR_X then ' Si Y > X
				PosFINAL_X = Val(MID(Param, PosDEFINIR_X + 2, Instr(MID(Param, PosDEFINIR_X + 2), " ")-1))
				PosFINAL_Y = Val(MID(Param, PosDEFINIR_Y + 2))
			else ' Si X > Y
				PosFINAL_X = Val(MID(Param, PosDEFINIR_X + 2))
				PosFINAL_Y = Val(MID(Param, PosDEFINIR_Y + 2, Instr(MID(Param, PosDEFINIR_Y + 2), " ")-1))
			end if
		else ' Si Y non present
			PosFINAL_X = Val(MID(Param, PosDEFINIR_X + 2))
		end if
	Elseif PosDEFINIR_Y > 0 then ' Si Y present seulement
		PosFINAL_Y = Val(MID(Param, PosDEFINIR_Y + 2))

	Else' Afficher les positions
		PosDEFINIR_X = instr(UCASE(Param), "X")
		PosDEFINIR_Y = instr(UCASE(Param), "Y")
		if PosDEFINIR_X > 0 Then
			
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, Clip)
				
				DEBUG(str(Pos_X), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			else
				DEBUG(str(POS(0)), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		end if
		if PosDEFINIR_Y > 0 Then
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, Clip)
				
				DEBUG(str(Pos_Y), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			else
				DEBUG(str(CSRLIN), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
		end if
		exit sub
	end if

	if PosFINAL_X > 0 then
		if PosFINAL_Y > 0 Then
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
				SetMouse(PosFINAL_X, PosFINAL_Y)
			else
				locate int(PosFINAL_Y), int(PosFINAL_X)
			End if
		else
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
				SetMouse(PosFINAL_X, Pos_Y)
			else
				locate CSRLIN, int(PosFINAL_X)
			End if
		end if
	else
		if PosFINAL_Y > 0 Then
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
				SetMouse(Pos_X, PosFINAL_Y)
			else
				locate int(PosFINAL_Y), POS(0)
			End if
		else
			IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, Clip)
				
				DEBUG("X:" & Pos_X & " Y:" & Pos_Y, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			else
				DEBUG("X:" & POS(0) & " Y:" & CSRLIN - 1, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
			' Si aucun parametre definir alors on affiche les deux positions sur la meme ligne
			
		end if

	end if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' STOPK/
Sub _CCP_CMD__.Cmd_Stopk() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" stopk/                     Stoppe directement le kernel", _
		             " stopk/                     Stop kernel.")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'stopKernel'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'arreter NET, le kernel ( en urgence )"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'CLear Screen'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to stop Kernel (With urgency)"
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

	' On affiche en mode console
	' CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_Resolution(0)
	SHELLCCP.CpcdosCP_SHELL("SYS/ /DEBUG = 1", _CLE_, NIVEAU_CCP, Param_1, Param_2)
	SHELLCCP.CpcdosCP_SHELL("SYS/ /DEBUG /CPINTICORE = 1", _CLE_, NIVEAU_CCP, Param_1, Param_2)
	SHELLCCP.CpcdosCP_SHELL("SYS/ /ECRAN 0", _CLE_, NIVEAU_CCP, Param_1, Param_2)
	doevents(1000)
	
	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[CpcdosC+] Arret d'urgence du Kernel Cpcdos...!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	Else
		DEBUG("[CpcdosC+] Stopping cpcdos kernel...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End if
	doevents(500000)
	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[Cpcdos] Fermeture des descripteurs de fichiers...!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	Else
		DEBUG("[Cpcdos] Closing file descriptor...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End if
	Reset()
	doevents(2000000)
	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[Cpcdos] OK, BYE!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	Else
		DEBUG("[Cpcdos] OK, BYE!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End if
	doevents(1000000)
	end
'-------------------------------------------------' CPCDOS_INSTANCE.CPintiCore_INSTANCE.Quitter_CPintiCore() -------------------------------------------------
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' COULEURC/  COLORF/
' Commande pour afficher du texte a l'ecran
Sub _CCP_CMD__.Cmd_Couleurc() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" couleurc/                  Changer la couleur des caracteres utf-8 ou accii", _
		             " colorf/                    Change fonts colors utf-8 or ascii")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'CouleurCaracteres'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de changer la couleur des caracteres de la console LC2, LC3 et IUG"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple graphique :"
			Mess_Aide &= CRLF & "   CouleurC/ R:255 V:100 B:010"
			Mess_Aide &= CRLF & "   txt/ Je suis de couleur Orange"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Couleurc/ R:255 V:000 B:000"
			Mess_Aide &= CRLF & "   txt/ Rouge/#R"
			Mess_Aide &= CRLF & "   couleurc/ V:255 R:000 B:000"
			Mess_Aide &= CRLF & "   txt/  Vert/#R"
			Mess_Aide &= CRLF & "   CouleurC/ B:255 R:000 V:000"
			Mess_Aide &= CRLF & "   txt/  Bleu/#R"
			Mess_Aide &= CRLF & "   couleurC/ R:100"
			Mess_Aide &= CRLF & "   txt/  Violet/#R"
			Mess_Aide &= CRLF & "   couleurC/ V:255"
			Mess_Aide &= CRLF & "   txt/  Bleu clair/#R"
			Mess_Aide &= CRLF & "   CouleurC/ B:255"
			Mess_Aide &= CRLF & "   txt/  Blanc/#R"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple console EGA (4 bits) 11 par defaut :"
			Mess_Aide &= CRLF & "   CouleurC/ 10"
			Mess_Aide &= CRLF & "   Txt/ Je suis de couleur Bleue clair"
			Mess_Aide &= CRLF & "   Couleurc/ 15"
			Mess_Aide &= CRLF & "   txt/ Je suis de couleur blanche"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   0:Noir 1:Bleu 2:Vert 3:Cyan 4:Rouge 5:Magenta 6:Brun 7:Gris clair 8:Gris fonce"
			Mess_Aide &= CRLF & "   9:Bleu brillant 10:Vert brillant 11:Cyan brillant 12:Rouge brillant"
			Mess_Aide &= CRLF & "   13:Magenta brillant 14:Jaune 15:Blanc"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , couleurf/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'ColorFont'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to change font color of LC2, LC3 console and IUG(GUI)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Graphic example :"
			Mess_Aide &= CRLF & "   colorf/ R:255 V:100 B:010"
			Mess_Aide &= CRLF & "   txt/ Je suis de couleur Orange"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Colorf/ R:255 V:000 B:000"
			Mess_Aide &= CRLF & "   txt/ Red/#R"
			Mess_Aide &= CRLF & "   colorF/ V:255 R:000 B:000"
			Mess_Aide &= CRLF & "   txt/  Green/#R"
			Mess_Aide &= CRLF & "   colorf/ B:255 R:000 V:000"
			Mess_Aide &= CRLF & "   txt/  Blue/#R"
			Mess_Aide &= CRLF & "   colorf/ R:100"
			Mess_Aide &= CRLF & "   txt/  Purple/#R"
			Mess_Aide &= CRLF & "   colorf/ V:255"
			Mess_Aide &= CRLF & "   txt/  light blue/#R"
			Mess_Aide &= CRLF & "   ColorF/ B:255"
			Mess_Aide &= CRLF & "   txt/  White/#R"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  EGA Console example (4 bits) 11 by default:"
			Mess_Aide &= CRLF & "   colorf/ 10"
			Mess_Aide &= CRLF & "   Txt/ I'm in blue color"
			Mess_Aide &= CRLF & "   colorf/ 15"
			Mess_Aide &= CRLF & "   txt/ I in white color"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   0:Black 1:Blue 2:Green 3:Cyan 4:Red 5:Magenta 6:Brun 7:Ligh gray 8:Black gray"
			Mess_Aide &= CRLF & "   9:Light blue 10:Light green 11:Light cyan 12:Light red 13:Light magenta"
			Mess_Aide &= CRLF & "   14:Yellow 15:White"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , colorb/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	Dim couleurC_R				as Integer
	Dim couleurC_V				as Integer
	Dim couleurC_B				as Integer
	Dim Test_CouleurEGA as String
	Param = UCASE(Param)
	' On recherche les couleurs
	couleurC_R = instr(UCASE(Param), "R:")
	couleurC_V = instr(UCASE(Param), "V:")
	IF couleurC_V < 1 Then couleurC_V = instr(UCASE(Param), "G:")
	couleurC_B = instr(UCASE(Param), "B:")
	' Et on attribue
	IF couleurC_R > 0 Then CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_R = Val(MID(Param, couleurC_R + 2, 3))
	IF couleurC_V > 0 Then CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_V = Val(MID(Param, couleurC_V + 2, 3))
	IF couleurC_B > 0 Then CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_B = Val(MID(Param, couleurC_B + 2, 3))
	
	' Tester si c'est une couleur EGA
	Test_CouleurEGA = MID(LTRIM(RTRIM(LTRIM(Param)), CHR(09)), 1)
	IF NOT Test_CouleurEGA = "" Then
		CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal = Val(Test_CouleurEGA)
	End if
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Couleurs graphiques choisies " & CRLF & " - Rouge " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_R & CRLF & " - Vert " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_V & CRLF & " - Bleu " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_B & CRLF & " - EGA " & CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Selected graphic color " & CRLF & " - Red " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_R & CRLF & " - Green " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_V & CRLF & " - Blue " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_B & CRLF & " - EGA " & CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF
	' Recuperer les Parametres
	'DEBUG(Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' COULEURF/  COLORB/
' Commande pour changer la couleur texte du fond
Sub _CCP_CMD__.Cmd_Couleurf() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" couleurf/                  Changer la couleur arriere plan de la console", _
		             " colorb/                    Change background color")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'CouleurFond'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de changer la couleur de fond de la console LC"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   CouleurC/ R:255 V:100 B:010"
			Mess_Aide &= CRLF & "   txt/ Je suis de couleur Orange"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   couleurf/ R:255 V:000 B:000"
			Mess_Aide &= CRLF & "   txt/ Rouge/#R"
			Mess_Aide &= CRLF & "   couleurf/ V:255 R:000 B:000"
			Mess_Aide &= CRLF & "   txt/  Vert/#R"
			Mess_Aide &= CRLF & "   couleurf/ B:255 R:000 V:000"
			Mess_Aide &= CRLF & "   txt/  Bleu/#R"
			Mess_Aide &= CRLF & "   couleurf/ R:100"
			Mess_Aide &= CRLF & "   txt/  Violet/#R"
			Mess_Aide &= CRLF & "   couleurf/ V:255"
			Mess_Aide &= CRLF & "   txt/  Bleu clair/#R"
			Mess_Aide &= CRLF & "   couleurf/ B:255"
			Mess_Aide &= CRLF & "   txt/  Blanc/#R"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple console EGA (4 bits) 0 par defaut :"
			Mess_Aide &= CRLF & "   couleurF/ 10"
			Mess_Aide &= CRLF & "   Txt/ Je suis de couleur Bleue clair"
			Mess_Aide &= CRLF & "   couleurf/ 4"
			Mess_Aide &= CRLF & "   txt/ Je suis de couleur route"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   0:Noir 1:Bleu 2:Vert 3:Cyan 4:Rouge 5:Magenta 6:Brun 7:Gris clair 8:Gris fonce"
			Mess_Aide &= CRLF & "   9:Bleu brillant 10:Vert brillant 11:Cyan brillant 12:Rouge brillant"
			Mess_Aide &= CRLF & "   13:Magenta brillant 14:Jaune 15:Blanc"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , couleurc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'ColorBackground'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to change background console"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   colorf/ R:255 V:100 B:010"
			Mess_Aide &= CRLF & "   txt/ Je suis de couleur Orange"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   colorb/ R:255 V:000 B:000"
			Mess_Aide &= CRLF & "   txt/ Red/#R"
			Mess_Aide &= CRLF & "   colorb/ V:255 R:000 B:000"
			Mess_Aide &= CRLF & "   txt/  Green/#R"
			Mess_Aide &= CRLF & "   colorb/ B:255 R:000 V:000"
			Mess_Aide &= CRLF & "   txt/  Blue/#R"
			Mess_Aide &= CRLF & "   colorb/ R:100"
			Mess_Aide &= CRLF & "   txt/  Purple/#R"
			Mess_Aide &= CRLF & "   colorb/ V:255"
			Mess_Aide &= CRLF & "   txt/  light blue/#R"
			Mess_Aide &= CRLF & "   colorb/ B:255"
			Mess_Aide &= CRLF & "   txt/  White/#R"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  EGA Console example (4 bits) 0 by default:"
			Mess_Aide &= CRLF & "   colorb/ 10"
			Mess_Aide &= CRLF & "   Txt/ I'm in blue color"
			Mess_Aide &= CRLF & "   colorB/ 4"
			Mess_Aide &= CRLF & "   txt/ I in red color"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   0:Black 1:Blue 2:Green 3:Cyan 4:Red 5:Magenta 6:Brun 7:Ligh gray 8:Black gray"
			Mess_Aide &= CRLF & "   9:Light blue 10:Light green 11:Light cyan 12:Light red 13:Light magenta"
			Mess_Aide &= CRLF & "   14:Yellow 15:White"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , colorf/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	Dim couleurC_R				as Integer
	Dim couleurC_V				as Integer
	Dim couleurC_B				as Integer
	
	Dim Test_CouleurEGA as String
	Param = UCASE(Param)
	' On recherche les couleurs
	couleurC_R = instr(UCASE(Param), "R:")
	couleurC_V = instr(UCASE(Param), "V:")
	IF couleurC_V < 1 Then couleurC_V = instr(UCASE(Param), "G:")
	couleurC_B = instr(UCASE(Param), "B:")
	' Et on attribue
	IF couleurC_R > 0 Then CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurF_R = Val(MID(Param, couleurC_R + 2, 3))
	IF couleurC_V > 0 Then CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurF_V = Val(MID(Param, couleurC_V + 2, 3))
	IF couleurC_B > 0 Then CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurF_B = Val(MID(Param, couleurC_B + 2, 3))
	
	' Tester si c'est une couleur EGA
	Test_CouleurEGA = MID(LTRIM(RTRIM(LTRIM(Param)), CHR(09)), 1)
	IF NOT Test_CouleurEGA = "" Then
		CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_FOND_caractere = Val(Test_CouleurEGA)
	End if
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Couleurs fond console choisies " & CRLF & " - Rouge " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_R & CRLF & " - Vert " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_V & CRLF & " - Bleu " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_B, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Selected console background color " & CRLF & " - Red " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_R & CRLF & " - Green " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_V & CRLF & " - Blue " & CPCDOS_INSTANCE.SCI_INSTANCE.UTF8_INSTANCE.utf8_CouleurP_B, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF
	' Recuperer les Parametres
	'DEBUG(Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' MESSAGE/  MSGBOX/
' Commande affichage d'une boite de dialogue
Sub _CCP_CMD__.Cmd_Message() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" message/                   Affichage une boite de dialogue graphique", _
		             " msgbox/                    Display an graphical message box")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'MeSsaGe'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'afficher une boite de dialogue graphique"
			Mess_Aide &= CRLF & "    pour l'utilisateur. Il en existe 5 types avec 4 modes differents"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Arguments :"
			Mess_Aide &= CRLF & "    /Titre:Titre du message"
			Mess_Aide &= CRLF & "    /Erreur:Numero d'erreur"
			Mess_Aide &= CRLF & "    /Type:Type de message (Oui,Non,Annuler...)"
			Mess_Aide &= CRLF & "    /EVENEMENT:Fichier evenement"
			Mess_Aide &= CRLF & "    /Nom:Nom de la fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Type d'erreur associe a une icone :"
			Mess_Aide &= CRLF & "    - 0 : (Par defaut) Simple message"
			Mess_Aide &= CRLF & "    - 1 : Information"
			Mess_Aide &= CRLF & "    - 2 : Question"
			Mess_Aide &= CRLF & "    - 3 : Avertissement"
			Mess_Aide &= CRLF & "    - 4 : Erreur"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Evenement (Par defaut):"
			Mess_Aide &= CRLF & "     OK_Button_MSGBOX.click()"
			Mess_Aide &= CRLF & "     YES_Button_MSGBOX.click()"
			Mess_Aide &= CRLF & "     NO_Button_MSGBOX.click()"
			Mess_Aide &= CRLF & "     CANCEL_Button_MSGBOX.click()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Type message :"
			Mess_Aide &= CRLF & "    - 0 : (Par defaut) "
			Mess_Aide &= CRLF & "    - 1 : Boutons Oui et Non"
			Mess_Aide &= CRLF & "    - 2 : Boutons Oui, Non et Annuler"
			Mess_Aide &= CRLF & "    - 3 : Bouton OK + TexteBox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Exemple 1 - Affiche un simple message" :
			Mess_Aide &= CRLF & "     Message/ Coucou je suis un msgbox !"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Exemple 2 - Affiche un message avec un titre + Avetissement"
			Mess_Aide &= CRLF & "     Message/ J'aime QUE les frites ! /TITRE:Hello /ERREUR:3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Exemple 3 - Question + Oui/Non + Evenement"
			Mess_Aide &= CRLF & "     Message/ Arreter l'ordi ? /ERREUR:2 /TYPE:1 /EVENEMENT:Fichier.cpc"
			Mess_Aide &= CRLF & "    Des que l'utilisateur va cliquer sur uns des boutons, Cpcdos"
			Mess_Aide &= CRLF & "    va executer la fonction CLIC() correspondant"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'MSGBOX'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fuctionnality :"
			Mess_Aide &= CRLF & "   This command allow to display an message box for user"
			Mess_Aide &= CRLF & "    There are 5 types and 4 modes"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Arguments :"
			Mess_Aide &= CRLF & "    /Title:Title of mesage"
			Mess_Aide &= CRLF & "    /Error:Error type number"
			Mess_Aide &= CRLF & "    /Type:Message type (yes,no,cancel..)"
			Mess_Aide &= CRLF & "    /EVENT:Event file"
			Mess_Aide &= CRLF & "    /Name:Window name"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Error type associated with an icon"
			Mess_Aide &= CRLF & "    - 0 : (By default) Simple message"
			Mess_Aide &= CRLF & "    - 1 : Information"
			Mess_Aide &= CRLF & "    - 2 : Question"
			Mess_Aide &= CRLF & "    - 3 : Caution"
			Mess_Aide &= CRLF & "    - 4 : Error"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Event (By default):"
			Mess_Aide &= CRLF & "     OK_Button_MSGBOX.click()"
			Mess_Aide &= CRLF & "     YES_Button_MSGBOX.click()"
			Mess_Aide &= CRLF & "     NO_Button_MSGBOX.click()"
			Mess_Aide &= CRLF & "     CANCEL_Button_MSGBOX.click()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Message type :"
			Mess_Aide &= CRLF & "    - 0 : (By default) "
			Mess_Aide &= CRLF & "    - 1 : Yes, No buttons"
			Mess_Aide &= CRLF & "    - 2 : BYes, No and Cancel button"
			Mess_Aide &= CRLF & "    - 3 : OK button + Textbox"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Example 1 - Display an simple message"
			Mess_Aide &= CRLF & "     msgbox/ Hello, I'm msgbox !"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Example 2 - Display an message with title + Caution"
			Mess_Aide &= CRLF & "     Msgbox/ I like ONLY bananas ! /TITLE:Hello /ERROR:3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Example 3 - Yes/No question + Event"
			Mess_Aide &= CRLF & "     Msgbox/ shutdown computer ? /ERROR:2 /TYPE:1 /EVENT:File.cpc"
			Mess_Aide &= CRLF & "    When user will click on button, cpcdos will execute"
			Mess_Aide &= CRLF & "    CLIC() function example"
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
	
	' Nettoyer les blancs
	
	Dim as integer FR_Titre, FR_Erreur, FR_Type, FR_EV, FR_Nom
	Dim as String STR_FR_Titre, STR_FR_Erreur, STR_FR_Type, STR_FR_EV, STR_FR_Nom
	
	Dim as integer EN_Titre, EN_Erreur, EN_Type, EN_EV, EN_Nom
	Dim as String STR_EN_Titre, STR_EN_Erreur, STR_EN_Type, STR_EN_EV, STR_EN_Nom
	
	Dim as String  STR_Titre, STR_Erreur, STR_Type, STR_EV, STR_Nom, STR_Message
	
	Dim Suite_msg as Integer
	
	STR_FR_Titre 	= "/TITRE:" 	: STR_EN_Titre 	= "/TITLE:"
	STR_FR_Erreur 	= "/ERREUR:" 	: STR_EN_Erreur = "/ERROR:"
	STR_FR_Type 	= "/TYPE:" 		: STR_EN_Type 	= "/TYPE:"
	STR_FR_EV 		= "/EVENEMENT:" : STR_EN_EV 	= "/EVENT:"
	STR_FR_Nom 		= "/NOM:" 		: STR_EN_Nom 	= "/NAME:"


	Param = Ltrim(Ltrim(Rtrim(Rtrim(Param), chr(09))), chr(09))
	
	Suite_msg = INSTR(Param, " /")
	STR_Message = Mid(Param, 1, Suite_msg - 1)
	
	FR_Titre = Instr(Ucase(Param), 	STR_FR_Titre)
	FR_Erreur = Instr(Ucase(Param), STR_FR_Erreur)
	FR_Type = Instr(Ucase(Param), 	STR_FR_Type)
	FR_EV = Instr(Ucase(Param), 	STR_FR_EV)
	FR_Nom = Instr(Ucase(Param), 	STR_FR_Nom)
	
	EN_Titre = Instr(Ucase(Param), 	STR_EN_Titre)
	EN_Erreur = Instr(Ucase(Param), STR_EN_Erreur)
	EN_Type = Instr(Ucase(Param), 	STR_EN_Type)
	EN_EV = Instr(Ucase(Param), 	STR_EN_EV)
	EN_Nom = Instr(Ucase(Param), 	STR_EN_Nom)
	
	' *****************
	' *** T I T R E ***
	' *****************
	
	IF FR_Titre > 0 Then
		Dim Suite as Integer = INSTR(FR_Titre, Param, " /")
		
		FR_Titre += Len(STR_FR_Titre)
		
		IF Suite > 0 Then
			STR_Titre = MID(Param, FR_Titre, Suite - FR_Titre) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Titre = MID(Param, FR_Titre)
		End if
	ElseIf EN_Titre > 0 Then
		Dim Suite as Integer = INSTR(EN_Titre, Param, " /")
		
		EN_Titre += Len(STR_EN_Titre)
		
		IF Suite > 0 Then
			STR_Titre = MID(Param, EN_Titre, Suite - EN_Titre) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Titre = MID(Param, EN_Titre)
		End if
	End if
	
	' *******************
	' *** E R R E U R ***
	' *******************
	
	IF FR_Erreur > 0 Then
		Dim Suite as Integer = INSTR(FR_Erreur, Param, " /")
		
		FR_Erreur += Len(STR_FR_Erreur)
		
		IF Suite > 0 Then
			STR_Erreur = MID(Param, FR_Erreur, Suite - FR_Erreur) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Erreur = MID(Param, FR_Erreur)
		End if
	ElseIf EN_Erreur > 0 Then
		Dim Suite as Integer = INSTR(EN_Erreur, Param, " /")
		
		EN_Erreur += Len(STR_EN_Erreur)
		
		IF Suite > 0 Then
			STR_Erreur = MID(Param, EN_Erreur, Suite - EN_Erreur) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Erreur = MID(Param, EN_Erreur)
		End if
	End if
	
	' ***************
	' *** T Y P E ***
	' ***************
	
	IF FR_Type > 0 Then
		Dim Suite as Integer = INSTR(FR_Type, Param, " /")
		
		FR_Type += Len(STR_FR_Type)
		
		IF Suite > 0 Then
			STR_Type = MID(Param, FR_Type, Suite - FR_Type) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Type = MID(Param, FR_Type)
		End if
	ElseIf EN_Type > 0 Then
		Dim Suite as Integer = INSTR(EN_Type, Param, " /")
		
		EN_Type += Len(STR_EN_Type)
		
		IF Suite > 0 Then
			STR_Type = MID(Param, EN_Type, Suite - EN_Type) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Type = MID(Param, EN_Type)
		End if
	End if
	
	' *************************
	' *** E V E N E M E N T ***
	' *************************
	
	IF FR_EV > 0 Then
		Dim Suite as Integer = INSTR(FR_EV, Param, " /")
		
		FR_EV += Len(STR_FR_EV)
		
		IF Suite > 0 Then
			STR_EV = MID(Param, FR_EV, Suite - FR_EV) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_EV = MID(Param, FR_EV)
		End if
	ElseIf EN_EV > 0 Then
		Dim Suite as Integer = INSTR(EN_EV, Param, " /")
		
		EN_EV += Len(STR_EN_EV)
		
		IF Suite > 0 Then
			STR_EV = MID(Param, EN_EV, Suite - EN_EV) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_EV = MID(Param, EN_EV)
		End if
	End if
	
	' *************
	' *** N O M ***
	' *************
	
	IF FR_Nom > 0 Then
		Dim Suite as Integer = INSTR(FR_Nom, Param, " /")
		
		FR_Nom += Len(STR_FR_Nom)
		
		IF Suite > 0 Then
			STR_Nom = MID(Param, FR_Nom, Suite - FR_Nom) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Nom = MID(Param, FR_Nom)
		End if
	ElseIf EN_Nom > 0 Then
		Dim Suite as Integer = INSTR(EN_Nom, Param, " /")
		
		EN_Nom += Len(STR_EN_Nom)
		
		IF Suite > 0 Then
			STR_Nom = MID(Param, EN_Nom, Suite - EN_Nom) ' Capturer jusqu'au prochain ' /'
		ELSE
			STR_Nom = MID(Param, EN_Nom)
		End if
	End if
	
	CPCDOS_INSTANCE.SCI_INSTANCE.creer_Msgbox(STR_Nom, STR_Message, STR_Titre, val(STR_Erreur), val(STR_Type), STR_EV, _CLE_)
		
	
	'Scope
		'Dim handle_num 	as Integer
		'Dim Arguments 	as String = STR_Message
		
		' Concatener les arguments selon ce qui a ete ecrit
		'if NOT STR_Titre = "" Then 	Arguments += "," & STR_Titre
		'if NOT STR_Erreur = "" Then Arguments += "," & STR_Erreur
		'if NOT STR_Type = "" Then 	Arguments += "," & STR_Type
		'if NOT STR_EV = "" Then 	Arguments += "," & STR_EV
		'if NOT STR_Nom = "" Then 	Arguments += "," & STR_Nom
		
		

		

		' Pour recuperer le numero de PID si le @# a ete definit
		'if NOT CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour = "" Then
		'	CpcdosCP_SHELL("@#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour & " txt/ /F:Gui.MsgBox(" & Arguments & ")", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		'Else
		'	CpcdosCP_SHELL("txt/ /F:Gui.MsgBox(" & Arguments & ")", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		'End if
		
		
	'End Scope
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

