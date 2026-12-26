' Commandes CpcdosC+ : Variables, fonctions et conditions
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Variables, fonctions et conditions

' ===============================================================
' FIX/  SET/
' Commande pour fixer une variable CpcdosC+
Sub _CCP_CMD__.Cmd_Set() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" fix/                       Cree ou modifie une variable ou de(s) tableau(x)", _
		             " set/                       Create or modify a variable or array(s)")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'FIXer'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer ou modifier une variable ou de(s) tableau(x)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   fix/ Ma_Variable = Johann"
			Mess_Aide &= CRLF & "   txt/ Salut %Ma_variable% !"
			Mess_Aide &= CRLF & "  Supprimer une variable/tableau:"
			Mess_Aide &= CRLF & "   fix/ /S Ma_variable"
			Mess_Aide &= CRLF & "  Poser une question a l'utilisateur:"
			Mess_Aide &= CRLF & "   fix/ /q Ma_Variable"
			Mess_Aide &= CRLF & "  Attendre la pression d'une touche (bloquant) :"
			Mess_Aide &= CRLF & "   fix/ /atouche Ma_Variable"
			Mess_Aide &= CRLF & "  Recuperer le contenu du buffer du clavier (non bloquant)"
			Mess_Aide &= CRLF & "   fix/ /touche Ma_Variable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple tableau :"
			Mess_Aide &= CRLF & "   fix/ Mon_Tableau[0] = Toto"
			Mess_Aide &= CRLF & "   fix/ Mon_Tableau[1] = Tata"
			Mess_Aide &= CRLF & "   fix/ Mon_Tableau[2] = titi"
			Mess_Aide &= CRLF & "   txt/ Contenu du tableau 1:%Mon_Tableau[0]% 2:%Mon_Tableau[1]% 3:%Mon_Tableau[2]% "
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Sortie :"
			Mess_Aide &= CRLF & "   Contenu du tableau 1:Toto 2:Tata 3:titi"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir: Les nom de variables contenant " & CHR(34) & "_, ., -, $, /, \, (, ), [, ], ~, &, #, ^, @" & CHR(34) & " sont autorises"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , ccp/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create a variable or array(s)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Simple exemple :"
			Mess_Aide &= CRLF & "   set/ My_Variable = Johann"
			Mess_Aide &= CRLF & "   txt/ Hi %My_variable% !"
			Mess_Aide &= CRLF & "  Delete variable/array:"
			Mess_Aide &= CRLF & "   set/ /S My_variable"
			Mess_Aide &= CRLF & "  Asking user :"
			Mess_Aide &= CRLF & "   set/ /q My_Variable"
			Mess_Aide &= CRLF & "   Wait key press (Blocking):"
			Mess_Aide &= CRLF & "   set/ /wkey My_Variable"
			Mess_Aide &= CRLF & "   Ckeck keyboard buffer content (no blocking):"
			Mess_Aide &= CRLF & "   set/ /key My_Variable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple tableau :"
			Mess_Aide &= CRLF & "   set/ My_Array[0] = Toto"
			Mess_Aide &= CRLF & "   set/ My_Array[1] = Tata"
			Mess_Aide &= CRLF & "   set/ My_Array[2] = titi"
			Mess_Aide &= CRLF & "   txt/ Array content 1:%My_Array[0]% 2:%My_Array[1]% 3:%My_Array[2]% "
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Results :"
			Mess_Aide &= CRLF & "   Array content 1:Toto 2:Tata 3:titi"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " To know: Variable names contenting " & CHR(34) & "_, ., -, $, /, \, (, ), [, ], ~, &, #, ^, @" & CHR(34) & " are authorized"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , ccp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	
	SCOPE
	' ====================================================================
	
	Dim RapidAdd				as Boolean = false
	Dim PosPP					as Integer = 0
	Dim PosMM					as Integer = 0
	Dim PosEgale 				as Integer = 0 ' 587
	Dim PosSupprimer 			as Integer = 0 ' 571
	Dim PosATouche_EN 			as Integer = 0
	Dim PosTouche_EN 			as Integer = 0
	Dim PosQuestion	 			as Integer = 0
	Dim PosATouche	 			as Integer = 0
	Dim PosTouche	 			as Integer = 0
	
	Dim index 					as integer = 0
	
	Dim Nom_Variable_a_FIXER 	as String
	Dim Donnees_Variables_de_FIX as String
	
	PosEgale = instr(Param, "=")
	
	PosPP = instr(UCASE(Param), "++") ' Ajouter +1 a une variable
	PosMM = instr(UCASE(Param), "--") ' Ajouter -1 a une variable
	if PosPP > 0 OR PosMM > 0 Then RapidAdd = true

	PosQuestion = instr(UCASE(Param), "/Q") ' Poser une question a l'utilisateur
	IF PosQuestion > 0 then
		if instr(UCASE(Param), "/Q ") > 0 Then
			if PosEgale > 0 then ' si = est present
				if PosQuestion < PosEgale then ' et qu'il soit apres le /s
					if instr(UCASE(Param), " /Q ") > PosQuestion then
						Message_erreur = ERRAVT("AVT_056", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					end if
				else
					PosQuestion = 0
				END IF
			END IF
		ELSE
			if PosEgale > 0 then ' si = est present
				if PosQuestion < PosEgale then ' et qu'il soit apres le /s
					Message_erreur = ERRAVT("AVT_049", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit sub
				else
					PosQuestion = 0
				END IF
			END IF
		END IF
	End if
	
	PosATouche = instr(UCASE(Param), "/ATOUCHE") ' Attendre la pression d'une touche
	IF PosATouche > 0 then
		if instr(UCASE(Param), "/ATOUCHE ") > 0 Then
			if PosEgale > 0 then ' si = est present
				if PosATouche < PosEgale then ' et qu'il soit apres le /s
					if instr(UCASE(Param), " /ATOUCHE ") > PosATouche then
						Message_erreur = ERRAVT("AVT_056", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					end if
				else
					PosATouche = 0
				END IF
			END IF
		ELSE
			if PosEgale > 0 then ' si = est present
				if PosATouche < PosEgale then ' et qu'il soit apres le /s
					Message_erreur = ERRAVT("AVT_049", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit sub
				else
					PosATouche = 0
				END IF
			END IF
		END IF
	End if

	PosTouche = instr(UCASE(Param), "/TOUCHE") ' Ckecker le contenu du buffer
	IF PosTouche > 0 then
		if instr(UCASE(Param), "/TOUCHE ") > 0 Then
			if PosEgale > 0 then ' si = est present
				if PosTouche < PosEgale then ' et qu'il soit apres le /TOUCHE
					if instr(UCASE(Param), " /TOUCHE ") > PosTouche then
						Message_erreur = ERRAVT("AVT_056", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					end if
				else
					PosTouche = 0
				END IF
			END IF
		ELSE
			if PosEgale > 0 then ' si = est present
				if PosTouche < PosEgale then ' et qu'il soit apres le /s
					Message_erreur = ERRAVT("AVT_049", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit sub
				else
					PosTouche = 0
				END IF
			END IF
		END IF
	End if
	
	PosATouche_EN = instr(UCASE(Param), "/WKEY") ' Attendre la pression d'une touche
	IF PosATouche_EN > 0 then
		if instr(UCASE(Param), "/WKEY ") > 0 Then
			if PosEgale > 0 then ' si = est present
				if PosATouche_EN < PosEgale then ' et qu'il soit apres le /WKEY
					if instr(UCASE(Param), " /WKEY ") > PosATouche_EN then
						Message_erreur = ERRAVT("AVT_056", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					end if
				else
					PosATouche_EN = 0
				END IF
			END IF
		ELSE
			if PosEgale > 0 then ' si = est present
				if PosATouche_EN < PosEgale then ' et qu'il soit apres le /s
					Message_erreur = ERRAVT("AVT_049", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit sub
				else
					PosATouche_EN = 0
				END IF
			END IF
		END IF
	End if
	
	PosTouche_EN = instr(UCASE(Param), "/KEY") ' Ckecker le contenu du buffer
	IF PosTouche_EN > 0 then
		if instr(UCASE(Param), "/KEY ") > 0 Then
			if PosEgale > 0 then ' si = est present
				if PosTouche_EN < PosEgale then ' et qu'il soit apres le /KEY
					if instr(UCASE(Param), " /KEY ") > PosTouche_EN then
						Message_erreur = ERRAVT("AVT_056", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					end if
				else
					PosTouche_EN = 0
				END IF
			END IF
		ELSE
			if PosEgale > 0 then ' si = est present
				if PosTouche_EN < PosEgale then ' et qu'il soit apres le /s
					Message_erreur = ERRAVT("AVT_049", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit sub
				else
					PosTouche_EN = 0
				END IF
			END IF
		END IF
	End if

	PosSupprimer = instr(UCASE(Param), "/S") ' Supprimer une variable
	IF PosSupprimer > 0 then
		if instr(UCASE(Param), "/S ") > 0 Then
			if PosEgale > 0 then ' si = est present
				if PosSupprimer < PosEgale then ' et qu'il soit apres le /s
					if instr(UCASE(Param), " /S ") > PosSupprimer then
						Message_erreur = ERRAVT("AVT_049", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					end if
				else
					PosSupprimer = 0
				end if
			end if
		ELSE
			if PosEgale > 0 then ' si = est present
				if PosEgale > PosSupprimer then
					Message_erreur = ERRAVT("AVT_049", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					exit sub
				else
					PosSupprimer = 0
				end if
			END IF
		End if
	End if


	' Gerer le probleme de placement du signe '='
	If PosEgale > 0 then
		if instr(Param, "=") > 0 Then
			if instr(Param, "=") > PosEgale then
				Message_erreur = ERRAVT("AVT_048", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			end if
		ELSE
			Message_erreur = ERRAVT("AVT_048", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		END IF
	End if

	' Si l'utilisateur rentre tard le soir d'une soir�e bien arros�e et
	' compl�tement torch� entre une commande du type :
	' fix/ /s mariable = contenu wtf
	if PosEgale > PosSupprimer THEN
		IF PosEgale > 0 then
			IF PosSupprimer > 0 Then
				Message_erreur = ERRAVT("AVT_049", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			End if
		End if
	End if

	if PosEgale > PosQuestion THEN
		IF PosEgale > 0 then
			IF PosQuestion > 0 Then
				Message_erreur = ERRAVT("AVT_048", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			End if
		End if
	End if
	
	if PosEgale > PosTouche THEN
		IF PosEgale > 0 then
			IF PosTouche > 0 Then
				Message_erreur = ERRAVT("AVT_048", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			End if
		End if
	End if
	
	if PosEgale > PosATouche THEN
		IF PosEgale > 0 then
			IF PosATouche > 0 Then
				Message_erreur = ERRAVT("AVT_048", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			End if
		End if
	End if
	
	if PosEgale > PosTouche_EN THEN
		IF PosEgale > 0 then
			IF PosTouche_EN > 0 Then
				Message_erreur = ERRAVT("AVT_048", 0)
				DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				exit sub
			End if
		End if
	End if
	
	' Si variable++ variable--
	if PosEgale < 1 AND PosATouche < 1 AND PosTouche_EN < 1 AND PosQuestion < 1 AND PosSupprimer < 1 Then 
		if RapidAdd = true Then
			Dim VariableCalc as double
			Dim VariableCalc_STR as String
			
			' Il s'agit d'un ++
			If PosPP > 0 Then
				VariableCalc_STR = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, 1, PosPP - 1), CHR(09)))), chr(13)), chr(10))
				if len(VariableCalc_STR) > 0 Then
					VariableCalc = Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(VariableCalc_STR, Niveau_2, _CLE_))
					
					VariableCalc += 1
					
					Retour_CMD = SHELLCCP.CpcdosCP_SHELL("SET/ " & VariableCalc_STR & " = " & VariableCalc, _CLE_, Niveau_2, Param_1, Param_2)
				Else
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
						DEBUG("[CpcdosC+] Impossible d'additionner. " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Unable to add " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
				exit sub
				
			' Il s'agit d'un --
			ElseIf PosMM > 0 Then
				VariableCalc_STR = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, 1, PosMM - 1), CHR(09)))), chr(13)), chr(10))
				if len(VariableCalc_STR) > 0 Then
					VariableCalc = Val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(VariableCalc_STR, Niveau_2, _CLE_))
					
					VariableCalc -= 1
					
					Retour_CMD = SHELLCCP.CpcdosCP_SHELL("SET/ " & VariableCalc_STR & " = " & VariableCalc, _CLE_, Niveau_2, Param_1, Param_2)
				Else
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
						DEBUG("[CpcdosC+] Impossible de soustraire. " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Unable to substract. " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
				End if
				
			End if
		
			exit sub
		Else
			Message_erreur = ERRAVT("AVT_083", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
	End if
	
	IF PosTouche > 0 OR PosTouche_EN > 0 Then
		' Si on veut juste le contenu du buffer
		dim VariableQuestion as string
		Dim KeyBuffer as String
		
		IF PosTouche > 0 Then
			VariableQuestion = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, PosTouche + 8), CHR(09)))), chr(13)), chr(10))
		Elseif PosTouche_EN > 0 Then
			VariableQuestion = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, PosTouche + 5), CHR(09)))), chr(13)), chr(10))
		else
			DEBUG("[CpcdosC+] ERR IND_1.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		
		KeyBuffer = Inkey
		
		if KeyBuffer = "" then KeyBuffer = "\#NULL"
		
		Retour_CMD = SHELLCCP.CpcdosCP_SHELL("SET/ " & VariableQuestion & " = " & KeyBuffer, _CLE_, Niveau_2, Param_1, Param_2)
	
		exit sub
	End if

	if PosQuestion > 0 OR PosATouche > 0 OR PosATouche_EN > 0 then
		' Si un veut une reponse de la part de l'utilisateur
		' Si on est en graphique, un messagebox apparait, si on est en console le message console apparait
		dim VariableQuestion as string
		
	
		' On recupere la variable en supprimant les espace et TABs
		IF PosATouche > 0 Then
			VariableQuestion = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, PosATouche + 9), CHR(09)))), chr(13)), chr(10))
		ElseIf PosATouche_EN > 0 Then
			VariableQuestion = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, PosATouche_EN + 6), CHR(09)))), chr(13)), chr(10))
		Elseif PosQuestion > 0 Then
			VariableQuestion = RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(MID(Param, PosQuestion + 3), CHR(09)))), chr(13)), chr(10))
		else
			DEBUG("[CpcdosC+] ERR IND_2.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
		
		' Faire sorte que quand on est en mode console, si une 2eme application
		' utilise cette commande, elle se met en pause.
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion 			= VariableQuestion
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion_TOCK 		= 0
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion_CLE_ 		= _CLE_
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion_NIVEAU_CCP = NIVEAU_CCP
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion_Param_1 	= Param_1
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion_Param_2 	= Param_2
		
		' Vider le contenu du buffer
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.Buffer_commande = ""
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.Curseur_Pos = 0
		CPCDOS_INSTANCE.CONSOLE_INSTANCE.Saisie_Taille = 0

		scope
		
		
			' Creer une instance de _STRUCT_THREAD_Cpcdos_OSx__, remplir le donnees
			Dim _TID_Console_QUESTION as uinteger
			Dim INSTANCE_STRUCT_THREAD as _STRUCT_THREAD_Cpcdos_OSx__
			' Remplir la structure
			INSTANCE_STRUCT_THREAD.Nom 		= "THREAD__GetTouche"			' Nom du thread
			INSTANCE_STRUCT_THREAD.Fonction = @THREAD__GetTouche			' Adresse memoire
			INSTANCE_STRUCT_THREAD.PROC_ID 	= Auth_PID						' PID du processus parent
			INSTANCE_STRUCT_THREAD.OS_ID	= CPCDOS_INSTANCE.get_id_OS()	' ID de l'OS
			INSTANCE_STRUCT_THREAD.THREAD_ID= Auth_TID
			INSTANCE_STRUCT_THREAD.USER_ID	= CPCDOS_INSTANCE.get_id_Utilisateur()	' ID de l'user
			INSTANCE_STRUCT_THREAD.KERNEL_ID= Auth_Kernel						' ID du kernel
			
			INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_ASSEZ_HAUTE
			INSTANCE_STRUCT_THREAD.handle	= 0								' Argument pour CPinti Core
			INSTANCE_STRUCT_THREAD.ARG_CP	= NULL							' Argument pour CPinti Core
			INSTANCE_STRUCT_THREAD.ARG_1 	= NULL
			INSTANCE_STRUCT_THREAD.ARG_2 	= NULL
			INSTANCE_STRUCT_THREAD.ARG_3	= NULL
			INSTANCE_STRUCT_THREAD.ARG_4	= NULL
			INSTANCE_STRUCT_THREAD.ARG_5 	= NULL
			INSTANCE_STRUCT_THREAD.ARG_6 	= NULL

			
			IF PosQuestion > 0 Then
				INSTANCE_STRUCT_THREAD.ARG_1 	= cast(any ptr, 2)
				INSTANCE_STRUCT_THREAD.Nom = INSTANCE_STRUCT_THREAD.Nom & "_QUESTION"
			ElseIf PosATouche > 0 OR PosATouche_EN > 0 Then
				INSTANCE_STRUCT_THREAD.ARG_1 	= cast(any ptr, 1)
				INSTANCE_STRUCT_THREAD.Nom = INSTANCE_STRUCT_THREAD.Nom & "_KEY"
			End if
			
			INSTANCE_STRUCT_THREAD.ARG_2 	= cast(any ptr, POS) 		' Position curseur X 
			INSTANCE_STRUCT_THREAD.ARG_3 	= cast(any ptr, CSRLIN) 	' Position curseur Y
			
			scope
				' Creer le thread temporaire grace a la structure ci-dessus
				_TID_Console_QUESTION = CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)
				' On bloque le thread tant que FIXQuestion n'est pas null
				while(CPCDOS_INSTANCE.CONSOLE_INSTANCE.FIXQuestion = VariableQuestion)
					doevents(50000)
				Wend
				
				' On ferme le thread qui a permi taper sur la console
				CPCDOS_INSTANCE.Fermer_thread(Auth_PID, _TID_Console_QUESTION, false)
				
			End scope
			
		End scope
		
		exit sub
	End if

	IF PosEgale > 0 then
		Dim PtitSautNomValide as integer
		Dim PremiereParenthese as integer = 0
		Dim DeuxiemeParenthese as integer = 0
		' Si on arrive la, c'est que le placement de '=' est OK! :-)
		' Recuperer le nom de variable
		Nom_Variable_a_FIXER = RTRIM(LTRIM(LTRIM(MID(Param, 1, PosEgale - 1)), CHR(09))) ' Supprimer ESPACES et tabulations
		
		
		' Verifier caractere par caractere s'il respecte le nom de variable type cpcdosc+
		For BoucleChercherValideNomVariable as integer = 1 to 255
			PtitSautNomValide = 0
			IF BoucleChercherValideNomVariable = 35 Then PtitSautNomValide = 1 ' #
			IF BoucleChercherValideNomVariable = 36 Then PtitSautNomValide = 1 ' $
			IF BoucleChercherValideNomVariable = 38 Then PtitSautNomValide = 1 ' &
			IF BoucleChercherValideNomVariable = 40 Then PtitSautNomValide = 1 ' (
			IF BoucleChercherValideNomVariable = 41 Then PtitSautNomValide = 1 ' )
			IF BoucleChercherValideNomVariable >= 45 Then
				IF BoucleChercherValideNomVariable <= 57 Then 
					PtitSautNomValide = 1  ' - . / 0 1 2 3 4 5 6 7 8 9
				End if
			End if
			IF BoucleChercherValideNomVariable >= 64 Then
				IF BoucleChercherValideNomVariable <= 95 Then 
					PtitSautNomValide = 1  ' @, A-Z (majuscule), [, \, ], ^
				End if
			End if
			IF BoucleChercherValideNomVariable >= 97 Then
				IF BoucleChercherValideNomVariable <= 122 Then 
					PtitSautNomValide = 1  ' a-z (minuscules)
				End if
			End if
			IF BoucleChercherValideNomVariable = 126 Then PtitSautNomValide = 1 ' ~
			'								Si 1 seule des 2 parentheses est presente
			IF PtitSautNomValide = 0 then
				IF INSTR(UCASE(Nom_Variable_a_FIXER), " A ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), " TO ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), "..") > 0 Then
				ELSE
					If Instr(Nom_Variable_a_FIXER, chr(BoucleChercherValideNomVariable)) > 0 Then
						Message_erreur = ERRAVT("AVT_048", 0)
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 then
							DEBUG("[CpcdosC+] " & Message_erreur & ". Caractere invalide '" & chr(BoucleChercherValideNomVariable) &"'. Commande:" & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							exit sub
						Else
							DEBUG("[CpcdosC+] " & Message_erreur & ". Invalid character '" & chr(BoucleChercherValideNomVariable) &"' Command:" & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
							exit sub
						End if
					End if
				End if
			End if
		Next BoucleChercherValideNomVariable

		' Si c'est un tableau et ce qui a entre les parentheses n'est pas un chiffres
		'  mais une varaible, alors on remplace ce nom de variable par son contenu
		PremiereParenthese = INSTR(Nom_Variable_a_FIXER, "[")
		
		IF PremiereParenthese > 0 Then
			DeuxiemeParenthese = INSTR(Nom_Variable_a_FIXER, "]")
			' Si la premi�re parenthese '[' est bien avant la deuxieme ']'
			if PremiereParenthese >= DeuxiemeParenthese Then 
				Message_erreur = ERRAVT("AVT_073", 0)
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[AVT_073]:" & Message_erreur & " votre nom de variable '" & Nom_Variable_a_FIXER & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[AVT_073]:" & Message_erreur & " your variable name '" & Nom_Variable_a_FIXER & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				exit sub
			End if
		End if

		' Maintenant qu'on a le nom de variable recupere, on recupere ce qu'il y a apres '='
		Donnees_Variables_de_FIX = MID(Param, PosEgale + 1)
		
		' S'il y a 1 espace, alors le conderer comme un espacement sur la syntaxe
		'  le 2eme sera pris en compte s'il est aussi present
		IF MID(Donnees_Variables_de_FIX, 1, 1) = " " THEN Donnees_Variables_de_FIX = MID(Donnees_Variables_de_FIX, 2)
			
		IF INSTR(UCASE(Nom_Variable_a_FIXER), " A ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), " TO ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), "..") > 0Then
			
			Dim PremierNombre as Integer
			Dim DeuxiemeNombre as Integer
			Dim NombreBoucle as integer
			
			Dim Crochet_1 as integer = INSTR(Nom_Variable_a_FIXER, "[")
			Dim Crochet_2 as integer = INSTRREV(Nom_Variable_a_FIXER, "]")
			
			Dim Jusqu_A as integer = INSTR(UCASE(Nom_Variable_a_FIXER), " A ")
			Dim Jusqu_TO as integer = INSTR(UCASE(Nom_Variable_a_FIXER), " TO ")
			Dim Jusqu_3PTS as integer = INSTR(UCASE(Nom_Variable_a_FIXER), "..")
			
			IF Jusqu_A > 0 Then
				' En enlevant les espaces et tab
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_A - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_A+2 + 1, Crochet_2 - (Jusqu_A+2 + 1)), chr(09))), chr(09))))
				
			ElseIf Jusqu_TO > 0 Then
				
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_TO - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_TO+3 + 1, Crochet_2 - (Jusqu_TO+3 + 1)), chr(09))), chr(09))))
			ElseIf Jusqu_3PTS > 0 Then
				
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_3PTS - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_3PTS+1 + 1, Crochet_2 - (Jusqu_3PTS+1 + 1)), chr(09))), chr(09))))
			
			End if
			
			Nom_Variable_a_FIXER = LTRIM(LTRIM(RTRIM(RTRIM(MID(Nom_Variable_a_FIXER, 1, Crochet_1 - 1)), CHR(09))), CHR(09))
			NombreBoucle = DeuxiemeNombre - PremierNombre
			
			' Si il a mis du genre [5 a 20]
			if NombreBoucle > 0 Then
				For Index_Boucle as integer = PremierNombre to DeuxiemeNombre
					' Creer en boucle le tableau mais avec le contenu souhaite !
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & CRLF & " - Taille:" & LEN(Donnees_Variables_de_FIX) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Donnees_Variables_de_FIX) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
					index = SHELLCCP.Gest_variables_ENREG (Nom_Variable_a_FIXER & "[" & Index_Boucle & "]", Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable [OK] -> [0x" & hex(index, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable [OK] -> [0x" & hex(index, 8) & "]" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
				Next Index_Boucle
			
			' Si il a mis du genre [20 a 5]
			Elseif NombreBoucle < 0 Then
				For Index_Boucle as integer = DeuxiemeNombre to PremierNombre
					' Creer en boucle le tableau mais avec le contenu souhaite !							
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & CRLF & " - Taille:" & LEN(Donnees_Variables_de_FIX) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Donnees_Variables_de_FIX) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
					index = SHELLCCP.Gest_variables_ENREG (Nom_Variable_a_FIXER & "[" & PremierNombre-(Index_Boucle-DeuxiemeNombre) & "]", Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable [OK] -> [0x" & hex(index, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable [OK] -> [0x" & hex(index, 8) & "]" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
				Next Index_Boucle
			Else
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] L'index du tableau ne peut etre nul.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Index array can't be null." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
				exit sub
			End if
			exit sub
		End if
			
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Creation de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & CRLF & " - Taille:" & LEN(Donnees_Variables_de_FIX) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Creating variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Donnees_Variables_de_FIX) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		END IF
		index = SHELLCCP.Gest_variables_ENREG (Nom_Variable_a_FIXER, Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Creation de la variable [OK] -> [0x" & hex(index, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Creating variable [OK] -> [0x" & hex(index, 8) & "]" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		END IF
		exit sub
	ELSEIF PosSupprimer > 0 Then
		' Si le Parametre /S est present, on supprime la variable
		' Recuperer le nom de variable
		Nom_Variable_a_FIXER = RTRIM(LTRIM(LTRIM(MID(Param, PosSupprimer + 3)), CHR(09)))
		
		' On supprime d'un element a un autre
		IF INSTR(UCASE(Nom_Variable_a_FIXER), " A ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), " TO ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), "..") > 0 Then
				
			Dim PremierNombre as Integer
			Dim DeuxiemeNombre as Integer
			Dim NombreBoucle as integer
			
			Dim Crochet_1 as integer = INSTR(Nom_Variable_a_FIXER, "[")
			Dim Crochet_2 as integer = INSTRREV(Nom_Variable_a_FIXER, "]")
			
			Dim Jusqu_A as integer = INSTR(UCASE(Nom_Variable_a_FIXER), " A ")
			Dim Jusqu_TO as integer = INSTR(UCASE(Nom_Variable_a_FIXER), " TO ")
			Dim Jusqu_3PTS as integer = INSTR(UCASE(Nom_Variable_a_FIXER), "..")
			
			IF Jusqu_A > 0 Then
				' En enlevant les espaces et tab
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_A - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_A+2 + 1, Crochet_2 - (Jusqu_A+2 + 1)), chr(09))), chr(09))))
				
			ElseIf Jusqu_TO > 0 Then
				
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_TO - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_TO+3 + 1, Crochet_2 - (Jusqu_TO+3 + 1)), chr(09))), chr(09))))
			ElseIf Jusqu_3PTS > 0 Then
				
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_3PTS - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_3PTS+1 + 1, Crochet_2 - (Jusqu_3PTS+1 + 1)), chr(09))), chr(09))))
			End if
			
			Nom_Variable_a_FIXER = LTRIM(LTRIM(RTRIM(RTRIM(MID(Nom_Variable_a_FIXER, 1, Crochet_1 - 1)), CHR(09))), CHR(09))
			NombreBoucle = DeuxiemeNombre - PremierNombre
			
			Donnees_Variables_de_FIX = "\#NULL"
			
			' Si il a mis du genre [5 a 20]
			if NombreBoucle > 0 Then
				For Index_Boucle as integer = PremierNombre to DeuxiemeNombre
					' Creer en boucle le tableau mais avec le contenu souhaite !
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Suppression de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(Auth_PID, 28) & "] -> 0x" & hex(Auth_PID, 7) & CRLF & " - Buffer:" & LEN(Commande) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Deleting variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(Auth_PID, 28) & "] -> 0x" & hex(Auth_PID, 7) & CRLF & " - Buffer:" & LEN(Commande) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
					IF SHELLCCP.Gest_variables_Suppr(Nom_Variable_a_FIXER & "[" & Index_Boucle & "]", NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID) = 0 Then
						Message_erreur = ERRAVT("AVT_008", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Nom_Variable_a_FIXER & CHR(34) & " dans " & CHR(34) & Commande & CHR(34), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					End if
				Next Index_Boucle
			
			' Si il a mis du genre [20 a 5]
			Elseif NombreBoucle < 0 Then
				For Index_Boucle as integer = DeuxiemeNombre to PremierNombre
					' Creer en boucle le tableau mais avec le contenu souhaite !							
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Kernel > Suppression de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(Auth_PID, 28) & "] -> 0x" & hex(Auth_PID, 7) & CRLF & " - Buffer:" & LEN(Commande) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Kernel > Deleting variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(Auth_PID, 28) & "] -> 0x" & hex(Auth_PID, 7) & CRLF & " - Buffer:" & LEN(Commande) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					End if
					IF SHELLCCP.Gest_variables_Suppr(Nom_Variable_a_FIXER & "[" & PremierNombre-(Index_Boucle-DeuxiemeNombre) & "]", NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID) = 0 Then
						Message_erreur = ERRAVT("AVT_008", 0)
						DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Nom_Variable_a_FIXER & CHR(34) & " dans " & CHR(34) & Commande & CHR(34), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						exit sub
					End if
				Next Index_Boucle
			Else
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] L'index du tableau ne peut etre nul.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Index array can't be null." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
				exit sub
			End if
			exit sub
		End if
		
		
		IF instr(Nom_Variable_a_FIXER, " ") > 0 Then ' Il y a des espaces!
			Message_erreur = ERRAVT("AVT_049", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		END If
		
						
		' On supprime tout le tableau ---> Il faut connaitre la taille :/ (son debut et sa fin))
		' IF INSTR(Nom_Variable_a_FIXER, "[]") > 0 Then
		
		' Nom de variable recupere, maintenant on la supprime!
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Suppression de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(Auth_PID, 28) & "] -> 0x" & hex(Auth_PID, 7) & CRLF & " - Buffer:" & LEN(Commande) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Deleting variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(Auth_PID, 28) & "] -> 0x" & hex(Auth_PID, 7) & CRLF & " - Buffer:" & LEN(Commande) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		END IF
		IF SHELLCCP.Gest_variables_Suppr(Nom_Variable_a_FIXER, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID) = 0 Then
			Message_erreur = ERRAVT("AVT_008", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Nom_Variable_a_FIXER & CHR(34) & " dans " & CHR(34) & Commande & CHR(34), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			exit sub
		End if
	Else
		Nom_Variable_a_FIXER = RTRIM(LTRIM(LTRIM(MID(Param, 1)), CHR(09))) ' Supprimer ESPACES et tabulations
		
		IF INSTR(UCASE(Nom_Variable_a_FIXER), " A ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), " TO ") > 0 OR INSTR(UCASE(Nom_Variable_a_FIXER), "..") > 0 Then
				
			Dim PremierNombre as Integer
			Dim DeuxiemeNombre as Integer
			Dim NombreBoucle as integer
			
			Dim Crochet_1 as integer = INSTR(Nom_Variable_a_FIXER, "[")
			Dim Crochet_2 as integer = INSTRREV(Nom_Variable_a_FIXER, "]")
			
			Dim Jusqu_A as integer = INSTR(UCASE(Nom_Variable_a_FIXER), " A ")
			Dim Jusqu_TO as integer = INSTR(UCASE(Nom_Variable_a_FIXER), " TO ")
			Dim Jusqu_3PTS as integer = INSTR(UCASE(Nom_Variable_a_FIXER), "..")
			
			IF Jusqu_A > 0 Then
				' En enlevant les espaces et tab
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_A - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_A+2 + 1, Crochet_2 - (Jusqu_A+2 + 1)), chr(09))), chr(09))))
				
			ElseIf Jusqu_TO > 0 Then
				
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_TO - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_TO+3 + 1, Crochet_2 - (Jusqu_TO+3 + 1)), chr(09))), chr(09))))
			ElseIf Jusqu_3PTS > 0 Then
				
				PremierNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Crochet_1 + 1, Jusqu_3PTS - (Crochet_1 + 1)), chr(09))), chr(09))))
				
				DeuxiemeNombre = VAL(LTRIM(LTRIM(RTRIM(RTRIM(Mid(Nom_Variable_a_FIXER, Jusqu_3PTS+1 + 1, Crochet_2 - (Jusqu_3PTS+1 + 1)), chr(09))), chr(09))))
			End if
			
			Nom_Variable_a_FIXER = LTRIM(LTRIM(RTRIM(RTRIM(MID(Nom_Variable_a_FIXER, 1, Crochet_1 - 1)), CHR(09))), CHR(09))
			NombreBoucle = DeuxiemeNombre - PremierNombre
			
			Donnees_Variables_de_FIX = "\#NULL"
			
			' Si il a mis du genre [5 a 20]
			if NombreBoucle > 0 Then
				For Index_Boucle as integer = PremierNombre to DeuxiemeNombre
					' Creer en boucle le tableau mais avec le contenu souhaite !
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & CRLF & " - Taille:" & LEN(Donnees_Variables_de_FIX) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Donnees_Variables_de_FIX) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
					index = SHELLCCP.Gest_variables_ENREG (Nom_Variable_a_FIXER & "[" & Index_Boucle & "]", Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable [OK] -> [0x" & hex(index, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable [OK] -> [0x" & hex(index, 8) & "]" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
				Next Index_Boucle
			
			' Si il a mis du genre [20 a 5]
			Elseif NombreBoucle < 0 Then
				For Index_Boucle as integer = DeuxiemeNombre to PremierNombre
					' Creer en boucle le tableau mais avec le contenu souhaite !							
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & CRLF & " - Taille:" & LEN(Donnees_Variables_de_FIX) & " octets" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable " & Nom_Variable_a_FIXER & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Donnees_Variables_de_FIX) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
					index = SHELLCCP.Gest_variables_ENREG (Nom_Variable_a_FIXER & "[" & PremierNombre-(Index_Boucle-DeuxiemeNombre) & "]", Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Creation de la variable [OK] -> [0x" & hex(index, 8) & "]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Creating variable [OK] -> [0x" & hex(index, 8) & "]" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					END IF
				Next Index_Boucle
			Else
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] L'index du tableau ne peut etre nul.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Index array can't be null." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
				exit sub
			End if
			exit sub
		End if
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' DECLARER/  DECLARE/
' Commande pour declarer une fonction CpcdosC+
Sub _CCP_CMD__.Cmd_Declarer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" declarer/                  Declare une fonction CpcdosC+ a un niveau choisis", _
		             " declare/                   Declare CpcdosC+ function with a level")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'DECLARER'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de declarer une fonction CpcdosC+ avec un niveau de"
			Mess_Aide &= CRLF & "    visibilite (publicite) personnalisable."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 1 (Visible partout) :"
			Mess_Aide &= CRLF & "   declarer/ Un_Exemple() : niveau(5)"
			Mess_Aide &= CRLF & "   Fonction/ Un_exemple()"
			Mess_Aide &= CRLF & "      retour/ Toto!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF & "   Txt/ /F:Un_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : Toto!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 2(Visible que pour l'application) :"
			Mess_Aide &= CRLF & "   declarer/ Un_Exemple() : niveau(2)"
			Mess_Aide &= CRLF & "   Fonction/ Un_exemple()"
			Mess_Aide &= CRLF & "      txt/ Je suis dans ma fonction!"
			Mess_Aide &= CRLF & "      retour/ Voila c'est finis!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF & "   Txt/ /F:Un_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : Je suis dans ma fonction!"
			Mess_Aide &= CRLF & "            Voila c'est finis!"
			Mess_Aide &= CRLF
			' Mess_Aide &= CRLF & "  Exemple 3 (Declarer depuis l'exterieur)"
			' Mess_Aide &= CRLF & "   ccp/ /fix.niveau = 2"
			' Mess_Aide &= CRLF & "   declarer/ Un_Exemple():MonProgramme.cpc"
			' Mess_Aide &= CRLF & "   Txt/ /F:Un_Exemple()"
			' Mess_Aide &= CRLF
			' Mess_Aide &= CRLF & "  Exemple 4 (Avec 2 arguments)"
			' Mess_Aide &= CRLF & "   ccp/ /fix.niveau = 2"
			' Mess_Aide &= CRLF & "   declarer/ Additionner(Valeur1, Valeur2)"
			' Mess_Aide &= CRLF & "   Fonction/ Additionner(Valeur1, Valeur2)"
			' Mess_Aide &= CRLF & "      retour/ /C(Valeur1 + Valeur2)"
			' Mess_Aide &= CRLF & "   Fin/ fonction"
			' Mess_Aide &= CRLF & "   Txt/ Resultat /F:Additionner(5, 2)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : Resultat 7"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , ccp/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to declare CpcdosC+ function"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 1 (public method) :"
			Mess_Aide &= CRLF & "   declare/ My_Exemple() : level(5)"
			Mess_Aide &= CRLF & "   Function/ My_Exemple()"
			Mess_Aide &= CRLF & "      Return/ Foo!"
			Mess_Aide &= CRLF & "   End/ Function"
			Mess_Aide &= CRLF & "   Txt/ /F:My_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Display : Foo!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 2(Public for current application only) :"
			Mess_Aide &= CRLF & "   ccp/ /set.level = 2"
			Mess_Aide &= CRLF & "   declare/ My_Exemple() : level(2)"
			Mess_Aide &= CRLF & "   Fonction/ My_Exemple()"
			Mess_Aide &= CRLF & "      txt/ I'm in my function!"
			Mess_Aide &= CRLF & "      return/ tada!!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF & "   Txt/ /F:My_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : I'm in my function!"
			Mess_Aide &= CRLF & "            tada!!"
			Mess_Aide &= CRLF
			' Mess_Aide &= CRLF & "  Exemple 3 (Declarer from extern)"
			' Mess_Aide &= CRLF & "   ccp/ /set.level = 2"
			' Mess_Aide &= CRLF & "   declare/ My_Exemple():MyProgram.cpc"
			' Mess_Aide &= CRLF & "   Txt/ /F:My_Exemple()"
			' Mess_Aide &= CRLF
			' Mess_Aide &= CRLF & "  Exemple 4 (With 2 arguments)"
			' Mess_Aide &= CRLF & "   ccp/ /set.level = 2"
			' Mess_Aide &= CRLF & "   Declare/ Addition(Value1, Value2)"
			' Mess_Aide &= CRLF & "   Fonction/ Addition(Value1, Value2)"
			' Mess_Aide &= CRLF & "      retourner/ /C(Value1 + Value2)"
			' Mess_Aide &= CRLF & "   End/ function"
			' Mess_Aide &= CRLF & "   Txt/ Results /F:Addition(5, 2)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : Results 7"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , ccp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	Dim NIVEAU_CCP_FONCT		as integer = 2 ' Par defaut
	Dim Position_Fonction 		as integer = 1
	Dim Position_1erParenthese 	as integer = Instr(Param, "(")
	Dim Position_2emParenthese	as integer = Instr(Param, ")")

	Dim NomFonction 			as string = Mid(Param, Position_Fonction, (Position_1erParenthese) - Position_Fonction)
	
	Dim Arguments 				as string = Mid(Param, Position_1erParenthese + 1, Position_2emParenthese - (Position_1erParenthese + 1))
	Dim Pos_Virgule_DEBUT 		as integer = 0
	Dim Pos_Virgule_FIN 		as integer = 0

	Dim Boucle as integer 
	For Boucle = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_PUBLIC
		
		if len(NomFonction) > 0 Then
			' Si le nom de fonction est deja declare
			if ucase(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle)) = Ucase(NomFonction) Then

				Dim Boucle_ARGS as integer = 0

				' Verifier le nombre d'arguments
				For Boucle_ARGS = 0 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS
					' Recuperer les positions
					Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1
					Pos_Virgule_FIN = Instr(Pos_Virgule_DEBUT, Arguments, ",")

					' Verifier la presence d'une vigule
					IF Pos_Virgule_FIN = 0 Then
						IF Boucle_ARGS = 0 Then exit for ' Aucun arguments
						exit for
					End if
				Next Boucle_ARGS

				' Si ca correspond au meme nombre d'arguments
				if SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle) = Boucle_ARGS Then
					' ALORS C'EST LA MEME FONCTION, MAIS QU'ON REMPLACE !

					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Redefinition de fonction pour " & NomFonction & "() avec " & Boucle_ARGS & " arguments.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Fonction redefinition for " & NomFonction & "() with " & Boucle_ARGS & " arguments.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End if
					exit for
				End if
			End if
		End if

		IF SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle) = "" Then
			exit for
		End if
	Next Boucle

	' Push le name
	SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle) = Ucase(NomFonction)
	
	' On recupere le nombre d'arguments
	Pos_Virgule_DEBUT 	= 0
	Pos_Virgule_FIN 	= 0
	
	For Boucle_ARGS 		as integer = 0 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS
		' Recuperer les positions
		Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1
		Pos_Virgule_FIN = Instr(Pos_Virgule_DEBUT, Arguments, ",")

		' Verifier la presence d'une vigule
		IF Pos_Virgule_FIN = 0 Then
			IF Boucle_ARGS = 0 Then exit for ' Aucun arguments
			' Ah .. C'est finis mon gros ;)
			SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle) = Boucle_ARGS ' Nombre d'arguments
			exit for
		End if
	Next Boucle_ARGS
	
	' Il y a 1 argument
	IF NOT Arguments = "" Then SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle) = SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle) + 1


	
	' ON recupere le chemin d'acces de la fonction
	SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle) = SHELLCCP.Gest_variables_LIRE("_EXE_PATH_", 2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)

	' On recherche le niveau de publicite.
	'  REMARQUE: Niveau 2 et 1 ne peuvent etre definit puisse que par defaut
	'				les fonctions sont d�j� au niveau 2 et le 1 le voit.
	IF instr(Param, ":") < Instr(Ucase(Param), "NIVEAU(5)") OR instr(Param, ":") < Instr(Ucase(Param), "LEVEL(5)") Then
		SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) = 5
	ElseIF instr(Param, ":") < Instr(Ucase(Param), "NIVEAU(4)") OR instr(Param, ":") < Instr(Ucase(Param), "LEVEL(4)") Then
		SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) = 4
	ELSEIF instr(Param, ":") < Instr(Ucase(Param), "NIVEAU(3)") OR instr(Param, ":") < Instr(Ucase(Param), "LEVEL(3)") Then
		SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) = 3
	ELSEIF instr(Param, ":") < Instr(Ucase(Param), "NIVEAU(2)") OR instr(Param, ":") < Instr(Ucase(Param), "LEVEL(2)") Then ' par defaut
		SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) = 2 
	ELSEIF instr(Param, ":") < Instr(Ucase(Param), "NIVEAU(1)") OR instr(Param, ":") < Instr(Ucase(Param), "LEVEL(1)") Then ' Inutile!
		SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) = 3
		Message_erreur = ERRAVT("AVT_064", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". Definition automatique sur niveau 3. Nom de la fonction : " & NomFonction & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". Automatic definition to level 3. Function name : " & NomFonction & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End if
	
	' La VM CCPC a une copie de cette table
	ccpc_k_declare(Boucle, strptr(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle)), SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle), SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle), strptr(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle)))
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Inscription de la fonction '" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle) & "()' en memoire. " & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle) & " argument(s). Niveau : " & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) & ". Source d'importation : '" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle) & "'. [OK]", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[CpcdosC+] Registration function '" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle) & "()' in memory. " & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_ARG(Boucle) & " argument(s). Level : " & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle) & ". Importation source : '" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle) & "'. [OK]", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
		DEBUG("(" & Auth_Kernel & ", " & Auth_OS & ", " & Auth_Utilisateur & ", " & Auth_PID & ", " & Auth_TID & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	End if
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' FONCTION/  FUNCTION/
' Commande pour declarer une fonction CpcdosC+
Sub _CCP_CMD__.Cmd_Fonction() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" fonction/                  Declare une fonction CpcdosC+ a un niveau choisis", _
		             " function/                  Declare CpcdosC+ function with a level")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'FONCTION'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer une fonction"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple:"
			Mess_Aide &= CRLF & "   Fonction/ Ma_Fonction()"
			Mess_Aide &= CRLF & "      Retourne/ Bonjour!"
			Mess_Aide &= CRLF & "   Fin/ Ma_Fonction"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   txt/ /F:Ma_Fonction()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : Declarer/ , exe/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create a function"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple:"
			Mess_Aide &= CRLF & "   Function/ My_Function()"
			Mess_Aide &= CRLF & "      return/ Hello!"
			Mess_Aide &= CRLF & "   end/ function"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   txt/ /F:My_Function()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : Declare/ , exe/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	Retour_CMD = "FONCTION:" & PARAM
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' RETOUR/  RETURN/
' Commande pour declarer une fonction CpcdosC+
Sub _CCP_CMD__.Cmd_Retour() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" retour/                    Retourner une valeur depuis une fonction CpcdosC+", _
		             " return/                    Return value from CpcdosC+ function")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'RETOUR'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de retourner une valeur non type"
			Mess_Aide &= CRLF & "    depuis une fonction CpcdosC+"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 1 :"
			Mess_Aide &= CRLF & "   Fonction/ Un_exemple()"
			Mess_Aide &= CRLF & "      retour/ Toto!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF & "   Txt/ /F:Un_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : Toto!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 2 :"
			Mess_Aide &= CRLF & "   Fonction/ Un_exemple()"
			Mess_Aide &= CRLF & "      txt/ Je suis dans ma fonction!"
			Mess_Aide &= CRLF & "      retour/ Voila c'est finis!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF & "   Txt/ /F:Un_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : txt/ , ccp/, declarer/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to declare CpcdosC+ function"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 1 :"
			Mess_Aide &= CRLF & "   Function/ My_Exemple()"
			Mess_Aide &= CRLF & "      Return/ Foo!"
			Mess_Aide &= CRLF & "   End/ Function"
			Mess_Aide &= CRLF & "   Txt/ /F:My_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Display : Foo!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 2 :"
			Mess_Aide &= CRLF & "   Fonction/ My_Exemple()"
			Mess_Aide &= CRLF & "      txt/ I'm in my function!"
			Mess_Aide &= CRLF & "      return/ tada!!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF & "   Txt/ /F:My_Exemple()"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Affiche : I'm in my function!"
			Mess_Aide &= CRLF & "            tada!!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : txt/ , ccp/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	Retour_CMD = "FONCTION-RETOUR:" & Param
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' SI/  IF/
Sub _CCP_CMD__.Cmd_Si() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" si/                        Condition sur deux expresssions", _
		             " if/                        Condition with two expressions")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'SI'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'executer du code sous une condition seulement"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Conditions disponible :"
			Mess_Aide &= CRLF & "   =  (Egale)                 N=  ou  !=  (Pas egale)"
			Mess_Aide &= CRLF & "   >  (Superieur)             N>  ou  !>  (Pas superieur)"
			Mess_Aide &= CRLF & "   <  (Inferieur)             N<  ou  !<  (Pas inferieur)"
			Mess_Aide &= CRLF & "   >= (Superieur ou egale)    N>= ou  !>= (Pas superieur ou egale)"
			Mess_Aide &= CRLF & "   <= (Inferieur ou egale)    N<= ou  !<= (Pas Inferieur ou egale)"
			Mess_Aide &= CRLF & "   ~= (Contient)			  N~= ou  !~= (Ne contient pas)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple (Mono ligne):"
			Mess_Aide &= CRLF & "   si/ " & CHR(34) & "%Valeur1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " alors: txt/ Ok!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple (Multiligne):"
			Mess_Aide &= CRLF & "   si/ " & CHR(34) & "5" & CHR(34) & " = " & CHR(34) & "%Valeur2%" & CHR(34) & " alors:"
			Mess_Aide &= CRLF & "     txt/ Ok!"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "   fin/ si"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple (Monoligne avec sinon):"
			Mess_Aide &= CRLF & "   si/ " & CHR(34) & "%Valeur1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " alors: txt/ Ok! sinon:txt/ Faux!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple (Multiligne):"
			Mess_Aide &= CRLF & "   si/ " & CHR(34) & "5" & CHR(34) & " = " & CHR(34) & "%Valeur2%" & CHR(34) & " alors:"
			Mess_Aide &= CRLF & "     txt/ Ok!"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "   sinon:"
			Mess_Aide &= CRLF & "     txt/ Faux!"
			Mess_Aide &= CRLF & "     txt/ pas bien!"
			Mess_Aide &= CRLF & "   fin/ si"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple (Multiligne/mono):"
			Mess_Aide &= CRLF & "   si/ " & CHR(34) & "%Valeur1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " alors:"
			Mess_Aide &= CRLF & "     txt/ Ok!"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "   sinon: txt/ C'est bon!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple (Mono ligne/Multiligne):"
			Mess_Aide &= CRLF & "   si/ " & CHR(34) & "%Valeur1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " alors:txt/ Ok!"
			Mess_Aide &= CRLF & "   sinon:"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "     txt/ Okai"
			Mess_Aide &= CRLF & "   fin/ si"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'IF'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to execute code under condition only"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Avaiable conditions :"
			Mess_Aide &= CRLF & "   =  (Equal)                 N=  ou  !=  (Not equal)"
			Mess_Aide &= CRLF & "   >  (upper)                 N>  ou  !>  (Not upper)"
			Mess_Aide &= CRLF & "   <  (lower)                 N<  ou  !<  (Not lower)"
			Mess_Aide &= CRLF & "   >= (upper ou equal)        N>= ou  !>= (Not upper ou equal)"
			Mess_Aide &= CRLF & "   <= (lower ou equal)        N<= ou  !<= (Not lower ou equal)"
			Mess_Aide &= CRLF & "   ~= (Content)			  	  N~= ou  !~= (Not content)"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  1.Example (Mono ligne):"
			Mess_Aide &= CRLF & "   if/ " & CHR(34) & "%Value1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " then: txt/ Ok!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  2.Simple example (Multiligne):"
			Mess_Aide &= CRLF & "   if/ " & CHR(34) & "5" & CHR(34) & " = " & CHR(34) & "%Value2%" & CHR(34) & " then:"
			Mess_Aide &= CRLF & "     txt/ Ok!"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "   fin/ if"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  3.Example (Monoligne with else):"
			Mess_Aide &= CRLF & "   if/ " & CHR(34) & "%Value1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " then: txt/ Ok! else:txt/ Faux!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  4.Example (Multiligne):"
			Mess_Aide &= CRLF & "   if/ " & CHR(34) & "5" & CHR(34) & " = " & CHR(34) & "%Value2%" & CHR(34) & " then:"
			Mess_Aide &= CRLF & "     txt/ Ok!"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "   else:"
			Mess_Aide &= CRLF & "     txt/ Faux!"
			Mess_Aide &= CRLF & "     txt/ pas bien!"
			Mess_Aide &= CRLF & "   fin/ if"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  5.Example (Multiligne/mono):"
			Mess_Aide &= CRLF & "   if/ " & CHR(34) & "%Value1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " then:"
			Mess_Aide &= CRLF & "     txt/ Ok!"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "   else: txt/ C'est bon!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  6.Example (Mono ligne/Multiligne):"
			Mess_Aide &= CRLF & "   if/ " & CHR(34) & "%Value1%" & CHR(34) & " = " & CHR(34) & "5" & CHR(34) & " then:txt/ Ok!"
			Mess_Aide &= CRLF & "   else:"
			Mess_Aide &= CRLF & "     txt/ C'est bon!"
			Mess_Aide &= CRLF & "     txt/ Okai"
			Mess_Aide &= CRLF & "   fin/ if"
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
	
	
	' AJOUTER : <> Different de


	Dim SI_ResultatCondition		as integer = 0 ' VRAIS / FAUX
	Dim SI_NonVAL					as integer
	Dim SI_RecupASCII_1 			as integer
	Dim SI_RecupASCII_2 			as integer

	Dim LA_Condition				as integer
	Dim Taille_Condition			as integer

	Dim SI_PosEgale 				as integer ' x = y
	Dim SI_PosPasEgale 				as integer ' x N= y
	Dim SI_PosPasEgaleN				as integer ' x != y
	
	Dim SI_PosContient 				as integer ' x ~= y
	Dim SI_PosContientPas			as integer ' x N~= y

	Dim SI_PosSuperieur				as integer ' x > y
	Dim SI_PosInferieur				as integer ' x < x

	Dim SI_PosEgaleSuperieur		as integer ' x => x
	Dim SI_PosEgaleInferieur		as integer ' x =< x

	Dim SI_PosPasSuperieur			as integer ' x N> x
	Dim SI_PosPasInferieur			as integer ' x N< x

	Dim SI_PosPasEgaleSuperieur		as integer ' x N=> x  ou
	Dim SI_PosPasEgaleInferieur		as integer ' x N=< x  ou

	Dim SI_PosAlors					as integer ' alors:   ou   then:
	Dim SI_PosAlorsREV				as integer ' alors:   ou   then:
	Dim SI_Alors_T					as integer
	Dim SI_PosSinon					as integer ' sinon:   ou   else:
	Dim SI_Sinon_T					as integer

	Dim SI_POSGuil_EXP_1			as integer
	Dim SI_POSGuil_EXP_2			as integer

	Dim SI_Expression_1				as string ' x
	Dim SI_Expression_2				as string ' y

	SI_PosAlors = Instr(UCASE(Param), "ALORS:") : SI_Alors_T = 5
	if NOT SI_PosAlors > 0 then SI_PosAlors = Instr(UCASE(Param), "THEN:") : SI_Alors_T = 4

	SI_PosAlorsREV = InstrREV(UCASE(Param), "ALORS:")
	if NOT SI_PosAlorsREV > 0 then SI_PosAlorsREV = InstrREV(UCASE(Param), "THEN:")
	IF SI_PosAlors = SI_PosAlorsREV then
		' Si il y a que 1 seul ALORS:, alors on s'approprie le SINON: si present
		'  Sinon il sera reserve pour le prochain SI/
		SI_PosSinon = Instr(UCASE(Param), "SINON:") : SI_Sinon_T = 5
		if NOT SI_PosSinon > 0 then SI_PosSinon = Instr(UCASE(Param), "ELSE:") : SI_Sinon_T = 4
	End if

	SI_PosEgale 	= Instr(Param, " = ")
	if SI_PosEgale = 0 Then SI_PosEgale = Instr(Param, " == ")
	
	SI_PosPasEgale 	= Instr(Param, " N= ")
	IF NOT SI_PosPasEgale > 0 then SI_PosPasEgale = Instr(Param, " != ") ' Nouveau

	SI_PosSuperieur = Instr(Param, " > ")
	SI_PosInferieur = Instr(Param, " < ")
	SI_PosEgaleSuperieur = Instr(Param, " >= ")
	SI_PosEgaleInferieur = Instr(Param, " <= ")
	
	SI_PosContient = Instr(Param, " ~= ")
	SI_PosContientPas = Instr(Param, " N~= ")
	IF NOT SI_PosContientPas > 0 Then SI_PosContientPas = Instr(Param, " !~= ") ' Nouveau
	
	SI_PosPasSuperieur = Instr(Param, " N> ") ' Ancien
	IF NOT SI_PosPasSuperieur > 0 Then SI_PosPasSuperieur = Instr(Param, " !> ") ' Nouveau

	SI_PosPasInferieur = Instr(Param, " N< ") ' Ancien
	IF NOT SI_PosPasInferieur > 0 Then SI_PosPasInferieur = Instr(Param, " !< ") ' Nouveau

	SI_PosPasEgaleSuperieur = Instr(Param, " N>= ") ' Ancien
	IF NOT SI_PosPasEgaleSuperieur > 0 Then SI_PosPasEgaleSuperieur = Instr(Param, " !>= ") ' Nouvea

	SI_PosPasEgaleInferieur = Instr(Param, " N<= ") ' Ancien
	IF NOT SI_PosPasEgaleInferieur > 0 then SI_PosPasEgaleInferieur = Instr(Param, " !<= ") ' Nouveau

	' Si un autre condition est presente apres le alors:
	if SI_PosAlors > 0 then
		if SI_PosAlors < SI_PosEgale 				then SI_PosEgale = 0
		if SI_PosAlors < SI_PosPasEgale 			then SI_PosPasEgale = 0
		if SI_PosAlors < SI_PosContient 			then SI_PosContient = 0
		if SI_PosAlors < SI_PosContientPas 			then SI_PosContientPas = 0
		if SI_PosAlors < SI_PosSuperieur 			then SI_PosSuperieur = 0
		if SI_PosAlors < SI_PosInferieur 			then SI_PosInferieur = 0
		if SI_PosAlors < SI_PosEgaleSuperieur 		then SI_PosEgaleSuperieur = 0
		if SI_PosAlors < SI_PosEgaleInferieur 		then SI_PosEgaleInferieur = 0
		if SI_PosAlors < SI_PosPasSuperieur 		then SI_PosPasSuperieur = 0
		if SI_PosAlors < SI_PosPasInferieur 		then SI_PosPasInferieur = 0
		if SI_PosAlors < SI_PosPasEgaleSuperieur 	then SI_PosPasEgaleSuperieur = 0
		if SI_PosAlors < SI_PosPasEgaleInferieur 	then SI_PosPasEgaleInferieur = 0
	End if

	IF SI_PosContientPas > 0 Then ' !~=
		LA_Condition = SI_PosContientPas
		Taille_Condition = 5
	elseif SI_PosPasEgaleInferieur > 0 Then ' !<=
		LA_Condition = SI_PosPasEgaleInferieur
		Taille_Condition = 5
	elseif SI_PosPasEgaleSuperieur > 0 Then ' !>=
		LA_Condition = SI_PosPasEgaleSuperieur
		Taille_Condition = 5
	elseif SI_PosPasSuperieur > 0 Then ' !>
		LA_Condition = SI_PosPasSuperieur
		Taille_Condition = 4
	elseif SI_PosPasInferieur > 0 Then ' !<
		LA_Condition = SI_PosPasInferieur
		Taille_Condition = 4
	elseif SI_PosContient > 0 Then ' ~=
		LA_Condition = SI_PosContient
		Taille_Condition = 3
	elseif SI_PosSuperieur > 0 Then ' >
		LA_Condition = SI_PosSuperieur
		Taille_Condition = 3
	elseif SI_PosInferieur > 0 Then ' <
		LA_Condition = SI_PosInferieur
		Taille_Condition = 3
	elseif SI_PosEgaleInferieur > 0 Then ' <=
		LA_Condition = SI_PosEgaleInferieur
		Taille_Condition = 3
	elseif SI_PosEgaleSuperieur > 0 Then ' >=
		LA_Condition = SI_PosEgaleSuperieur
		Taille_Condition = 3
	elseif SI_PosEgale > 0 Then ' =
		LA_Condition = SI_PosEgale
		Taille_Condition = 3
	elseif SI_PosPasEgale > 0 Then ' !=
		LA_Condition = SI_PosPasEgale
		Taille_Condition = 4
	Else
		Message_erreur = ERRAVT("AVT_018", 0)
		DEBUG("CpcdosC+ :" & Message_erreur & ". --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	end if

	' Recuperer les expressions entre le debut , '=' puis 'alors:'
	SI_Expression_1 = MID(Param, 1, LA_Condition - 1)
	SI_Expression_2 = MID(Param, LA_Condition + Taille_Condition, SI_PosAlors - (LA_Condition + Taille_Condition))

	' On recupere la position du premier " et le deuxi�me " pour la PREMIERE expression
	SI_POSGuil_EXP_1 = Instr(SI_Expression_1, CHR(34)) ' guillemet de gauche
	SI_POSGuil_EXP_2 = InstrRev(SI_Expression_1, CHR(34)) ' guillemet de droit

	if SI_POSGuil_EXP_1 < 0 OR _
		SI_POSGuil_EXP_2 < 0 OR _
		SI_POSGuil_EXP_1 = SI_POSGuil_EXP_2 OR _
		SI_POSGuil_EXP_1 > SI_POSGuil_EXP_2 Then
		
		' Erreur de guillemets
		Message_erreur = ERRAVT("AVT_017", 0)
		DEBUG("CpcdosC+ :" & Message_erreur & ". --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
		
	End if

	' *** Recuperer la premiere expression finale ***
	SI_Expression_1 = MID(SI_Expression_1, SI_POSGuil_EXP_1 + 1, (SI_POSGuil_EXP_2 - SI_POSGuil_EXP_1) - 1)


	' On recupere la position du premier " et le deuxi�me " pour la DEUXIEME expression
	SI_POSGuil_EXP_1 =  Instr(SI_Expression_2, CHR(34)) ' guillemet de gauche
	SI_POSGuil_EXP_2 =  Instrrev(SI_Expression_2, CHR(34)) ' guillemet de droit

	' *** Recuperer la deuxieme expression finale ***
	SI_Expression_2 = MID(SI_Expression_2, SI_POSGuil_EXP_1 + 1, (SI_POSGuil_EXP_2 - SI_POSGuil_EXP_1) - 1)

	
	SI_NonVAL = 0
	dim SI_Expression_1_len as integer = Len(SI_Expression_1)
	dim SI_Expression_2_len as integer = Len(SI_Expression_2)
	' Chercher la presence d'une chaine de caractere (et/ou avec exp numerique) ou d'un expression numerique seulement
	for SI_BoucleNB as integer = 1 to SI_Expression_1_len
		SI_RecupASCII_1 = ASC(SI_Expression_1, SI_BoucleNB) ' Recuperer 1 caractere par 1
		IF SI_RecupASCII_1 < 48 Then ' Si plus petit que zero en ASCII
			SI_NonVAL = 1
			exit for ' Pas besoin de chercher plus.On optimise
		ElseIF SI_RecupASCII_1 > 57 then ' Si plus grand que 9 en ASCII
			SI_NonVAL = 1
			exit for ' Pas besoin de chercher plus.On optimise
		End if
	next SI_BoucleNB
	
	for SI_BoucleNB as integer = 1 to SI_Expression_2_len
		SI_RecupASCII_2 = ASC(SI_Expression_2, SI_BoucleNB) ' Recuperer 1 caractere par 1

		IF SI_RecupASCII_2 < 48 Then ' Si plus petit que zero en ASCII
			SI_NonVAL = 1
			exit for ' Pas besoin de chercher plus.On optimise
		ElseIF SI_RecupASCII_2 > 57 then ' Si plus grand que 9 en ASCII
			SI_NonVAL = 1
			exit for ' Pas besoin de chercher plus.On optimise
		End if
	next SI_BoucleNB
	
	' Tests conditionnels
	IF SI_PosContient > 0 Then
		IF INSTR(SI_Expression_1, SI_Expression_2) > 0 then ' ~=
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosContientPas > 0 Then
		IF INSTR(SI_Expression_1, SI_Expression_2) > 0 then ' ~=
			SI_ResultatCondition = 0
		Else
			SI_ResultatCondition = 1
		End if		
	elseif SI_PosPasEgaleInferieur > 0 Then
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF NOT Val(SI_Expression_1) <= val(SI_Expression_2) Then ' !<=
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosPasEgaleSuperieur > 0 Then
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF NOT Val(SI_Expression_1) >= val(SI_Expression_2) Then ' !>=
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosPasSuperieur > 0 Then
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF NOT Val(SI_Expression_1) > val(SI_Expression_2) Then ' !>
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosPasInferieur > 0 Then
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF NOT Val(SI_Expression_1) < val(SI_Expression_2) Then ' !<
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosSuperieur > 0 Then
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF Val(SI_Expression_1) > val(SI_Expression_2) Then ' >
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosInferieur > 0 Then
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF Val(SI_Expression_1) < val(SI_Expression_2) Then ' <
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosEgaleInferieur > 0 Then '
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF Val(SI_Expression_1) <= val(SI_Expression_2) Then ' <=
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosEgaleSuperieur > 0 Then ' >=
		IF SI_NonVAL = 1 then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("CpcdosC+ : Presence de caracteres non numeriques. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("CpcdosC+ : Presence of non-numeric characters. --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		IF Val(SI_Expression_1) >= val(SI_Expression_2) Then ' >=
			SI_ResultatCondition = 1
		Else
			SI_ResultatCondition = 0
		End if
	elseif SI_PosEgale > 0 Then ' =

		if SI_NonVAL = 1 then ' Si il a pas que des chiffres
			IF SI_Expression_1 = SI_Expression_2 Then ' Chaine
				SI_ResultatCondition = 1
			Else
				SI_ResultatCondition = 0
			End if
		Else ' Si il y a que des chiffres numeriques
			IF Val(SI_Expression_1) = val(SI_Expression_2) Then ' Valeur
				SI_ResultatCondition = 1
			Else
				SI_ResultatCondition = 0
			End if
		End if
	elseif SI_PosPasEgale > 0 Then ' !=
		if SI_NonVAL = 1 then ' Si il a pas que des chiffres
			IF NOT SI_Expression_1 = SI_Expression_2 Then ' Chaine
				SI_ResultatCondition = 1
			Else
				SI_ResultatCondition = 0
			End if
		Else ' Si il y a que des chiffres numeriques
			IF NOT Val(SI_Expression_1) = val(SI_Expression_2) Then ' Valeur
				SI_ResultatCondition = 1
			Else
				SI_ResultatCondition = 0
			End if
		End if
	Else
		Message_erreur = ERRAVT("AVT_018", 0)
		DEBUG("CpcdosC+ :" & Message_erreur & ". --> " & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	end if
	
	' Si le 'alors:' ou 'then:' est manquant alors on renvoie la valeur de la condition
	if NOT SI_PosAlors > 0 then
		DEBUG(str(SI_ResultatCondition), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		exit sub
	End if

	' Test final
	IF SI_ResultatCondition = 1 then
		' La condition est VRAIE
		Dim Commande_A_Executer as string
		if SI_PosSinon > 0 then ' Si le ALORS: ou THEN: et SINON: ou ELSE: sont present sur la meme ligne
			Commande_A_Executer = MID(Param, (SI_PosAlors + SI_Alors_T + 1), SI_PosSinon - (SI_PosAlors + SI_Alors_T + 1))
		Else ' s'il y a seulement ALORS:
			Commande_A_Executer = MID(Param, (SI_PosAlors + SI_Alors_T + 1))
		End if
		IF Len(Commande_A_Executer) > 3 then ' Taille minimale d'une commande
			Dim TestRetouuReuuh as string
			' On execute la commande CCP apres le alors
		
			TestRetouuReuuh = SHELLCCP.CpcdosCP_SHELL(Commande_A_Executer, _CLE_, NIVEAU_CCP, Param_1, Param_2)
			IF Instr(UCASE(TestRetouuReuuh), "ALLER/ ") > 0 Then
				Retour_CMD = TestRetouuReuuh
				exit sub
			End if
		else
			' Sinon on va chercher en mode multiligne
			Retour_CMD = "SI:ALORS"
			exit sub
		end if
	ElseIF SI_ResultatCondition = 0 then
		' La condition est FAUSSE

		Dim Commande_A_Executer as string
		IF SI_PosSinon > 0 then ' Si SINON: sur la meme ligne
			Commande_A_Executer = MID(Param, (SI_PosSinon + SI_Sinon_T + 1))
		
			IF Len(Commande_A_Executer) > 3 then ' Taille minimale d'une commande
				' On execute la commande CCP apres le alors
				SHELLCCP.CpcdosCP_SHELL(Commande_A_Executer, _CLE_, NIVEAU_CCP, Param_1, Param_2)
				
				exit sub
			end if
		else
			' Sinon on va chercher en mode multiligne
			IF len(MID(Param, (SI_PosAlors + SI_Alors_T + 1))) > 3 then 
				Retour_CMD = "SI:FAUX"
			else
				Retour_CMD = "SI:SINON"
			End if
		End if
	End if

	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' FIN/  END/
' Fin d'une fonction
Sub _CCP_CMD__.Cmd_Fin() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" fin/                       Delimite les conditions / fonctions", _
		             " end/                       Condition / function delimiter")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'FIN'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet simplement de delimiter la fin d'une fonction"
			Mess_Aide &= CRLF & "   ou d'une condition"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples :"
			Mess_Aide &= CRLF & "   si/ 1 = 1 alors:"
			Mess_Aide &= CRLF & "      Txt/ Vrais"
			Mess_Aide &= CRLF & "   fin/ si"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Fonction/ Ma_Fonction()"
			Mess_Aide &= CRLF & "     txt/ Coucou!"
			Mess_Aide &= CRLF & "   Fin/ fonction"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Fenetre/ Ma_fenetre"
			Mess_Aide &= CRLF & "     ... {voir la syntaxe fenetre/)"
			Mess_Aide &= CRLF & "   fin/ fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Voir aussi : Exe/ , SI/ , Fonction/"
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'FIN'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow simply to delimit condition or function"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples :"
			Mess_Aide &= CRLF & "   if/ 1 = 1 then:"
			Mess_Aide &= CRLF & "      Txt/ Vrais"
			Mess_Aide &= CRLF & "   end/ if"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Function/ Ma_Fonction()"
			Mess_Aide &= CRLF & "     txt/ Coucou!"
			Mess_Aide &= CRLF & "   end/ function"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   window/ my_window"
			Mess_Aide &= CRLF & "     ... {see window/ syntax)"
			Mess_Aide &= CRLF & "   fin/ fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " See also : Exe/ , IF/ , Function/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(0, "") = 0 Then exit sub
	SCOPE
	' ====================================================================

	Param = Ucase(LTrim(Ltrim(RTrim(Param), CHR(09))))
	
	IF Instr(UCASE(Param), "SI") > 0 AND Len(Param) = 2 Then
		Retour_CMD = "SI:FIN"
		exit sub
	Elseif Instr(UCASE(Param), "IF") > 0 AND Len(Param) = 2 Then
		Retour_CMD = "SI:FIN"
		exit sub
	End if
	
	IF Instr(UCASE(Param), "FONCTION") > 0 Then
		Retour_CMD = "FONCTION:FIN"
		exit sub
	Elseif Instr(UCASE(Param), "FUNCTION") > 0 Then
		Retour_CMD = "FONCTION:FIN"
		exit sub
	End if
		
	
	IF Instr(UCASE(Param), "FENETRE") > 0 Then
		Retour_CMD = "IUG:FENETRE_FIN"
		exit sub
	ElseIF Instr(UCASE(Param), "WINDOW") > 0 Then
		Retour_CMD = "IUG:FENETRE_FIN"
		exit sub
	End if
	
	
	IF Instr(UCASE(Param), "BOUTON") > 0 Then
		Retour_CMD = "IUG:BOUTON_FIN"
		exit sub
	End if
	IF Instr(UCASE(Param), "BUTTON") > 0 Then
		Retour_CMD = "IUG:BOUTON_FIN"
		exit sub
	End if
	
	
	IF Instr(UCASE(Param), "IMAGEBOX") > 0 Then
		Retour_CMD = "IUG:PICTUREBOX_FIN"
		exit sub
	End if
	
	IF Instr(UCASE(Param), "PICTUREBOX") > 0 Then
		Retour_CMD = "IUG:PICTUREBOX_FIN"
		exit sub
	End if
	
	IF Instr(UCASE(Param), "TEXTEBLOC") > 0 Then
		Retour_CMD = "IUG:TEXTEBLOC_FIN"
		exit sub
	ElseIF Instr(UCASE(Param), "TEXTBLOCK") > 0 Then
		Retour_CMD = "IUG:TEXTEBLOC_FIN"
		exit sub
	End if
	
	IF Instr(UCASE(Param), "TEXTEBOX") > 0 Then
		Retour_CMD = "IUG:TEXTEBOX_FIN"
		exit sub
	ElseIF Instr(UCASE(Param), "TEXTBOX") > 0 Then
		Retour_CMD = "IUG:TEXTEBOX_FIN"
		exit sub
	End if
	
	IF Instr(UCASE(Param), "BARREPROGRESSION") > 0 Then
		Retour_CMD = "IUG:PROGRESSBAR_FIN"
		exit sub
	ElseIF Instr(UCASE(Param), "PROGRESSBAR") > 0 Then
		Retour_CMD = "IUG:PROGRESSBAR_FIN"
		exit sub
	End if
	
	iF Instr(UCASE(Param), "CHECKBOX") > 0 Then
		Retour_CMD = "IUG:CHECKBOX_FIN"
		exit sub
	End if
	
	iF Instr(UCASE(Param), "EXPLORER") > 0 Then
		Retour_CMD = "IUG:EXPLORER_FIN"
		exit sub
	End if

	iF Instr(UCASE(Param), "LISTBOX") > 0 Then
		Retour_CMD = "IUG:LISTBOX_FIN"
		exit sub
	End if
	
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' STOP/
' Arreter la lecture d'un fichier CpcdosC+
Sub _CCP_CMD__.Cmd_Stop() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" stop/                      Met fin a la lecture d'un fichier .CPC", _
		             " stop/                      Ending .CPC file")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'STOP'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet simplement de mettre fin a la lecture d'un"
			Mess_Aide &= CRLF & "   fichier CpcdosC+."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Txt/ Cette ligne sera affichee"
			Mess_Aide &= CRLF & "   Stop/"
			Mess_Aide &= CRLF & "   Txt/ Cette ligne ne sera jamais affichee"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Voir aussi : exe/ , stopk/"
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'STOP'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow simply to stop CpcdosC+ file execution."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   txt/ This line will be displayed"
			Mess_Aide &= CRLF & "   stop/"
			Mess_Aide &= CRLF & "   txt/ This line will never be deplayed"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " See also : exe/ , stopk/"
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(0, "") = 0 Then exit sub
	Retour_CMD = "STOP:FIN"

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' ALLER/  GOTO/
' Commande pour atteindre un label code
Sub _CCP_CMD__.Cmd_Aller() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" aller/                     Atteindre un label dans un code en execution", _
		             " goto/                      Go to at specified label in code in execution")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'atteindre un label sp�cifi� dans le code"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   txt/ Coucou"
			Mess_Aide &= CRLF & "   aller/ MonLabel"
			Mess_Aide &= CRLF & "   txt/ Ca va ?"
			Mess_Aide &= CRLF & "  :MonLabel:"
			Mess_Aide &= CRLF & "   txt/ Aurevoir"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Sortie :"
			Mess_Aide &= CRLF & "   Coucou"
			Mess_Aide &= CRLF & "   Aurevoir"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : exe/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to go to in a specified label in your code"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   txt/ Hello"
			Mess_Aide &= CRLF & "   aller/ MyLabel"
			Mess_Aide &= CRLF & "   txt/ How are you?"
			Mess_Aide &= CRLF & "  :MonLabel:"
			Mess_Aide &= CRLF & "   txt/ Bye!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Results :"
			Mess_Aide &= CRLF & "   Hello"
			Mess_Aide &= CRLF & "   Bye!"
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

	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Saut vers :" & Param & ":", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Jump to :" & Param & ":", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End If
	End if

	Retour_CMD = "ALLER/ " & Param ' on renvoie ca a la boucle while de la lecture

	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

