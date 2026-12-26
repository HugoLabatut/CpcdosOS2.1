' CCPC : services du noyau pour la machine virtuelle CpcdosC+ (voir Include/CCPC.bi)
'  Chaque fonction est appelee par CCPC/src/kernel/glue.c

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Machine virtuelle CCPC

Private Sub CCPC_Sortie(_SORTIE_ as any ptr, Texte as String)
	ccpc_k_put(_SORTIE_, strptr(Texte), len(Texte))
End Sub

' Commande CpcdosC+ : la ligne est deja substituee, calculee et tracee
Sub ccpc_h_syscall cdecl Alias "ccpc_h_syscall" (Ligne as CONST ZString ptr, _CLE_ as double, Niveau as integer, Param_1 as integer, Param_2 as CONST ZString ptr, _SORTIE_ as any ptr)
	CCPC_Sortie(_SORTIE_, CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL(*Ligne, _CLE_, Niveau, _CCPC_LIGNE_PRETE - Param_1, *Param_2))
End Sub

Private Function CCPC_Sans_Valeur(byref Contenu as String) as boolean
	return Contenu = " #Fonction Cpcdos non disponible#" OR Contenu = " #Cpcdos function not avaiable#" OR Contenu = CPCDOS_INSTANCE._CONTENU_IMPROPABLE
End Function

' Variable du noyau "CPC.*". Retourne 0 si elle n'existe pas
Function ccpc_h_var cdecl Alias "ccpc_h_var" (Nom as CONST ZString ptr, _CLE_ as double, _SORTIE_ as any ptr) as integer
	Dim Contenu as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.Recherche_Fonction_Var(*Nom, _CLE_)

	IF CCPC_Sans_Valeur(Contenu) Then return 0

	CCPC_Sortie(_SORTIE_, Contenu)
	return 1
End Function

' Fonction du noyau "CPC.*()" : une variable s'il n'y a pas d'arguments, sinon une fonction
Function CCP_Appel_Noyau(byref Nom as String, byref Arguments as String, byval _CLE_ as double, byval Niveau as integer, byref RetourVAR as String) as String
	IF len(Arguments) = 0 Then
		Dim Contenu as String = CPCDOS_INSTANCE.SHELLCCP_INSTANCE.Recherche_Fonction_Var(Nom, _CLE_)

		IF NOT CCPC_Sans_Valeur(Contenu) Then return Contenu
	End if

	return CPCDOS_INSTANCE.SHELLCCP_INSTANCE.Recherche_Fonction_CPCDOS(Nom, Arguments, 0, Niveau, CPCDOS_INSTANCE.get_id_kernel(_CLE_), CPCDOS_INSTANCE.get_id_OS(_CLE_), CPCDOS_INSTANCE.get_id_Utilisateur(_CLE_), CPCDOS_INSTANCE.get_id_PID(_CLE_), CPCDOS_INSTANCE.get_id_TID(_CLE_), RetourVAR)
End Function

Sub ccpc_h_fn cdecl Alias "ccpc_h_fn" (Nom as CONST ZString ptr, Arguments as CONST ZString ptr, _CLE_ as double, Niveau as integer, Param_1 as integer, Param_2 as CONST ZString ptr, _SORTIE_ as any ptr)
	Dim RetourVAR as String = ""

	Dim Nom_ as String = *Nom
	Dim Arguments_ as String = *Arguments

	IF Param_1 >= 330 Then RetourVAR = *Param_2

	CCPC_Sortie(_SORTIE_, CCP_Appel_Noyau(Nom_, Arguments_, _CLE_, Niveau, RetourVAR))
End Sub

' Emplacement d'un fichier, comme le voit Fichier_Existe()
Sub ccpc_h_path cdecl Alias "ccpc_h_path" (Chemin as CONST ZString ptr, _SORTIE_ as any ptr)
	Dim Source as String = *Chemin

	IF NOT Instr(Source, ":") > 0 Then Source = CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_ExeEnCours(2) & "\" & Source

	CCPC_Sortie(_SORTIE_, CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(Source, CHR(09)), CR), LF)), CHR(09))), TRUE, TRUE, FALSE))
End Sub

' Commande inconnue : un fichier a ouvrir ? Retourne 0 pour arreter le script (ERR_009)
Function ccpc_h_unknown cdecl Alias "ccpc_h_unknown" (Ligne as CONST ZString ptr, _CLE_ as double) as integer
	Dim Source as String = *Ligne

	IF NOT Instr(Source, ":") > 0 Then Source = CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_ExeEnCours(2) & "\" & Source
	Source = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(Source, CHR(09)), CR), LF)), CHR(09))), TRUE, TRUE, FALSE)

	IF CPCDOS_INSTANCE.Fichier_Existe(Source) = true Then
		IF CPCDOS_INSTANCE.Executer_Fichier(Source, _CLE_) = true Then return 1
		DEBUG("[CpcdosC+] Unknow file format '" & Source & "'", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	Else
		DEBUG("[CpcdosC+] " & ERRAVT("ERR_009", 0) & " " & CHR(34) & *Ligne & CHR(34) & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	End if

	return 0
End Function

' SYS/ /SWITCH : numero de l'OS, -1 s'il n'existe pas
Function ccpc_h_os cdecl Alias "ccpc_h_os" (Nom as CONST ZString ptr) as integer
	Dim Nom_OS as String = Ltrim(Rtrim(*Nom))
	Dim Numero_OS as integer = CPCDOS_INSTANCE.test_OSPresent(Nom_OS)

	IF Numero_OS > -1 Then
		CPCDOS_INSTANCE.SCI_INSTANCE.set_OSid(Numero_OS)
		DEBUG("[SHELL] OS -> '" & Nom_OS & "' (OSID:" & Numero_OS & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Action, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	ElseIF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
		DEBUG("[CpcdosC+] Systeme d'exploitation '" & Nom_OS & "' non present.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	Else
		DEBUG("[CpcdosC+] Operating system '" & Nom_OS & "' not found.", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	End if

	return Numero_OS
End Function

Function ccpc_h_thread cdecl Alias "ccpc_h_thread" () as integer
	return CPCDOS_INSTANCE.get_ThreadEnCours()
End Function

Sub ccpc_h_yield cdecl Alias "ccpc_h_yield" ()
	IF CPCDOS_INSTANCE.SHELLCCP_INSTANCE.En_Section_Critique() = FALSE Then doevents(0)
End Sub

' Objets graphiques : un etat par fichier ou fonction en cours (Include/CCP_IUG.bi)
Function ccpc_h_gui_open cdecl Alias "ccpc_h_gui_open" (_CLE_ as double, Nouvelle_Cle as double) as any ptr
	Dim IUG as _CCP_IUG__ ptr = New _CCP_IUG__

	IF IUG > 0 Then IUG->Ouvrir(_CLE_, Nouvelle_Cle)
	return IUG
End Function

Function ccpc_h_gui cdecl Alias "ccpc_h_gui" (_IUG_ as any ptr, Retour as CONST ZString ptr, Ligne as CONST ZString ptr, Nouvelle_Cle as double, Niveau as integer, Param_1 as integer, Param_2 as CONST ZString ptr) as integer
	Dim IUG 			as _CCP_IUG__ ptr = _IUG_
	Dim RetourCCP 		as String = *Retour
	Dim Buffer_lecture 	as String = *Ligne
	Dim Param_2_ 		as String = *Param_2
	Dim RetourVAR 		as String = ""

	IF Param_1 >= 330 Then RetourVAR = Param_2_

	return IUG->Traiter(RetourCCP, Buffer_lecture, Nouvelle_Cle, Niveau, Param_1, Param_2_, 1, RetourVAR)
End Function

Sub ccpc_h_gui_close cdecl Alias "ccpc_h_gui_close" (_IUG_ as any ptr)
	Dim IUG as _CCP_IUG__ ptr = _IUG_
	Delete IUG
End Sub

' Sablier
Sub ccpc_h_busy cdecl Alias "ccpc_h_busy" (Actif as integer)
	IF Actif = 0 Then CPCDOS_INSTANCE.En_Charge(false) Else CPCDOS_INSTANCE.En_Charge(true)
End Sub

Sub ccpc_h_message cdecl Alias "ccpc_h_message" (Code as CONST ZString ptr, Objet as CONST ZString ptr)
	Dim Texte as String

	IF *Code = "DEPTH" Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then Texte = "Trop d'appels imbriques" Else Texte = "Too many nested calls"
	ElseIF *Code = "OOM" Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then Texte = "Memoire insuffisante" Else Texte = "Out of memory"
	Else
		Texte = *Code
		Texte = ERRAVT(Texte, 0)
	End if

	DEBUG("[CpcdosC+] " & Texte & " " & CHR(34) & *Objet & CHR(34), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
End Sub

Sub ccpc_h_trace cdecl Alias "ccpc_h_trace" (Type_EVT as CONST ZString ptr, Champ_1 as CONST ZString ptr, Champ_2 as CONST ZString ptr, Champ_3 as CONST ZString ptr)
	CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CCP_Trace(*Type_EVT, *Champ_1, *Champ_2, *Champ_3)
End Sub
