' Commandes CpcdosC+ : Proprietes des objets graphiques
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Proprietes des objets graphiques

' ===============================================================
' .TITRE  .TITLE
Sub _CCP_CMD__.Cmd_Prop_Titre() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> Titre              Donner un titre a une fenetre", _
		             "  GUI -> Title              Put title on Window")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Titre'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique t-elle qu'une fenetre, permet de nommer la barre de titre de la fenetre"
			Mess_Aide &= CRLF & ""
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Title'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, as window"
			Mess_Aide &= CRLF & "    allow to name title bar of window"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_TITRE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .NOM  .NAME
Sub _CCP_CMD__.Cmd_Prop_Nom() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> nom                Nom du processus / objet", _
		             "  GUI -> name               Process / Object name")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Nom'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de nommer le nom du processus si vous creez une fenetre"
			Mess_Aide &= CRLF & "    ou bien le nom d'instance si c'est un objet"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Title'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to name"
			Mess_Aide &= CRLF & "    your process if it's a window, and instance name if it's an object."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_NOM=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .TEXTE  .TEXT
Sub _CCP_CMD__.Cmd_Prop_Texte() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> texte              Texte graphique de l'objet", _
		             "  GUI -> text               Graphic text object")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Texte'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet d'inclure du texte dans une propriete le supportant."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/' 'imagebox'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Text'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to include"
			Mess_Aide &= CRLF & "    text in your graphical object who support this."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_TEXTE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .PID
Sub _CCP_CMD__.Cmd_Prop_Pid() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> pid                Numero du processus parent/hote", _
		             "  GUI -> pid                Parent/host process number")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.ProcessusIDentification'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de selectionner un processus parent. Ceci vous permet"
			Mess_Aide &= CRLF & "    d'heberger votre fenetre graphique."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre est NUL :"
			Mess_Aide &= CRLF & "   - Pour une fenetre, il prendra le numero de PID parent du thread executif"
			Mess_Aide &= CRLF & "   - Pour un objet, IDEM, mais seulement si le nuemro de handle correspond a la fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.ProcessIDentification'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to select"
			Mess_Aide &= CRLF & "    parent process. This allow you to hosting your window."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is NULL"
			Mess_Aide &= CRLF & "   - For a window, it takes executive thread PID parent number."
			Mess_Aide &= CRLF & "   - For an object, IDEM, but only if handle number match with window handle."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param)  
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_PID=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .HANDLE
Sub _CCP_CMD__.Cmd_Prop_Handle() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> handle             Numero du processus parent/hote", _
		             "  GUI -> handle             Parent/host process number")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Handle'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de pr�ciser sous quel numero de handle l'objet devra"
			Mess_Aide &= CRLF & "    etre heberge. Fonctionne uniquement si le numero handle correspond a une fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre est NUL :"
			Mess_Aide &= CRLF & "   - Pour une fenetre, elle meme heberge sur le handle du bureau"
			Mess_Aide &= CRLF & "   - Pour un objet, une erreur se produira. Un objet doit etre heberge dans une fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Handle'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to select"
			Mess_Aide &= CRLF & "    handle window (for hosting objects). Works only if handle number match with a window."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is NULL"
			Mess_Aide &= CRLF & "   - For a window, her will hosted on desktop handle."
			Mess_Aide &= CRLF & "   - For an object, an error will occur. An object must hosted on window."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_HANDLE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .VALEUR  .VALUE
Sub _CCP_CMD__.Cmd_Prop_Valeur() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> Valeur             Valeur attendu d'un objet", _
		             "  GUI -> Value              Expected object value")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Valeur'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de pr�ciser une valeur attendue"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre est NULL ou non indiquee, par defaut elle sera a '0'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'BarreProgression/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/ , fenetre/ , bouton/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Value'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to put"
			Mess_Aide &= CRLF & "    an expected value"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is NULL, the value will be to '0'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Seeing 'ProgressBar/' command"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : picturebox/ , textbox/ , textbloc/ , button/ , window/ "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ====================================================================
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:VALEUR=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .PARAMETRES  .PARAMETERS
Sub _CCP_CMD__.Cmd_Prop_Parametres() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> type               Type de fenetre graphique", _
		             "  GUI -> type               Graphic window type")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Parametres'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet d'ajouter des parametres a la creation d'un objet ou fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voici les differents type de fenetres:"
			Mess_Aide &= CRLF & "   - TYPE:1 : Fenetre normale (PAR DEFAUT)"
			Mess_Aide &= CRLF & "   - TYPE:2 : Fenetre sans le conteneur visible "
			Mess_Aide &= CRLF & "   - TYPE:3 : Fenetre sans le bitmap de titre visible"
			Mess_Aide &= CRLF & "   - TYPE:4 : Fenetre sans le conteneur et le bitmap de titre visible"
			Mess_Aide &= CRLF & "   - TYPE:5 : Fenetre sans barre de titre"
			Mess_Aide &= CRLF & "   - TYPE:6 : Fenetre sans barre de titre et sans conteneur visible"
			Mess_Aide &= CRLF & "   - BORD:1    : Bordure autour de la fenetre. (PAR DEFAUT)"
			Mess_Aide &= CRLF & "   - BORD:0    : Sans bordure autour de la fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Pour un picturebox:"
			Mess_Aide &= CRLF & "   - IMGAUTO:0 : Affichage normale (PAR DEFAUT)"
			Mess_Aide &= CRLF & "   - IMGAUTO:1 : Affichage avec les dimentions du picturebox qui s'adaptent a l'image."
			Mess_Aide &= CRLF & "   - IMGAUTO:2 : Affichage avec les dimentions de l'image qui s'adaptend au picturebox."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Parameters'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    parameters for object or window."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  This is type of window."
			Mess_Aide &= CRLF & "   - TYPE:1 : Normal window (BY DEFAULT)"
			Mess_Aide &= CRLF & "   - TYPE:2 : Window without visible contener."
			Mess_Aide &= CRLF & "   - TYPE:3 : Window without bitmap tible visible."
			Mess_Aide &= CRLF & "   - TYPE:4 : Window without visible contener and visible bitmap."
			Mess_Aide &= CRLF & "   - TYPE:5 : Window without title bar."
			Mess_Aide &= CRLF & "   - TYPE:6 : Window without title bar and without visible contener."
			Mess_Aide &= CRLF & "   - BORD:1    : Border arround window. (BY DEFAULT)"
			Mess_Aide &= CRLF & "   - BORD:0    : Without border arround window."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  For a picturebox"
			Mess_Aide &= CRLF & "   - IMGAUTO:0 : Normal displaying (BY DEFAULT)"
			Mess_Aide &= CRLF & "   - IMGAUTO:1 : Displaying with picturebox dimentions who adapts with image dimentions."
			Mess_Aide &= CRLF & "   - IMGAUTO:2 : Displaying with image dimentions who adapts with picturebox dimentions."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_TYPE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .COULEURFENETRE  .WINDOWCOLOR
Sub _CCP_CMD__.Cmd_Prop_Couleurfenetre() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> couleurfenetre     Couleur de la fenetre", _
		             "  GUI -> windowcolor        Window color")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.CouleurFenetre'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la couleur de la fenetre de maniere general en RVB."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, la fenetre sera de couleur grise/blanche."
			Mess_Aide &= CRLF & "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:"
			Mess_Aide &= CRLF & "    CouleurFenetre = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.WindowColor'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    a general window color in RGB."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be gray/white color. "
			Mess_Aide &= CRLF & "  You must specify RGB color type with 3 digit for each. ex: "
			Mess_Aide &= CRLF & "   WindowColor = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "   Even if color is zero, you must specify 3 digits '000'"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_COULEURFENETRE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .COULEURFOND  .BACKCOLOR
Sub _CCP_CMD__.Cmd_Prop_Couleurfond() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> couleurfond        Couleur du conteneur de la fenetre", _
		             "  GUI -> windowcolor        Window container color")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.CouleurFond'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la couleur du fond du conteneur de la fenetre."
			Mess_Aide &= CRLF & "    Le conteneur c'est la ou vont se trouver vos objets graphiques"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, le fond sera de couleur grise."
			Mess_Aide &= CRLF & "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:"
			Mess_Aide &= CRLF & "    CouleurFenetre = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.WindowColor'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    The color of the window of container."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be gray color. "
			Mess_Aide &= CRLF & "  You must specify RGB color type with 3 digit for each. ex: "
			Mess_Aide &= CRLF & "   WindowColor = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "   Even if color is zero, you must specify 3 digits '000'"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_COULEURFOND=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .COULEURTITRE  .TITLECOLOR
Sub _CCP_CMD__.Cmd_Prop_Couleurtitre() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> couleurtitre       Couleur du titre de la fenetre", _
		             "  GUI -> windowcolor        Color of title of the windows")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.CouleurTitre'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la couleur des caracteres du titre de la fenetre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, le fond sera de couleur grise."
			Mess_Aide &= CRLF & "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:"
			Mess_Aide &= CRLF & "    CouleurTitre = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.TitleColor'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the color of title in window title bar."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be black. "
			Mess_Aide &= CRLF & "  You must specify RGB color type with 3 digit for each. ex: "
			Mess_Aide &= CRLF & "   TitleColor = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "   Even if color is zero, you must specify 3 digits '000'"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_COULEURTITRE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .COULEURTEXTE  .TEXTCOLOR
Sub _CCP_CMD__.Cmd_Prop_Couleurtexte() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> couleurtexte       Couleur du titre de la fenetre", _
		             "  GUI -> textcolor          Color of title of the windows")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.CouleurTitre'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la couleur des caracteres du texte de l'objet"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, le fond sera de couleur grise."
			Mess_Aide &= CRLF & "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:"
			Mess_Aide &= CRLF & "    CouleurTexte = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.TitleColor'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the color of text in gui object."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be black. "
			Mess_Aide &= CRLF & "  You must specify RGB color type with 3 digit for each. ex: "
			Mess_Aide &= CRLF & "   TextColor = " & CHR(34) & "120,050,000" & chr(34)
			Mess_Aide &= CRLF & "   Even if color is zero, you must specify 3 digits '000'"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_COULEURTEXTE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .ICONE  .ICON
Sub _CCP_CMD__.Cmd_Prop_Icone() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> icone              Icone de la fenetre", _
		             "  GUI -> icon               Window icon")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.ICONE'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir une icone representative a la fenetre"
			Mess_Aide &= CRLF & "   Format PNG, BMP et JPG accepte! Les dimentions recommandes est de 16x16"
			Mess_Aide &= CRLF & "   Si votre icone ne respecte pas ces dimentions, Cpcdos va l'ajuster automatiquement. "
			Mess_Aide &= CRLF & "    Oui.. chaque jours, 1 developpeurs sur 3 est touche par de la flemardise..  moi en particulier :P"
			Mess_Aide &= CRLF & "    et oui, une maladie la plus dangereuse au monde #StopFlemardise.com"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, ou que l'icone n'est pas disponible l'icone"
			Mess_Aide &= CRLF & "   par defaut sera ICO_DEF.PNG."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.ICON'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the icon of your window. PNG, JPG and BMP formats are accepted! The recommanded"
			Mess_Aide &= CRLF & "    resolution is 16x16. If this resolution is not respected, Cpcdos will"
			Mess_Aide &= CRLF & "    re-work automatically for adapting your icon."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, your window will use default icon ICO_DEF.PNG"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:ICONE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .IMGTITRE  .TITLEIMG
Sub _CCP_CMD__.Cmd_Prop_Imgtitre() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> imgtitre           Image de fond de la barre de titre", _
		             "  GUI -> titleimg           background image of title")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.IMGTITRE'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir votre image de la barre de titre de fond"
			Mess_Aide &= CRLF & "    de votre fenetre."
			Mess_Aide &= CRLF & "   Format PNG, BMP et JPG sont acceptes!"

			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, la barre sera transparente."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.TITLEIMG'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the image background of your title bar of you window."
			Mess_Aide &= CRLF & "    PNG, JPG and BMP formats are accepted!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, the title bar will be transparently"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour 
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:IMGTITRE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .IMAGE
Sub _CCP_CMD__.Cmd_Prop_Image() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> image              Image du conteneur", _
		             "  GUI -> image              Container image")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.IMAGE'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir votre image du conteneur de votre objet ou "
			Mess_Aide &= CRLF & "    de votre fenetre."
			Mess_Aide &= CRLF & "   Format PNG, BMP et JPG sont acceptes!"

			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, le conteneur reste neutre"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.IMAGE'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the image in your container for your objects or your window"
			Mess_Aide &= CRLF & "    PNG, JPG and BMP formats are accepted!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, container remains neutral."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:IMAGE=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .OPACITE  .OPACITY
Sub _CCP_CMD__.Cmd_Prop_Opacite() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> opacite            Opacite(Alpha) de l'objet/fenetre", _
		             "  GUI -> opacity            Window/object opacity")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.OPACITE'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la transparence de votre fenetre ou objet"
			Mess_Aide &= CRLF & "    de votre fenetre."
			Mess_Aide &= CRLF & "     Valeurs 0:Transparent <--> 255:Opaque"

			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, il sera par defaut a 255"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.OPACITY'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    transparency of your window or gui elements"
			Mess_Aide &= CRLF & "     Values 0:Transparent <--> 255:Opaque"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, the default value is 255"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_ALPHA=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .PX
Sub _CCP_CMD__.Cmd_Prop_Px() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> px                 Position horizontale", _
		             "  GUI -> px                 Horizontal position")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.PositionX'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la position horizontale de la fenetre sur la zone"
			Mess_Aide &= CRLF & "    horizontale de l'ecran, ou votre object sur la zone horizontale de la fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, la fenetre sera place de maniere recursif."
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.PositionX'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the horizontal position of your window in horizontal screen area"
			Mess_Aide &= CRLF & "    or an object position in the horizontal area of the window."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be positioned in a recursive position."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_PX=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .PY
Sub _CCP_CMD__.Cmd_Prop_Py() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> py                 Position verticale", _
		             "  GUI -> py                 Vertical position")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.PositionY'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la position verticale de la fenetre sur la zone"
			Mess_Aide &= CRLF & "    verticale de l'ecran, ou votre object sur la zone verticale de la fenetre."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, la fenetre sera place de maniere recursif."
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.PositionX'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the vertical position of your window in vertical screen area"
			Mess_Aide &= CRLF & "    or an object position in the vertical area of the window."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be positioned in a recursive position."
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_PY=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .TX  .SX
Sub _CCP_CMD__.Cmd_Prop_Tx() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> tx                 Taille horizontale", _
		             "  GUI -> sx                 Horizontal size")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.TailleX'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la taille horizontale de votre fenetre ou objet."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, la fenetre sera taillee a '100' pixels"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.SizeX'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the horizontal size of your window or your object."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be sized at '100' pixels"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_TX=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .TY  .SY
Sub _CCP_CMD__.Cmd_Prop_Ty() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> ty                 Taille verticale", _
		             "  GUI -> sy                 Vertical size")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.TailleY'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de choisir la taille verticale de votre fenetre ou objet."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce parametre n'est pas specifie, la fenetre taillee a '150' pixels"
			Mess_Aide &= CRLF 
			Mess_Aide &= CRLF & "  Exemple :"
			Mess_Aide &= CRLF & "   -> Voir la commande 'fenetre/'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.SizeY'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to choice"
			Mess_Aide &= CRLF & "    the vertical size of your window, or object"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this parameter is not specified, window will be sized at '150' pixels"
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_TY=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' .EVENEMENT  .EVENT
Sub _CCP_CMD__.Cmd_Prop_Evenement() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide("  IUG -> evenement          Fichier contenant les fonctions d'evenements", _
		             "  GUI -> event              File with events functions")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  '.Evenement'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande utilisable uniquement pendant l'incription d'une propriete"
			Mess_Aide &= CRLF & "    graphique, permet de definir le fichier source contenant les fonctions evenementielles."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Un evenement est une interaction graphique ou automatique entre les objets"
			Mess_Aide &= CRLF & "   et l'utilisateur. Par exemple des que l'utilisateur clique sur un bouton,"
			Mess_Aide &= CRLF & "   nomme 'MonBouton' avec la propriete .EVENEMENT definit sur 'MonFichier.cpc', il cherchera la ligne"
			Mess_Aide &= CRLF & "   'FONCTION/ MonBouton.CLIC()' dans le fichier 'MonFichier.cpc'."
			Mess_Aide &= CRLF & "   si cette fonction n'est pas trouve, le programme continue son execution."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Si ce propriete n'est pas specifie, aucun evenement sera donc possible !"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : picturebox/ , textebox/ , textebloc/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  '.Event'"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command usable only during registering graphic properties, allow to define"
			Mess_Aide &= CRLF & "    source file, with event content function."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  An event is a graphic ou automatic interaction between objects and user. Example"
			Mess_Aide &= CRLF & "   when user clic on a button called 'MyButton' with .EVENT propertie defined to 'MyFile.cpc',"
			Mess_Aide &= CRLF & "   he search this line 'FUNCTION/ MyButton.CLIC()' in 'MyFile.cpc'."
			Mess_Aide &= CRLF & "   If this file is not found, program continue execution."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  If this propertie is not specified, no event will be possible! "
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
	
	' Retourner le contenu des quotes des proprietes graphiques
	Dim Retour_quotes as String = SHELLCCP.get_DonneesQuotesPROP_GUI(Param) 
 			if NOT Instr(Param, CHR(34)) > 0 Then Retour_quotes = "#@#RETOUR-VAL#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour
	
	' Verifier qu'il n'y a pas eu d'erreurs
	IF NOT Retour_quotes = "-1~#ERR" Then
		Retour_CMD = "IUG:PROP_EVENEMENT=" & Retour_quotes
	else
		Message_erreur = ERRAVT("AVT_065", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] AVT_065 : " & Message_erreur & ". Commande:" & Commande, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End If
	End if
	
	' ====================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

