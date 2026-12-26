' Commandes CpcdosC+ : Fichiers et dossiers
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Fichiers et dossiers

' ===============================================================
' SUPPRIMER/  DELETE/
' Commande d'effacement de l'ecran
Sub _CCP_CMD__.Cmd_Supprimer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" supprimer/                 Supprimer un fichier", _
		             " delete/                    Delete a file")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Supprimer'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de supprimer un fichier d'un support"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Supprimer/ MonDossier/MonFichier.log"
			Mess_Aide &= CRLF & "   Supprimer/ ../fichier.txt"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir que cpcdos supporte les deux formats '\' ou '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : copier/ , deplacer/ , ouvrir/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Delete'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to delete a file from device"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :"
			Mess_Aide &= CRLF & "   Delete/ MyDirectoy/MyFile.log"
			Mess_Aide &= CRLF & "   delete/ MyFile.cpc"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Good to know that cpcdos can support path formats '\' or '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : copy/ , move/ , open/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	
	SCOPE
	' ====================================================================
	
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Effacement du fichier '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Deleting file '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF
	
	' INFO DU 29/09 : Faire une suppression avec l'option securise (plus lent)
	' INDEPENDANCE DOS --> Creer la fonction de suppression de fichier depuis CPinti Core
	
	
	Dim Resultat as integer = kill(Param) ' Utilisation Temporaire du CRT0 FreeBasic --> DOS
	
	If Resultat <> 0 Then
		' ERREUR
		DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		Dim Message_erreur as String = ERRAVT("ERR_061", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	Else
		' OK
		DEBUG("OK", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fichier '" & Param & "' a ete supprime!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] The file '" & Param & "' has been deleted!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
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
' COPIER/  COPY/
' Commande d'effacement de l'ecran
Sub _CCP_CMD__.Cmd_Copier() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" copier/                    Copier un fichier dans un dossier", _
		             " copy/                      Copy a file in a directory")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Copier'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de copier un fichier source dans un dossier"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Parametres disponibles :"
			Mess_Aide &= CRLF & "    /Progression:NomDeVariable -> Stocke le pourcentage de la progression en cours"
			Mess_Aide &= CRLF & "    /Octets:NomDeVariable -> Stocke le nombre d'octets copie de la progression en cours"
			Mess_Aide &= CRLF & "    /OctetsParSec:NomDeVariable -> Stocke le nombre d'octets copie par secondes"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Copier/ MonDossier/MonFichier.log MonAutreDossier/MonFichier.log"
			Mess_Aide &= CRLF & "   Copier/ fichier.txt, MonDossier"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Vous pouvez recuperer le pourcentage de la progression depuis un autre thread"
			Mess_Aide &= CRLF & "   via une variable de niveau 5 :"					
			Mess_Aide &= CRLF & "    Copier/ Source.txt, Destination.txt /Progression:MaVariable"
			Mess_Aide &= CRLF & "      --> Et durant la copie, la variable %MaVariable% contient la progression en % de la copie"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Meme chose pour le nombre d'octets copie :"
			Mess_Aide &= CRLF & "    Copier/ Source.txt, Destination.txt /Octets:MaVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Le nombre d'octets par secondes :"
			Mess_Aide &= CRLF & "    Copier/ Source.txt, Destination.txt /OctetsParSec:MaVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Ou les 2 ou 3 parametres en meme temps aussi !"
			Mess_Aide &= CRLF & "    Copier/ Source.txt, Destination.txt /Pogresson:Var1 /octets:Var2 /OctetsParSec:Var3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir que cpcdos supporte les deux formats '\' ou '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : supprimer/ , deplacer/ , ouvrir/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'copy'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to copy a source file"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Avaiable parameters :"
			Mess_Aide &= CRLF & "    /Progression:VariableName -> Put actual pourcentage during copy"
			Mess_Aide &= CRLF & "    /Bytes:VariableName -> Put bytes number during copy"
			Mess_Aide &= CRLF & "    /BytesBySec:VariableName -> Put number of byte copied by secondes"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :"
			Mess_Aide &= CRLF & "   Copy/ MyDirectory/MyFile.log MyOtherDirectory/MyFile.log"
			Mess_Aide &= CRLF & "   Copy/ File.txt, MyDirectory"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  You can get pourcentage during copy from another thread with level 5 variable :"			
			Mess_Aide &= CRLF & "    Copy/ Source.txt, Destination.txt /Progression:MyVariable"
			Mess_Aide &= CRLF & "      --> And during copy, variable %MyVariable% content the % of the copy"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Same thing with bytes :"
			Mess_Aide &= CRLF & "    Copy/ Source.txt, Destination.txt /Bytes:MyVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Count of byte by seconds :"
			Mess_Aide &= CRLF & "    Copy/ Source.txt, Destination.txt /BytesBySec:MyVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Or more parameters in same time!"
			Mess_Aide &= CRLF & "    Copy/ Source.txt, Destination.txt /Progression:Var1 /Bytes:Var2 /BytesBySec:Var3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Good to know that cpcdos can support path formats '\' or '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : delete/ , move/ , open/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	' ====================================================================
	SCOPE
	
	Dim Resultat 			as boolean
	
	Dim PosOctets 			as integer
	Dim PosBytes 			as integer
	
	Dim PosOctetsParSec		as integer
	Dim PosBytesBySec		as integer
	
	Dim Priorite_copie		as integer = 0
	
	Dim Source 				as String
	Dim Destination 		as String
	
	Dim Var_Progression 	as String
	Dim Var_Octets 			as String
	Dim Var_OctetsParSec 	as String
	Dim Var_Annuler 		as String
	Dim GUI_CopyMonitor 	as boolean = false
	Dim Console_CopyMonitor as boolean = false
	Dim Internal_CopyWorker as boolean = false
	Dim Token_InternalCopyWorker as String = " /INTERNALCOPYWORKER"
	Dim Console_ResultVar as String = "CPC_SYS.IO.COPY_CUI.RESULT"
	Dim Console_DoneVar as String = "CPC_SYS.IO.COPY_CUI.DONE"
	Dim Console_CancelVar as String = "CPC_SYS.IO.COPY_CUI.CANCEL"
	
	

	Dim PosProgress as integer = Instr(Ucase(Param), " /PROGRESSION:")
				Dim PosInternalCopyWorker as integer = Instr(Ucase(Param), Token_InternalCopyWorker)
				if PosInternalCopyWorker > 0 Then
					Internal_CopyWorker = true
					Param = Param & " "
					Param = Mid(Param, 1, PosInternalCopyWorker - 1) & " " & Mid(Param, Instr(PosInternalCopyWorker + Len(Token_InternalCopyWorker), Param & " ", " ") + 1)
				End if

				PosProgress = Instr(Ucase(Param), " /PROGRESSION:")
	
	IF NOT INSTR(Param, ",") > 0 Then 
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Pour cette version vous devez separer les arguments par une virgule ',' " & CRLF & "Exemple: COPIER/ FichierA, FichierB", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] For this version, you must separate arguments by a comma ','" & CRLF & "Examble: COPY/ FileA, FileB", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		exit sub
	End if
	
	if PosProgress > 0 Then
		IF PosProgress > Instr(Param, ",") Then
			Var_Progression = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, PosProgress + 14, Instr(PosProgress + 14, Param & " ", " ") - (PosProgress + 14)), CHR(09))), CHR(09)))
			
			Param = Param & " "
			
			' Supprimer le progress
			Param = Mid(Param, 1, PosProgress - 1) & " " & Mid(Param, Instr(PosProgress + 14, Param & " ", " ") + 1)

		Else
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Veuillez placer l'argument '/PROGRESSION' apres le path de destination ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Please put '/PROGRESSION' argument after path destination", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
			exit sub
		End if
	End if
	
	PosOctets = Instr(Ucase(Param), " /OCTETS:")
	PosBytes  = Instr(Ucase(Param), " /BYTES:")

	if PosOctets > 0 OR PosBytes > 0 Then
		IF PosOctets > Instr(Param, ",") Then
			Var_Octets = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, PosOctets + 9, Instr(PosOctets + 9, Param & " ", " ") - (PosOctets + 9)), CHR(09))), CHR(09)))
			
			Param = Param & " "
			
			' Supprimer le octets
			Param = Mid(Param, 1, PosOctets - 1) & " " & Mid(Param, Instr(PosOctets + 9, Param & " ", " ") + 1)
			
		ElseIf PosBytes > Instr(Param, ",") Then
			Var_Octets = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, PosBytes + 8, Instr(PosBytes + 8, Param & " ", " ") - (PosBytes + 8)), CHR(09))), CHR(09)))
			
			Param = Param & " "
			
			' Supprimer le bytes
			Param = Mid(Param, 1, PosBytes - 1) & " " & Mid(Param, Instr(PosBytes + 8, Param & " ", " ") + 1)
			
		Else
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Veuillez placer l'argument '/OCTETS' ou '/BYTES' apres le path de destination ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Please put '/OCTETS' or '/BYTES' argument after path destination", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
			exit sub
		End if
	End if
	
	PosOctetsParSec	= Instr(Ucase(Param), " /OCTETSPARSEC:")
	PosBytesBySec 	= Instr(Ucase(Param), " /BYTESBYSEC:")
	
	if PosOctetsParSec > 0 OR PosBytesBySec > 0 Then
		IF PosOctetsParSec > Instr(Param, ",") Then
			Var_OctetsParSec = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, PosOctetsParSec + 15, Instr(PosOctetsParSec + 15, Param & " ", " ") - (PosOctetsParSec + 15)), CHR(09))), CHR(09)))
			
			Param = Param & " "

			' Supprimer le OctetsParSec
			Param = Mid(Param, 1, PosOctetsParSec - 1) & " " & Mid(Param, Instr(PosOctetsParSec + 15, Param & " ", " "))
			
		ElseIf PosBytesBySec > Instr(Param, ",") Then
			Var_OctetsParSec = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, PosBytesBySec + 13, Instr(PosBytesBySec + 13, Param & " ", " ") - (PosBytesBySec + 13)), CHR(09))), CHR(09)))
			
			Param = Param & " "
			
			' Supprimer le bytesBySec
			Param = Mid(Param, 1, PosBytesBySec - 1) & " " & Mid(Param, Instr(PosBytesBySec + 13, Param & " ", " ") + 1)
			
		Else
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Veuillez placer l'argument '/OctetsParSec' ou '/BytesBySec' apres le path de destination ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Please put '/OctetsParSec' or '/BytesBySec' argument after path destination", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
			exit sub
		End if
	End if
	
	' ==== MAX ===
	IF Instr(Ucase(Param), " /PRIORITE:MAX") > 0 Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITE:MAX") - 1)
		Priorite_copie = 3
	End if
	
	IF Instr(Ucase(Param), " /PRIORITY:MAX") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITY:MAX") - 1)
		Priorite_copie = 3
	End if
	
	' ==== STANDARD ===
	IF Instr(Ucase(Param), " /PRIORITY:STD") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITY:STD") - 1)
		Priorite_copie = 2
	End if
	
	IF Instr(Ucase(Param), " /PRIORITE:STD") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITE:STD") - 1)
		Priorite_copie = 2
	End if
	
	' ==== MINIMAL ====
	IF Instr(Ucase(Param), " /PRIORITY:MIN") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITY:MIN") - 1)
		Priorite_copie = 1
	End if
	
	IF Instr(Ucase(Param), " /PRIORITE:MIN") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITE:MIN") - 1)
		Priorite_copie = 1
	End if
	
	' ==== AUTOMATISEE SELON LE CPU ===
	IF Instr(Ucase(Param), " /PRIORITY:AUTO") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITY:AUTO") - 1)
		Priorite_copie = 0
	End if
	
	IF Instr(Ucase(Param), " /PRIORITE:AUTO") Then
		Param = Mid(Param, Instr(Ucase(Param), " /PRIORITE:AUTO") - 1)
		Priorite_copie = 0
	End if
	
	Param = Rtrim(Param)

	IF NOT INSTR(Param, ",") > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Pour cette version vous devez separer les arguments par une virgule ',' " & CRLF & "Exemple: COPIER/ FichierA, FichierB", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] For this version, you must separate arguments by a comma ','" & CRLF & "Examble: COPY/ FileA, FileB", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if

		exit sub
	End if
	
	Source 		 = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, 1, Instr(Param, ",") - 1)), CHR(09))), CHR(09))
	Destination  = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Param, ",") + 1)), CHR(09))), CHR(09))

	' Corriger les retours chariot parasites dans les chemins de fichiers
	Source      = RTRIM(Source, ANY CHR(13) & CHR(10))
	Destination = RTRIM(Destination, ANY CHR(13) & CHR(10))

	if CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = true AND CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = true Then
		GUI_CopyMonitor = true
		if Var_Progression = "" Then Var_Progression = "CPC_SYS.IO.COPY_GUI.PCT"
		if Var_Octets = "" Then Var_Octets = "CPC_SYS.IO.COPY_GUI.BYTES"
		if Var_OctetsParSec = "" Then Var_OctetsParSec = "CPC_SYS.IO.COPY_GUI.SPEED"
		Var_Annuler = "CPC_SYS.IO.COPY_GUI.CANCEL"

		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.PCT = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.BYTES = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.SPEED = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.CANCEL = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.DONE = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.RESULT = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.SRC = " & CHR(34) & Source & CHR(34), _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.DST = " & CHR(34) & Destination & CHR(34), _CLE_, 3, 0, "")

		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("CMD/ /THREAD[STD] EXE/ & %CPC.REP.KRNL%/CONFIG/ENV_GUI/COPY.CPC", _CLE_, 3, 0, "")
		' Laisser le thread GUI demarrer et s'initialiser avant de lancer la copie
		Sleep 150
		doevents(0)
	ElseIf Internal_CopyWorker Then
		if Var_Progression = "" Then Var_Progression = "CPC_SYS.IO.COPY_CUI.PCT"
		if Var_Octets = "" Then Var_Octets = "CPC_SYS.IO.COPY_CUI.BYTES"
		if Var_OctetsParSec = "" Then Var_OctetsParSec = "CPC_SYS.IO.COPY_CUI.SPEED"
		Var_Annuler = Console_CancelVar
	ElseIf Affichage > 0 Then
		Console_CopyMonitor = true
		if Var_Progression = "" Then Var_Progression = "CPC_SYS.IO.COPY_CUI.PCT"
		if Var_Octets = "" Then Var_Octets = "CPC_SYS.IO.COPY_CUI.BYTES"
		if Var_OctetsParSec = "" Then Var_OctetsParSec = "CPC_SYS.IO.COPY_CUI.SPEED"
		Var_Annuler = Console_CancelVar
	End if
	
	If Internal_CopyWorker = false Then
		IF Not Var_Progression = "" Then
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Copie du fichier '" & Source & "' a '" & Destination & "' (Priorite:" & Priorite_copie & ") ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] File copy '" & Source & "' a '" & Destination & "' (Priority:" & Priorite_copie & ")  ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			END IF
		Else
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Copie du fichier '" & Source & "' a '" & Destination & "' avec " & Var_Progression & " comme indicateur (Priorite:" & Priorite_copie & ") ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] File copy '" & Source & "' a '" & Destination & "' with " & Var_Progression & " like indicator (Priority:" & Priorite_copie & ") ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			END IF
		End if
	End if

	if Console_CopyMonitor Then
		Dim Console_Commande as String
		Dim Console_TotalOctets as UInteger = CPCDOS_INSTANCE.Taille_Fichier(Source)
		Dim Console_Progression as Integer = 0
		Dim Console_Octets as UInteger = 0
		Dim Console_Vitesse as UInteger = 0
		Dim Console_PrecedentPourcent as Integer = -1
		Dim Console_PrecedentOctets as UInteger = 0
		Dim Console_PrecedentVitesse as UInteger = 0
		Dim Console_AttenteTicks as Integer = 0
		Dim Console_Barre as String
		Dim Console_Texte as String
		Dim Console_TailleTexte as String
		Dim Console_TailleTotaleTexte as String
		Dim Console_VitesseTexte as String
		Dim Console_BarreMax as Integer = 32
		Dim Console_BarreRemplie as Integer = 0

		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Var_Progression & " = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Var_Octets & " = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Var_OctetsParSec & " = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Console_CancelVar & " = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Console_ResultVar & " = 0", _CLE_, 3, 0, "")
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Console_DoneVar & " = 0", _CLE_, 3, 0, "")

		' Commande worker volontairement courte: les variables de suivi sont forcees cote worker.
		Console_Commande = "CMD/ /THREAD[STD] COPY/ " & Source & ", " & Destination & " /INTERNALCOPYWORKER"
		' Ne pas injecter /PRIORITE:* ici: le parseur copy/ interne peut perdre la virgule source,destination.

		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL(Console_Commande, _CLE_, 3, 0, "")

		while val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(Console_DoneVar, 3, _CLE_)) = 0
			Console_Progression = val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(Var_Progression, 3, _CLE_))
			Console_Octets = val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(Var_Octets, 3, _CLE_))
			Console_Vitesse = val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(Var_OctetsParSec, 3, _CLE_))

			if Console_Progression <> Console_PrecedentPourcent OR Console_Octets <> Console_PrecedentOctets OR Console_Vitesse <> Console_PrecedentVitesse Then
				Console_AttenteTicks = 0
				Console_PrecedentPourcent = Console_Progression
				Console_PrecedentOctets = Console_Octets
				Console_PrecedentVitesse = Console_Vitesse

				Console_BarreRemplie = CInt((Console_Progression * Console_BarreMax) / 100)
				if Console_BarreRemplie < 0 Then Console_BarreRemplie = 0
				if Console_BarreRemplie > Console_BarreMax Then Console_BarreRemplie = Console_BarreMax

				if Console_BarreRemplie >= Console_BarreMax Then
					Console_Barre = String(Console_BarreMax, ASC("#"))
				ElseIf Console_BarreRemplie > 0 Then
					Console_Barre = String(Console_BarreRemplie, ASC("#")) & ">" & String(Console_BarreMax - Console_BarreRemplie - 1, ASC("-"))
				Else
					Console_Barre = ">" & String(Console_BarreMax - 1, ASC("-"))
				End if

				if Console_Octets < CPCDOS_INSTANCE._KILO_OCTETS Then
					Console_TailleTexte = STR(Console_Octets) & " B"
				elseif Console_Octets < CPCDOS_INSTANCE._MEGA_OCTETS Then
					Console_TailleTexte = STR(CINT(Console_Octets / CPCDOS_INSTANCE._KILO_OCTETS)) & " KB"
				elseif Console_Octets < CPCDOS_INSTANCE._GIGA_OCTETS Then
					Console_TailleTexte = STR(CINT(Console_Octets / CPCDOS_INSTANCE._MEGA_OCTETS)) & " MB"
				Else
					Console_TailleTexte = STR(CINT(Console_Octets / CPCDOS_INSTANCE._GIGA_OCTETS)) & " GB"
				End if

				if Console_TotalOctets < CPCDOS_INSTANCE._KILO_OCTETS Then
					Console_TailleTotaleTexte = STR(Console_TotalOctets) & " B"
				elseif Console_TotalOctets < CPCDOS_INSTANCE._MEGA_OCTETS Then
					Console_TailleTotaleTexte = STR(CINT(Console_TotalOctets / CPCDOS_INSTANCE._KILO_OCTETS)) & " KB"
				elseif Console_TotalOctets < CPCDOS_INSTANCE._GIGA_OCTETS Then
					Console_TailleTotaleTexte = STR(CINT(Console_TotalOctets / CPCDOS_INSTANCE._MEGA_OCTETS)) & " MB"
				Else
					Console_TailleTotaleTexte = STR(CINT(Console_TotalOctets / CPCDOS_INSTANCE._GIGA_OCTETS)) & " GB"
				End if

				if Console_Vitesse < CPCDOS_INSTANCE._KILO_OCTETS Then
					Console_VitesseTexte = STR(Console_Vitesse) & " B/s"
				elseif Console_Vitesse < CPCDOS_INSTANCE._MEGA_OCTETS Then
					Console_VitesseTexte = STR(CINT(Console_Vitesse / CPCDOS_INSTANCE._KILO_OCTETS)) & " KB/s"
				elseif Console_Vitesse < CPCDOS_INSTANCE._GIGA_OCTETS Then
					Console_VitesseTexte = STR(CINT(Console_Vitesse / CPCDOS_INSTANCE._MEGA_OCTETS)) & " MB/s"
				Else
					Console_VitesseTexte = STR(CINT(Console_Vitesse / CPCDOS_INSTANCE._GIGA_OCTETS)) & " GB/s"
				End if

				Console_Texte = "[COPY] [" & Console_Barre & "] " & Console_Progression & "% - " & Console_TailleTexte & "/" & Console_TailleTotaleTexte & " - " & Console_VitesseTexte & "      "
				DEBUG(Console_Texte, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CR, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				Console_AttenteTicks += 1
				if Console_AttenteTicks > 400 Then Exit while
			End if

			Sleep 25
			doevents(0)
		wend

		DEBUG("", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		if val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(Console_DoneVar, 3, _CLE_)) = 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Worker copy console indisponible, bascule en copie directe...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Console copy worker unavailable, switching to direct copy...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
			Resultat = CPCDOS_INSTANCE.Copier_Fichier(Source, Destination, Priorite_copie, Var_Progression, Var_Octets, Var_OctetsParSec, Var_Annuler, _CLE_)
		Else
			Resultat = (val(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable(Console_ResultVar, 3, _CLE_)) = 1)
		End if
	Else
		Resultat = CPCDOS_INSTANCE.Copier_Fichier(Source, Destination, Priorite_copie, Var_Progression, Var_Octets, Var_OctetsParSec, Var_Annuler, _CLE_) ' Utilisation Temporaire du CRT0 FreeBasic --> DOS
	End if
	if GUI_CopyMonitor Then
		if Resultat = true Then
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.RESULT = 1", _CLE_, 3, 0, "")
		Else
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.RESULT = 0", _CLE_, 3, 0, "")
		End if
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.DONE = 1", _CLE_, 3, 0, "")
	ElseIf Internal_CopyWorker Then
		if Resultat = true Then
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Console_ResultVar & " = 1", _CLE_, 3, 0, "")
		Else
			CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Console_ResultVar & " = 0", _CLE_, 3, 0, "")
		End if
		CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("SET/ " & Console_DoneVar & " = 1", _CLE_, 3, 0, "")
	End if
	
	If Resultat = false And Internal_CopyWorker = false Then
		' ERREUR
		DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		Dim Message_erreur as String = ERRAVT("ERR_062", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	ElseIf Internal_CopyWorker = false Then
		' OK
		DEBUG("OK", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fichier '" & Param & "' a ete copie!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] The file '" & Param & "' has been copied!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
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
' RENOMMER/  RENAME/
' Commande de renommage
Sub _CCP_CMD__.Cmd_Renommer() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" renommer/                  Renommer un fichier ou un dossier", _
		             " rename/                    Rename a file or a directory")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'Renommer'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de renommer un fichier source ou un dossier"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   Renommer/ MonDossier/MonFichier.log, NouveauNom.txt"
			Mess_Aide &= CRLF & "   Renommer/ dossier/dossier2, MonDossier"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Non disponible pour les dossiers pour cette version"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir que cpcdos supporte les deux formats '\' ou '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : supprimer/ , deplacer/ , ouvrir/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Rename'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to rename a source file or directory"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :"
			Mess_Aide &= CRLF & "   Rename/ MyDirectory/MyFile.log MyNewFile.txt"
			Mess_Aide &= CRLF & "   Rename/ Folder, NewFolder"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  !! Not avaiable for folder for this version !!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Good to know that cpcdos can support path formats '\' or '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : delete/ , move/ , open/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	
	SCOPE
	' ====================================================================
	
	Dim Resultat as boolean 
	
	Dim Source 		as String
	Dim Destination as String
	
	
	
	Param = Rtrim(Param)
	
	
	
	IF NOT INSTR(Param, ",") > 0 Then 
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Pour cette version vous devez separer les arguments par une virgule ',' " & CRLF & "Exemple: COPIER/ FichierA, FichierB", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] For this version, you must separate arguments by a comma ','" & CRLF & "Examble: COPY/ FileA, FileB", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
		exit sub
	End if
	
	Source 		 = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, 1, Instr(Param, ",") - 1)), CHR(09))), CHR(09))
	Destination  = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Param, ",") + 1)), CHR(09))), CHR(09))
	
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Renommage du fichier '" & Source & "' a '" & Destination & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] File renaming '" & Source & "' to '" & Destination & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF
	

	Resultat = CPCDOS_INSTANCE.Renommer_Fichier(Source, Destination) ' Utilisation Temporaire du CRT0 FreeBasic --> DOS
	
	If Resultat = false Then
		' ERREUR
		DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		Dim Message_erreur as String = ERRAVT("ERR_062", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	Else
		' OK
		DEBUG("OK", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fichier '" & Param & "' a ete renomme!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] The file '" & Param & "' has been renamed!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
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
' DOSSIER/  FOLDER/
' Commande de creation dossier
Sub _CCP_CMD__.Cmd_Dossier() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" dossier/                   Creer un repertoire", _
		             " folder/                    Create a folder")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'dossier'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer un repertoire de maniere complete"
			Mess_Aide &= CRLF & "    par exemple si vous voulez creer le dossier A, puis le dossier B"
			Mess_Aide &= CRLF & "    dans A puis le dossier C dans B, vous pouvez tout specifier en 1 ligne"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples"
			Mess_Aide &= CRLF & "   Creer un simple repertoire dans le dossier relatif :"
			Mess_Aide &= CRLF & "    dossier/ MonRepertoire"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Creer le repertoire MonDossier1 puis MonDossier2 puis MonDossier3 :"
			Mess_Aide &= CRLF & "   Dossier/ MonDossier1/MonDossier2/MonDossier3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir que cpcdos supporte les deux formats '\' ou '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : supprimer/ , deplacer/ , ouvrir/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Rename'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to create a new 'complete' directory"
			Mess_Aide &= CRLF & "    By example, if you want to create A folder, B folder in A and"
			Mess_Aide &= CRLF & "    C folder in B, vous can do this with 1 code line"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Examples"
			Mess_Aide &= CRLF & "   Create relative directory:"
			Mess_Aide &= CRLF & "    dossier/ MonRepertoire"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Create MyFolter1, myfolder2 and Myfolder3"
			Mess_Aide &= CRLF & "   Dossier/ MyFolder1/myfolder2/Myfolder3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Good to know that cpcdos can support path formats '\' or '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : delete/ , move/ , open/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	
	SCOPE
	' ====================================================================
	
	Param = Rtrim(Param)
	
	Dim Resultat 	as boolean 
	Dim Source 		as String = Rtrim(Rtrim(Ltrim(Ltrim(Param, CHR(09))), CHR(09)))
	
	Source = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Source, TRUE, TRUE, FALSE)
	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation du repertoire '" & Source & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating directory '" & Source & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF

	Resultat = CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Source, "")
	
	If Resultat = false Then
		' ERREUR
		DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		Dim Message_erreur as String = ERRAVT("ERR_062", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	Else
		' OK
		DEBUG("OK", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Le dossier '" & Param & "' a ete cree!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] The folder '" & Param & "' has been created!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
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
' REP/  DIR/
' Commande de listage repertoire
Sub _CCP_CMD__.Cmd_Rep() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" rep/                       Lister le contenu d'un repertoire", _
		             " dir/                       List directory content")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'rep'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de lister le contenu d'un repertoire"
			Mess_Aide &= CRLF & "    Vous pouvez lister les dossier et fichiers presents"
			Mess_Aide &= CRLF & "     ainsi que leur attributs."
			Mess_Aide &= CRLF & "    Vous pouvez utiliser les filtres . et *"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Lister le repertoire courant :"
			Mess_Aide &= CRLF & "     rep/    ou    rep/ .     ou    rep/ .\" '"
			Mess_Aide &= CRLF & "   Lister le contenu d'un autre repertoire :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier1/MonDossier2"
			Mess_Aide &= CRLF & "   Lister les fichier avec l'extension .CPC :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier1/*.cpc"
			Mess_Aide &= CRLF & "   Lister les fichier qui contient 'f' :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier1/*f*.*"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Stocker la liste des fichiers/dossiers dans un tableau indexe :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier/ /L:MaVariable"
			Mess_Aide &= CRLF & "     --> La Liste des Fichiers ET Dossiers sont stockes dans le tableau %MaVariable()%"
			Mess_Aide &= CRLF & "     --> La commande retourne le nombre d'elements indexes est retourne"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Stocker la liste des Fichiers dans un tableau indexe :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier/ /F:MaVariable"
			Mess_Aide &= CRLF & "     --> La Liste des Fichiers sont stockes dans le tableau %MaVariable()%"
			Mess_Aide &= CRLF & "     --> La commande retourne le nombre d'elements indexes est retourne"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Stocker la liste des Dossiers dans un tableau indexe :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier/ /D:MaVariable"
			Mess_Aide &= CRLF & "     --> La Liste des Dossiers sont stockes dans le tableau %MaVariable()%"
			Mess_Aide &= CRLF & "     --> La commande retourne le nombre d'elements indexes est retourne"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Stocker la liste des attributs dans un tableau indexe :"
			Mess_Aide &= CRLF & "     Rep/ MonDossier/ /A:MaVariable"
			Mess_Aide &= CRLF & "     --> La Liste des attributs sont stockes dans le tableau %MaVariable()%"
			Mess_Aide &= CRLF & "     --> La commande retourne le nombre d'elements indexes est retourne"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Si vous voulez des informations breves, utilisez /B :"
			Mess_Aide &= CRLF & "     Rep/ MonRepertoire /B     or    Rep/ /B MonRepertoire"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir que cpcdos supporte les deux formats '\' ou '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : supprimer/ , deplacer/ , ouvrir/ , dossier/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'dir'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to list the directory content"
			Mess_Aide &= CRLF & "    You can list files, folders and attributes"
			Mess_Aide &= CRLF & "    You can also use filters . and *"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  List the current directory"
			Mess_Aide &= CRLF & "    dir/ .   or   dir/ .\" '"
			Mess_Aide &= CRLF & "  List the content of another directory"
			Mess_Aide &= CRLF & "    dir/ MyFolder1/MyFolder2"
			Mess_Aide &= CRLF & "  List files with .CPC extention:"
			Mess_Aide &= CRLF & "    Rep/ MonDossier1/*.cpc"
			Mess_Aide &= CRLF & "  List files with 'f' in file name :"
			Mess_Aide &= CRLF & "    Rep/ MonDossier1/*f*.*"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "   Store Files/Directory in indexed array :"
			Mess_Aide &= CRLF & "     Dir/ MyFolder/ /L:MyVariable"
			Mess_Aide &= CRLF & "     --> The Files AND Directory list are stored in %MyVariable()% array"
			Mess_Aide &= CRLF & "     --> This command return the number of indexed elements"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Store Files in indexed array :"
			Mess_Aide &= CRLF & "     Dir/ MyFolder/ /F:MyVariable"
			Mess_Aide &= CRLF & "     --> The Files list are stored in %MyVariable()% array"
			Mess_Aide &= CRLF & "     --> This command return the number of indexed elements"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Store Directory in indexed array :"
			Mess_Aide &= CRLF & "     Dir/ MyFolder/ /D:MyVariable"
			Mess_Aide &= CRLF & "     --> The Directory list are stored in %MyVariable()% array"
			Mess_Aide &= CRLF & "     --> This command return the number of indexed elements"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Store Attributes in indexed array :"
			Mess_Aide &= CRLF & "     Dir/ MyFolder/ /A:MyVariable"
			Mess_Aide &= CRLF & "     --> The Attributes list are stored in %MyVariable()% array"
			Mess_Aide &= CRLF & "     --> This command return the number of indexed elements"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   If you want brief information, you can use /B :"
			Mess_Aide &= CRLF & "     Dir/ MyFolder /B     or    Dir/ /B MyFolder"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Good to know that cpcdos can support path formats '\' or '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : delete/ , move/ , open/ , folder/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================

	Param = Rtrim(Param)
	
	Dim Affichage_Breve as boolean
	Dim Source 			as String
	Dim CPY_Source		as String 
	
	Dim SourceRecherche as String
	Dim Source_exe_path as String
	
	IF Instr(Ucase(Param), "/B") > 0 Then
		' Enlever l'argument
		Param = Mid(Param, 1, Instr(Ucase(Param), "/B") - 1) & Mid(Param, Instr(Ucase(Param), "/B") + 3)
		
		Affichage_Breve = True
	End if
	
	IF Instr(Ucase(Param), "/L:") > 0 Then
		' Lister les Fichier/Dossiers dans un tableau CpcdosC+
		Dim NomVariable as String = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Ucase(Param), "/L:") + 3), CHR(09))), CHR(09)))
		Param = Mid(Param, 1, Instr(Ucase(Param), "/L:") - 1)
		
		
		
	ElseIF Instr(Ucase(Param), "/F:") > 0 Then
		' Lister les Fichier dans un tableau CpcdosC+
		Dim NomVariable as String = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Ucase(Param), "/F:") + 3), CHR(09))), CHR(09)))
		Param = Mid(Param, 1, Instr(Ucase(Param), "/F:") - 1)
		
		
	ElseIF Instr(Ucase(Param), "/D:") > 0 Then
		' Lister les Dossiers dans un tableau CpcdosC+
		Dim NomVariable as String = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Ucase(Param), "/D:") + 3), CHR(09))), CHR(09)))
		Param = Mid(Param, 1, Instr(Ucase(Param), "/D:") - 1)
		
		
	ElseIF Instr(Ucase(Param), "/A:") > 0 Then
		' Lister les Attributs dans un tableau CpcdosC+
		Dim NomVariable as String = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Ucase(Param), "/A:") + 3), CHR(09))), CHR(09)))
		Param = Mid(Param, 1, Instr(Ucase(Param), "/A:") - 1)
		
		
	End if
	
	Source 			= Rtrim(Rtrim(Ltrim(Ltrim(Param, CHR(09))), CHR(09)))
	CPY_Source		= CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Source, TRUE, TRUE, FALSE)
	
	
	
	IF Instr(CPY_Source, "\") > 0 Then '"
		' Ex: REP/ Dossier\    ou   REP/ Dossier\*.*
		'  --> REP/ Dossier\*.*
		SourceRecherche = Mid(Source, InstrREV(CPY_Source, "\") +1) '"
		
		If SourceRecherche = "" Then SourceRecherche = "\*.*"
		
		IF NOT Instr(CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(SourceRecherche, TRUE, TRUE, FALSE), "_") > 0 Then
			SourceRecherche = "\*.*"
		Else
			Source = Mid(Source, 1, InstrREV(CPY_Source, "\") -1) 
			IF NOT Instr(SourceRecherche, "\") > 0 Then SourceRecherche = "\" & SourceRecherche
		End if

	Else
		' Ex: REP/ .
		' --> REP/ .\*.*
		IF Len(CPY_Source) = 1 Then
			IF CPY_Source = "." Then
				SourceRecherche = ".\*.*"
				Source = ""
			Else
				SourceRecherche = ".\*.*"
				Source = ""
			End if
		Else
			' EX: REP/
			' --> REP/ *.*
			SourceRecherche = "\*.*"
			' Source = ""
		End if
	End if
	
	' Si rien n'a ete precise
	if Source = "" Then
		' Si on ne precise rien, alors c'est le dossier courant dans l'executable
		Source_exe_path = UCASE(CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Lire_Variable("_EXE_PATH_F_", 2, _CLE_))
		
		' Verifier si la variable existe
		if Source_exe_path = Ucase(CPCDOS_INSTANCE._CONTENU_IMPROPABLE) Then Source_exe_path = ""
		
		' Optimisation
		IF NOT Source_exe_path = "" Then
			Source = Source_exe_path
			Source = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Source_exe_path, TRUE, TRUE, FALSE)
		
			
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Recuperation du contenu du repertoire '" & Source & "' avec les filtres '" & SourceRecherche & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Getting '" & Source & "' directory content with '" & SourceRecherche & "' filters ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			END IF

		Else
			Source = "."
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Recuperation du contenu du repertoire CPCDOS avec les filtres '" & SourceRecherche & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Getting CPCDOS directory content with '" & SourceRecherche & "' filters ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			END IF
		End if
	Else
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Recuperation du contenu du repertoire '" & Source & "' avec les filtres '" & SourceRecherche & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Getting '" & Source & "' directory content with '" & SourceRecherche & "' filters ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
		END IF
	End if
	
	scope
		Dim instance_FICHER_DOSSIER_ as _FICHER_DOSSIER_ 
		Dim Resultat as Boolean = CPCDOS_INSTANCE.SYSTEME_INSTANCE.lister_Repertoire(Source, SourceRecherche, instance_FICHER_DOSSIER_)
		
		If instance_FICHER_DOSSIER_.Est_OK = False Then
			' ERREUR
			DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			
			Dim Message_erreur as String = ERRAVT("ERR_064", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End if
			exit sub
		Else
			Dim TailleCH 		as integer
			Dim TailleFichier 	as uinteger
			Dim TailleFinal 	as uinteger
			Dim TexteTaille 	as String
			Dim as String octets, kilo, mega, giga, tera
			Dim Resultat_chaine as String = ""
			
			Dim TexteTaille_FINAL as String
			
			' OK
			
			IF Affichage_Breve = False Then
				If CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					Resultat_chaine += " Contenu du repertoire '" & Source & "' :" & CRLF
				Else
					Resultat_chaine += " Directory content '" & Source & "' :" & CRLF
				End if
			End if
			
			
			' Afficher la bonne taille (Octets, Kilos, Mega, Giga)
			
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				octets = "o"
				kilo = "ko"
				mega = "mo"
				giga = "go"
				tera = "to"
			Else
				octets = "b"
				kilo = "kb"
				mega = "mb"
				giga = "gb"
				tera = "tb"
			End if
			
			for b as integer = 1 to instance_FICHER_DOSSIER_.nb_Elements
		
				if instance_FICHER_DOSSIER_.attributs_Elements(b).EstUnDossier = True Then
				
					TexteTaille = ""
				
					' Calculer la taille de la chaine pour enlever des espaces
					TailleCH = ((8 + 1 + 3) + 16) - len("[" & instance_FICHER_DOSSIER_.liste_Elements(b) & "]")
					
					' Ajouter le nom + l'attribut dossier
					IF Affichage_Breve = False Then
						Resultat_chaine += " - [" & instance_FICHER_DOSSIER_.liste_Elements(b) & "]" & SPACE(TailleCH) & " <D"
					Else
						Resultat_chaine += "[" & instance_FICHER_DOSSIER_.liste_Elements(b) & "] <D"
					End if
				Else
					' Calculer la taille de la chaine pour enlever des espaces
					TailleCH = ((8 + 1 + 3) + 16) - len(instance_FICHER_DOSSIER_.liste_Elements(b))
					
					' Recuperer la taille du fichier et le convertir en KiloOctets
					TailleFichier = instance_FICHER_DOSSIER_.attributs_Elements(b).taille
					
					' Incrmenter la taille total
					TailleFinal += TailleFichier
					
					Scope 

						' Attribuer l'unite correspondante a la taille
						IF TailleFichier < 1 Then
							' Fichier VIDE
							TexteTaille = "0 " & octets
						Else
							IF (TailleFichier/1024^4) < 1 Then ' Tera
								IF (TailleFichier/1024^3) < 1 Then ' Giga
									IF (TailleFichier/1024^2) < 1 Then ' Mega
										IF (TailleFichier/1024) < 1 Then ' Kilo
											TexteTaille = TailleFichier & " " & octets ' OCTETS
										Else
											TexteTaille = Left(str(TailleFichier/1024), instr(str(TailleFichier/1024), ".") + 3) & " " & kilo ' KILOS
										End if
									Else
										TexteTaille = Left(str(TailleFichier/1024^2), instr(str(TailleFichier/1024^2), ".") + 3) & " " & mega ' MEGA
									End if
								Else
									TexteTaille = Left(str(TailleFichier/1024^3), instr(str(TailleFichier/1024^3), ".") + 3) & " " & giga ' GIGA
								End if
							Else
								TexteTaille = Left(str(TailleFichier/1024^4), instr(str(TailleFichier/1024^4), ".") + 3) & " " & tera ' TERA
							End if
						End if
					End Scope
					
					' Ajouter le nom + l'attribut fichier
					IF Affichage_Breve = False Then
						Resultat_chaine += " - " & instance_FICHER_DOSSIER_.liste_Elements(b) & SPACE(TailleCH) & " <F"
					Else
						Resultat_chaine += instance_FICHER_DOSSIER_.liste_Elements(b) & " <F"
					End if
				end if
				
				' ** Ajouter les autres attributs **
				
				' Lecture Seule
				if instance_FICHER_DOSSIER_.attributs_Elements(b).attrib_ReadOnly = True Then Resultat_chaine += ",r"
				
				' Cache
				if instance_FICHER_DOSSIER_.attributs_Elements(b).attrib_Hidden = True Then Resultat_chaine += ",h"
				
				' Systeme
				if instance_FICHER_DOSSIER_.attributs_Elements(b).attrib_System = True Then Resultat_chaine += ",s"
				
				' Archive
				if instance_FICHER_DOSSIER_.attributs_Elements(b).attrib_Archive = True Then Resultat_chaine += ",a"
				
				' Normal
				if instance_FICHER_DOSSIER_.attributs_Elements(b).attrib_Normal = True Then Resultat_chaine += ",n"
				
				
				' Ajouter un retour chariot
				IF Affichage_Breve = False Then
					Resultat_chaine += "> " & SPACE(15 - (instance_FICHER_DOSSIER_.attributs_Elements(b).attrib_Nombre * 2 + 2)) & TexteTaille & CRLF
				Else
					Resultat_chaine += "> " & TexteTaille & CRLF
				End if
			next b
			
			
			
			' Attribuer l'unite correspondante a la taille
			IF TailleFinal < 1 Then
				' Fichier VIDE
				TexteTaille_FINAL = "0 " & octets
			Else
				IF (TailleFinal/1024^4) < 1 Then ' Tera
					IF (TailleFinal/1024^3) < 1 Then ' Giga
						IF (TailleFinal/1024^2) < 1 Then ' Mega
							IF (TailleFinal/1024) < 1 Then ' Kilo
								TexteTaille_FINAL = TailleFinal & " " & octets ' OCTETS
							Else
								TexteTaille_FINAL = Left(str(TailleFinal/1024), instr(str(TailleFinal/1024), ".") + 3) & " " & kilo ' KILOS
							End if
						Else
							TexteTaille_FINAL = Left(str(TailleFinal/1024^2), instr(str(TailleFinal/1024^2), ".") + 3) & " " & mega ' MEGA
						End if
					Else
						TexteTaille_FINAL = Left(str(TailleFinal/1024^3), instr(str(TailleFinal/1024^3), ".") + 3) & " " & giga ' GIGA
					End if
				Else
					TexteTaille_FINAL = Left(str(TailleFinal/1024^4), instr(str(TailleFinal/1024^4), ".") + 3) & " " & tera ' TERA
				End if
			End if
			
			IF Affichage_Breve = False Then
				If CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					Resultat_chaine += " " & instance_FICHER_DOSSIER_.nb_Dossiers & " dossier(s)" & " " & instance_FICHER_DOSSIER_.nb_Fichiers & " fichier(s) " & _
											" Total : " & instance_FICHER_DOSSIER_.nb_Elements & " element(s) " & TexteTaille_FINAL
				Else
					Resultat_chaine += " " & instance_FICHER_DOSSIER_.nb_Dossiers & " folder(s)" & " " & instance_FICHER_DOSSIER_.nb_Fichiers & " file(s) " & _
											" Total : " & instance_FICHER_DOSSIER_.nb_Elements & " element(s) " & TexteTaille_FINAL
				End if
			Else
				Resultat_chaine += "-> D:" & instance_FICHER_DOSSIER_.nb_Dossiers & " F:" & instance_FICHER_DOSSIER_.nb_Fichiers & _
											" T:" & instance_FICHER_DOSSIER_.nb_Elements & " S:" & TexteTaille_FINAL
			End if
			
			DEBUG(Resultat_chaine, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	End scope
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' DECOMPRESSER/  DECOMPRESS/
' Commande de decompression
Sub _CCP_CMD__.Cmd_Decompresser() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" decompresser/              Decompresser un fichierZIP", _
		             " decompress/                Decompress an ZIP file")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  'decompresser'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de decompresser un fichier ZIP, GZ .."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   decompresser/ MonFichier.zip  (Par defaut dans le dossier TEMP)"
			Mess_Aide &= CRLF & "   decompresser/ MonFichier.zip MonDossier"
			Mess_Aide &= CRLF & "   decompresser/ dossier/MonFichier.zip MonDossier/temp"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " A savoir que cpcdos supporte les deux formats '\' ou '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : supprimer/ , deplacer/ , ouvrir/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  'Decompress'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to decompress ZIP, gz ... files"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example :"
			Mess_Aide &= CRLF & "   decompress/ MyFile.zip   (By default in the TEMP folder)"
			Mess_Aide &= CRLF & "   decompress/ MyFile.zip MyFolder"
			Mess_Aide &= CRLF & "   decompress/ MyFolder/MyFile.zip MyFolder/temp"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Good to know that cpcdos can support path formats '\' or '/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : delete/ , move/ , open/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	
	SCOPE
	' ====================================================================
	Dim Resultat as integer
	
	
	Dim Source 		as String
	Dim Destination as String
	
	
	
	Param = Rtrim(Param)
	
	
	IF INSTR(Param, ", ") > 0 Then 
		Source 		= Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, 1, Instr(Param, ", ") - 1)), CHR(09))), CHR(09))
		Destination	= Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Param, ", ") + 2)), CHR(09))), CHR(09))
	else
		IF INSTR(Param, " ") > 0 Then 
			Source 		= Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, 1, Instr(Param, " ") - 1)), CHR(09))), CHR(09))
			Destination	= Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, Instr(Param, " ") + 1)), CHR(09))), CHR(09))
		else
			Source 		= Rtrim(Rtrim(Ltrim(Ltrim(Param)), CHR(09)), CHR(09))
			Destination = "temp"
		End if
	End if

	
	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Decompression du fichier '" & Source & "' a '" & Destination & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] File uncompressing '" & Source & "' to '" & Destination & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	END IF
	

	Resultat = CPCDOS_INSTANCE.Fichier_decompress(Source, Destination) ' Utilisation Temporaire du CRT0 FreeBasic --> DOS
	
	If Resultat < 1 Then
		' ERREUR
		DEBUG("0", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		Dim Message_erreur as String = ERRAVT("ERR_062", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] " & Message_erreur & ". '" & Param & "'", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End if
	Else
		' OK
		DEBUG("OK", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Fichier '" & Param & "' a ete decompresse!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] The file '" & Param & "' has been uncompressed!", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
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
' OUVRIR/  OPEN/
' Commande pour ouvrir directement/simplement un fichier
Sub _CCP_CMD__.Cmd_Ouvrir() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" ouvrir/                    Lire simplement le contenu d'un fichier", _
		             " open/                      Read only file content")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet simplement de lire le contenu d'un fichier et transferer le flux"
			Mess_Aide &= CRLF & "    de donnees a l'ecran ou dans une autre direction '@#, @$..'"
			Mess_Aide &= CRLF & "   Cette commande est aussi pratique puisse que cpcdos ouvre, lit et ferme le fichier"
			Mess_Aide &= CRLF & "    automatiquement."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  1er exemple simple (Affichage sur la console) :"
			Mess_Aide &= CRLF & "   Ouvrir/ index.htm"
			Mess_Aide &= CRLF & "   Ouvrir/ Dossier\Texte.txt"
			Mess_Aide &= CRLF & "   Ouvrir/ C:\Temp\resultats.log"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  2eme exemple (R�cuperation du texte -> Variable)"
			Mess_Aide &= CRLF & "   @#MonTexte Ouvrir/ C:\Redaction.txt"
			Mess_Aide &= CRLF & "   txt/ Voici le contenu du fichier : %MonTexte%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  3eme exemple (R�cuperation du texte -> Autre fichier)"
			Mess_Aide &= CRLF & "   @$C:\Copie.txt Ouvrir/ C:\Redaction.txt"
			Mess_Aide &= CRLF & "   txt/ Redaction.txt a ete copi�!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  4eme exemple (Lire la 4eme ligne) :"
			Mess_Aide &= CRLF & "   Ouvrir/ texte.txt/ligne:4"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  5eme exemple (Lire la ligne qui contient 'toto') :"
			Mess_Aide &= CRLF & "   Ouvrir/ texte.txt /texte:toto"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : ecrire/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allows simply to read a file content and get data and display"
			Mess_Aide &= CRLF & "    this to screen or in another direction '@#, @$ .. '"
			Mess_Aide &= CRLF & "   This command is also pratical, because, he open, reads, and closes files automatically."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  1st example simple (Displaying on console) :"
			Mess_Aide &= CRLF & "   Ouvrir/ index.htm"
			Mess_Aide &= CRLF & "   Ouvrir/ Directory\Text.txt"
			Mess_Aide &= CRLF & "   Ouvrir/ C:\Temp\Results.log"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  2th exemple (Getting data -> Variable)"
			Mess_Aide &= CRLF & "   @#MyText Open/ C:\Redaction.txt"
			Mess_Aide &= CRLF & "   txt/ This is the file content : %MyText%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  3th example (Getting data -> Other file)"
			Mess_Aide &= CRLF & "   @$C:\Copy.txt Open/ C:\Redaction.txt"
			Mess_Aide &= CRLF & "   txt/ Redaction.txt has been copied!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  4th example (Getting 4th line) :"
			Mess_Aide &= CRLF & "   Open/ text.txt /line:4 "
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  5th example (Lire la ligne qui contient 'foo') :"
			Mess_Aide &= CRLF & "   Open/ text.txt /text:foo"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : write/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	Param = LTRIM(LTRIM(RTRIM(RTRIM(MID(Commande, CommPosition + TailleComm + 2), CHR(09))), CHR(09)))
	SCOPE
	' ===================================================================
	
	Dim Numero_Ligne as integer = -2
	Dim Text_Recherche as String = ""
	Dim PosParam as integer = 0
	Dim TailleParam as integer = 0
	if instr(UCASE(Param), "/LIGNE:") > 0 Then
		PosParam = instr(UCASE(Param), "/LIGNE:")
		Numero_Ligne = -1
		TailleParam = 7
	elseif instr(UCASE(Param), "/LINE:") > 0 Then
		PosParam = instr(UCASE(Param), "/LINE:")
		Numero_Ligne = -1
		TailleParam = 6
	elseif instr(UCASE(Param), "/TEXTE:") > 0 Then
		PosParam = instr(UCASE(Param), "/TEXTE:")
		TailleParam = 7
	elseif instr(UCASE(Param), "/TEXT:") > 0 Then
		PosParam = instr(UCASE(Param), "/TEXT:")
		TailleParam = 6
	end if
	
	if PosParam > 0 Then
		if Numero_Ligne = -1 then ' Numero de ligne
			Numero_Ligne = val(Mid(Param, PosParam + TailleParam, 8)) ' Limite a 8 digits
		elseif Numero_Ligne = -2 Then ' Texte
			Text_Recherche = Mid(Param, PosParam + TailleParam, 24) ' Limite 24 caracteres
		end if
		
		Param = Mid(Param, 1, PosParam - 1)
	End if
	
	
	' Tester l'existence du fichier
	If CPCDOS_INSTANCE.Fichier_Existe(Param) = TRUE then
		Dim TailleRetourCHR as integer
		

		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] OK, Ouverture de '" & Param & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] OK, opening of '" & Param & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		'doevents(_PAUSE_CRT) ' Pause CRT CPinticore

		' Lire le contenu depuis CPinti core
		Dim Buffer_CCP as String = CPCDOS_INSTANCE.Lire_fichier_complet(Param)
		
		' Cuter le contenu si le numero de ligne a ete demande
		if Numero_Ligne > -1 Then 
			dim Decoupage as integer = 1
			dim Buffer_CCP_len as integer = Len(Buffer_CCP)
			do while Decoupage <= Numero_Ligne - 1 AND Buffer_CCP_len > 0
				
				if Decoupage > 1 Then
					' S'il y a un CRLF, alors on cut !
					if Instr(Buffer_CCP, CRLF) > 0 Then
						Buffer_CCP = Mid(Buffer_CCP, Instr(Buffer_CCP, CRLF) + 2)
						
					' Ou... s'il y a un CR
					Elseif Instr(Buffer_CCP, CR) > 0 Then
						Buffer_CCP = Mid(Buffer_CCP, Instr(Buffer_CCP, CR) + 2)
					
					' Ou... s'il y a un LF
					Elseif Instr(Buffer_CCP, LF) > 0 Then
						Buffer_CCP = Mid(Buffer_CCP, Instr(Buffer_CCP, LF) + 2)
					end if
				End if
				
				' Jusqu'a qu'on atteingne le nombre de ligne
				if Decoupage > Numero_Ligne-1 Then exit do
		
				' Nombre de lignes cutes
				Decoupage += 1
				Buffer_CCP_len = Len(Buffer_CCP)
			loop
		
			' Puis on cute les autres lignes!
			if Instr(Buffer_CCP, CRLF) > 0 Then
				Buffer_CCP = Mid(Buffer_CCP, 1, Instr(Buffer_CCP, CRLF) - 1)
			Elseif Instr(Buffer_CCP, CR) > 0 Then
				Buffer_CCP = Mid(Buffer_CCP, 1, Instr(Buffer_CCP, CR) - 1)
			Elseif Instr(Buffer_CCP, LF) > 0 Then
				Buffer_CCP = Mid(Buffer_CCP, 1, Instr(Buffer_CCP, LF) - 1)
			end if
			
		' Cuter le contenu a partir de la ligne souhaite ou le texte apparait
		ElseIf Numero_Ligne = -2 Then
			dim Decoupage as integer = 1
			if len(Text_Recherche) > 0 Then
				dim Buffer_CCP_len as integer = Len(Buffer_CCP)
				do while Decoupage <= Buffer_CCP_len AND Buffer_CCP_len > 0
					
					if Decoupage > 1 Then
						' S'il y a un CRLF, alors on cut !
						if Instr(Buffer_CCP, CRLF) > 0 Then
							Buffer_CCP = Mid(Buffer_CCP, Instr(Buffer_CCP, CRLF) + 2)
							
						' Ou... s'il y a un CR
						Elseif Instr(Buffer_CCP, CR) > 0 Then
							Buffer_CCP = Mid(Buffer_CCP, Instr(Buffer_CCP, CR) + 1)
						
						' Ou... s'il y a un LF
						Elseif Instr(Buffer_CCP, LF) > 0 Then
							Buffer_CCP = Mid(Buffer_CCP, Instr(Buffer_CCP, LF) +1 )
						end if
					End if
					
					' Des qu'il y a le texte recherche!
					if Instr(Mid(Buffer_CCP, 1, Instr(Buffer_CCP, CRLF) - 1), Text_Recherche) > 0 Then Exit do
					if Instr(Mid(Buffer_CCP, 1, Instr(Buffer_CCP, CR) - 1), Text_Recherche) > 0 Then Exit do
					if Instr(Mid(Buffer_CCP, 1, Instr(Buffer_CCP, LF) - 1), Text_Recherche) > 0 Then Exit do
						
					' Jusqu'a qu'on atteingne le nombre de ligne
					if Decoupage > Len(Buffer_CCP) Then exit do
					
					' Nombre de lignes cutes
					Decoupage += 1
					Buffer_CCP_len = Len(Buffer_CCP)
					
				loop
			
				' Puis on cute les autres lignes!
				if Instr(Buffer_CCP, CRLF) > 0 Then
					Buffer_CCP = Mid(Buffer_CCP, 1, Instr(Buffer_CCP, CRLF) - 1)
				Elseif Instr(Buffer_CCP, CR) > 0 Then
					Buffer_CCP = Mid(Buffer_CCP, 1, Instr(Buffer_CCP, CR) - 1)
				Elseif Instr(Buffer_CCP, LF) > 0 Then
					Buffer_CCP = Mid(Buffer_CCP, 1, Instr(Buffer_CCP, LF) - 1)
				end if
			End if
		End if
		
		' Recuperer la taille d fichier
		Dim Taille_Du_Fichier as uinteger = Len(Buffer_CCP)
		
		

		
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Taille " & Taille_Du_Fichier & " octets ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Size " & Taille_Du_Fichier & " bytes ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		
		' Verifier si CPintiCore nous a communique une erreur
		IF Taille_Du_Fichier = 0 then
			' ca sert a rien de continuer si le fichier est vide
			exit sub
		Else
			' Fichier OK !
			DEBUG(Buffer_CCP, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Fin de lecture de " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] End reading " & Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End If
			End if


		End if ' l'erreur interne
	else 
		' Ah bah fichier indisponible
		Message_erreur = ERRAVT("ERR_015", 0)
		DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Param & CHR(34), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End if
	' Fin
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' ECRIRE/  WRITE/
' Commande pour ecrire directement/simplement un fichier
Sub _CCP_CMD__.Cmd_Ecrire() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" ecrire/                    Ecrire simplement dans un fichier", _
		             " write/                     Write in file")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet simplement d'ecrire dans un fichier"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Parametres diponibles:"
			Mess_Aide &= CRLF & "   /BIN : Ecrire en mode BINaire"
			Mess_Aide &= CRLF & "   /APP : Ecrire en mode APPending"
			Mess_Aide &= CRLF & "   /APPBIN ou /BINAPP :"
			Mess_Aide &= CRLF & "          Ecrire binaire en mode APPending"
			Mess_Aide &= CRLF & "   Sans parametres : Ecriture normale"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 1 :"
			Mess_Aide &= CRLF & "   Ecrire/ toto.txt = Hello le monde!"
			Mess_Aide &= CRLF & "   Ecrire/ /APP index.htm = Vous allez bien ?"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 2 (Ajoute 1 saut de ligne) :"
			Mess_Aide &= CRLF & "   Ecrire/ toto.txt = Bonjour %CPC.CRLF%Ca va ?"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 3 (A partir d'une variable) :"
			Mess_Aide &= CRLF & "   FIX/ Mon_Contenu = Voici le contenu du fichier."
			Mess_Aide &= CRLF & "   Ecrire/ toto.txt = %Mon_Contenu% Et c'est tout!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple 4 (Copier le contenu d'un fichier dans un autre) :"
			Mess_Aide &= CRLF & "   @#Donnees Ouvrir/ Source.txt"
			Mess_Aide &= CRLF & "   Ecrire/ Destination.txt = %Donnees%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Autres informations :"
			Mess_Aide &= CRLF & "  En mode binaire, le retour chariot CRLF n'est pas ecrit en fin de ligne"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : Ouvrir/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allows write in a file."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Avaiable parameters:"
			Mess_Aide &= CRLF & "   /BIN : Writing in BINary mode"
			Mess_Aide &= CRLF & "   /APP : Writing in APPending mode"
			Mess_Aide &= CRLF & "   /APPBIN  or  /BINAPP :"
			Mess_Aide &= CRLF & "          Writing in BINary and APPending mode"
			Mess_Aide &= CRLF & "   Without parameters : Normal writing"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example 1 :"
			Mess_Aide &= CRLF & "   Write/ foo.txt = Hello everyone!"
			Mess_Aide &= CRLF & "   Write/ /APP foo.txt = how are you?"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example 2 (Add 1 jump line) :"
			Mess_Aide &= CRLF & "   Write/ foo.txt = Hello %CPC.CRLF%how are you?"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example 3 (From variable) :"
			Mess_Aide &= CRLF & "   SET/ My_Content = This is the file content"
			Mess_Aide &= CRLF & "   Write/ foo.txt = %My_Content% the end!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example 4 (Copy the file content for another)"
			Mess_Aide &= CRLF & "   @#Data Open/ Source.txt"
			Mess_Aide &= CRLF & "   Write/ Destination.txt = %Data%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Others informations :"
			Mess_Aide &= CRLF & "  In binary mode, the CRLF is not included on each lines"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : open/"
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
			DEBUG("[CpcdosC+][CPinti] Creation d'une nouvelle instance de CPinti pour l'ecriture de " & Param & " ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+][CPinti] Creating new CPinti instance for writing " & Param & " ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End If
	End if

	
	Dim FLAG as integer = 0 ' Par defaut (ca ecrase tout)
	
	Dim PosEgECR as integer = 0 ' 0 par defaut = ecrase tout
	Dim PosParamFLAG(0 to 3) as integer
	
	Dim Donnees as string
	Dim Nom_Fichier as String
	PosEgECR = Instr(Ucase(Param), "=")
	if PosEgECR > 0 then ' Tant que les parametres serons derriere le '='
	
		PosParamFLAG(0) = instr(ucase(Param), "/BIN ") ' Mode binaire
		PosParamFLAG(1) = instr(ucase(Param), "/APP ") ' Mode appending
		PosParamFLAG(2) = instr(ucase(Param), "/BINAPP ") ' Mode binaire appending
		PosParamFLAG(3) = instr(ucase(Param), "/APPBIN ") ' Mode binaire appending

		if PosParamFLAG(3) > 0 and PosParamFLAG(3) < PosEgECR then
			Param = Mid(Param, PosParamFLAG(3) + 8)
			FLAG = 3 ' Mode binaire + appending 
		elseif PosParamFLAG(2) > 0  and PosParamFLAG(2) < PosEgECR then
			Param = Mid(Param, PosParamFLAG(2) + 8)
			FLAG = 3 ' Mode binaire + appending 
		elseif PosParamFLAG(1) > 0  and PosParamFLAG(1) < PosEgECR then
			Param = Mid(Param, PosParamFLAG(1) + 5)
			FLAG = 2 ' Mode appending
		elseif PosParamFLAG(0) > 0  and PosParamFLAG(0) < PosEgECR then
			Param = Mid(Param, PosParamFLAG(0) +5)
			FLAG = 1 ' Mode binaire
		end if
	end if
	

	PosEgECR = Instr(Ucase(Param), "=")
	
	' Si le signe '=' est present
	if PosEgECR > 0 then
		Nom_Fichier = LTRIM(RTRIM(LTRIM(Mid(Param, 1, PosEgECR - 1))), CHR(09)) ' Recuperer le nom enlevant TAB, et espaces avant et apres
		
		Donnees = Mid(Param, PosEgECR + 1)
		
		' Si ca commence par un espace alors on le compte pas, le 2eme oui
		if MID(Donnees, 1, 1) = " " Then Donnees = MID(Donnees, 2)
		
		' Si c'est PAS en binaire, alors on ajoute le CRLF
		IF FLAG = 0 OR FLAG = 2 Then
			if NOT Donnees = "" Then
				Donnees = Donnees & CRLF
			End if
		END IF
	else
		' Pas de "=" on cree simplement le fichier
		Nom_Fichier = LTRIM(RTRIM(LTRIM(Mid(Param, 1, PosEgECR - 1))), CHR(09)) ' Recuperer le nom enlevant TAB, et espaces avant et apres
		Donnees = ""
		FLAG = 0
	end if
	
	if Nom_Fichier = "" then 
		' Avertissment 
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Entrez un nom de fichier correct.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Please enter correct name file", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
		exit sub
	end if
	
	
	' Ecrire les donnees depuis CPinti Core
	if CPCDOS_INSTANCE.Ecrire_fichier_complet(Nom_Fichier, Donnees, FLAG) >= 0 then
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Ecriture terminee", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Writting is finish", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
	else
		' erreur
		Message_erreur = ERRAVT("ERR_053", 0) ' Erreur lors de l'ecriture du fichier
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] ERR_053:" & Message_erreur & " Verifiez son chemin d'acces et sa disponibilitee.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] ERR_053:" & Message_erreur & " Please verify access path and his disponibilities.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	end if
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

