' Ancien interpreteur des fichiers CpcdosC+ : CCP/ /ENGINE = LEGACY
'  La VM CCPC le remplace. Pour un noyau sans lui : make LEGACY=0
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#if CCP_LEGACY = 1

#print * Ancien interpreteur CpcdosC+ (LEGACY)

' Executer le fichier Param, avec /FN:fonction() ou /L:label
Sub _CCP_CMD__.Interpreter_Fichier() : On local Error Goto Intercept_Error
	Dim CCP_discretion as boolean = false
	Dim CCP_Fonction_ARGS_N 	as Integer
	Dim CCP_Fonction_ARGS		(0 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS) as String
	Dim CCP_Fonction_ARGS_2		(0 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS) as String
	Dim CCP_Fonction_DATA		(0 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS) as String
	Dim CCP_Fonction_CLE		(0 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS) as double
	Dim Nom_Fichier 			as String
	Dim NomLblAAtteindre		as String
	Dim LabelAChercher 			as String
	Dim CCP_Fonction_EXEC		as String
	Dim NumeroDeLigneAChercher	as Integer = 0
	Dim PosLabelLigneExec		as Integer = 0
	Dim PosFonctExec			as Integer = 0
	Dim PosLabelExec			as Integer = 0
	Dim Position_DEBUT 			as Integer = 0
	Dim Position_FIN 			as Integer = 0

	IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Creation d'un processus d'execution CCP...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Creating execution CCP process...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		End If
	End if
	Dim Si_Non_EXE_FONCT as integer = 0
	' Ici on cherche un nouvel emplacement memoire pour creer une nouveau processus

	NomLblAAtteindre = ""
	
	' Si le parametre "/FN:" {Fonction} est present
	PosFonctExec = Instr(UCASE(Param), "/FN:")
	
	' Etre sur que ces attributs publiques sont vides
	CCP_Fonction_EXEC = ""
	CCP_Fonction_ARGS_N = 0
	For b as integer = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS : CCP_Fonction_ARGS(b) = "" : CCP_Fonction_DATA(b) = "" : CCP_Fonction_CLE(b) = 0 : next b
	
	Dim Arguments_CCP_FONCT_exec as string
	
	IF PosFonctExec > 0 Then
		
		' Declarer les attributs qui vont permettre la recherche
		Dim Pos_Virgule_DEBUT 		as integer = 0
		Dim Pos_Virgule_FIN 		as integer = 0
		
		Dim NomFonctExec 			as String = MID(Param, PosFonctExec + 4)
		Dim Position_1erParenthese 	as integer = Instr(NomFonctExec, "(")
		Dim Position_2emParenthese	as integer = InstrREV(NomFonctExec, ")")
		Dim NomFonction 			as string = Mid(NomFonctExec, 1, (Position_1erParenthese) - 1)
		Dim Arguments 				as string = Mid(NomFonctExec, Position_1erParenthese + 1, Position_2emParenthese - (Position_1erParenthese + 1))
		Dim Cle_CALLER_stack		as double = VAL(Mid(NomFonctExec, Instr(NomFonctExec, "->") + 2))
		
		' CORRECTION de cette PUTAIN FUCKING majuscule DANS les arguments ! 
		
		NomFonction = Ucase(NomFonction)
		NomFonctExec = Ucase(NomFonctExec)
		
		Arguments_CCP_FONCT_exec = Arguments
		
		' Transferer dans un attribut publique
		CCP_Fonction_EXEC = NomFonction
		
		
		
		
		' Recuperer les arguments pour les placer dans un tableau
		IF Position_1erParenthese = Position_2emParenthese - 1 then
			' S'il s'agit d'une fonction sans arguments
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Fonction sans arguments.",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Function without arguments.",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			End if
		else

			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Fonction avec argument(s).",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Function with argument(s).",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			End if
			' Une fonction avec 1 ou plusieurs arguments
			For Boucle_ARGS 		as integer = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS
				' Recuperer les positions
				Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1
				Pos_Virgule_FIN = Instr(Pos_Virgule_DEBUT, Arguments, ",")

				' Verifier la presence d'une vigule
				IF Pos_Virgule_FIN > 0 Then
					'  Virgule presente!
					CCP_Fonction_ARGS(Boucle_ARGS) = LTrim(MID(Arguments, Pos_Virgule_DEBUT, (Pos_Virgule_FIN) - Pos_Virgule_DEBUT))
				else
					' Hop on recupere le dernier argument avant la parenthese
					CCP_Fonction_ARGS(Boucle_ARGS) = LTrim(MID(Arguments, Pos_Virgule_DEBUT, (Position_2emParenthese) - Pos_Virgule_DEBUT))
					
					' Ah .. C'est finis mon gros ;)
					CCP_Fonction_ARGS_N = Boucle_ARGS
					exit for
				End if
				
			Next Boucle_ARGS
		End if

		IF CCP_Fonction_ARGS_N > 0 Then
			' On recupere si possible les donnees des variables
			For boucle_rempl as integer = 0 to CCP_Fonction_ARGS_N
			
				Dim Test_Remplace as string
				
				' Si c'est une variable
				If InstrREV(Commande, "%") > Instr(Commande, "%") THEN
					
					' Recuperer les ID des variables en argument depuis le Stack de celui qui a appele la fonction.
					Dim tmp_Auth_Kernel				as uinteger = CPCDOS_INSTANCE.get_id_kernel		(Cle_CALLER_stack)
					Dim tmp_Auth_OS					as uinteger = CPCDOS_INSTANCE.get_id_OS			(Cle_CALLER_stack)
					Dim tmp_Auth_Utilisateur		as uinteger = CPCDOS_INSTANCE.get_id_Utilisateur(Cle_CALLER_stack)
					Dim tmp_Auth_PID				as uinteger = CPCDOS_INSTANCE.get_id_PID		(Cle_CALLER_stack)
					Dim tmp_Auth_TID				as uinteger = CPCDOS_INSTANCE.get_id_TID		(Cle_CALLER_stack)


					' Retrouver toutes les variables en memoire depuis la precedente stack
					Test_Remplace = SHELLCCP.CCP_Rempl_VAR(CCP_Fonction_ARGS(boucle_rempl), NIVEAU_CCP, tmp_Auth_Kernel, tmp_Auth_OS, tmp_Auth_Utilisateur, tmp_Auth_PID, tmp_Auth_TID, RetourVAR)
					
					' Si ce n'est pas une variable, alors se sont des donnees brutes ?
					IF NOT Test_Remplace = CPCDOS_INSTANCE._CONTENU_IMPROPABLE then
						' On recupere les donnees
						CCP_Fonction_DATA(boucle_rempl) = Test_Remplace
					Else
						Message_erreur = ERRAVT("AVT_008", 0)
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] AVT_008:" & Message_erreur & " --> '" & CCP_Fonction_ARGS(boucle_rempl) & "' depuis l'appel de fonction " & CCP_Fonction_EXEC & ". (KRNL_ID:" & tmp_Auth_Kernel & " OS:" & tmp_Auth_OS & " USER:" & tmp_Auth_Utilisateur & " PID:" & tmp_Auth_PID & " TID:" & tmp_Auth_TID & ") CleID: &" & Cle_CALLER_stack & " [&B" & Bin(Cle_CALLER_stack, 36) & "] -> 0x" & hex(Cle_CALLER_stack, 10), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						Else
							DEBUG("[CpcdosC+] AVT_008:" & Message_erreur & " --> '" & CCP_Fonction_ARGS(boucle_rempl) & "' from calling function " & CCP_Fonction_EXEC & ". (KRNL_ID:" & tmp_Auth_Kernel & " OS:" & tmp_Auth_OS & " USER:" & tmp_Auth_Utilisateur & " PID:" & tmp_Auth_PID & " TID:" & tmp_Auth_TID & ") CleID: &" & Cle_CALLER_stack & " [&B" & Bin(Cle_CALLER_stack, 36) & "] -> 0x" & hex(Cle_CALLER_stack, 10), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
						End If
					End if
				Else
					CCP_Fonction_DATA(boucle_rempl) = CCP_Fonction_ARGS(boucle_rempl)
					
				End if
			Next boucle_rempl
		End if
		
		
		' Enlever le '/FN:'
		Param = MID(Param, 1, PosFonctExec - 2)
		
		
		' IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			' IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				' DEBUG("[CpcdosC+] Redefinition de la cle d'identification", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			' Else
				' DEBUG("[CpcdosC+] Redefinition key ID", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			' End If
		' End if	
		
		' ' Redefinition des cle d'identifications
		' Auth_TID = int(Auth_TID + CPCDOS_INSTANCE.Generer_RND(1, 99))
		' _CLE_ = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID)
		
		' IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			' DEBUG("[OK] --> CleID:" & _CLE_ & " [&B" & Bin(_CLE_, 36) & "] -> 0x" & hex(_CLE_, 10) & " (TID:" & Auth_TID & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
		' End if	

		Si_Non_EXE_FONCT = 1
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Appel de la fonction '" & CCP_Fonction_EXEC & "()'...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Calling function '" & CCP_Fonction_EXEC & "()'...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if	

				
	End if

	' Si le parametre "/L:{Nom du label}" ou "/L:#{Numero de ligne}" est present
	PosLabelExec = Instr(UCASE(Param), "/L:")
	IF PosLabelExec > 0 Then

		' On se positionne a partir du premier "/"
		NomLblAAtteindre = MID(Param, PosLabelExec)

		' On verifie si il y a pas le "#" a cote
		PosLabelLigneExec = Instr(UCASE(Param), "/L:#")
		IF PosLabelLigneExec > 0 Then
			' Si oui, on Recupere le NUMERO DE LIGNE
			NumeroDeLigneAChercher = Val(MID(Param, PosLabelLigneExec + 4))
			NomLblAAtteindre = ""
			' Puis releve le /L:# pour recuperer le nom de fihcier uniquement
			Param = MID(Param, 1, PosLabelLigneExec - 2)
		Else
			' Si non, on Recupere le NOM DE LABEL
			NomLblAAtteindre = UCASE(MID(Param, PosLabelExec + 3))

			' Puis releve le /L: pour recuperer le nom de fihcier uniquement
			Param = MID(Param, 1, PosLabelExec - 2)
		End if
	End if

	Nom_Fichier = UCASE(Param)
	IF Instr(MID(Nom_Fichier, 1, 1), " ") > 0 Then Nom_Fichier = MID(Nom_Fichier, 2)
	
	' Tester si la nouvelle instance d'objet a reussi
	IF 1 = 1 Then
		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+][CPinti] OK, Test de l'existence de '" & Nom_Fichier & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+][CPinti] OK, Testing existence '" & Nom_Fichier & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if
		
		Nom_Fichier_DBG = Nom_Fichier
		' Tester l'existence du fichier
		If CPCDOS_INSTANCE.Fichier_Existe(Nom_Fichier) = TRUE then				
			
			Dim Taille_Du_Fichier 	as uinteger = 0
			Dim Buffer_CCP 			as String = ""
			' exe/
			Dim RetourCCP 			as String = ""
			
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] OK, Ouverture de '" & Param & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] OK, opening of '" & Param & "' ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End If
			End if
			'doevents(_PAUSE_CRT) ' Pause CRT CPinticore
			
			if CPCDOS_INSTANCE.Fichier_Existe(Nom_Fichier) = true Then
				' Lire le contenu depuis CPinti core
				Buffer_CCP = CPCDOS_INSTANCE.Lire_fichier_complet(Nom_Fichier)
			End if
			
			' Recuperer la taille d fichier
			Taille_Du_Fichier = Len(Buffer_CCP)
			
			' ENTRER_SectionCritique()
			' Print "Contenu fichier : " & Buffer_CCP & "."
			' print "Taille final : " & Taille_Du_Fichier & "."
			' dim touche as string
			' SORTIR_SectionCritique()
			
			' while(true)
				' touche = inkey
				' if touche = "1" then exit while
			' wend
			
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
				
				Dim FinDuFichier		as Integer = 0
				Dim Passage				as Integer = 0
				Dim TestALLER 			as Integer = 0
				
				DIM PILE_SI(0 to 64) 	as integer
				DIM Execute_SI		 	as integer = 0
				
				DIM PILE_SI_NB			as integer = 0
				DIM NB_Si_Non_Exe		as integer = 0
				DIM SI_CEST_FONCTION	as integer = 0
				Dim Empl_1 				as integer = 0
				Dim ModeAnalyse			as integer = 0
				if SHELLCCP.Cpcdos_Optimisation > 0 Then ModeAnalyse = 1
				
				Dim Index_Label			as integer = 0
				
				Dim Temp_exe 				as Integer
				
				Dim EmplacementLabel	(0 to CPCDOS_INSTANCE.SHELLCCP_INSTANCE.MEMOIRE_CCP._MAX_LABEL + 1) 	as integer
				Dim NoLigneLabel		(0 to CPCDOS_INSTANCE.SHELLCCP_INSTANCE.MEMOIRE_CCP._MAX_LABEL + 1)		as integer
				Dim NomLabel_Emplace	(0 to CPCDOS_INSTANCE.SHELLCCP_INSTANCE.MEMOIRE_CCP._MAX_LABEL + 1) 	as String
				
				' Forcer la memoire vide 6 octets
				for nom_boucle as integer = 0 to CPCDOS_INSTANCE.SHELLCCP_INSTANCE.MEMOIRE_CCP._MAX_LABEL + 1
					NomLabel_Emplace(nom_boucle) = chr(0) & chr(0) & chr(0) & chr(0) & chr(0) & chr(0)
					NomLabel_Emplace(nom_boucle) = ""
				next nom_boucle
				
				Dim Nouvelle_TID 			as uinteger 
				Dim Nouvelle_Cle 			as double 
				Dim TID_CCPC				as integer = 0 ' TID donne par la VM CCPC
				Dim Objets_Crees			as integer = 0 ' Leurs evenements garderont cette cle
				
				
				
				Dim Buffer_lecture 			as String
				
				Position_DEBUT	 	= 1
				Position_FIN 	 	= 0
				Buffer_lecture  	= ""
				Numero_de_Ligne 	= 0
				RetourCCP 			= ""
				LabelAChercher		= RTRIM(RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(LTRIM(LTRIM(UCASE(NomLblAAtteindre)), chr(09)), chr(10)), chr(13)), chr(09)), chr(13)), chr(10)))
				TestALLER 			= 0
				Niveau_2			= 2

				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG(" - Cle id:" & _CLE_, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG(" - Key id:" & _CLE_, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				
				IF NOT EXEC_FONCTION_FICHIER = "" THEN
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Pas de redefinition de la cle d'identification d'executable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] No redefinition key ID for executable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End If
					End if
					' Pas de changements si c'est une fonction car elle c'est deja fait 
					Nouvelle_TID = Auth_TID
					Nouvelle_Cle = _CLE_
				' Elseif Slash_FN_Presend = TRUE Then
					' ' Idem car on le FERA 
					' Nouvelle_TID = Auth_TID
					' Nouvelle_Cle = _CLE_
					
				Else
				
					' On doit conserver l'ID
					if SAME_ID = true Then
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[CpcdosC+] (SAME_ID) Pas de redefinition de la cle d'identification d'executable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							Else
								DEBUG("[CpcdosC+] (SAME_ID) No redefinition key ID for executable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							End If
						End if
						
						Nouvelle_TID = Auth_TID
						Nouvelle_Cle = _CLE_
					Else
				
						' Si c'est pas une fonction, si Same_ID, on regenere une nouvelle cle
						IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
							IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
								DEBUG("[CpcdosC+] Redefinition de la cle d'identification d'executable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							Else
								DEBUG("[CpcdosC+] Redefinition key ID for executable", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.NoCRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
							End If
						End if
		
						IF SHELLCCP.MOTEUR_VM = 1 Then
							' Au hasard, il pourrait etre celui d'un fichier en cours dans la VM
							TID_CCPC = ccpc_k_tid_new(_CLE_)
							Nouvelle_TID = TID_CCPC
						Else
							Nouvelle_TID = int(Auth_TID + CPCDOS_INSTANCE.Generer_RND(50, 99))
						End if
						Nouvelle_Cle = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID)
					End if
				End if
				
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					DEBUG("[OK] --> CleID:" & Nouvelle_Cle & " [&B" & Bin(Nouvelle_Cle, 36) & "] -> 0x" & hex(Nouvelle_Cle, 10) & " (TID:" & Auth_TID & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_OK, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if	

				
				SHELLCCP.CpcdosCP_SHELL("SET/ _EXE_PATH_ = " & Param, Nouvelle_Cle, 2, Param_1, Param_2)
				
				dim exe_path_dir_tmp as string 
				if INSTRREV(Param, "\") > 0 then
					if INSTRREV(Param, "/") > 0 Then
						if INSTRREV(Param, "/") > INSTRREV(Param, "\") Then ' Si / et \ son present sur la meme ligne
							exe_path_dir_tmp = Mid(Param, 1, INSTRREV(Param, "/") - 1) ' S'arreter avant le dernier /
						elseif INSTRREV(Param, "/") < INSTRREV(Param, "\") Then
							exe_path_dir_tmp = Mid(Param, 1, INSTRREV(Param, "\") - 1) ' S'arreter avant le dernier \
						End if
					else
						exe_path_dir_tmp = Mid(Param, 1, INSTRREV(Param, "\") - 1) ' S'arreter avant le dernier \
					End if
				elseif INSTRREV(Param, "/") > 0 then

					if INSTRREV(Param, "/") > 0 Then
						if INSTRREV(Param, "/") > INSTRREV(Param, "\") Then ' Si / et \ son present sur la meme ligne
							exe_path_dir_tmp = Mid(Param, 1, INSTRREV(Param, "/") - 1) ' S'arreter avant le dernier /
						elseif INSTRREV(Param, "/") < INSTRREV(Param, "\") Then
							exe_path_dir_tmp = Mid(Param, 1, INSTRREV(Param, "\") - 1) ' S'arreter avant le dernier \
						End if
					else
						exe_path_dir_tmp = Mid(Param, 1, INSTRREV(Param, "/") - 1) ' S'arreter avant le dernier /
					End if

				end if

				SHELLCCP.CpcdosCP_SHELL("SET/ _EXE_PATH_DIR_ = " & exe_path_dir_tmp, Nouvelle_Cle, 2, Param_1, Param_2)
				
				SHELLCCP.CpcdosCP_SHELL("SET/ _EXE_PID_ = " & Auth_PID , Nouvelle_Cle, 2, Param_1, Param_2)
				
				SHELLCCP.CpcdosCP_SHELL("SET/ _EXE_TID_ = " & CPCDOS_INSTANCE.get_ThreadEnCours(), Nouvelle_Cle, 2, Param_1, Param_2)
				
				SHELLCCP.CpcdosCP_SHELL("SET/ _EXE_DATE_ = " & CPCDOS_INSTANCE.get_Date("AAAA-MM-JJ") & " " & CPCDOS_INSTANCE.get_Heure("HH:MM:SS"), Nouvelle_Cle, 2, Param_1, Param_2)
				
				IF ModeAnalyse = 1 then
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] Debut de l'analyse du programme pour d'eventuels optimisations...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] Starting analysis program for possible optimizations...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End If
					End if
				End if

				
			scope
				Dim NumeroOS					as Integer = Auth_OS
				' Objet graphique en cours de declaration
				Dim IUG as _CCP_IUG__
				IUG.Ouvrir(_CLE_, Nouvelle_Cle)
				
				Dim si_EXE_FIXE_VARIABLES as integer = 0
				Dim si_EXE_FONCTION_NIV_1 as integer = 0
		
				'doevents(_PAUSE_CRT) ' Pause CRT CPinticore
				
				DIM Pourcent_CPU 		as integer
				Dim TailleRetourCHR 	as integer
				Dim Deja_Affiche		as boolean = false
				Dim Buffer_LABEL 		as String
				
				
				CPCDOS_INSTANCE.En_Charge(true)
				while ((LEN(Buffer_CCP)-Position_FIN) > 0) ' Si on est encore a l'interieur

					TailleRetourCHR = 0

					' Recuperer l'emplacement de 13 10
					Position_FIN = Instr(Position_DEBUT, Buffer_CCP, CHR(13) & CHR(10))
					TailleRetourCHR = 2

					' Si ca existe, on capture les 13 10
					IF Position_FIN > 0 Then 
						Position_FIN = Position_FIN + 2
					Else
						' Autrmement on cherche 13
						if Position_FIN = 0 Then Position_FIN = Instr(Position_DEBUT, Buffer_CCP, CHR(13)) : TailleRetourCHR = 1
						
						' Autrmement on cherche 10
						if Position_FIN = 0 Then Position_FIN = Instr(Position_DEBUT, Buffer_CCP, CHR(10)) : TailleRetourCHR = 1
						
						' Si rien n'a ete trouve, alors on est a la fin du fichier
						if Position_FIN = 0 Then Position_FIN = LEN(Buffer_CCP)

					End if

					' On capture du debut de la ligne jusqu'a la fin
					Buffer_lecture = LTRIM(LTRIM(MID(Buffer_CCP, Position_DEBUT, Position_FIN-Position_DEBUT)), chr(09))

					' On se place apres les retour chariot
					Position_DEBUT = Position_FIN ' + TailleRetourCHR - 1

					IF ModeAnalyse = 1 then
					
						If LEN(Buffer_CCP)-Position_FIN > 0 then 
							Buffer_LABEL = ""
							IF TailleRetourCHR > 0 Then
								Empl_1 = 0
								Numero_de_Ligne = Numero_de_Ligne + 1
							End if
							
							If NOT Empl_1 > 0 Then
								Empl_1 = Instr(Buffer_lecture, ":")
							End if
							
							Dim Empl_2 as integer = InstrREV(Buffer_lecture, ":")
		
							IF Empl_1 < Empl_2 Then
								Buffer_LABEL = Ucase(Mid(Buffer_lecture, Empl_1+1, (Empl_2) - (Empl_1+1)))
								
								IF NOT Instr(UCASE(Buffer_LABEL), " ") > 0 Then
									IF NOT Instr(UCASE(Buffer_LABEL), "/") > 0 Then
										IF NOT Instr(UCASE(Buffer_LABEL), "\") > 0 Then
											IF Len(Buffer_LABEL) <= 64 Then ' Taille max des noms de labels
												IF Len(Buffer_LABEL) > 1 Then
													Index_Label = Index_Label + 1
													
												
													if Index_Label < CPCDOS_INSTANCE.SHELLCCP_INSTANCE.MEMOIRE_CCP._MAX_LABEL Then
														NoLigneLabel(Index_Label) = Numero_de_Ligne
														EmplacementLabel(Index_Label) = Position_FIN
														NomLabel_Emplace(Index_Label) = Buffer_LABEL
														IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
															IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
																DEBUG(" #Optimisation " & Index_Label & "/" & Taille_Du_Fichier & " pointage [0x" & Hex(EmplacementLabel(Index_Label), 8) & "]:" & EmplacementLabel(Index_Label), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
															Else
																DEBUG(" #Optimising " & Index_Label & "/" & Taille_Du_Fichier & " pointing [0x" & Hex(EmplacementLabel(Index_Label), 8) & "]:" & EmplacementLabel(Index_Label), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
															End If
														End if
													Else
														IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
															IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
																DEBUG("Taille memoire par indexage maximale atteinte (" & index_label & "). Impossible d'optimiser plus", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
															Else
																DEBUG("Maximum indexing size limit (" & index_label & "). Can't optimize more", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
															End If
														End if
													End if
													Buffer_LABEL = ""
													Empl_1 = 0
													Empl_2 = 0
												End if
											else
												Empl_1 = 0
											End if
										else
											Empl_1 = 0
										End if
									else
										Empl_1 = 0
									End if
								else
									Empl_1 = 0
								End if
							Else
								' S'il ya rien a optimiser, on quitte l'opti! <--- Correction 12/04/2020 (boucle infinie) - Jordan
								' ModeAnalyse = 2
								' Position_FIN = 0
								' Position_DEBUT = 1
								' Buffer_lecture = ""
								' TestALLER = 0
								' Numero_de_Ligne = 0
								' Empl_1 = 0
								' FinDuFichier = 0
								' Numero_de_Ligne = 0
								' IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
									' if Index_Label > 0 Then
										' IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
											' DEBUG("[CpcdosC+] Fin de l'analyse. Optimisation gagne " & int(((Index_Label/Taille_Du_Fichier)*100)*(Taille_Du_Fichier/6)) & "%", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
										' Else
											' DEBUG("[CpcdosC+] End of analysis. Optimising gained " & int(((Index_Label/Taille_Du_Fichier)*100)*(Taille_Du_Fichier/6)) & "%", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
										' End If
									' Else
										' IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
											' DEBUG("[CpcdosC+] Fin de l'analyse. Aucune optimisations.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
										' Else
											' DEBUG("[CpcdosC+] End of analysis. No optimizations.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
										' End If
									' End if
								' End if
							End if
						Else
							ModeAnalyse = 2
							Position_FIN = 0
							Position_DEBUT = 1
							Buffer_lecture = ""
							TestALLER = 0
							Numero_de_Ligne = 0
							Empl_1 = 0
							FinDuFichier = 0
							Numero_de_Ligne = 0
							IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
								if Index_Label > 0 Then
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[CpcdosC+] Fin de l'analyse. Optimisation gagne " & int(((Index_Label/Taille_Du_Fichier)*100)*(Taille_Du_Fichier/6)) & "%", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG("[CpcdosC+] End of analysis. Optimising gained " & int(((Index_Label/Taille_Du_Fichier)*100)*(Taille_Du_Fichier/6)) & "%", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End If
								Else
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[CpcdosC+] Fin de l'analyse. Aucune optimisations.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG("[CpcdosC+] End of analysis. No optimizations.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End If
								End if
							End if
						End if
						
						' Goto NoLGNSaut
						Continue while
					End if


					IF NumeroDeLigneAChercher > 0 Then
						IF Numero_de_Ligne > NumeroDeLigneAChercher Then
							' On a atteint le nombre de lignes demande
							NumeroDeLigneAChercher = 0
						Else
							' On saute on execute pas
							Numero_de_Ligne = Numero_de_Ligne + 1
							
							' Goto NoLGNSaut
							Continue while
						End if
					End if

					IF LEN(LabelAChercher) > 0 then ' On recherche un label
						IF ModeAnalyse = 2 then ' Avec le mode optimisation
							IF Deja_Affiche = false then
								Deja_Affiche = true
								IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG(" #Recherche en mode optimise", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG(" #Search in optimised mode", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End If
								End if
							End if
							For BoucleChercherLabelNom as integer = 1 to CPCDOS_INSTANCE.SHELLCCP_INSTANCE.MEMOIRE_CCP._MAX_LABEL ' MEMOIRE_CCP.CpcdosCP_Variable_MAXI
							
								IF (":" & NomLabel_Emplace(BoucleChercherLabelNom) & ":") = (":" & LabelAChercher & ":") Then
									Numero_de_Ligne = NoLigneLabel(BoucleChercherLabelNom)
									Position_FIN = EmplacementLabel(BoucleChercherLabelNom)
									Position_DEBUT = Position_FIN
									LabelAChercher = ""
									exit for
								End if
							Next BoucleChercherLabelNom
						else ' Sans le mode optimisation
							IF Deja_Affiche = false then
								Deja_Affiche = true
								IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG(" #Recherche en mode standard --> :" & LabelAChercher & ":", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG(" #Search in standard mode --> :" & LabelAChercher & ":", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End If
								End if
							End if
							Numero_de_Ligne = Numero_de_Ligne + 1
							IF Instr(UCASE(Buffer_lecture), ":" & LabelAChercher & ":") > 0 Then ' si ils correspondent
								LabelAChercher = ""
							End if ' Hop on reboucle!
						end if
					Else ' Si aucun label a chercher

						Numero_de_Ligne = Numero_de_Ligne + 1
						IF FinDuFichier = 0 Then
							' Suppression du CRLF si on n'est pas a la fin du fichier
							IF TailleRetourCHR = 2 Then
								Buffer_lecture = MID(Buffer_lecture, 1, LEN(Buffer_lecture) - 2)
							ElseIf TailleRetourCHR = 1 Then
								Buffer_lecture = MID(Buffer_lecture, 1, LEN(Buffer_lecture) - 1)
							End if
						End if
						
						' OPTIMISATION : Si la commande est "REM/" ou // ou ' on quitte la fonction
						Scope
							Dim Test_REM as Integer = Instr(Ucase(Buffer_lecture), "REM/")
							Dim Test_CMD as Integer = 0
							
							' Si elle est presente, on verifie sa syntaxe
							If Test_REM > 0 Then
								IF NOT SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, Test_REM) > 10 Then Buffer_lecture = ""
							End if
							
							' Si la ligne commence par // ou par ' alors c'est un commentaire
							IF INSTR(Buffer_lecture, "// ") = 1 OR INSTR(Buffer_lecture, "//" & CHR(09)) = 1 OR INSTR(Buffer_lecture, "///") = 1 OR INSTR(Buffer_lecture, "' ") = 1 OR INSTR(Buffer_lecture, "''") = 1 Then Buffer_lecture = ""
						End Scope

						IF LEN(Buffer_lecture) > 0 then
							
							Passage = Passage + 1
							
							' Si la section critique est active, on n'execute PAS le yielding
							IF SHELLCCP.SECTION_CRITIQUE = FALSE THEN
								' Si le CPU est en galere
								' if Passage > 8 Then
									' Pourcent_CPU = CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_cpu_pourcent()
									' if Pourcent_CPU > 80 Then
										' doevents(1000) ' On libere 1ms
										
									' elseif Pourcent_CPU >= 100 Then ' On libere 100ms
										' doevents(100000)
									' End if
								' End if
								
								if SHELLCCP.Cpcdos_Optimisation = 2 then
									IF Passage > 42 then doevents(0) : Passage = 0
								else
									IF Passage > 24 then doevents(0) : Passage = 0
								End if
								
							End if

_scope_SAUT_COMMANDE

							' On verifie si on doit executer une fonction dans le fichier
							IF Si_Non_EXE_FONCT = 1 Then
								IF NOT CCP_Fonction_EXEC = "" Then		
									' On recherche dans la table des fonctions publiques
									'  ( les fameuses fonction externes! )
									Dim Boucle_table as integer
									' On verifie deja si on est pas deja dans le fichier qui contient
									'  sinon ca boucle et ca crash .. lol
									' IF NOT Ucase(this.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle_table)) = Ucase(Nom_Fichier) Then

										For Boucle_table = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_PUBLIC
											' Si le nom de la fonction existe
											IF SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table) = CCP_Fonction_EXEC THEN
												IF SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NIV(Boucle_table) >= NIVEAU_CCP Then ' Le niveau est correct
													Dim Retour_Fonction_ as string
													' Verifier s'il sagit d'une fonction du noyau
								
													IF Instr(Ucase(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table)), "CPC.") > 0 Then
														' C'est une fonction declare qui appartient au noyau
														IF Arguments_CCP_FONCT_exec = "" Then
															
															
															' Si il n'y a pas d'arguments, on cherche si c'est pas une fonction VAR
															Retour_Fonction_ = SHELLCCP.Recherche_Fonction_Var(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table), Nouvelle_Cle)
															' Verifier ce qu'il retourne
															IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
																IF Retour_Fonction_ = " #Fonction Cpcdos non disponible#" Then
																	' Ce n'est pas une fonction interne
																	' Chercher dans les fonctions du noyau Cpcdos
																	Retour_Fonction_ = SHELLCCP.Recherche_Fonction_CPCDOS(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table), Arguments_CCP_FONCT_exec, 0, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID, RetourVAR)
																	Retour_CMD = "FONCTION-RETOUR:" & Retour_Fonction_
																	Si_Non_EXE_FONCT = 0
																	' Goto _FIN_EXE_CCP_EXE
																	exit while
																End if
															Else
																IF Retour_Fonction_ = " #Cpcdos function not avaiable#" Then
																	' Ce n'est pas une fonction interne
																	' Chercher dans les fonctions du noyau Cpcdos
																	Retour_Fonction_ = SHELLCCP.Recherche_Fonction_CPCDOS(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table), Arguments_CCP_FONCT_exec, 0, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID, RetourVAR)
																	Retour_CMD = "FONCTION-RETOUR:" & Retour_Fonction_
																	Si_Non_EXE_FONCT = 0
																	' Goto _FIN_EXE_CCP_EXE
																	exit while
																End if
															End if
														Else
															' Chercher dans les fonctions du noyau Cpcdos
															Retour_Fonction_ = SHELLCCP.Recherche_Fonction_CPCDOS(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table), Arguments_CCP_FONCT_exec, 0, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID, RetourVAR)
															' Retour_Fonction_ = Recherche_Fonction_CPCDOS(this.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table), Arguments_CCP_FONCT_exec, 0, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID, RetourVAR)
															Retour_CMD = "FONCTION-RETOUR:" & Retour_Fonction_
															Si_Non_EXE_FONCT = 0
															' Goto _FIN_EXE_CCP_EXE
															exit while
															
														End if
													Else	
														' Dim Nouvelle_Cle as double = CPCDOS_INSTANCE.Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_PID + CPCDOS_INSTANCE.Generer_RND(100, 999))
														
														' IF NOT this.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle_table) = Nom_Fichier then
														IF NOT PosFonctExec > 0 AND NOT Nom_Fichier = "KRNL\NULL.CPC" Then 
															' Si le /FN: a ete utilise pas la pene de recommencer!
															' Autrement ca boucle a l'infinit jusqu'a crash s'en suive..
															' C'est une fonction ecrit dans un fichier externe																	
															
															Retour_CMD = SHELLCCP.CpcdosCP_SHELL("EXE/ " & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle_table) & " /FN:" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table) & "(" & Arguments_CCP_FONCT_exec & ")->" & _CLE_, _CLE_, NIVEAU_CCP, Param_1, Param_2)
														else
															IF Nom_Fichier = "KRNL\NULL.CPC" then
																Retour_CMD = SHELLCCP.CpcdosCP_SHELL("EXE/ " & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle_table) & " /FN:" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table) & "(" & Arguments_CCP_FONCT_exec & ")->" & _CLE_, _CLE_, NIVEAU_CCP, Param_1, Param_2)
																Si_Non_EXE_FONCT = 0
																
																' Goto _FIN_EXE_CCP_EXE
																exit while
															End if
															' Goto Saut_Fincp
															exit for
														End if
													End if
													Si_Non_EXE_FONCT = 0
													' Goto _FIN_EXE_CCP_EXE
													exit while
												End if
											End if
										Next Boucle_table
									' End if
' Saut_Fincp:
									 
									' On verifie si on tombe bien sur la ligne de la syntaxe ou se situe la fonction
									Dim POSCommFONCTION_FR as integer = Instr(Ucase(Buffer_lecture), SHELLCCP.Liste_CMD_FR(23) & " ") ' FONCTION/
									Dim POSCommFONCTION_EN as integer = Instr(Ucase(Buffer_lecture), SHELLCCP.Liste_CMD_EN(23) & " ") ' FUNCTION/

									IF POSCommFONCTION_FR > 0 OR POSCommFONCTION_EN > 0 Then
										IF Instr(Ucase(Buffer_lecture), CCP_Fonction_EXEC) > 0 Then
											Dim NomFonctExec as String
											Dim testCMD	as integer 
											IF POSCommFONCTION_FR > 0 Then 
												testCMD = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, POSCommFONCTION_FR - 1)
												NomFonctExec = UCASE(MID(Buffer_lecture, POSCommFONCTION_FR + LEN(SHELLCCP.Liste_CMD_FR(23)) + 1)) ' MODIF 22-02-2017 : Suppr POSCommFONCTION_FR + 4))
											ElseIF POSCommFONCTION_EN > 0 Then 
												testCMD = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, POSCommFONCTION_EN - 1)
												NomFonctExec = UCASE(MID(Buffer_lecture, POSCommFONCTION_EN + LEN(SHELLCCP.Liste_CMD_EN(23)) - 1)) ' MODIF 22-02-2017 : Suppr POSCommFONCTION_EN + 4))
											End if

											
											' Si la commande est bonne
											IF testCMD < 10 Then 
												' On verifie si le nombre d'arguments concordent
												
												Dim Position_1erParenthese 	as integer = Instr(NomFonctExec, "(")
												Dim Position_2emParenthese	as integer = InstrREV(NomFonctExec, ")")
												Dim Arguments 				as string = Mid(NomFonctExec, Position_1erParenthese + 1, Position_2emParenthese - (Position_1erParenthese + 1))
												
												' Declarer les attributs qui vont permettre la recherche
												Dim Pos_Virgule_DEBUT 	as integer = 0
												Dim Pos_Virgule_FIN 	as integer = 0
												Dim Nombre_Arguments	as integer = 0
												
												' Recuperer les arguments pour les placer dans un tableau
												' IF Position_1erParenthese = Position_2emParenthese then

												IF Position_1erParenthese = Position_2emParenthese - 1 then
													' S'il s'agit d'une fonction sans arguments
													IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
														IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
															DEBUG("[CpcdosC+] : Fonction sans arguments.",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
														Else
															DEBUG("[CpcdosC+] : Function without arguments.",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
														End if
													End if
												else
												
													IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
														IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
															DEBUG("[CpcdosC+] : Fonction avec argument(s).",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
														Else
															DEBUG("[CpcdosC+] : Function with argument(s).",  Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
														End if
													End if
													
													' Une fonction avec 1 ou plusieurs arguments
													For Boucle_ARGS as integer = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS
														' Recuperer les positions
														Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1
														Pos_Virgule_FIN = Instr(Pos_Virgule_DEBUT, Arguments, ",")

														' Verifier la presence d'une vigule
														IF Pos_Virgule_FIN > 0 Then
															'  Virgule presente!
															CCP_Fonction_ARGS_2(Boucle_ARGS) = LTrim(MID(Arguments, Pos_Virgule_DEBUT, (Pos_Virgule_FIN) - Pos_Virgule_DEBUT))
														else
															' Hop on recupere le dernier argument avant la parenthese
															CCP_Fonction_ARGS_2(Boucle_ARGS) = LTrim(MID(Arguments, Pos_Virgule_DEBUT, (Position_2emParenthese) - Pos_Virgule_DEBUT))
															
															' Ah .. C'est finis mon gros ;)
															Nombre_Arguments = Boucle_ARGS 
															exit for
														End if
													Next Boucle_ARGS
												End if
												
												IF CCP_Fonction_ARGS_N = Nombre_Arguments then
													' Le nom de fonction + le nombre d'arguments concordent, DONC
													'  on active la lecture et on relit la prochaine ligne
													
													Si_Non_EXE_FONCT = 0
													si_EXE_FIXE_VARIABLES = 1
													si_EXE_FONCTION_NIV_1 = 1
													' Le moteur ccp devrai croiser FIN/ FONCTION et arreter la lecture
													exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
												End if
											End if ' testCMD < 10 
										End if ' Instr(Ucase(Buffer_lecture), CCP_Fonction_EXEC) > 0
									End if ' POSCommFONCTION_FR > 0 OR POSCommFONCTION_EN > 0
								End IF
							End IF
							
							' ========== FONCTION ==========
							IF SI_CEST_FONCTION = 1 then
								Dim FonctionPresentFR as integer
								Dim FonctionPresentEN as integer
								Dim FinPresentFR as integer
								Dim FinPresentEN as integer
								Dim RetourPresentFR as integer
								Dim RetourPresentEN as integer
								' Attendre qu'on croise un FIN/ FONCTION
								
								FonctionPresentFR = Instr(UCASE(Buffer_lecture), " FONCTION")
								
								' Verifier si c'est pas plutot un " FONCTION/" au lieu d'un " FONCTION" en EN
								if FonctionPresentFR > 0 Then
									IF INSTR(UCASE(Buffer_lecture), " FONCTION/") = FonctionPresentFR Then
										FonctionPresentFR = 0 ' Ne pas continuer
									End if
								End if
								
								FonctionPresentEN = Instr(UCASE(Buffer_lecture), " FUNCTION")
								
								' Verifier si c'est pas plutot un " FUNCTION/" au lieu d'un " FUNCTION" en EN
								if FonctionPresentEN > 0 Then
									IF INSTR(UCASE(Buffer_lecture), " FUNCTION/") = FonctionPresentEN Then
										FonctionPresentEN = 0 ' Ne pas continuer
									End if
								End if
								
								IF FonctionPresentFR + FonctionPresentEN > 0 Then
									FinPresentFR = Instr(UCASE(Buffer_lecture), "FIN/ ")
									FinPresentEN = Instr(UCASE(Buffer_lecture), "END/ ")
									IF FinPresentFR + FinPresentEN > 0 Then

										' si on le croise, verifier sa syntaxe
										IF FinPresentFR > 0 Then 
											FinPresentFR = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, FinPresentFR - 1)
											IF FinPresentEN < 6 then
												' Si sa syntaxe est bonne on execute a nouveau
												SI_CEST_FONCTION = 0
												exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
											end if
										ELSEIF FinPresentEN > 0 Then 
											FinPresentEN = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, FinPresentEN - 1)
											IF FinPresentEN < 6 then
												' Si sa syntaxe est bonne on execute a nouveau
												SI_CEST_FONCTION = 0
												exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
											end if
										End if
									end if
								End if
							End if
							' ========== CONDITION ==========
							
							' Verifier si on est dans un SI
							If PILE_SI_NB > 0 Then
								Dim SinonPresent as integer
								Dim SiPresent as integer

								IF PILE_SI(PILE_SI_NB) = 3 Then ' niveau attente fin
									IF Execute_SI = 0 Then
										SiPresent = Instr(UCASE(Buffer_lecture), "SI/ ")
										if NOT SiPresent > 0 then SiPresent = Instr(UCASE(Buffer_lecture), "IF/ ")
										IF SiPresent > 0 Then
											SiPresent = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, SiPresent - 1)
											IF SiPresent < 6 Then
												SiPresent = Instr(UCASE(Buffer_lecture), "ALORS:")
												if NOT SiPresent > 0 then SiPresent = Instr(UCASE(Buffer_lecture), "THEN:")
												IF SiPresent > 0 Then ' il y a bien un SI/ avec ALORS:
													IF Len(MID(Buffer_lecture, SiPresent + 5)) < 3 Then
														NB_Si_Non_Exe = NB_Si_Non_Exe + 1
														exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
													End if
												End if
											End if
										End if
									End if
								ElseIF PILE_SI(PILE_SI_NB) = 1 Then ' niveau positif
									' Verifier si on croise un SINON: 
									SinonPresent = Instr(UCASE(Buffer_lecture), "SINON:")
									if NOT SinonPresent > 0 then SinonPresent = Instr(UCASE(Buffer_lecture), "ELSE:")
									IF SinonPresent > 0 Then
										' Et que la syntaxe est correcte
										SinonPresent = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, SinonPresent - 1)
										IF SinonPresent < 6 THEN
											' Si oui, on execute plus rien jusqu'a FIN/ SI
											Execute_SI = 0
											PILE_SI(PILE_SI_NB) = 3 ' En attente de fin
											exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
										End if
									End if
								ElseIF PILE_SI(PILE_SI_NB) = 2 Then ' niveau negatif
									IF Execute_SI = 0 Then
										SiPresent = Instr(UCASE(Buffer_lecture), "SI/ ")
										if NOT SiPresent > 0 then SiPresent = Instr(UCASE(Buffer_lecture), "IF/ ")
										IF SiPresent > 0 Then
											SiPresent = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, SiPresent - 1)
											IF SiPresent < 6 Then
												SiPresent = Instr(UCASE(Buffer_lecture), "ALORS:")
												if NOT SiPresent > 0 then SiPresent = Instr(UCASE(Buffer_lecture), "THEN:")
												IF SiPresent > 0 Then ' il y a bien un SI/ avec ALORS:
													IF Len(MID(Buffer_lecture, SiPresent + 5)) < 3 Then
														NB_Si_Non_Exe = NB_Si_Non_Exe + 1
														exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
													End if
												End if
											End if
										End if
									End if
									IF NB_Si_Non_Exe < 1 Then 
										SinonPresent = Instr(UCASE(Buffer_lecture), "SINON:")
										if NOT SinonPresent > 0 then SinonPresent = Instr(UCASE(Buffer_lecture), "ELSE:")
										IF SinonPresent > 0 Then
										' Et que la syntaxe est correcte
											SinonPresent = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, SinonPresent - 1)
											IF SinonPresent < 6 THEN
												IF PILE_SI(PILE_SI_NB) = 1 Then
													Execute_SI = 0
													exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
												else
													Execute_SI = 1
													exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
												End if
											End if
										End if
									End if
								End if
							End if
							IF PILE_SI(PILE_SI_NB) > 0 Then 
								IF Execute_SI = 0 Then 
									Dim ExecCMDEXE as Boolean = FALSE
									Dim SinonPresent as integer
									' Attendre qu'on croise un FIN/ SI 
									SinonPresent = Instr(UCASE(Buffer_lecture), " SI")
									if NOT SinonPresent > 0 then SinonPresent = Instr(UCASE(Buffer_lecture), " IF")
									IF SinonPresent > 0 Then
										
										SinonPresent = Instr(UCASE(Buffer_lecture), "FIN/ ")
										if NOT SinonPresent > 0 then SinonPresent = Instr(UCASE(Buffer_lecture), "END/ ")
										IF SinonPresent > 0 Then
											' si on le croise, verifier sa syntaxe
											SinonPresent = SHELLCCP.CCP_Verifier_Syntaxe(Buffer_lecture, SinonPresent - 1)
											IF SinonPresent < 6 then
												IF NB_Si_Non_Exe > 0 then 
													NB_Si_Non_Exe = NB_Si_Non_Exe - 1
													exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
												End if
												' Si sa syntaxe est bonne on decend d'un niveau
												ExecCMDEXE = TRUE ' Goto ExecCMDEXE
											end if
										end if
									End if
									IF ExecCMDEXE = False Then exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
								End if
							End if
' ExecCMDEXE:							
							IF NB_Si_Non_Exe > 0 OR Si_Non_EXE_FONCT = 1 Then exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
							' ===============================

							
							Temp_exe = Niveau_2
							
							IF si_EXE_FONCTION_NIV_1 = 1 then
								si_EXE_FONCTION_NIV_1 = 0
								Niveau_2 = 1
							End if
							
							
							
							' Si on lit une fonction de maniere externe
							IF SI_CEST_FONCTION = 1 then exit _scope_SAUT_COMMANDE ' Goto Saut_Commande
							IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
								IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
									DEBUG(" Lecture : " & Buffer_lecture, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
								Else
									DEBUG(" Reading : " & Buffer_lecture, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
								End If
							End if
							
							
							
							IF si_EXE_FIXE_VARIABLES = 1 then
								si_EXE_FIXE_VARIABLES = 0
								For Boucle_FIXER as integer = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_ARGS
									IF NOT CCP_Fonction_ARGS_2(Boucle_FIXER) = "" THEN
										SHELLCCP.CpcdosCP_SHELL("SET/ " & CCP_Fonction_ARGS_2(Boucle_FIXER) & " = " & CCP_Fonction_DATA(Boucle_FIXER), Nouvelle_Cle, Niveau_2, Param_1, Param_2)
									End if
								Next Boucle_FIXER
							End if
							
							' Si la commande contient un appel de fonction, on va executer
							'  cette fonction dans une nouvelle instance de CpcdosCP_SHELL() bloquante
							IF Instr(Ucase(Buffer_lecture), "/F:") > 0 Then
								' Pour executer une fonction en local qui se situe dans le meme 'Nom_Fichier'
								Dim Deja_Trouve as integer = 0
								Dim Fonction_a_test as string = Mid(Buffer_lecture, instr(Ucase(Buffer_lecture), "/F:") + 3)
								Fonction_a_test = Mid(Fonction_a_test, 1, Instr(Fonction_a_test, "(") -1)
								
								For Boucle_Cherche as integer = 1 to SHELLCCP.MEMOIRE_CCP._MAX_FONCTION_PUBLIC
									IF Instr(SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_Cherche), Ucase(Fonction_a_test)) > 0 AND INSTR(Buffer_lecture, ")") > INSTR(Buffer_lecture, "(") Then
										Buffer_lecture = "##FONCTION=:" & SHELLCCP.MEMOIRE_CCP.TAB_FONCTION_CCP_SRC(Boucle_Cherche) & ":=##" & Ltrim(Ltrim(Buffer_lecture, CHR(09)))
										Deja_Trouve = 1
										Exit for
									End if
								next Boucle_Cherche
								IF Deja_Trouve = 0 then
									Buffer_lecture = "##FONCTION=:" & Nom_Fichier & ":=##" & Ltrim(Ltrim(Buffer_lecture, CHR(09)))
								End if
							End if

							if NOT len(Buffer_lecture) < 2 then
								' Trace CCPC : ligne lue par l'executeur
								IF SHELLCCP.TRACE_ACTIF > 0 Then SHELLCCP.CCP_Trace("L", Nom_Fichier, Str(Numero_de_Ligne), Buffer_lecture)

								RetourCCP = SHELLCCP.CpcdosCP_SHELL(Buffer_lecture, IUG.Cle_Commande(Buffer_lecture, Nouvelle_Cle), Niveau_2, Param_1, Param_2)

								' Trace CCPC : retour non vide (canal de controle SI:, ALLER/, FONCTION-RETOUR: ...)
								IF SHELLCCP.TRACE_ACTIF > 0 Then
									IF NOT RetourCCP = "" Then SHELLCCP.CCP_Trace("R", RetourCCP, "", "")
								End if
							End if

							IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
								IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
									DEBUG(" Retour : " & RetourCCP, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
								Else
									DEBUG(" Return : " & RetourCCP, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
								End If
							End if
							
							Niveau_2 = Temp_exe
							
							If Instr(RetourCCP, "FIX_NIVEAU") > 0 Then
								IF RetourCCP = "FIX_NIVEAU1" Then 
									Niveau_2 = 1
								ELSEIF RetourCCP = "FIX_NIVEAU2" Then 
									Niveau_2 = 2
								ELSEIF RetourCCP = "FIX_NIVEAU3" Then 
									Niveau_2 = 3
								ELSEIF RetourCCP = "FIX_NIVEAU4" Then 
									Niveau_2 = 4
								ELSEIF RetourCCP = "FIX_NIVEAU5" Then 
									Niveau_2 = 5
								END IF
							END IF
							
							
							if RetourCCP = "ERR_050" Then Retour_CMD = RetourCCP
							
							
							if RetourCCP = "#DISCRETION:0" Then
								if CCP_discretion = true then
									CPCDOS_INSTANCE.En_Charge(true)
									CCP_discretion = false
								end if
							elseif RetourCCP = "#DISCRETION:1" Then
								if CCP_discretion = false then
									CPCDOS_INSTANCE.En_Charge(false)
									CCP_discretion = true
								End if
							End if
							
							IF Instr(RetourCCP, "SWITCH:OS_ID=") > 0 Then
								Dim tmpNomOS 		as String = Ltrim(Rtrim(Mid(RetourCCP, Instr(RetourCCP, "SWITCH:OS_ID=") + 13)))
								Dim NumeroOS_tmp 	as integer = CPCDOS_INSTANCE.test_OSPresent(tmpNomOS)
								Dim Ancien_OS 		as String = CPCDOS_INSTANCE.get_OSPresent(NumeroOS)
								
								if Ancien_OS = "" then Ancien_OS = "<null>"

								IF NumeroOS_tmp > -1 Then

									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[SHELL] Switch de '" & Ancien_OS & "' (OSID:" & NumeroOS & ") a '" & tmpNomOS & "' (OSID:" & NumeroOS_tmp & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Action, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
									Else
										DEBUG("[SHELL] Switching from " & Ancien_OS & " (OSID:" & NumeroOS & ") OSID:" & NumeroOS & " to '" & tmpNomOS & "' (OSID:" & NumeroOS_tmp & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Action, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
									End if
									
									NumeroOS = NumeroOS_tmp
									Nouvelle_Cle = CPCDOS_INSTANCE.Generer_cle(CPCDOS_INSTANCE.get_id_kernel(), NumeroOS, CPCDOS_INSTANCE.get_id_Utilisateur(), Auth_PID, 0)
									
									' Et definit le OS id sans le SCI
									CPCDOS_INSTANCE.SCI_INSTANCE.set_OSid(NumeroOS)
									
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[SHELL] Nouvelle CleID:" & _CLE_ & " [0x" & hex(_CLE_, 8) & "]", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Validation, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
									Else
										DEBUG("[SHELL] New KeyID:" & _CLE_ & " [0x" & hex(_CLE_, 8) & "]", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Validation, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
									End if
								Else
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[CpcdosC+] Systeme d'exploitation '" & tmpNomOS & "' non present.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
									Else
										DEBUG("[CpcdosC+] Operating system '" & tmpNomOS & "' not found.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourCCP)
									End if
								ENd if
							End if
							
							
							' Ceci stoppe la lecture du code
							IF RetourCCP = "ERR_010" Then ' Erreur syntaxe
								_COMMANDE_ = Buffer_lecture
								testCMD = 42 ' 32
								EXIT while
							End if
							
							IF RetourCCP = "ERR_009" Then ' Label introuvable
								EXIT while
							End if

							
							' On arrive a la fin de la section de la fonction
							IF RetourCCP = "FONCTION:FIN" Then 
								IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[CpcdosC+] Fin de fonction", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG("[CpcdosC+] End function", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End if
								END IF
								EXIT while
							End if
							
							' Renvoyer le contenu de la fonction qui envoit un retour
							IF Instr(RetourCCP, "FONCTION-RETOUR:") > 0 Then
								IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[CpcdosC+] Retour de fonction", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG("[CpcdosC+] Return in function", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End if
								END IF
								Retour_CMD = RetourCCP
								EXIT while
							End if
							
							' Arreter l'execution du code CC+
							IF RetourCCP = "STOP:FIN" Then
								IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
									IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
										DEBUG("[CpcdosC+] Fin de l'execution du fichier CpcdosC+.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									Else
										DEBUG("[CpcdosC+] Ending CpcdosC+ file execution.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
									End if
								END IF
								EXIT while
							End if
							
							IF RetourCCP = "&NONRETOUR" THEN EXIT while
							IF INSTR(RetourCCP, "FONCTION:") > 0 Then SI_CEST_FONCTION = 1
							TestALLER = Instr(UCASE(RetourCCP), "ALLER/ ")
							
_end_scope_SAUT_COMMANDE
							
' Saut_Commande:
							If TestALLER > 0 Then
								LabelAChercher = RTRIM(RTRIM(RTRIM(RTRIM(LTRIM(LTRIM(UCASE(MID(RetourCCP, TestALLER + 7))), chr(09)), chr(09)), chr(13)), chr(10)))
								TestALLER = 0
								Position_FIN = 1
								FinDuFichier = 0
								Numero_de_Ligne = 0
							ELSE
								IF FinDuFichier = 1 Then FinDuFichier = 0 : Exit while
							END IF
							If Instr(RetourCCP, "SI:") > 0 Then
								IF RetourCCP = "SI:ALORS" Then
									' On monte d'un niveau positif
									PILE_SI_NB = PILE_SI_NB + 1
									PILE_SI(PILE_SI_NB) = 1
									Execute_SI = 1
								ElseIF RetourCCP = "SI:SINON" Then
									' On monte d'un niveau negatif
									PILE_SI_NB = PILE_SI_NB + 1
									PILE_SI(PILE_SI_NB) = 2
									Execute_SI = 0
								ElseIF RetourCCP = "SI:FIN" Then
									' On decend d'un niveau
									PILE_SI(PILE_SI_NB) = 0
									PILE_SI_NB = PILE_SI_NB - 1
									if NB_Si_Non_Exe > 0 then 
										Execute_SI = 0 
									else 
										IF PILE_SI(PILE_SI_NB) = 2 then Execute_SI = 1
										IF PILE_SI(PILE_SI_NB) = 1 then Execute_SI = 1
									End if
								End if
								RetourCCP = ""
							End if
							
							IF Instr(RetourCCP, "IUG:") > 0 Then
								IF IUG.Traiter(RetourCCP, Buffer_lecture, Nouvelle_Cle, Niveau_2, Param_1, Param_2, Affichage, RetourVAR) = 1 Then Objets_Crees = 1
							End if
							
							
							If Instr(RetourCCP, "FIX_NIVEAU") > 0 Then
								IF RetourCCP = "FIX_NIVEAU1" Then Niveau_2 = 1
								ELSEIF RetourCCP = "FIX_NIVEAU2" Then Niveau_2 = 2
								ELSEIF RetourCCP = "FIX_NIVEAU3" Then Niveau_2 = 3
								ELSEIF RetourCCP = "FIX_NIVEAU4" Then Niveau_2 = 4
								ELSEIF RetourCCP = "FIX_NIVEAU5" Then Niveau_2 = 5
							END IF
						End if ' SI Buffer_lecture > 0
					End if
					
					Buffer_lecture = ""
					Position_DEBUT = Position_FIN
' NoLGNSaut:
				Wend
_FIN_EXE_CCP_EXE:
				
				' Fonction CpcdosC+ introuvable
				IF Si_Non_EXE_FONCT = 1 Then
					Message_erreur = ERRAVT("ERR_050", 0)
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] " & Message_erreur & ". Nom de la fonction : " & CCP_Fonction_EXEC & " avec " & CCP_Fonction_ARGS_N & " argument(s).", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					Else
						DEBUG("[CpcdosC+] " & Message_erreur & ". Function name : " & CCP_Fonction_EXEC & " with " & CCP_Fonction_ARGS_N & " argument(s).", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
					End If
					Retour_CMD = "ERR_050"
				End if
				
				ENTRER_SectionCritique()
				
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Fin d'execution de " & Nom_Fichier, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] End executing " & Nom_Fichier, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				' Vider les variables utilises pour la creation de l'instance en memoire pour l'execution du code CpcdosC+
				SHELLCCP.Gest_variables_Suppr ("_EXE_PATH_", 	2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID)
				SHELLCCP.Gest_variables_Suppr ("_EXE_PATH_F_", 	2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID)
				SHELLCCP.Gest_variables_Suppr ("_EXE_PID_", 		2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID)
				SHELLCCP.Gest_variables_Suppr ("_EXE_TID_", 		2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID)
				SHELLCCP.Gest_variables_Suppr ("_EXE_DATE_", 	2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Nouvelle_TID)
				IF TID_CCPC > 0 Then ccpc_k_tid_end(TID_CCPC, Objets_Crees)
				
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] Nettoyage memoire [OK] (PID:" & Auth_PID & " TID:" & Nouvelle_TID & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] Memory cleaning [OK] (PID:" & Auth_PID & " TID:" & Nouvelle_TID & ")", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End If
				End if
				
				SORTIR_SectionCritique()

				IF LEN(LabelAChercher) > 0 Then
					Message_erreur = ERRAVT("ERR_013", 0)
					DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Commande & CHR(34) & " --> :" & LabelAChercher & ":", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
				
			End scope
			
				if CCP_discretion = false Then CPCDOS_INSTANCE.En_Charge(false)
			
			End if ' Erreur interne de CPinti
		Else
			' Fichier existe pas
			Message_erreur = ERRAVT("ERR_015", 0)
			DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Param & CHR(34), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	Else
		' Instance impossible
		Message_erreur = ERRAVT("ERR_048", 0)
		DEBUG("[CpcdosC+] " & Message_erreur & " " & CHR(34) & Param & CHR(34), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
	End if

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

#endif

