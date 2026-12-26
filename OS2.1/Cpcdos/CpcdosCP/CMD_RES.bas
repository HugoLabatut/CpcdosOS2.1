' Commandes CpcdosC+ : Reseau
'  Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.bas)
'  Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

#include "cpcdos.bi"
#include "CCP_CMD.bi"

#print * Commandes : Reseau

' ===============================================================
' PING/
' Commande pour pinger une machine
Sub _CCP_CMD__.Cmd_Ping() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" ping/                      Tester une machine sur le reseau", _
		             " ping/                      Test a network machine")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet d'envoyer une requete ICMP sur une machine connect�e"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   Ping/ 192.168.1.1"
			Mess_Aide &= CRLF & "   Ping/ www.google.fr"
			Mess_Aide &= CRLF & "   Ping/ cpcdos.fr.nf"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : serveur/ , "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to test a network machine with ICMP request"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Simple exemple :"
			Mess_Aide &= CRLF & "   Ping/ 192.168.1.1"
			Mess_Aide &= CRLF & "   Ping/ www.google.fr"
			Mess_Aide &= CRLF & "   Ping/ cpcdos.fr.nf"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : server/ "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ===================================================================
	
	Dim AdresseIP 	as String
	Dim TestPing	as Integer
	Dim TempsPris	as Integer

' --------------------- if 1 = 1 then ''if Demarrage_OK = 1 then ----------------------------------------
	if 1 = 1 then
		IF Param <> "" Then
			If Param <> " " Then
				AdresseIP = Param
			End if
		End if

		IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Envoi d'une requete ICMP a " & AdresseIP & " ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Sending ICMP request to " & AdresseIP & " ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
			End If
		End if

		' Appeler la fonction pour envoyer la requete ping
		TestPing = CPCDOS_INSTANCE.RESEAU_INSTANCE.Ping(AdresseIP, _CLE_)
		
		if TestPing >= 0 then ' La machine a repondu a la requete ICMP
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CPinti] Reseau Ping " & AdresseIP & " a repondu! (" & TestPing & " ms)", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CPinti] Network Ping: Reponse from " & AdresseIP & "! (" & TestPing & " ms)" , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End If					
		elseif TestPing < -1 then
			' Probleme reseau
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CPinti] Reseau Ping: (" & AdresseIP & ") Erreur reseau...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CPinti] Network Ping: (" & AdresseIP & ") Network error...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End If
		else
			' La machine n'a pas repondu..
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CPinti] Reseau Ping: " & AdresseIP & " n'a pas repondu...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CPinti] Network Ping: No reponse from " & AdresseIP & " ..." , Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End If
		end if
	Else ' Aucun pilote reseau ou mode DOSBOX
		IF CPCDOS_INSTANCE.DosBox = True Then
			Message_erreur = ERRAVT("AVT_055", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CPinti] Reseau ping: (" & AdresseIP & ") " & Message_erreur & ". Impossible de pinger la machine", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CPinti] Network Ping: (" & AdresseIP & ") " & Message_erreur & ". Unable to ping machine", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		ELSE
			Message_erreur = ERRAVT("AVT_023", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CPinti] Reseau ping: (" & AdresseIP & ") " & Message_erreur & ". Impossible de pinger la machine", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CPinti] Network Ping: (" & AdresseIP & ") " & Message_erreur & ". Unable to ping machine", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		END IF
	end if

	if TestPing >= 0 Then 
		' Si ca ping

		' Carte dispo
		CPCDOS_INSTANCE.NETWORK_DRIVERCARD 	= true
		if NOT INSTR(AdresseIP, "127.0.0") > 0 Then 
			CPCDOS_INSTANCE.NETWORK_LOCAL 	= true
		End if

	else
		' Si adresse loopback
		if INSTR(AdresseIP, "127.0.0") > 0 Then 
			' Et ca ping pas LAISSE BET' ET CASSE TOI FDP NETWORK TU ES MAUUUUVAIS WILLY, TU EST MAUUUVAIS
			CPCDOS_INSTANCE.NETWORK_DRIVERCARD 			= false
			CPCDOS_INSTANCE.NETWORK_LOCAL 				= false
			CPCDOS_INSTANCE.NETWORK_ROUTER				= false
			CPCDOS_INSTANCE.NETWORK_INTERNET			= false
			CPCDOS_INSTANCE.NETWORK_INTERNET_AND_DNS	= false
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
' TELECHARGER/  DOWNLOAD/
' Commande pour telecharger un fichier en http
Sub _CCP_CMD__.Cmd_Telecharger() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" telecharger/               Telecharge un fichier HTTP", _
		             " download/                  Download HTTP file")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de t�l�charger un fichier sur un serveur HTTP"
			Mess_Aide &= CRLF & "   Par defaut, les fichiers telecharges se trouve dans le dossier TEMP\NET"
			Mess_Aide &= CRLF & "    Variable utilisee pour cette operation %CPC_TEMP.NET%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemple simple :"
			Mess_Aide &= CRLF & "   Telecharger/ http://www.google.fr/"
			Mess_Aide &= CRLF & "   Telecharger/ http://192.168.1.1/index.html"
			Mess_Aide &= CRLF & "   Telecharger/ http://monsiteWeb/dossier/fichier.cpc"
			Mess_Aide &= CRLF & "   Telecharger/ http://monsiteweb/images/photo.png"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Recevoir uniquement les information du serveur (HEAD command)"
			Mess_Aide &= CRLF & "   Telecharger/ /SRVINFO http://MonSiteWeb.com/toto.html"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Recevoir les information du serveur + les donnees"
			Mess_Aide &= CRLF & "   Telecharger/ /+SRVINFO http://MonSiteWeb.com/toto.html"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Vous pouvez recuperer le pourcentage de la progression depuis un autre thread"
			Mess_Aide &= CRLF & "   via une variable de niveau 5 :"					
			Mess_Aide &= CRLF & "    telecharger/ http://blabla.com /Progression:MaVariable"
			Mess_Aide &= CRLF & "      --> Et durant le telechargement, la variable %MaVariable% contient la progression en % de la copie"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Meme chose pour le nombre d'octets copie :"
			Mess_Aide &= CRLF & "    telecharger/ http://blabla.com /Octets:MaVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Le nombre d'octets par secondes :"
			Mess_Aide &= CRLF & "    telecharger/ http://blabla.com /OctetsParSec:MaVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Ou les 2 ou 3 parametres en meme temps aussi !"
			Mess_Aide &= CRLF & "    telecharger/ http://blabla.com /Pogresson:Var1 /octets:Var2 /OctetsParSec:Var3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Recuperer le numero de socket :"
			Mess_Aide &= CRLF & "    telecharger/ http://blabla.com /socket:MaVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Choisir le dossier de destination manuellement :"
			Mess_Aide &= CRLF & "   Telecharger/ http://monsite.com/toto.html /Temp:c:\Dossier"
			Mess_Aide &= CRLF & "  Choisir le fichier de destination en plus du dossier :"
			Mess_Aide &= CRLF & "   Telecharger/ http://monsite.com/toto.html /Temp:c:\Dossier\Fichier.html"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : serveur/ , ping/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to download a HTTP file"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "   Download/ http://www.google.com/"
			Mess_Aide &= CRLF & "   download/ http://192.168.1.1/index.html"
			Mess_Aide &= CRLF & "   download/ http://myWebSite/directory/file.cpc"
			Mess_Aide &= CRLF & "   Download/ http://myWebSite/images/picture.png"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Recieve only server informations (HEAD command)"
			Mess_Aide &= CRLF & "   Download/ /SRVINFO http://MyWebSite.com/foo.html"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Recieve server informations + file data"
			Mess_Aide &= CRLF & "   Telecharger/ /+SRVINFO http://MyWebSite.com/foo.html"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Choice manually directory destination :"
			Mess_Aide &= CRLF & "   Download/ http://monsite.com/toto.html /Temp:c:\MyDirectory"
			Mess_Aide &= CRLF & "  Choice the name file :"
			Mess_Aide &= CRLF & "   Download/ http://monsite.com/toto.html /Temp:c:\MyDirectory\MyFile.html"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  You can get pourcentage during downloading from another thread with level 5 variable :"			
			Mess_Aide &= CRLF & "    download/ http://blabla.com /Progression:MyVariable"
			Mess_Aide &= CRLF & "      --> And during downloading, variable %MyVariable% content the % of donwload"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Same thing with bytes :"
			Mess_Aide &= CRLF & "    download/ http://blabla.com /Bytes:MyVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Count of bytes by seconds :"
			Mess_Aide &= CRLF & "    download/ http://blabla.com /BytesBySec:MyVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Get socket number : "
			Mess_Aide &= CRLF & "    download/ http://blabla.com /Socket:MyVariable"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Or more parametrers in same time"
			Mess_Aide &= CRLF & "    download/ http://blabla.com /Progression:Var1 /Bytes:Var2 /BytesBySec:Var3"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : server/ , ping/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	SCOPE
	' ===================================================================
	
	' === A FAIRE ===
	' Telecharger du HTTP avec nom du fichier dans l'URI. Si nom de fichier URI non present, alors index.htm
	' Telecharger uniquement le HEAD
	' Telecharer AVEC le HEAD
	' Telecharger avec comme destination l'ecran ou dossier TEMP
	' Telecharger avec un port perso
	' === A FAIRE ===

	
	if 1 = 1 then ''if Demarrage_OK = 1 then
		Dim DossierTemp_NET 		as string = UCASE(SHELLCCP.CCP_Lire_Variable("CPC_TEMP.NET", 5, _CLE_))
		Dim Adresse_Serveur 		as string = "255.255.255.255"
		Dim Adresse_URI				as String
		Dim Commande_HTTP 			as string = "    "
		Dim Redirection				as string = ""
		Dim Redirection_REPERTOIRE	as string = ""
		Dim Redirection_MANUEL		as String
		
		Dim POS_http				as Integer
		Dim POS_https				as Integer
		Dim POS_ftp					as integer
		
		Dim POS_SRVINFO				as integer
		Dim POS_PlusSRVINFO			as integer
		
		Dim POS_Temp				as integer
		Dim POS_Temp_Relatif		as integer
		
		Dim PosOctets 			as integer
		
		
		Dim PosBytes 			as integer
		
		Dim PosOctetsParSec		as integer
		Dim PosBytesBySec		as integer

		
		Dim Var_Progression 	as String
		Dim Var_Octets 			as String
		Dim Var_OctetsParSec 	as String
		Dim VAR_Socket			as String
		
		Dim PosProgress as integer = Instr(Ucase(Param), " /PROGRESSION:")
		
		
		' Supprimer les espaces et tabulations
		Param = RTRIM(LTRIM(LTRIM(Param), chr(09)))
		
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
		
		Dim PosSocket as integer = Instr(Ucase(Param), " /SOCKET:")
		
		
		' Supprimer les espaces et tabulations
		Param = RTRIM(LTRIM(LTRIM(Param), chr(09)))
		
		if PosSocket > 0 Then
			IF PosSocket > Instr(Param, ",") Then
				VAR_Socket = Rtrim(Rtrim(Ltrim(Ltrim(Mid(Param, PosSocket + 9, Instr(PosSocket + 9, Param & " ", " ") - (PosProgress + 14)), CHR(09))), CHR(09)))
				
				Param = Param & " "
				
				' Supprimer le progress
				Param = Mid(Param, 1, PosSocket - 1) & " " & Mid(Param, Instr(PosSocket + 9, Param & " ", " ") + 1)

			Else
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Veuillez placer l'argument '/SOCKET' apres le path de destination ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Please put '/SOCKET' argument after path destination", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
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
		
		if len(Var_Progression) > 0 or len(Var_OctetsParSec) > 0 or len(Var_Octets) > 0 Then
			IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] Telechargement avec : Progression '" & Var_Progression & "' Vitesse '" & Var_OctetsParSec & "' Recu '" & Var_Octets & "' comme indicateur ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				Else
					DEBUG("[CpcdosC+] Downloading with : Progression '" & Var_Progression & "' Speed '" & Var_OctetsParSec & "' Reveive '" & Var_Octets & "' like indicator ...", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
				End if
			END IF
		END IF
		
		
		' Uniquement l'entete
		POS_SRVINFO = INSTR(Ucase(Param), "/SRVINFO")
		
		' Avec l'entete
		POS_PlusSRVINFO = INSTR(Ucase(Param), "/+SRVINFO")
		
		' On veut la HEAD
		IF POS_SRVINFO > 0 Then
			' Enlever l'argument
			Param = MID(Param, 1, POS_SRVINFO - 1) & MID(Param, POS_SRVINFO + LEN("/SRVINFO") + 1)
			Commande_HTTP = "HEAD"
			
		' On veut la HEAD + la requete
		ElseIf POS_PlusSRVINFO > 0 Then
			' Enlever l'argument
			Param = MID(Param, 1, POS_PlusSRVINFO - 1) & MID(Param, POS_PlusSRVINFO + LEN("/+SRVINFO") + 1)
			Commande_HTTP = "GET"
		Else
			' Get normal ;)
			Commande_HTTP = "GET"
		End if
		
		' Dossier tempoaire absolue
		POS_Temp = INSTR(Ucase(Param), "/TEMP:")
		
		' Dossier temporaire relatif a l'emplacement du fichier sur le serveur WEB
		POS_Temp_Relatif = INSTR(Ucase(Param), "/TEMPR:")
		
		' on change de dossier temporaire
		IF POS_Temp > 0 Then
		
			' Recuperer le chemin
			Redirection_MANUEL = MID(Param, (POS_Temp + LEN("/TEMP:")), INSTR(POS_Temp, Param, " ") - (POS_Temp + LEN("/TEMP:")))
			
			' Enlever l'argument jusqu'au prochain espace
			Param = MID(Param, 1, POS_Temp - 1) & MID(Param, INSTR(POS_Temp, Param, " ") + 1)

		' On veut la HEAD + la requete
		ElseIf POS_Temp_Relatif > 0 Then
		
			' Recuperer le chemin et modifier le dossier temporaire directement
			DossierTemp_NET = MID(Param, (POS_Temp_Relatif + LEN("/TEMPR:")), INSTR(POS_Temp_Relatif, Param, " ") - (POS_Temp_Relatif + LEN("/TEMPR:")))

			' Enlever l'argument jusqu'au prochain espace
			Param = MID(Param, 1, POS_Temp_Relatif - 1) & MID(Param, INSTR(POS_Temp_Relatif, Param, " ") + 1)
		Else
			' Get normal ;)
			' Commande_HTTP = "GET"
		End if

		' Recuperer la position de 'HTTP://'
		POS_http = INSTR(Ucase(Param), "HTTP://")
		
		' Recuperer la position de 'HTTPS://'
		POS_https = INSTR(Ucase(Param), "HTTPS://")
		
		' Recuperer la position de 'FTP://'
		POS_ftp = INSTR(Ucase(Param), "FTP://")
		
		
		
		' C'est le protocole HTTP
		IF POS_http > 0 Then
			
			Dim URL				as String
			DIM Fichier_http	as String
			Dim PosPremierSLASH as Integer
			
			URL = MID(Param, LEN("HTTP://") + 1)
			
			' Rechercher le premier '/' 
			PosPremierSLASH = INSTR(URL, "/")
			
			IF PosPremierSLASH >  0 Then
				' Pour recuperer le nom du serveur avant l'URI (http://Serveur/blabla)
				Adresse_Serveur = MID(URL, 1, PosPremierSLASH - 1)
			
				' Recuperer le reste apres le premier '/'. Il est problable qu'il y a rien (http://serveur/)
				Adresse_URI = MID(URL, PosPremierSLASH + 1)
				
				' Si le dernier caractere se finit par '/'
				If LEN(Adresse_URI) > 0 AND MID(Adresse_URI, LEN(Adresse_URI)) = "/" Then
					Adresse_URI = MID(Adresse_URI, 1, LEN(Adresse_URI) - 1) ' On supprime le caractere
				End if
				
				' Recuperer le dernier element du URI
				Fichier_http = MID(Adresse_URI, INSTRREV(Adresse_URI, "/") + 1)
				
				' Verifier s'il finit par "?"
				IF INSTR(Fichier_http, "?") > 0 Then ' le nom de fichier avant "?"
			
					' Si oui, on recupere ce qu'il y a AVANT
					Fichier_http = MID(Fichier_http, 1, INSTR(Fichier_http, "?") - 1)  ' Recuperer avant "?"
				End if
			Else
				' S'il y a pas de '/' c'est qu'il y a uniquement le nom du serveur
				Adresse_Serveur = URL
			End if

			' Si y'a aucun fichier
			IF Adresse_URI = "" Then
				Adresse_URI = "/"
				Redirection = DossierTemp_NET & "\" & Adresse_Serveur & "\index.htm"
			Else
				' Remplacer les '/' par '\' pour l'inscrire dans un fichier
				Redirection = DossierTemp_NET & "\" & Adresse_Serveur & "\" & CPCDOS_INSTANCE.remplacer_Caractere(Adresse_URI, "/", "\")

				
				
				' Recuperer ce qu'il y a avant "?"
				' Verifier s'il finit par "?"
				IF INSTR(Redirection, "?") > 0 Then ' le nom de fichier avant "?"
					' Si oui, on recupere ce qu'il y a AVANT
					
					
					Redirection = MID(Redirection, 1, INSTR(Redirection, "?") - 1)  ' Recuperer avant "?"
					
					
					
				End if
			End if
			
			' Recuperer seulement le repertoire
			Redirection_REPERTOIRE = Mid(Redirection, 1, InstrREV(Redirection, "\") - 1)

			' On check les caracteres interdits (< > ? ....)
			Redirection_REPERTOIRE = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Redirection_REPERTOIRE, TRUE, TRUE, FALSE)
			
			
			
			
			IF NOT Redirection_MANUEL = "" Then 					
				' Creer la structure du repertoire
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Redirection_MANUEL, "")
			Else					
				' Creer la structure du repertoire
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Redirection_REPERTOIRE, "")
			End if
			

		' C'est le protocole HTTPS
		ElseIF POS_https > 0 Then
			Dim URL				as String
			DIM Fichier_http	as String
			Dim PosPremierSLASH as Integer
			
			URL = MID(Param, LEN("HTTPS://") + 1)
			
			' Rechercher le premier '/' 
			PosPremierSLASH = INSTR(URL, "/")
			
			IF PosPremierSLASH >  0 Then
				' Pour recuperer le nom du serveur avant l'URI (http://Serveur/blabla)
				Adresse_Serveur = MID(URL, 1, PosPremierSLASH - 1)
			
				' Recuperer le reste apres le premier '/'. Il est problable qu'il y a rien (http://serveur/)
				Adresse_URI = MID(URL, PosPremierSLASH + 1)
				
				' Si le dernier caractere se finit par '/'
				If LEN(Adresse_URI) > 0 AND MID(Adresse_URI, LEN(Adresse_URI)) = "/" Then
					Adresse_URI = MID(Adresse_URI, 1, LEN(Adresse_URI) - 1) ' On supprime le caractere
				End if
				
				' Recuperer le dernier element du URI
				Fichier_http = MID(Adresse_URI, INSTRREV(Adresse_URI, "/") + 1)
				
				' Verifier s'il finit par "?"
				IF INSTR(Fichier_http, "?") > 0 Then ' le nom de fichier avant "?"
			
					' Si oui, on recupere ce qu'il y a AVANT
					Fichier_http = MID(Fichier_http, 1, INSTR(Fichier_http, "?") - 1)  ' Recuperer avant "?"
				End if
			Else
				' S'il y a pas de '/' c'est qu'il y a uniquement le nom du serveur
				Adresse_Serveur = URL
			End if

			
			' Si y'a aucun fichier
			IF Adresse_URI = "" Then
				Adresse_URI = "/"
				Redirection = DossierTemp_NET & "\" & Adresse_Serveur & "\index.htm"
			Else
				' Remplacer les '/' par '\' pour l'inscrire dans un fichier
				Redirection = DossierTemp_NET & "\" & Adresse_Serveur & "\" & CPCDOS_INSTANCE.remplacer_Caractere(Adresse_URI, "/", "\")
				
				' Recuperer ce qu'il y a avant "?"
				' Verifier s'il finit par "?"
				IF INSTR(Redirection, "?") > 0 Then ' le nom de fichier avant "?"
					' Si oui, on recupere ce qu'il y a AVANT
					Redirection = MID(Redirection, 1, INSTR(Redirection, "?") - 1)  ' Recuperer avant "?"

				End if
			End if
			
			' Recuperer seulement le repertoire
			Redirection_REPERTOIRE = Mid(Redirection, 1, InstrREV(Redirection, "\") - 1)
			
			
			' On check les caracteres interdits (< > ? ....)
			Redirection_REPERTOIRE = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Redirection_REPERTOIRE, TRUE, TRUE, FALSE)

			
			IF NOT Redirection_MANUEL = "" Then 
				' Creer la structure du repertoire
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Redirection_MANUEL, "")
			Else
				' Creer la structure du repertoire
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Redirection_REPERTOIRE, "")
			End if
			
		' C'est le protocole FTP
		ElseIF POS_ftp > 0 Then
			Dim URL				as String
			DIM Fichier_http	as String
			Dim PosPremierSLASH as Integer
			
			URL = MID(Param, LEN("FTP://") + 1)
			
			' Rechercher le premier '/' 
			PosPremierSLASH = INSTR(URL, "/")
			
			IF PosPremierSLASH >  0 Then
				' Pour recuperer le nom du serveur avant l'URI (http://Serveur/blabla)
				Adresse_Serveur = MID(URL, 1, PosPremierSLASH - 1)
			
				' Recuperer le reste apres le premier '/'. Il est problable qu'il y a rien (http://serveur/)
				Adresse_URI = MID(URL, PosPremierSLASH + 1)
				
				' Si le dernier caractere se finit par '/'
				If LEN(Adresse_URI) > 0 AND MID(Adresse_URI, LEN(Adresse_URI)) = "/" Then
					Adresse_URI = MID(Adresse_URI, 1, LEN(Adresse_URI) - 1) ' On supprime le caractere
				End if
				
				' Recuperer le dernier element du URI
				Fichier_http = MID(Adresse_URI, INSTRREV(Adresse_URI, "/") + 1)
				
				' Verifier s'il finit par "?"
				IF INSTR(Fichier_http, "?") > 0 Then ' le nom de fichier avant "?"
			
					' Si oui, on recupere ce qu'il y a AVANT
					Fichier_http = MID(Fichier_http, 1, INSTR(Fichier_http, "?") - 1)  ' Recuperer avant "?"
				End if
			Else
				' S'il y a pas de '/' c'est qu'il y a uniquement le nom du serveur
				Adresse_Serveur = URL
			End if

			' Si y'a aucun fichier
			IF Adresse_URI = "" Then
				Adresse_URI = "/"
				Redirection = DossierTemp_NET & "\" & Adresse_Serveur & "\index.htm"
			Else
				' Remplacer les '/' par '\' pour l'inscrire dans un fichier
				Redirection = DossierTemp_NET & "\" & Adresse_Serveur & "\" & CPCDOS_INSTANCE.remplacer_Caractere(Adresse_URI, "/", "\")
				
				' Recuperer ce qu'il y a avant "?"
				' Verifier s'il finit par "?"
				IF INSTR(Redirection, "?") > 0 Then ' le nom de fichier avant "?"
					' Si oui, on recupere ce qu'il y a AVANT
					Redirection = MID(Redirection, 1, INSTR(Redirection, "?") - 1)  ' Recuperer avant "?"
				End if
			End if
			
			' Recuperer seulement le repertoire
			Redirection_REPERTOIRE = Mid(Redirection, 1, InstrREV(Redirection, "\") - 1)
			
			
			' On check les caracteres interdits (< > ? ....)
			Redirection_REPERTOIRE = CPCDOS_INSTANCE.SYSTEME_INSTANCE.check_NomAutorise(Redirection_REPERTOIRE, TRUE, TRUE, FALSE)
			
			
			IF NOT Redirection_MANUEL = "" Then 
				' Creer la structure du repertoire					
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Redirection_MANUEL, "")
			Else
				' Creer la structure du repertoire
				CPCDOS_INSTANCE.SYSTEME_INSTANCE.creer_Repertoire(Redirection_REPERTOIRE, "")
			End if
			
		Else
			' Vous devez specifier un nom de protocole
			Message_erreur = ERRAVT("AVT_061", 0)
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] : " & Message_erreur & ". (http, ftp) Impossible de telecharger.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] : " & Message_erreur & ". (http, ftp) Unable download.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End If
		
		' Si c'est une redirection du dossier temporaire manuel, alors on suppime le chemin d'acces 
		'  du debut pour le remplacer par le nouvea, tout en gardant uniquement le nom du fichier
		IF NOT Redirection_MANUEL = "" Then
			Redirection = Redirection_MANUEL & "\" & MID(Redirection, INSTRREV(Redirection, "\") + 1)
		End if

		Redirection = Rtrim(Rtrim(Ltrim(Rtrim(Rtrim(Ltrim(Redirection, CHR(09)), CR), LF)), CHR(09)))
		
		IF NOT Commande_HTTP = "" Then
			
			if Commande_HTTP = "GET" then
				IF POS_PlusSRVINFO > 0 Then
					' Telecharger le FICHIER + INFO
					
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] : Telechargement du fichier + entete des informations serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] : Downloading file + server informations header .", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					End if
					
					
					CPCDOS_INSTANCE.RESEAU_INSTANCE.get_http(Adresse_Serveur, 80, Adresse_URI, Redirection, TRUE, _CLE_, RetourVAR, Var_Progression, Var_OctetsParSec, Var_Octets, VAR_Socket)
				Else
					' Telecharger le FICHIER uniquement
					
					IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
						IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
							DEBUG("[CpcdosC+] : Telechargement du fichier uniquement .", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						Else
							DEBUG("[CpcdosC+] : Downloading file only.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
						End if
					End if
					CPCDOS_INSTANCE.RESEAU_INSTANCE.get_http(Adresse_Serveur, 80, Adresse_URI, Redirection, FALSE, _CLE_, RetourVAR, Var_Progression, Var_OctetsParSec, Var_Octets, VAR_Socket)
				End if
			ElseIF Commande_HTTP = "HEAD" Then
				' Telecharger l'entete seulement
				
				IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
					IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
						DEBUG("[CpcdosC+] : Telechargement des informations serveur uniquement.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					Else
						DEBUG("[CpcdosC+] : Downloading server informatons only.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, RetourVAR)
					End if
				End if
				
				CPCDOS_INSTANCE.RESEAU_INSTANCE.head_http(Adresse_Serveur, 80, Adresse_URI, Redirection, _CLE_, RetourVAR)
			End if
		End if
		
		
		IF 1 = 2 Then
			
		End if
	END IF
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' SERVEUR/  SERVER/
' Commande pour creer / stopper un serveur TCP
Sub _CCP_CMD__.Cmd_Serveur() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" Serveur/                   Demarre ou stoppe un serveur TCP avec un numero de port desir�", _
		             " Server/                    Start or stop a TCP server with your port number")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer ou stopper un serveur TCP/UDP"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Mode CCP=Interpretation en ligne de commandes CpcdosC+"
			Mess_Aide &= CRLF & "  Mode TEL=Interpretation en telnet depuis la console CpcdosC+"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples creation d'un serveur:"
			Mess_Aide &= CRLF & "   - Demarrer un serveur sur le port 1234 (Mode GET par defaut):"
			Mess_Aide &= CRLF & "      Serveur/ /TCP:1234"
			Mess_Aide &= CRLF & "   - Demarrer un serveur d'interpreteur CpcdosC+ avec le mode CCP"
			Mess_Aide &= CRLF & "      Serveur/ /MODE:CCP /TCP:1234"
			Mess_Aide &= CRLF & "   - Demarrer un serveur Telnet avec le mode TELNET ou TEL"
			Mess_Aide &= CRLF & "      Serveur/ /MODE:TEL /TCP:1234"
			Mess_Aide &= CRLF & "   - Demarrer un serveur de renvoi de requetes avec le mode ECHO"
			Mess_Aide &= CRLF & "      Serveur/ /MODE:ECHO /TCP:1234"
			Mess_Aide &= CRLF & "   - Arreter un serveur via son numero de port (ex:1234):"
			Mess_Aide &= CRLF & "      Serveur/ /Stop:1234"
			Mess_Aide &= CRLF & "   - Envoyer un message a un client via son numero de port (socket 8):"
			Mess_Aide &= CRLF & "      Serveur/ /envoyer:1234 TCP#8=Salut toi!"
			Mess_Aide &= CRLF & "   - Envoyer un message a tous les clients:"
			Mess_Aide &= CRLF & "      Serveur/ /envoyer:1234 Salut tous le monde!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Remarque: Cette commande renvoie '1' si le serveur a bien ete cree"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : ping/ , telecharger/ , client/ "
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to start or stop a TCP/UDP server"
			Mess_Aide &= CRLF & "   You can also start a TCP client connection"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  CCP mode=Line command interpretation in CpcdosC+"
			Mess_Aide &= CRLF & "  TEL mode=Telnet interpretation under CpcdosC+ console"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples sreate a TCP server :"
			Mess_Aide &= CRLF & "   - Start 1 simple server on 1234 port (VAR mode by default) :"
			Mess_Aide &= CRLF & "      Server/ /TCP:1234"
			Mess_Aide &= CRLF & "   - Start 1 simple server on 1234 port with CCP mode specified:"
			Mess_Aide &= CRLF & "      Server/ /MODE:CCP /TCP:1234"
			Mess_Aide &= CRLF & "   - Start 1 simple server on 1234 port with TELNET or TEL mode specified:"
			Mess_Aide &= CRLF & "      Server/ /MODE:TELNET /TCP:1234"
			Mess_Aide &= CRLF & "   - Start 1 simple echo server on 1234 port with ECHO mode specified:"
			Mess_Aide &= CRLF & "      Server/ /MODE:ECHO /TCP:1234"
			Mess_Aide &= CRLF & "   - Stopping server with his port number:"
			Mess_Aide &= CRLF & "      Server/ /Stop:1234"
			Mess_Aide &= CRLF & "   - Send message for specific connected client (socket number:8):"
			Mess_Aide &= CRLF & "      Server/ /send:1234 TCP#8=Hello!"
			Mess_Aide &= CRLF & "   - Send message for all connected client (ex:4321):"
			Mess_Aide &= CRLF & "      Server/ /send:1234 Hello all!"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Remark: This command return '1' if server has been created."
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : ping/ , download/ , client/ "
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	Dim posCMD2deSRV as integer
	SCOPE
	' ====================================================================
	
	
	' Numero de port du serveur
	Dim Port_du_Serveur 		as Integer
	
	' Mode : RAW ou Admin
	Dim ModeDuServeurR			as String
	
	' Resultat: 1:TCP raw , 2:TCP admin , 3:UDP raw, 23:Telnet
	Dim Type_Serveur			as Integer
	
	' 0:Creer serveur , 1:Envoyer , 2:Recevoir , 3:STOP
	Dim Action					as integer
	
	Dim NombreUtilisateur		as integer = 8 ' 8 par defaut
	
	' Donnees recu ou a envoyer
	Dim DONNEES					as String
	
	' Arguments checker
	Dim PosSrvMode				as Integer
	Dim Pos2pTcp				as Integer
	Dim Pos2pUdp				as Integer

	Dim Pos2PStop				as Integer
	Dim Pos2PEnvoyer			as Integer
	Dim Pos2PSend				as Integer
	Dim Pos2PRecevoir			as Integer
	Dim Pos2PReceive			as Integer
	
	Dim Pos2ATTENDRE			as integer
	Dim Pos2WAIT				as integer
	Dim TempsAttente			as Double

	' IF Len(Param) < 4 then Goto SERVEUR_ParamDispo
	
	' Creation d'un serveur TCP/UDP
	Pos2pTcp 		= Instr(UCASE(Param), "/TCP:")
	Pos2pUdp 		= Instr(UCASE(Param), "/UDP:")
	
	' Mode CONSOLE ou Mode RAW (par defaut)
	PosSrvMode 		= instr(UCASE(Param), "/MODE:")
	
	' Discuter avec le buffer
	Pos2PEnvoyer	= Instr(UCASE(Param), "/ENVOYER:") ' Envoyer
	Pos2PSend		= Instr(UCASE(Param), "/SEND:") 	' Envoyer
	Pos2PRecevoir	= Instr(UCASE(Param), "/RECEVOIR:")' Receptionner
	Pos2PReceive	= Instr(UCASE(Param), "/RECEIVE:") ' Receptionner
	
	Pos2ATTENDRE	= Instr(UCASE(Param), "/ATTENDRE") ' Attendre la reception
	Pos2WAIT		= Instr(UCASE(Param), "/WAIT") 	' Attendre la reception
	
	' Arreter un serveur ou client
	Pos2PStop 		= Instr(UCASE(Param), "/STOP:")
	
	posCMD2deSRV 	= Instr(UCASE(Param), "SERVEUR/")
	if posCMD2deSRV < 1 then posCMD2deSRV = Instr(UCASE(Param), "SERVER/")


	' Verifier si les parametres ne sont pas suivit via une autre instance de 'SERVEUR/
	if posCMD2deSRV > 0 then
		if PosSrvMode 		>= posCMD2deSRV+5 then PosSrvMode 		= 0
		if Pos2PEnvoyer		>= posCMD2deSRV+8 then Pos2PEnvoyer		= 0
		if Pos2PSend		>= posCMD2deSRV+5 then Pos2PSend 		= 0
		if Pos2PRecevoir 	>= posCMD2deSRV+9 then Pos2PRecevoir 	= 0
		if Pos2PReceive		>= posCMD2deSRV+8 then Pos2PReceive 	= 0
		if Pos2pTcp 		>= posCMD2deSRV+4 then Pos2pTcp 		= 0
		if Pos2pUdp 		>= posCMD2deSRV+4 then Pos2pUdp 		= 0
		if Pos2PStop 		>= posCMD2deSRV+5 then Pos2PStop 		= 0
		if Pos2ATTENDRE		>= posCMD2deSRV+8 then Pos2ATTENDRE		= 0
		if Pos2WAIT			>= posCMD2deSRV+4 then Pos2WAIT			= 0
	end if

	' Envoyer les donnees
	If Pos2PEnvoyer > 0 then ' (SERVEUR/ /ENVOYER:[NoPort] Blablablabla..)
		Action = 1 ' Envoyer
		
		' Position de l'espace entre le NoPort et les donnees
		Dim PosEspace as integer = INSTR(Pos2PEnvoyer, Param, " ")
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PEnvoyer + 9, PosEspace - (Pos2PEnvoyer + 9)))), CHR(09)))

		' Recuperer les donnees a envoyer
		DONNEES = MID(Param, PosEspace + 1)

	Elseif Pos2PSend > 0 then ' (SERVEUR/ /SEND:[NoPort] Blablablabla..)
		Action = 1 ' Send
		
		' Position de l'espace entre le NoPort et les donnees
		Dim PosEspace as integer = INSTR(Pos2PSend, Param, " ")
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PSend + 6, PosEspace - (Pos2PSend + 6))), CHR(09))))

		' Recuperer les donnees a envoyer
		DONNEES = MID(Param, PosEspace + 1)
		
	' Recevoir des donnees
	Elseif Pos2PRecevoir > 0 then ' (SERVEUR/ /RECEVOIR:[NoPort])
		Action = 2 ' Recevoir
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PRecevoir + 10)), CHR(09))))
		
		IF Pos2ATTENDRE > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2ATTENDRE + 10))), CHR(09)))
		ElseIF Pos2WAIT > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2WAIT + 5))), CHR(09)))
		End if
		
		' Si le temps est inferieur ou egale a zero, pas de pause
		IF TempsAttente <= 0 Then TempsAttente = 0
		
	Elseif Pos2PReceive > 0 then ' (SERVEUR/ /RECEIVE:[NoPort])
		Action = 2 ' Recevoir
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PReceive + 9))), CHR(09)))
		
		IF Pos2ATTENDRE > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2ATTENDRE + 10))), CHR(09)))
		ElseIF Pos2WAIT > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2WAIT + 5))), CHR(09)))
		End if
		
		' Si le temps est inferieur ou egale a zero, pas de pause
		IF TempsAttente <= 0 Then TempsAttente = 0
	
	' ==== Protocole   T C P ==== (SERVEUR/ /TCP:[NoPort])
	ElseIf Pos2pTcp > 0 Then ' TCP
		Type_Serveur = 1
		Action = 0 ' creer
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2pTcp + 5)), CHR(09))))

	' ==== Protocole   U D P ====
	ElseIF Pos2pUdp > 0 Then ' UDP (SERVEUR/ /UDP:[NoPort])
		Type_Serveur = 2
		Action = 0 ' creer
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2pUdp + 5)), CHR(09))))
		
	' Arreter le serveur
	Elseif Pos2PStop > 0 Then ' (SERVEUR/ /STOP:[NoPort])
		Action = 3 ' arreter
		
		' Recuperer le port du serveur
		Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PStop + 6)), CHR(09))))
		
	Else
SERVEUR_ParamDispo:
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Parametres disponibles : /TCP:[No Port], /UDP:[No Port] , /ENVOYER:[No Port] [TCP#[NoSocket]=] [UDP#[NoSocket]=]Donnees, /RECEVOIR:[No Port]  , /STOP:[No Port]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Avaiable Parameters : /TCP:[No Port], /UDP:[No Port] , /SEND:[No Port] [TCP#[NoSocket]=] [UDP#[NoSocket]=]Data, /RECEIVE:[No Port]  , /STOP:[No Port]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		exit sub
	End if
	
	' Mode du serveur (TCP, UDP, TCP admin (CCP) , Telnet ou Echo
	if PosSrvMode > 0 then
		ModeDuServeurR = Ucase(MID(Param, PosSrvMode + 6, 3))
		If ModeDuServeurR = "CCP" OR ModeDuServeurR = "TEL" OR ModeDuServeurR = "ECH" then
			' Acc�s a la console d'administration en CpcdosC+
			
			if Type_Serveur = 3 then
				' Serveur d'administrateur en UDP --> A eviter!
				
				Message_erreur = ERRAVT("AVT_067", 0) ' UDP en admin
				IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
					DEBUG("[CpcdosC+] " & Message_erreur & ". Le TCP sera utilise.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				Else
					DEBUG("[CpcdosC+] " & Message_erreur & ". TCP will be used.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
				End if
			end if
			
			if ModeDuServeurR = "CCP" Then
				Type_Serveur = 3 ' TCP admin (CCP)
			ElseIF ModeDuServeurR = "TEL" Then
				Type_Serveur = 4 ' TCP admin (Telnet)
			ElseIF ModeDuServeurR = "ECH" Then
				Type_Serveur = 5 ' TCP Echo 
			End if
			
		Elseif ModeDuServeurR = "STD" then
			' STanDard (Defaut) : Reception&Envoie des donnees via un buffer publique
			
		else
			' Si le mode specifie n'existe pas
			IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
				DEBUG("[CpcdosC+] Modes disponibles : STD, CCP.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			Else
				DEBUG("[CpcdosC+] Avaiable modes : STD, CCP.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			exit sub
		End if
	else
		' Si aucun mode est specifie, par defaut il s'agit de STD
		ModeDuServeurR = "STD"
	End if
	Dim Resultat as integer = 0
	
	If Action = 1 Then ' Envoyer
		' **** Receptionner les donnees ****
		
		Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.ENVOYER_Serveur(DONNEES, Port_du_Serveur, Auth_PID, RetourVAR)
		
	ElseIf Action = 2 Then
		' **** Receptionner les donnees ****
		
		IF Pos2ATTENDRE > 0 OR Pos2WAIT > 0 Then
			Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.RECEVOIR_Serveur(Port_du_Serveur, Auth_PID, RetourVAR, TRUE, TempsAttente)
		Else
			Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.RECEVOIR_Serveur(Port_du_Serveur, Auth_PID, RetourVAR, FALSE, 0)
		End if
		
	ElseIf Action = 3 Then
		' **** Arreter un serveur ****

		Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.STOP_Serveur(Port_du_Serveur, Auth_PID, RetourVAR)
		
	ElseIf Action = 0 Then
		' **** Creer un serveur TCP/UDP ****

		if Type_Serveur = 1 OR Type_Serveur = 3 OR Type_Serveur = 4 OR Type_Serveur = 5 Then
			
			' Creer un serveur TCP
			Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.Serveur_TCP(Port_du_Serveur, NombreUtilisateur, Auth_PID, Type_Serveur, RetourVAR)
			
		ElseIf Type_Serveur = 2 OR Type_Serveur = 6 Then
		
			' Creer un serveur UDP
			Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.Serveur_UDP(Port_du_Serveur, NombreUtilisateur, Auth_PID, RetourVAR)
			
		End if
	Else ' Aucun
	
		
		
	end if
	
	
	IF Resultat = CPCDOS_INSTANCE._DOSBOX Then ' Mode DOSBOX
		Message_erreur = ERRAVT("AVT_055", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_055:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_055:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ElseIf Resultat = CPCDOS_INSTANCE._SANS_Reseau Then ' Mode sans reseau ( Mode avion )
		Message_erreur = ERRAVT("AVT_072", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_072:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_072:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -2 Then ' Erreur config socket
		Message_erreur = ERRAVT("ERR_054", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_054:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network]ERR_054: " & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -3 Then ' Driver manquant
		Message_erreur = ERRAVT("AVT_023", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_023:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_023:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -4 Then ' Erreur binding
		Message_erreur = ERRAVT("ERR_055", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_055:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_055" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -5 Then ' Erreur ecoute
		Message_erreur = ERRAVT("ERR_056", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_056:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_056" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -6 Then ' Erreur Select()
		Message_erreur = ERRAVT("ERR_057", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_057:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_057:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -7 Then ' Erreur ERRPIPE
		Message_erreur = ERRAVT("ERR_058", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_058:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_058:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -8 Then ' Erreur DNS (pour client!)
		Message_erreur = ERRAVT("AVT_071", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_071:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_071:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -9 Then ' Erreur Memoire
		Message_erreur = ERRAVT("ERR_059", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_059:" & Message_erreur & ". Impossible de demarrer le serveur.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_059:" & Message_erreur & ". Unable to starting server.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
	' ----------------------------------------------------------------
	
	ElseIf Resultat = -10 Then ' Port introuvable
		Dim Message_erreur as String = ERRAVT("AVT_068", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_068:" & Message_erreur & " (" & Port_du_Serveur & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[Network] AVT_068:" & Message_erreur & " (" & Port_du_Serveur & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
	ElseIf Resultat = -11 Then ' Port deja existant
		dim Message_erreur as String = ERRAVT("ERR_051", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_051:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_051:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ElseIf Resultat = -12 Then ' Impossible de creer d'AUTRES serveurs
		dim Message_erreur as String = ERRAVT("AVT_070", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_070:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_070:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	else
		IF Action = 0 Then
			' Serveur cree!
			DEBUG("1", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	END IF
	
	' ===================================================================
	END SCOPE
	' Fin de l'operation

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

' ===============================================================
' CLIENT/
' Commande pour creer / stopper un client TCP/UDP
Sub _CCP_CMD__.Cmd_Client() : On local Error Goto Intercept_Error
	IF AfficherAide = 1 Then
		Ajouter_Aide(" Client/                    Etablie/Stoppe une connexion client a un serveur TCP/UDP", _
		             " Client/                    Start or stop a TCP/UDP client connection")
		exit sub
	End if
	IF AfficherAide = 2 Then
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 THEN
			Mess_Aide &= CRLF & "  Fonctionnalit�e :"
			Mess_Aide &= CRLF & "   Cette commande permet de creer ou stopper un client TCP ou UDP"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Exemples connexion a un serveur tant que client: (TCP par defaut)"
			Mess_Aide &= CRLF & "    - Demarrer une connexion (ex:192.168.1.7:1234):"
			Mess_Aide &= CRLF & "       Client/ 192.168.1.7:1234"
			Mess_Aide &= CRLF & "       (Cette commande renvoit un numero de TID --> A garder!!)"
			Mess_Aide &= CRLF & "    - Arreter la connexion (Exemple de TID 2803):"
			Mess_Aide &= CRLF & "       client/ /stop:2803"
			Mess_Aide &= CRLF & "    - Envoyer un message a un serveur (Exemple de TID 2803):"
			Mess_Aide &= CRLF & "       Client/ /Envoyer:2803 Bonjour serveur!"
			Mess_Aide &= CRLF & "    - Recevoir un message (Exemple de TID 2803):"
			Mess_Aide &= CRLF & "       Client/ /Recevoir:2803"
			Mess_Aide &= CRLF & "       ( Si le serveur a ferme la connexion, vous receverez '#DECO')"
			Mess_Aide &= CRLF & "    - Configurer fichier tempon pour creation d'un fichier binaire"
			Mess_Aide &= CRLF & "       client/ /envoyer:2803 #CFG_TMPFILE TEMP/NET/Fichier.ZIP"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Remarque: Vous pouvez stocker le numero de TID du client directement"
			Mess_Aide &= CRLF & "           dans une variable ex:"
			Mess_Aide &= CRLF & "            @#MyTIDNumber Client/ 192.168.1.7:1234"
			Mess_Aide &= CRLF & "            txt/ Votre numero de TID du client est %MyTIDNumber%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Voir aussi : serveur/ , ping/ , telecharger/"
			Mess_Aide &= CRLF
		ELSEIF CPCDOS_INSTANCE.Utilisateur_Langage = 1 THEN
			Mess_Aide &= CRLF & "  Fonctionnality :"
			Mess_Aide &= CRLF & "   This command allow to start or stop a TCP server in CPinti"
			Mess_Aide &= CRLF & "   You can also start a TCP client connection"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  Example connection to server as TCP client:"
			Mess_Aide &= CRLF & "       Client/ 192.168.1.7:1234"
			Mess_Aide &= CRLF & "       (This command return a TID number --> Important!!)"
			Mess_Aide &= CRLF & "    - Stop connection  (TID example 2803):"
			Mess_Aide &= CRLF & "       client/ /stop:2803"
			Mess_Aide &= CRLF & "    - Send a message to server: (Example, TID:2803):"
			Mess_Aide &= CRLF & "       Client/ /Send:2803 Hello server!"
			Mess_Aide &= CRLF & "    - Receive a message (Exemple, TID:2803):"
			Mess_Aide &= CRLF & "       Client/ /Receive:2803"
			Mess_Aide &= CRLF & "       (If server has closed connection, you will receive '#DECO')"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & " Remark: You can redirect the TID number directly on a variable. Ex:"
			Mess_Aide &= CRLF & "            @#MyTIDNumber SERVER/ /CLIENT 192.168.1.7:1234"
			Mess_Aide &= CRLF & "            txt/ You TID number is %MyTIDNumber%"
			Mess_Aide &= CRLF
			Mess_Aide &= CRLF & "  See also : Server/ , ping/ , download/"
			Mess_Aide &= CRLF
		END IF
		Afficher_Aide()
		exit sub
	END IF
	IF Lire_Param(Param_1, Param_2) = 0 Then exit sub
	Dim posCMD2deCLIENT as integer
	SCOPE
	' ====================================================================
	
	' Numero de port du serveur
	Dim Port_du_Serveur as Integer
	Dim TID_CLIENT 		as uInteger
	
	' Adresse du serveur
	Dim Adresse_du_Serveur		as String
	
	' 1:TCP , 2:TCP admin , 3:UDP
	Dim Type_Client				as integer
	
	' 0:Creer client , 1:Envoyer , 2:Recevoir , 3:STOP
	Dim Action					as integer
	' Donnees recu ou a envoyer
	Dim DONNEES					as String

	
	' Arguments checker
	Dim Pos2pTcp				as Integer
	Dim Pos2pUdp				as Integer

	Dim Pos2PStop				as Integer
	Dim Pos2PEnvoyer			as Integer
	Dim Pos2PSend				as Integer
	Dim Pos2PRecevoir			as Integer
	Dim Pos2PReceive			as Integer
	
	Dim Pos2ATTENDRE			as integer
	Dim Pos2WAIT				as integer
	Dim TempsAttente			as integer

	' IF Len(Param) < 4 then Goto SERVEUR_ParamDispo
	
	' Creation d'un client TCP/UDP
	Pos2pTcp 		= Instr(UCASE(Param), "/TCP:")
	Pos2pUdp 		= Instr(UCASE(Param), "/UDP:")
	
	
	' Discuter avec le buffer
	Pos2PEnvoyer	= Instr(UCASE(Param), "/ENVOYER:") ' Envoyer
	Pos2PSend		= Instr(UCASE(Param), "/SEND:") ' Envoyer
	Pos2PRecevoir	= Instr(UCASE(Param), "/RECEVOIR:") ' Receptionner
	Pos2PReceive	= Instr(UCASE(Param), "/RECEIVE:") ' Receptionner
	
	Pos2ATTENDRE	= Instr(UCASE(Param), "/ATTENDRE") ' Attendre la reception
	Pos2WAIT		= Instr(UCASE(Param), "/WAIT") 	' Attendre la reception
	
	' Arreter un client
	Pos2PStop 		= Instr(UCASE(Param), "/STOP:")
	
	posCMD2deCLIENT 	= Instr(UCASE(Param), "CLIENT/")
	if posCMD2deCLIENT < 1 then posCMD2deCLIENT = Instr(UCASE(Param), "CLIENT/")


	' Verifier si les parametres ne sont pas suivit via une autre instance de 'CLIENT/
	if posCMD2deCLIENT > 0 then

		if Pos2PEnvoyer		>= posCMD2deCLIENT+8 then Pos2PEnvoyer		= 0
		if Pos2PSend		>= posCMD2deCLIENT+5 then Pos2PSend 		= 0
		if Pos2PRecevoir 	>= posCMD2deCLIENT+9 then Pos2PRecevoir 	= 0
		if Pos2PReceive		>= posCMD2deCLIENT+8 then Pos2PReceive 		= 0
		if Pos2pTcp 		>= posCMD2deCLIENT+4 then Pos2pTcp 			= 0
		if Pos2pUdp 		>= posCMD2deCLIENT+4 then Pos2pUdp 			= 0
		if Pos2PStop 		>= posCMD2deCLIENT+5 then Pos2PStop 		= 0
		if Pos2ATTENDRE		>= posCMD2deCLIENT+8 then Pos2ATTENDRE		= 0
		if Pos2WAIT			>= posCMD2deCLIENT+8 then Pos2WAIT			= 0
	end if

	' ==== Protocole   T C P ==== (CLIENT/ /TCP:[NoPort])
	' Envoyer des donnees
	if Pos2PEnvoyer > 0 then ' (client/ /ENVOYER:[NoPort] Blablablabla..)
		Action = 1 ' Envoyer
		
		' Position de l'espace entre le NoPort et les donnees
		Dim PosEspace as integer = INSTR(Pos2PEnvoyer, Param, " ")
		
		' Recuperer le port du client
		TID_CLIENT = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PEnvoyer + 9, PosEspace - (Pos2PEnvoyer + 9)))), CHR(09)))

		' Recuperer les donnees a envoyer
		DONNEES = MID(Param, PosEspace + 1)
		
	Elseif Pos2PSend > 0 then ' (client/ /SEND:[NoPort] Blablablabla..)
		Action = 1 ' Send
		
		' Position de l'espace entre le NoPort et les donnees
		Dim PosEspace as integer = INSTR(Pos2PSend, Param, " ")
		
		' Recuperer le port du client
		TID_CLIENT = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PSend + 6, PosEspace - (Pos2PSend + 6))), CHR(09))))

		' Recuperer les donnees a envoyer
		DONNEES = MID(Param, PosEspace + 1)
		
	' Recevoir des donnees
	Elseif Pos2PRecevoir > 0 then ' (client/ /RECEVOIR:[NoPort])
		Action = 2 ' Recevoir
		
		' Recuperer le port du client
		TID_CLIENT = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PRecevoir + 10)), CHR(09))))
		
		IF Pos2ATTENDRE > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2ATTENDRE + 10))), CHR(09)))
		ElseIF Pos2WAIT > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2WAIT + 5))), CHR(09)))
		End if
		
		' Si le temps est inferieur ou egale a zero, pas de pause
		IF TempsAttente <= 0 Then TempsAttente = 0
		
	Elseif Pos2PReceive > 0 then ' (client/ /RECEIVE:[NoPort])
		Action = 2 ' Recevoir
		
		' Recuperer le port du client
		TID_CLIENT = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PReceive + 9))), CHR(09)))
		
		IF Pos2ATTENDRE > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2ATTENDRE + 10))), CHR(09)))
		ElseIF Pos2WAIT > 0 Then
			TempsAttente = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2WAIT + 5))), CHR(09)))
		End if
		
		' Si le temps est inferieur ou egale a zero, pas de pause
		IF TempsAttente <= 0 Then TempsAttente = 0

	ElseIf Pos2pTcp > 0 Then ' TCP
		Type_Client = 1
		Action = 0 ' creer
		
		Dim Pos2points as integer = INSTR(Pos2pTcp + 5, Param, ":")
		
		' Verifier si l'utilisateur a specifie un numero de port. Sinon c'est 80 par defaut.
		if Pos2points > 0 Then
			' Recuperer l'adresse IP/Nom du client
			Adresse_du_Serveur = RTRIM(LTRIM(LTRIM(MID(Param, Pos2pTcp + 5, Pos2points - (Pos2pTcp +5))), CHR(09)))
		
			' Recuperer le port du client
			Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2points + 1)), CHR(09))))
		Else
			' Aucun numero de port specifie, on lui indique 80 par defaut (WEB/HTTP)
			Port_du_Serveur = 80
			
			' Recuperer l'adresse IP/Nom du client
			Adresse_du_Serveur = RTRIM(LTRIM(LTRIM(Mid(Param, Pos2pTcp + 5)), CHR(09)))
		End if

	' ==== Protocole   U D P ====
	ElseIF Pos2pUdp > 0 Then ' UDP (client/ /UDP:[NoPort])
		Type_Client = 3
		Action = 0 ' creer
		
		Dim Pos2points as integer = INSTR(Pos2pUdp + 5, Param, ":")
		
		' Verifier si l'utilisateur a specifie un numero de port. Sinon c'est 80 par defaut.
		if Pos2points > 0 Then
			' Recuperer l'adresse IP/Nom du client
			Adresse_du_Serveur = RTRIM(LTRIM(LTRIM(MID(Param, Pos2pUdp + 5, Pos2points - (Pos2pUdp +5))), CHR(09)))
		
			' Recuperer le port du client
			Port_du_Serveur = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2points + 1)), CHR(09))))
		Else
			' Aucun numero de port specifie, on lui indique 80 par defaut (WEB/HTTP)
			Port_du_Serveur = 80
			
			' Recuperer l'adresse IP/Nom du client
			Adresse_du_Serveur = RTRIM(LTRIM(LTRIM(Mid(Param, Pos2pUdp + 5)), CHR(09)))
		End if

	' Arreter le client
	Elseif Pos2PStop > 0 Then ' (client/ /STOP:[NoPort])
		Action = 3 ' arreter
		
		' Recuperer le TID
		TID_CLIENT = val(RTRIM(LTRIM(LTRIM(MID(Param, Pos2PStop + 6)), CHR(09))))

	

	Else
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[CpcdosC+] Parametres disponibles : /TCP:[Adresse IP:port], /UDP:[Adresse IP:port] , /ENVOYER:[No TID] Donnees, /RECEVOIR:[No TID], /STOP:[No TID] ", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[CpcdosC+] Avaiable Parameters : /TCP:[IP address:port], /UDP:[IP address:port] , /SEND:[No TID] Data, /RECEIVE:[No TID], /STOP:[No TID]", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		exit sub
	End if

	Dim Resultat as integer

	If Action = 1 Then ' Envoyer
		' **** Envoyer les donnees ****
		
		Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.ENVOYER_Client(DONNEES, Port_du_Serveur, TID_CLIENT, RetourVAR)
		
	ElseIf Action = 2 Then
		' **** Receptionner les donnees ****
		
		IF Pos2ATTENDRE > 0 OR Pos2WAIT > 0 Then
			Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.RECEVOIR_Client(Port_du_Serveur, TID_CLIENT, RetourVAR, TRUE, TempsAttente)
		Else
			Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.RECEVOIR_Client(Port_du_Serveur, TID_CLIENT, RetourVAR, FALSE, 0)
		End if

	ElseIf Action = 3 Then
		' **** Arreter un client ****
		
		Resultat = CPCDOS_INSTANCE.RESEAU_INSTANCE.STOP_Client(Adresse_du_Serveur, Port_du_Serveur, TID_CLIENT, RetourVAR)
		
	ElseIf Action = 0 Then
		' **** Creer un client TCP/UDP ****
		Dim Resultat_ as integer
		
		if Type_Client = 1 OR Type_Client = 2 Then
			
			' Creer un client TCP
			Resultat_ = CPCDOS_INSTANCE.RESEAU_INSTANCE.Client_TCP(Adresse_du_Serveur, Port_du_Serveur, Auth_PID, RetourVAR)

			if Resultat_ = 0 Then Resultat_ = -12
			if Resultat_ = 1 Then Resultat_ = CPCDOS_INSTANCE._DOSBOX 
			if Resultat_ = 2 Then Resultat_ = CPCDOS_INSTANCE._SANS_Reseau 
			
			if Resultat_ > 1 Then
				' Afficher le numero de TID
				DEBUG(STR(Resultat_), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
			
			
		ElseIf Type_Client = 3 Then
		
		
			' Creer un client UDP
			Resultat_ = CPCDOS_INSTANCE.RESEAU_INSTANCE.Client_UDP(Adresse_du_Serveur, Port_du_Serveur, Auth_PID, RetourVAR)
			
			if Resultat_ = 0 Then Resultat_ = -12
			if Resultat_ = 1 Then Resultat_ = CPCDOS_INSTANCE._DOSBOX 
			if Resultat_ = 2 Then Resultat_ = CPCDOS_INSTANCE._SANS_Reseau 
			
			if Resultat_ > 1 Then
				' Afficher le numero de TID
				DEBUG(STR(Resultat_), Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_SURBRILLE, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
			End if
		End if

		
	Else ' Aucun
	
	End if
	
	IF Resultat = CPCDOS_INSTANCE._DOSBOX Then ' Mode DOSBOX
		Message_erreur = ERRAVT("AVT_055", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_055:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_055:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ElseIF Resultat = CPCDOS_INSTANCE._SANS_Reseau Then ' Mode sans reseau ( Mode avion )
		Message_erreur = ERRAVT("AVT_072", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_072:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_072:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -2 Then ' Erreur config socket
		Message_erreur = ERRAVT("ERR_054", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_054:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_054:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -3 Then ' Driver manquant
		Message_erreur = ERRAVT("AVT_023", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_023:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_023:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -4 Then ' Erreur binding
		Message_erreur = ERRAVT("ERR_055", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_055:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_055:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -5 Then ' Erreur ecoute
		Message_erreur = ERRAVT("ERR_056", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_056:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_056:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -6 Then ' Erreur Select()
		Message_erreur = ERRAVT("ERR_057", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_057:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_057:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -7 Then ' Erreur ERRPIPE
		Message_erreur = ERRAVT("ERR_058", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_058:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_058:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -8 Then ' Erreur DNS (pour client!)
		Message_erreur = ERRAVT("AVT_071", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_071:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_071:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ELSEIF Resultat = -9 Then ' Erreur Memoire
		Message_erreur = ERRAVT("ERR_059", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_059:" & Message_erreur & ". Impossible de demarrer le client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_059:" & Message_erreur & ". Unable to starting client.", Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
		
	' ----------------------------------------------------------------
	
	ElseIf Resultat = -10 Then ' Port introuvable
		Dim Message_erreur as String = ERRAVT("AVT_068", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_068:" & Message_erreur & " (" & Port_du_Serveur & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[Network] AVT_068:" & Message_erreur & " (" & Port_du_Serveur & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
	ElseIf Resultat = -11 Then ' Port deja existant
		dim Message_erreur as String = ERRAVT("ERR_051", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] ERR_051:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] ERR_051:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if
	ElseIf Resultat = -12 Then ' Impossible de creer d'AUTRES serveurs
		dim Message_erreur as String = ERRAVT("AVT_070", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_070:" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		Else
			DEBUG("[Network] AVT_070" & Message_erreur, CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ERREUR, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)
		End if				
	ElseIf Resultat = -13 Then ' TID introuvable
		Dim Message_erreur as String = ERRAVT("AVT_069", 0)
		IF CPCDOS_INSTANCE.Utilisateur_Langage = 0 Then
			DEBUG("[Reseau] AVT_069:" & Message_erreur & " (" & TID_CLIENT & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		Else
			DEBUG("[Network] AVT_069:" & Message_erreur & " (" & TID_CLIENT & ")", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_VALIDATION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
		End if
	END IF
	
	' Fin de l'operation
	
	' ===================================================================
	END SCOPE

	exit sub
	' *** E R R O R   I N T E R C E P T I O N ***
	Intercept_Error:
		cpinti.interception.Erreur_Fatale(Err, Erl, cptr(ZString ptr, Ermn), cptr(ZString ptr, Erfn))
End Sub

