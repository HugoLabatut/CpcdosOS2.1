' Execution d'une commande CpcdosC+ : preparation de la ligne, recherche de la commande et erreurs
'  Les commandes sont dans CMD_*.bas
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes CpcdosC+

' Noms francais et anglais, dans l'ordre de AIDE/. Le numero est celui de Appeler()
#define _NB_COMMANDES 69
Dim Shared CCP_Noms(1 to _NB_COMMANDES, 1 to 2) as CONST ZString ptr = { _
	{ @"aide/", @"help/" }, _
	{ @"rem/", @"rem/" }, _
	{ @"cls/", @"cls/" }, _
	{ @"supprimer/", @"delete/" }, _
	{ @"copier/", @"copy/" }, _
	{ @"renommer/", @"rename/" }, _
	{ @"dossier/", @"folder/" }, _
	{ @"rep/", @"dir/" }, _
	{ @"txt/", @"txt/" }, _
	{ @"fix/", @"set/" }, _
	{ @"demarrer/", @"start/" }, _
	{ @"iug/", @"gui/" }, _
	{ @"fenetre/", @"window/" }, _
	{ @"imagebox/", @"picturebox/" }, _
	{ @"bouton/", @"button/" }, _
	{ @"textebloc/", @"textblock/" }, _
	{ @"textebox/", @"textbox/" }, _
	{ @"barreprogression/", @"progressbar/" }, _
	{ @"checkbox/", @"checkbox/" }, _
	{ @"explorer/", @"explorer/" }, _
	{ @"listbox/", @"listbox/" }, _
	{ @"actualiser/", @"refresh/" }, _
	{ @"decompresser/", @"decompress/" }, _
	{ @".titre", @".title" }, _
	{ @".nom", @".name" }, _
	{ @".texte", @".text" }, _
	{ @".pid", @".pid" }, _
	{ @".handle", @".handle" }, _
	{ @".valeur", @".value" }, _
	{ @".parametres", @".parameters" }, _
	{ @".couleurfenetre", @".windowcolor" }, _
	{ @".couleurfond", @".backcolor" }, _
	{ @".couleurtitre", @".titlecolor" }, _
	{ @".couleurtexte", @".textcolor" }, _
	{ @".icone", @".icon" }, _
	{ @".imgtitre", @".titleimg" }, _
	{ @".image", @".image" }, _
	{ @".opacite", @".opacity" }, _
	{ @".px", @".px" }, _
	{ @".py", @".py" }, _
	{ @".tx", @".sx" }, _
	{ @".ty", @".sy" }, _
	{ @".evenement", @".event" }, _
	{ @"creer/", @"create/" }, _
	{ @"si/", @"if/" }, _
	{ @"fin/", @"end/" }, _
	{ @"stop/", @"stop/" }, _
	{ @"pos/", @"loc/" }, _
	{ @"stopk/", @"stopk/" }, _
	{ @"aller/", @"goto/" }, _
	{ @"retour/", @"return/" }, _
	{ @"fonction/", @"function/" }, _
	{ @"cmd/", @"cmd/" }, _
	{ @"ouvrir/", @"open/" }, _
	{ @"ecrire/", @"write/" }, _
	{ @"ping/", @"ping/" }, _
	{ @"telecharger/", @"download/" }, _
	{ @"ccp/", @"ccp/" }, _
	{ @"exe/", @"exe/" }, _
	{ @"message/", @"msgbox/" }, _
	{ @"serveur/", @"server/" }, _
	{ @"client/", @"client/" }, _
	{ @"LOGIN/", @"LOGIN/" }, _
	{ @"fermer/", @"close/" }, _
	{ @"sys/", @"sys/" }, _
	{ @"couleurc/", @"colorf/" }, _
	{ @"couleurf/", @"colorb/" }, _
	{ @"declarer/", @"declare/" }, _
	{ @"dos/", @"dos/" } _
}

Function _CCP_CMD__.Lancer() as String : On local Error Goto Intercept_Error
	Select case Preparer()
		case 0
			return Retour_CMD
		case 1
			Executer(Chercher_Nom(1))
	End select
	
	Conclure()
	return Retour_CMD

	exit function
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Function

' Rendre la ligne executable : commentaires, options \#, fonctions, variables et calculs
Function _CCP_CMD__.Preparer() as integer : On local Error Goto Intercept_Error
	Dim Ligne_Prete			as integer = 0
	Dim Non_Remplace 		as integer = 0
	Dim Non_Fonction 		as integer = 0
	
	' La VM CCPC a deja fait ce qui precede l'execution de la commande (CCPC.bi)
	IF Param_1 <= _CCPC_LIGNE_PRETE Then
		Param_1 = _CCPC_LIGNE_PRETE - Param_1
		Ligne_Prete = 1
	End if
	
	' Recuperer les identifiants uniques
	Auth_Kernel				= CPCDOS_INSTANCE.get_id_kernel		(_CLE_)
	Auth_OS					= CPCDOS_INSTANCE.get_id_OS			(_CLE_)
	Auth_Utilisateur		= CPCDOS_INSTANCE.get_id_Utilisateur(_CLE_)
	Auth_PID				= CPCDOS_INSTANCE.get_id_PID		(_CLE_)
	Auth_TID				= CPCDOS_INSTANCE.get_id_TID		(_CLE_)
	
	' Supprimer toutes les espaces et/ou tabulations sur la gauche
	_COMMANDE_ = LTRIM(LTRIM(_COMMANDE_), CHR(09))
	
	' OPTIMISATION : La syntaxe CpcdosC+ n'a aucune commande faisant moins de 3 caracteres
	If LEN(_COMMANDE_) < 3 Then return 0

	' OPTIMISATION : Si la commande est "REM/" on quitte la fonction
	IF Ligne_Prete = 0 Then
	Scope
		Dim Test_REM as Integer = Instr(Ucase(_COMMANDE_), "REM/")
		Dim Test_CMD as Integer = 0
		
		' Si elle est presente, on verifie sa syntaxe
		If Test_REM > 0 Then
			IF NOT SHELLCCP.CCP_Verifier_Syntaxe(_COMMANDE_, Test_REM) > 10 Then return 0
		End if
		
		' Si la ligne commence par // ou par ' alors c'est un commentaire
		IF INSTR(_COMMANDE_, "// ") = 1 OR INSTR(_COMMANDE_, "//" & CHR(09)) = 1 OR INSTR(_COMMANDE_, "///") = 1 OR INSTR(_COMMANDE_, "' ") = 1 OR INSTR(_COMMANDE_, "''") = 1 Then return 0
	End Scope
	End if

	Commande = _COMMANDE_

	Affichage = CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran
	Niveau_2 = 2

	if Param_1 >= 330 Then
		RetourVAR = Param_2
	Else
		RetourVAR = ""
	end if

	
	IF Ligne_Prete = 0 Then DEBUG("[SHELL CC+] > " & Commande, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	
	IF Ligne_Prete = 1 Then
		' Seules ces deux options restent en fin de ligne
		IF Right(Commande, 7) = "\#PAUSE" Then
			Commande = Left(Commande, len(Commande) - 7)
			IF RetourVAR = "" Then RetourVAR = "#PAUSE"
		End if
		IF Right(Commande, 8) = "\#SAMEID" Then
			Commande = Left(Commande, len(Commande) - 8)
			SAME_ID = true
		End if
	Else ' Preparation de la ligne
	
	IF INSTR(Commande, "﻿") > 0 Then ' UTF-8
		Message_erreur = ERRAVT("AVT_079", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". Des erreurs peuvent se produire.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". Error can be requested.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
		
		testCMD = 1
		CommTrouve = 1
		return 2
	ElseIF INSTR(Commande, "��") > 0 Then ' UTF 16 Big Endian
		Message_erreur = ERRAVT("AVT_079", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". Des erreurs peuvent se produire.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". Error can be requested.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
		
		testCMD = 1
		CommTrouve = 1
		return 2
	ElseIF INSTR(Commande, "��") > 0 Then ' UTF 16 Little Endian
		Message_erreur = ERRAVT("AVT_079", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". Des erreurs peuvent se produire.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". Error can be requested.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
		
		testCMD = 1
		CommTrouve = 1
		return 2
	End if

	
	' Si le parametre \#Non-var est present alors on ne remplace pas la variable
	IF Instr(ucase(Commande), "\#NO") > 0 then
		IF Instr(ucase(Commande), "\#NON-VAR") > 0 then
			Non_Remplace = 1
			Commande = MID(Commande, 1, Instr(ucase(Commande), "\#NON-VAR")-1)
		elseIF Instr(ucase(Commande), "\#NO-VAR") > 0 then
			Non_Remplace = 1
			Commande = MID(Commande, 1, Instr(ucase(Commande), "\#NO-VAR")-1)
		elseIF Instr(ucase(Commande), "\#NO-FN") > 0 then
			Non_Fonction = 1
			Commande = MID(Commande, 1, Instr(ucase(Commande), "\#NO-FN")-1)
		elseIF Instr(ucase(Commande), "\#NON-FN") > 0 then
			Non_Fonction = 1
			Commande = MID(Commande, 1, Instr(ucase(Commande), "\#NON-FN")-1)
		end if
	else
		Non_Remplace = 0
		Non_Fonction = 0
	end if
	
	' Verifier que le parametre PAUSE est present
	IF Instr(ucase(Commande), "\#PAUSE") > 0 then
		' Verifier qu'il n'y a pas autre chose
		IF RetourVAR = "" Then
			RetourVAR = "#PAUSE"
		End if
		
		Commande = MID(Commande, 1, Instr(ucase(Commande), "\#PAUSE")-1)
	end if
	
	' Conserver l'identifiant
	IF Instr(UCASE(Commande), "\#SAMEID") > 0 Then
		' Enlever l'argument a la fin
		Commande = Mid(Commande, 1, Instr(UCASE(Commande), "\#SAMEID") - 1)
		
		' Et signaler l'activation de SAME_ID
		SAME_ID = true
	End if
	
	' Contexte clic droit
	if Instr(Ucase(Commande), "#CTX_TEXTBOX") > 0 Then
		Presse_Papier()
		return 0
	End if

	' Executer une fonction d'un fichier (DIRECT)
	IF Instr(UCASE(Commande), "##FONCTION=:") > 0 Then
		IF Instr(UCASE(Commande), ":=##") > 10 Then
			Dim Position1 as integer = Instr(UCASE(Commande), "##FONCTION=:") + 12
			Dim Position2 as integer = Instr(UCASE(Commande), ":=##")
			EXEC_FONCTION_FICHIER = MID(Commande, Position1, (Position2) - Position1)

			' Execution des actions des menu contextuels
			if instr(ucase(EXEC_FONCTION_FICHIER), "#CTX_ACTION:") > 0 Then
				Dim commande_action_index as integer = Val(Ltrim(Rtrim(Mid(ucase(EXEC_FONCTION_FICHIER), instr(ucase(EXEC_FONCTION_FICHIER), "#CTX_ACTION:") + 12))))

				Commande = CPCDOS_INSTANCE.SCI_INSTANCE.ContextMenu_INSTANCE.item_list(commande_action_index).action
				DEBUG("[CpcdosC+] Executing context menu action (" & commande_action_index & ") --> " & Commande, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
				EXEC_FONCTION_FICHIER = ""

				' Fermer le menu contextuel si deja ouvert
				CPCDOS_INSTANCE.SCI_INSTANCE.fermer_ContextMenu()
				
				' Executer cmd du clic droit
				Retour_CMD = SHELLCCP.CpcdosCP_SHELL(Commande, _CLE_, NIVEAU_CCP, Param_1, Param_2)
				return 0 
			End if
			Commande = Ltrim(Ltrim(MID(Commande, Position2 + 4), chr(09)))
		End if
	End if
	
	
	IF Non_Fonction = 0 Then
		dim NePasExec as boolean = false
		
		' Si c'est une commande qui veut JUSTEMENT creer un thread pour la fonction
		if Instr(UCASE(Commande), "CMD/") > 0 Then
			IF Instr(UCASE(Commande), "/CMD") > 0 OR Instr(UCASE(Commande), "/THREAD") > 0Then
				NePasExec = true
			end if
		end if
		
		if NePasExec = false Then
			' Demande d'execution d'une fonction d'un fichier CpcdosC+
			IF Instr(UCASE(Commande), "/F:") > 0 AND Instr(UCASE(Commande), "(") > Instr(UCASE(Commande), "/F:") AND Instr(UCASE(Commande), ")") > Instr(UCASE(Commande), "(") Then 
				Commande = SHELLCCP.CCP_Function(Commande, EXEC_FONCTION_FICHIER, _CLE_, NIVEAU_CCP, Param_1, Param_2)
				if mid(Commande, 1, 4) = "ERR_" Then
					Retour_CMD = Commande
					return 0
				end if
			END IF
		End if
	End if
	
	' 
	IF Instr(UCASE(Commande), "/FN:") > 0 AND Instr(UCASE(Commande), "(") > Instr(UCASE(Commande), "/F:") AND Instr(UCASE(Commande), ")") > Instr(UCASE(Commande), "(") Then 
		Non_Remplace = 1
		' Slash_FN_Presend = TRUE
	END IF
	
	' Verifier a nouveau que la commande fait au moins 3 caracteres
	IF LEN(Commande) < 3 Then 
		' DEBUG("[SHELL CC+] > Erreur de syntaxe ''" & Commande & "''.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Retour_CMD = ""
		return 0
	End if
	
	' Si il y a 2 '%' alors on va verifier si c'est une variable. Si oui on le remplace (OPTIMISATION)
	If InstrREV(Commande, "%") > Instr(Commande, "%") THEN
		' Remplacer toutes les variables par leur contenu
		IF Non_Remplace = 0 then Commande = SHELLCCP.CCP_Rempl_VAR(Commande, NIVEAU_CCP, Auth_Kernel, Auth_OS , Auth_Utilisateur, Auth_PID, Auth_TID, RetourVAR)
		if Commande = CPCDOS_INSTANCE._CONTENU_IMPROPABLE then return 2 ' Variable introuvable
	end if
	
	' Si on execute une fonction on cree une nouvelle CLE ID APRES avoir charger
	'  le contenu des %variables% en arguments
	' IF NOT EXEC_FONCTION_FICHIER = "" THEN
		' IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			' IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				' DEBUG("[CpcdosC+] Redefinition de la cle d'identification de fonction", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			' Else
				' DEBUG("[CpcdosC+] Redefinition key ID for function", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			' End If
		' End if
		
		' ' Redefinition des cle d'identifications
		' Auth_TID = int(Auth_TID + CPCDOS_INSTANCE.Generer_RND(1, 99))
		' _CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
		
		' IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			' DEBUG("[OK] --> CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & " (TID:" & Auth_TID & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		' End if	
	' END IF
	
	' Calculer
	IF Instr(UCASE(Commande), "/C(") > 0 Then Commande = SHELLCCP.CCP_Calcul(Commande)
	
	End if ' Preparation de la ligne
	
	' Verifer si c'est pas un label
	If InstrREV(Commande, ":") > Instr(Commande, ":") Then VerifierLabel = 1
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 1 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Tentative d'execution : " & Commande & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Commande) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Ready to executing : " & Commande & CRLF & " - CleID:" & Auth_PID & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(Auth_PID, 10) & CRLF & " - Size:" & LEN(Commande) & " bytes" & CRLF & " - Niveau:" & NIVEAU_CCP & CRLF & " - idKernel:" & Auth_Kernel & CRLF & " - idOS:" & Auth_OS & CRLF & " - idUtilisateur:" & Auth_Utilisateur & CRLF & " - PID:" & Auth_PID & CRLF & " - TID:" & Auth_TID, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	End if

	' Verifier a nouveau que la commande fait au moins 3 caracteres
	IF LEN(Commande) < 3 Then 
		' DEBUG("[SHELL CC+] > Erreur de syntaxe ''" & Commande & "''.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Retour_CMD = ""
		return 0
	End if

	IF Reconnaitre() = 0 Then return 2


	' Trace CCPC : commande reconnue + ligne finale (apres /F:, %var% et /C)
	IF SHELLCCP.TRACE_ACTIF > 0 AND Ligne_Prete = 0 Then SHELLCCP.CCP_Trace("C", OnCherche, Str(NIVEAU_CCP), Commande)

	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[SHELL CC+] > Execution de : " & Commande, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
	Else
		DEBUG("[SHELL CC+] > Executing : " & Commande, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
	End if
	
	return 1

	exit function
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Function

' Trouver la commande dans la ligne : OnCherche, CommPosition et TailleComm. Retourne 0 si elle est inconnue
Function _CCP_CMD__.Reconnaitre() as integer : On local Error Goto Intercept_Error
	Dim Position_CMD			as integer = 0
	Dim tst_Cap				as String
	Dim CMD_tst				as String
	
	' Ceci ameliore l'aspect du CpcdosC+ en terme de recherche des bonnes commandes
	CMD_tst = UCASE(Commande)
	OnCherche = ""
	
	' A partir d'ici, nous n'avions plus d'espaces au debut
	'  On cherche donc le prochain espace et on a la CMD!
	Position_CMD = 0
	Dim Position_CMD_FIN as integer = 0

	Dim Arrob as boolean = false
	
	' Capturer la cmd au la prochaine espace apres '/'
	Position_CMD_FIN = Instr(CMD_tst, CHR(32))
	if Position_CMD_FIN > 0 Then
		tst_Cap = MID(CMD_tst, 1, Position_CMD_FIN - 1)
	Else
		tst_Cap = CMD_tst
	End if
	IF NOT tst_Cap = "" then
		IF MID(tst_Cap, 1, 1) = CHR(64) Then ' Caractere '@'
			Position_CMD = Position_CMD_FIN
			Arrob = true

			' Chercher le prochain espace apres l'espace precedent
			Position_CMD_FIN = Instr(Position_CMD + 1, CMD_tst, CHR(32))
			if Position_CMD_FIN > 0 Then
				tst_Cap = MID(CMD_tst, 1, Position_CMD_FIN - 1)
			Else
				tst_Cap = CMD_tst
			End if
		End if
	Else
		tst_Cap = CMD_tst
	END IF

	' Memoire de resolution de commande : le resultat ne depend que du premier mot.
	'  Une case par mot, choisie par une petite somme de ses caracteres.
	Static cache_tst_cap(0 to 63) as String
	Static cache_oncherche(0 to 63) as String
	Static cache_taillecomm(0 to 63) as integer
	Dim cache_case as uinteger = len(tst_Cap)

	For Boucle as integer = 0 to len(tst_Cap) - 1
		cache_case = cache_case * 5 + tst_Cap[Boucle]
	Next Boucle
	cache_case = cache_case AND 63

	if len(tst_Cap) > 0 AND cache_tst_cap(cache_case) = tst_Cap Then
		OnCherche = cache_oncherche(cache_case)
		TailleComm = cache_taillecomm(cache_case)
		CommPosition = Position_CMD
	else

	for Boucle as integer = 1 to SHELLCCP._MAX_CMD_CCP
		if boucle > SHELLCCP._MAX_CMD_CCP then exit for
	
		' DEV temporaire: Si commande vide alors on saute
		'  directement aux commandes graphiques
		IF SHELLCCP.Liste_CMD_FR(boucle) = "" AND boucle < 128 Then boucle = 128

		' Chercher la syntaxe Anglophone
		IF Instr(tst_Cap, SHELLCCP.Liste_CMD_EN(Boucle)) > 0 Then
			if Mid(SHELLCCP.Liste_CMD_EN(Boucle), 1, 1) = "." Then 
				dim cap_tmp as string = Ltrim(Ltrim(Rtrim(Rtrim(Rtrim(Rtrim(tst_Cap ), chr(10)), chr(13)), chr(09))), CHR(09))

				if NOT Instr(cap_tmp, ".") > 0 Then
					if Arrob = false Then
						if Instr(cap_tmp, "./") > 0 OR Instr(cap_tmp, ".\") > 0 Then exit for ' il s'agit purement d'un path
						if Instr(cap_tmp, "/.") > 0 OR Instr(cap_tmp, "\.") > 0 Then exit for ' il s'agit purement d'un path
						if Instr(cap_tmp, " = ") > 0 Then
							if Instr(cap_tmp, ".") > Instr(cap_tmp, " = ") Then
								exit for
							End if
						End if
					End if
				End if
			End if

			TailleComm = LEN(SHELLCCP.Liste_CMD_EN(Boucle))
			CommPosition = Position_CMD
			OnCherche = Lcase(SHELLCCP.Liste_CMD_EN(Boucle))
			Exit for
		End if
		
		' Chercher la syntaxe Francophone
		IF Instr(tst_Cap, SHELLCCP.Liste_CMD_FR(Boucle)) > 0 Then
			if Mid(SHELLCCP.Liste_CMD_EN(Boucle), 1, 1) = "." Then 
				dim cap_tmp as string = Rtrim(Ltrim(tst_Cap, chr(10)), chr(13))

				if Instr(cap_tmp, ".") > 0 Then
					if Arrob = false Then
						if Instr(cap_tmp, "./") > 0 OR Instr(cap_tmp, ".\") > 0 Then exit for ' il s'agit purement d'un path
						if Instr(cap_tmp, "/.") > 0 OR Instr(cap_tmp, "\.") > 0 Then exit for ' il s'agit purement d'un path
						if Instr(cap_tmp, " = ") > 0 Then
							if Instr(cap_tmp, ".") > Instr(cap_tmp, " = ") Then
								exit for
							End if
						End if
					End if
				End if
			End if

			Static _warned_fr(100) as boolean
			If Boucle >= 0 AND Boucle <= 100 Then   ' verifier les bornes AVANT l'acces tableau (FB n'a pas de court-circuit sur AND)
				If NOT _warned_fr(Boucle) Then
					_warned_fr(Boucle) = true
					Debug("/!\ French syntax is deprecated and will be removed in future major release ! You should use " & SHELLCCP.Liste_CMD_EN(Boucle) & " instead", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End If
			End If
			TailleComm = LEN(SHELLCCP.Liste_CMD_FR(Boucle))
			CommPosition = Position_CMD
			OnCherche = Lcase(SHELLCCP.Liste_CMD_FR(Boucle))
			Exit for
		End if
		
	Next Boucle

	IF NOT OnCherche = "" Then
		cache_tst_cap(cache_case) = tst_Cap
		cache_oncherche(cache_case) = OnCherche
		cache_taillecomm(cache_case) = TailleComm
	End if
	end if
	
	IF OnCherche = "" Then return 0 Else return 1

	exit function
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Function

' Numero de OnCherche dans CCP_Noms, a partir de Premier. 0 : aucun
Function _CCP_CMD__.Chercher_Nom(byval Premier as integer) as integer
	IF Len(OnCherche) = 0 Then return 0
	
	For Boucle as integer = Premier to _NB_COMMANDES
		IF CCP_strcmp(strptr(OnCherche), CCP_Noms(Boucle, 1)) = 0 Then return Boucle
		IF CCP_strcmp(strptr(OnCherche), CCP_Noms(Boucle, 2)) = 0 Then return Boucle
	Next Boucle
	
	return 0
End Function

Sub _CCP_CMD__.Executer(byval Numero as integer)
	CommTrouve = 0
	IF Numero = 0 Then exit sub
	
	Fini = 1
	CommTrouve = 1
	Appeler(Numero)
	IF Fini = 1 Then exit sub
	
	' AIDE/ : la commande demandee affiche son aide, ou toutes ajoutent leur ligne a la liste
	CommTrouve = 0
	IF AfficherAide = 1 Then
		For Boucle as integer = Numero + 1 to _NB_COMMANDES
			Appeler(Boucle)
		Next Boucle
	Else
		Numero = Chercher_Nom(Numero + 1)
		IF Numero > 0 Then
			CommTrouve = 1
			Appeler(Numero)
		End if
	End if
End Sub

Sub _CCP_CMD__.Appeler(byval Numero as integer)
	Select case as const Numero
		case 1 : Cmd_Aide()
		case 2 : Cmd_Rem()
		case 3 : Cmd_Cls()
		case 4 : Cmd_Supprimer()
		case 5 : Cmd_Copier()
		case 6 : Cmd_Renommer()
		case 7 : Cmd_Dossier()
		case 8 : Cmd_Rep()
		case 9 : Cmd_Txt()
		case 10 : Cmd_Set()
		case 11 : Cmd_Demarrer()
		case 12 : Cmd_IUG()
		case 13 : Cmd_Fenetre()
		case 14 : Cmd_Imagebox()
		case 15 : Cmd_Bouton()
		case 16 : Cmd_Textebloc()
		case 17 : Cmd_Textebox()
		case 18 : Cmd_Barreprogression()
		case 19 : Cmd_Checkbox()
		case 20 : Cmd_Explorer()
		case 21 : Cmd_Listbox()
		case 22 : Cmd_Actualiser()
		case 23 : Cmd_Decompresser()
		case 24 : Cmd_Prop_Titre()
		case 25 : Cmd_Prop_Nom()
		case 26 : Cmd_Prop_Texte()
		case 27 : Cmd_Prop_Pid()
		case 28 : Cmd_Prop_Handle()
		case 29 : Cmd_Prop_Valeur()
		case 30 : Cmd_Prop_Parametres()
		case 31 : Cmd_Prop_Couleurfenetre()
		case 32 : Cmd_Prop_Couleurfond()
		case 33 : Cmd_Prop_Couleurtitre()
		case 34 : Cmd_Prop_Couleurtexte()
		case 35 : Cmd_Prop_Icone()
		case 36 : Cmd_Prop_Imgtitre()
		case 37 : Cmd_Prop_Image()
		case 38 : Cmd_Prop_Opacite()
		case 39 : Cmd_Prop_Px()
		case 40 : Cmd_Prop_Py()
		case 41 : Cmd_Prop_Tx()
		case 42 : Cmd_Prop_Ty()
		case 43 : Cmd_Prop_Evenement()
		case 44 : Cmd_Creer()
		case 45 : Cmd_Si()
		case 46 : Cmd_Fin()
		case 47 : Cmd_Stop()
		case 48 : Cmd_Pos()
		case 49 : Cmd_Stopk()
		case 50 : Cmd_Aller()
		case 51 : Cmd_Retour()
		case 52 : Cmd_Fonction()
		case 53 : Cmd_Cmd()
		case 54 : Cmd_Ouvrir()
		case 55 : Cmd_Ecrire()
		case 56 : Cmd_Ping()
		case 57 : Cmd_Telecharger()
		case 58 : Cmd_Ccp()
		case 59 : Cmd_Exe()
		case 60 : Cmd_Message()
		case 61 : Cmd_Serveur()
		case 62 : Cmd_Client()
		case 63 : Cmd_Login()
		case 64 : Cmd_Fermer()
		case 65 : Cmd_Sys()
		case 66 : Cmd_Couleurc()
		case 67 : Cmd_Couleurf()
		case 68 : Cmd_Declarer()
		case 69 : Cmd_Dos()
	End select
End Sub

Function _CCP_CMD__.Lire_Param(byval P1 as integer, byref P2 as String) as integer : On local Error Goto Intercept_Error
	' Tester la syntaxe
	testCMD	= SHELLCCP.CCP_Verifier_Syntaxe(Commande, CommPosition)
	IF testCMD > 10 Then return 0
	
	' Entre 1-5 = Pas d'affichage via le @, @$ ou @#
	IF testCMD > 0 AND testCMD < 6 Then
		Affichage = 0
		IF testCMD = 3 Then SHELLCCP.CpcdosCP_SHELL("SET/ " & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour & " = \#NULL", _CLE_, NIVEAU_CCP, P1, P2) : RetourVAR = _CLE_ & "N" & NIVEAU_CCP & "->" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
		if testCMD = 2 Then RetourVAR = "$>" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour ' ajouter une securite ?
	Else
		Affichage = 1
	End if
	
	' Recuperer les Parametres
	Param = MID(Commande, CommPosition + TailleComm + 2)
	return 1

	exit function
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Function

Sub _CCP_CMD__.Ajouter_Aide(byref Francais as String, byref Anglais as String)
	IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		CommandesAide &= CRLF & Francais
	Else
		CommandesAide &= CRLF & Anglais
	End if
End Sub

Sub _CCP_CMD__.Afficher_Aide()
	DEBUG(Mess_Aide, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	testCMD = 0
	AfficherAide = 0
End Sub

' Afficher la liste de AIDE/, ouvrir le fichier donne a la place d'une commande, ou signaler l'erreur
Sub _CCP_CMD__.Conclure() : On local Error Goto Intercept_Error
	IF LEN(CommandesAide) > 1 then
	REM IF CommandesAide <> "" then
		DEBUG(CommandesAide, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.couleur_normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, Aide_Retour)

		CommandesAide = ""
	else

		IF VerifierLabel = 0 then ' Si ce n'est pas non plus un label
			IF CommTrouve = 0 then
			
				' Verifier si c'est pas un fichier a executer
				dim ProbableFichier as String = _COMMANDE_
				' Obtenir le path courant si le path n'est pas abolue mais relative
				if NOT instr(ProbableFichier, ":") > 0 Then ProbableFichier = CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_ExeEnCours(2) & "\" & ProbableFichier
				

				
				ProbableFichier = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(ProbableFichier, CHR(09)), CR), LF)), CHR(09))), TRUE, TRUE, FALSE)

				if CPCDOS_INSTANCE.Fichier_Existe(ProbableFichier) = true then
					' C'est un fichier existant !
					if CPCDOS_INSTANCE.Executer_Fichier(ProbableFichier, _CLE_) = false then
						DEBUG("[CpcdosC+] Unknow file format '" & ProbableFichier & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						Retour_CMD = "ERR_009"
					End if
					
				else
					Message_erreur = ERRAVT("ERR_009", 0)
					IF Numero_de_Ligne > 0 Then Message_erreur = "(lgn:" & Numero_de_Ligne & ") " & Message_erreur
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					
					' IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
						' CpcdosCP_SHELL("Msgbox/ " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & ". /TITLE:ERR_009 : " & Nom_Fichier_DBG & ":" & Numero_de_Ligne & " - CpcdosC+ Shell /ERROR:3", _CLE_, NIVEAU_CCP, Param_1, Param_2)
					' End if
					
					Retour_CMD = "ERR_009"
				End if
			End if
		End if
	END IF
	IF testCMD > 10 Then
		Message_erreur = ERRAVT("ERR_010", 0)
		IF Numero_de_Ligne > 0 Then Message_erreur = "(" & Nom_Fichier_DBG & ":" & Numero_de_Ligne & ") " & Message_erreur
		DEBUG("[SHELL CC+] > " & Message_erreur & " " & CHR(34) & _COMMANDE_ & CHR(34) & " -> '" & CHR(testCMD - 10) & "'.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Erreur, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		' IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE then 
			' CpcdosCP_SHELL("Msgbox/ " & Message_erreur & " " & CHR(34) & _COMMANDE_ & CHR(34) & " -> '" & CHR(testCMD - 10) & " /TITLE:ERR_010:" & Nom_Fichier_DBG & ":" & Numero_de_Ligne & " - CpcdosC+ Shell /ERROR:3", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		' End if
		
		Retour_CMD = "ERR_010"
	End if

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' Menu du clic droit dans un textebox : #CTX_TEXTBOX_COPY, CUT, PAST et DEL suivis de son nom
Sub _CCP_CMD__.Presse_Papier() : On local Error Goto Intercept_Error

	' Copier le contenu d'un textebox
	IF Instr(Ucase(Commande), "#CTX_TEXTBOX_COPY ") > 0 Then
		Dim NomTextebox as String = Mid(Commande, Instr(Ucase(Commande), "#CTX_TEXTBOX_COPY ") + Len("#CTX_TEXTBOX_COPY "))
		
		for INDEX_Textbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom) = NomTextebox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					
					DEBUG("[CPCDOS] CTX TEXT COPY : '" & CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")

					' EFFECTUER UNE COPIE (selection prioritaire)
					Dim Sel_Debut_COPY as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Debut
					Dim Sel_Fin_COPY as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Fin
					Dim HasSelection_COPY as boolean = FALSE
					If Sel_Debut_COPY >= 0 And Sel_Fin_COPY > Sel_Debut_COPY Then
						If CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.Console = TRUE Then
							Dim TIS_COPY as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Terminal_InputStart
							If Sel_Fin_COPY > TIS_COPY Then
								If Sel_Debut_COPY < TIS_COPY Then Sel_Debut_COPY = TIS_COPY
								If Sel_Fin_COPY > Sel_Debut_COPY Then HasSelection_COPY = TRUE
							End If
						Else
							HasSelection_COPY = TRUE
						End If
					End If

					If HasSelection_COPY Then
						CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ = Mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Sel_Debut_COPY + 1, Sel_Fin_COPY - Sel_Debut_COPY)
					Else
						CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte
					End If

					' Actualiser l'affichage du textebox pour conserver la selection visible
					CPCDOS_INSTANCE.SCI_INSTANCE.Creer_TextBox(INDEX_Textbox, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).identification_objet.Index_FNT_PARENT)

				
					exit for
				end if
			End if
		Next INDEX_Textbox

		
	End if

	' Couper le contenu d'un textebox
	IF Instr(Ucase(Commande), "#CTX_TEXTBOX_CUT ") > 0 Then
		Dim NomTextebox as String = Mid(Commande, Instr(Ucase(Commande), "#CTX_TEXTBOX_CUT ") + Len("#CTX_TEXTBOX_CUT "))
		
		for INDEX_Textbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom) = NomTextebox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					
					DEBUG("[CPCDOS] CTX TEXT CUT : '" & CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")

					' EFFECTUER UNE COPIE + SUPPRESSION (selection prioritaire)
					Dim Sel_Debut_CUT as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Debut
					Dim Sel_Fin_CUT as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Fin
					Dim HasSelection_CUT as boolean = FALSE
					If Sel_Debut_CUT >= 0 And Sel_Fin_CUT > Sel_Debut_CUT Then
						If CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.Console = TRUE Then
							Dim TIS_CUT as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Terminal_InputStart
							If Sel_Fin_CUT > TIS_CUT Then
								If Sel_Debut_CUT < TIS_CUT Then Sel_Debut_CUT = TIS_CUT
								If Sel_Fin_CUT > Sel_Debut_CUT Then HasSelection_CUT = TRUE
							End If
						Else
							HasSelection_CUT = TRUE
						End If
					End If

					If HasSelection_CUT Then
						CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ = Mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Sel_Debut_CUT + 1, Sel_Fin_CUT - Sel_Debut_CUT)
						CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = Left(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Sel_Debut_CUT) & Mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Sel_Fin_CUT + 1)
						CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.UserEdit_Pos = Sel_Debut_CUT
					Else
						' Fallback historique
						IF CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.Console = TRUE Then
							Dim TIS_CUT as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Terminal_InputStart
							CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ = Mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, TIS_CUT + 1)
							CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = Left(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, TIS_CUT)
							CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.UserEdit_Pos = TIS_CUT
						Else
							CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte
							CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = ""
						End If
					End If

					' Effacer la selection apres couper
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Ancre = -1
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Debut = -1
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Fin   = -1

					' Actualiser l'affichage du textebox
					CPCDOS_INSTANCE.SCI_INSTANCE.Creer_TextBox(INDEX_Textbox, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).identification_objet.Index_FNT_PARENT)

					
				
					exit for
				end if
			End if
		Next INDEX_Textbox

	End if

	' Coller le contenu d'un textebox
	IF Instr(Ucase(Commande), "#CTX_TEXTBOX_PAST ") > 0 Then
		Dim NomTextebox as String = Mid(Commande, Instr(Ucase(Commande), "#CTX_TEXTBOX_PAST ") + Len("#CTX_TEXTBOX_PAST "))
		
		for INDEX_Textbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom) = NomTextebox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					
					DEBUG("[CPCDOS] CTX TEXT PAST : '" & CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__ & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")							
					
					' EFFECTUER UN COLLER (remplacer la selection si presente)
					Dim position_curseur as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.UserEdit_Pos
					Dim Sel_Debut_PASTE as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Debut
					Dim Sel_Fin_PASTE as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Fin
					Dim HasSelection_PASTE as boolean = FALSE
					If Sel_Debut_PASTE >= 0 And Sel_Fin_PASTE > Sel_Debut_PASTE Then
						If CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.Console = TRUE Then
							Dim TIS_PSEL as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Terminal_InputStart
							If Sel_Fin_PASTE > TIS_PSEL Then
								If Sel_Debut_PASTE < TIS_PSEL Then Sel_Debut_PASTE = TIS_PSEL
								If Sel_Fin_PASTE > Sel_Debut_PASTE Then HasSelection_PASTE = TRUE
							End If
						Else
							HasSelection_PASTE = TRUE
						End If
					End If

					If HasSelection_PASTE Then
						CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = Left(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Sel_Debut_PASTE) & Mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, Sel_Fin_PASTE + 1)
						position_curseur = Sel_Debut_PASTE
					End If

					' En mode console, forcer le collage dans la zone de saisie
					IF CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.Console = TRUE Then
						Dim TIS_PASTE as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Terminal_InputStart
						IF position_curseur < TIS_PASTE Then position_curseur = Len(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte)
					End If

					' Placer le texte o� est positionn� le curseur
					Dim Traitement as string = mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, 1, position_curseur) & CPCDOS_INSTANCE.__PRESSE_PAPIER_TEXTE__
					
					' Positionner apres le texte coll�
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.UserEdit_Pos = len(Traitement)

					' Completer la fin du texte
					Traitement +=  mid(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, position_curseur)

					'Mettre a jour
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = Traitement

					' Effacer la selection apres coller
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Ancre = -1
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Debut = -1
					CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Sel_Fin   = -1

					' Actualiser l'affichage du textebox
					CPCDOS_INSTANCE.SCI_INSTANCE.Creer_TextBox(INDEX_Textbox, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).identification_objet.Index_FNT_PARENT)

				
					exit for
				end if
			End if
		Next INDEX_Textbox
	End if

	' Supprimer le contenu d'un textebox
	IF Instr(Ucase(Commande), "#CTX_TEXTBOX_DEL ") > 0 Then
		Dim NomTextebox as String = Mid(Commande, Instr(Ucase(Commande), "#CTX_TEXTBOX_DEL ") + Len("#CTX_TEXTBOX_DEL "))
		
		for INDEX_Textbox as integer = 0 to CPCDOS_INSTANCE._MAX_GUI_TEXTBOX

			if ucase(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Identification_Objet.Nom) = NomTextebox Then

				Dim _cle_win_Auth_Kernel			as uinteger = CPCDOS_INSTANCE.get_id_kernel		(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_OS				as uinteger = CPCDOS_INSTANCE.get_id_OS			(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)
				Dim _cle_win_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(INDEX_Textbox).Identification_Objet._CLE_)

				if _cle_win_Auth_Kernel = Auth_Kernel AND _cle_win_Auth_OS = Auth_OS AND _cle_win_Auth_Utilisateur = Auth_Utilisateur Then 
					
					DEBUG("[CPCDOS] CTX TEXT DELETED", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")

					' EFFACER
					' En mode console, ne supprimer que la zone de saisie
					IF CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.Console = TRUE Then
						Dim TIS_DEL as integer = CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Terminal_InputStart
						CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = Left(CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte, TIS_DEL)
						CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).PROP_TYPE.UserEdit_Pos = TIS_DEL
					Else
						CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).Texte = ""
					End If

					' Actualiser l'affichage du textebox
					CPCDOS_INSTANCE.SCI_INSTANCE.Creer_TextBox(INDEX_Textbox, CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__TEXTBOX(INDEX_Textbox).identification_objet.Index_FNT_PARENT)

					
				
					exit for
				end if
			End if
		Next INDEX_Textbox
	End if

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

