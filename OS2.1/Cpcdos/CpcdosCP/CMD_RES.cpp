#include "commande.h"

// Commandes CpcdosC+ : Reseau
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// PING/
// Commande pour pinger une machine

void _CCP_CMD__::Cmd_Ping()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" ping/                      Tester une machine sur le reseau");
		Chaine tmp2(" ping/                      Test a network machine");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'envoyer une requete ICMP sur une machine connectee");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   Ping/ 192.168.1.1");
			Mess_Aide += texte(CRLF, "   Ping/ www.google.fr");
			Mess_Aide += texte(CRLF, "   Ping/ cpcdos.fr.nf");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : serveur/ , ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to test a network machine with ICMP request");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Simple exemple :");
			Mess_Aide += texte(CRLF, "   Ping/ 192.168.1.1");
			Mess_Aide += texte(CRLF, "   Ping/ www.google.fr");
			Mess_Aide += texte(CRLF, "   Ping/ cpcdos.fr.nf");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : server/ ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Chaine AdresseIP;
		int32_t TestPing = 0;

		// --------------------- if 1 = 1 then ''if Demarrage_OK = 1 then ----------------------------------------
		if (1 == 1)
		{
			if (!Param.vide())
			{
				if (Param != " ")
					AdresseIP = Param;
			}

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Envoi d'une requete ICMP a ", AdresseIP, " ...")
					: texte("[CpcdosC+] Sending ICMP request to ", AdresseIP, " ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			// Appeler la fonction pour envoyer la requete ping
			TestPing = noyau().RESEAU_INSTANCE.Ping(AdresseIP, _CLE_);

			if (TestPing >= 0)	// La machine a repondu a la requete ICMP
				journal(en_francais()
					? texte("[CPinti] Reseau Ping ", AdresseIP, " a repondu! (", TestPing, " ms)")
					: texte("[CPinti] Network Ping: Reponse from ", AdresseIP, "! (", TestPing, " ms)"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			else if (TestPing < -1)
			{
				// Probleme reseau
				journal(en_francais()
					? texte("[CPinti] Reseau Ping: (", AdresseIP, ") Erreur reseau...")
					: texte("[CPinti] Network Ping: (", AdresseIP, ") Network error..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
			{
				// La machine n'a pas repondu..
				journal(en_francais()
					? texte("[CPinti] Reseau Ping: ", AdresseIP, " n'a pas repondu...")
					: texte("[CPinti] Network Ping: No reponse from ", AdresseIP, " ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}
		else	// Aucun pilote reseau ou mode DOSBOX
		{
			if (noyau().Dosbox)
			{
				Message_erreur = ERRAVT("AVT_055", 0);
				journal(en_francais()
					? texte("[CPinti] Reseau ping: (", AdresseIP, ") ", Message_erreur, ". Impossible de pinger la machine")
					: texte("[CPinti] Network Ping: (", AdresseIP, ") ", Message_erreur, ". Unable to ping machine"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
			{
				Message_erreur = ERRAVT("AVT_023", 0);
				journal(en_francais()
					? texte("[CPinti] Reseau ping: (", AdresseIP, ") ", Message_erreur, ". Impossible de pinger la machine")
					: texte("[CPinti] Network Ping: (", AdresseIP, ") ", Message_erreur, ". Unable to ping machine"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

		if (TestPing >= 0)
		{
			// Si ca ping

			// Carte dispo
			noyau().NETWORK_DRIVERCARD = true;
			if (AdresseIP.cherche("127.0.0") <= 0)
				noyau().NETWORK_LOCAL = true;
		}
		else
		{
			// Si adresse loopback
			if (AdresseIP.cherche("127.0.0") > 0)
			{
				// Et ca ping pas LAISSE BET' ET CASSE TOI FDP NETWORK TU ES MAUUUUVAIS WILLY, TU EST MAUUUVAIS
				noyau().NETWORK_DRIVERCARD = false;
				noyau().NETWORK_LOCAL = false;
				noyau().NETWORK_ROUTER = false;
				noyau().NETWORK_INTERNET = false;
				noyau().NETWORK_INTERNET_AND_DNS = false;
			}
		}

	}
}

// TELECHARGER/  DOWNLOAD/
// Commande pour telecharger un fichier en http

void _CCP_CMD__::Cmd_Telecharger()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" telecharger/               Telecharge un fichier HTTP");
		Chaine tmp2(" download/                  Download HTTP file");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de telecharger un fichier sur un serveur HTTP");
			Mess_Aide += texte(CRLF, "   Par defaut, les fichiers telecharges se trouve dans le dossier TEMP\\NET");
			Mess_Aide += texte(CRLF, "    Variable utilisee pour cette operation %CPC_TEMP.NET%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   Telecharger/ http://www.google.fr/");
			Mess_Aide += texte(CRLF, "   Telecharger/ http://192.168.1.1/index.html");
			Mess_Aide += texte(CRLF, "   Telecharger/ http://monsiteWeb/dossier/fichier.cpc");
			Mess_Aide += texte(CRLF, "   Telecharger/ http://monsiteweb/images/photo.png");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Recevoir uniquement les information du serveur (HEAD command)");
			Mess_Aide += texte(CRLF, "   Telecharger/ /SRVINFO http://MonSiteWeb.com/toto.html");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Recevoir les information du serveur + les donnees");
			Mess_Aide += texte(CRLF, "   Telecharger/ /+SRVINFO http://MonSiteWeb.com/toto.html");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Vous pouvez recuperer le pourcentage de la progression depuis un autre thread");
			Mess_Aide += texte(CRLF, "   via une variable de niveau 5 :");
			Mess_Aide += texte(CRLF, "    telecharger/ http://blabla.com /Progression:MaVariable");
			Mess_Aide += texte(CRLF, "      --> Et durant le telechargement, la variable %MaVariable% contient la progression en % de la copie");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Meme chose pour le nombre d'octets copie :");
			Mess_Aide += texte(CRLF, "    telecharger/ http://blabla.com /Octets:MaVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Le nombre d'octets par secondes :");
			Mess_Aide += texte(CRLF, "    telecharger/ http://blabla.com /OctetsParSec:MaVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Ou les 2 ou 3 parametres en meme temps aussi !");
			Mess_Aide += texte(CRLF, "    telecharger/ http://blabla.com /Pogresson:Var1 /octets:Var2 /OctetsParSec:Var3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Recuperer le numero de socket :");
			Mess_Aide += texte(CRLF, "    telecharger/ http://blabla.com /socket:MaVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Choisir le dossier de destination manuellement :");
			Mess_Aide += texte(CRLF, "   Telecharger/ http://monsite.com/toto.html /Temp:c:\\Dossier");
			Mess_Aide += texte(CRLF, "  Choisir le fichier de destination en plus du dossier :");
			Mess_Aide += texte(CRLF, "   Telecharger/ http://monsite.com/toto.html /Temp:c:\\Dossier\\Fichier.html");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : serveur/ , ping/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to download a HTTP file");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Download/ http://www.google.com/");
			Mess_Aide += texte(CRLF, "   download/ http://192.168.1.1/index.html");
			Mess_Aide += texte(CRLF, "   download/ http://myWebSite/directory/file.cpc");
			Mess_Aide += texte(CRLF, "   Download/ http://myWebSite/images/picture.png");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Recieve only server informations (HEAD command)");
			Mess_Aide += texte(CRLF, "   Download/ /SRVINFO http://MyWebSite.com/foo.html");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Recieve server informations + file data");
			Mess_Aide += texte(CRLF, "   Telecharger/ /+SRVINFO http://MyWebSite.com/foo.html");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Choice manually directory destination :");
			Mess_Aide += texte(CRLF, "   Download/ http://monsite.com/toto.html /Temp:c:\\MyDirectory");
			Mess_Aide += texte(CRLF, "  Choice the name file :");
			Mess_Aide += texte(CRLF, "   Download/ http://monsite.com/toto.html /Temp:c:\\MyDirectory\\MyFile.html");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  You can get pourcentage during downloading from another thread with level 5 variable :");
			Mess_Aide += texte(CRLF, "    download/ http://blabla.com /Progression:MyVariable");
			Mess_Aide += texte(CRLF, "      --> And during downloading, variable %MyVariable% content the % of donwload");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Same thing with bytes :");
			Mess_Aide += texte(CRLF, "    download/ http://blabla.com /Bytes:MyVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Count of bytes by seconds :");
			Mess_Aide += texte(CRLF, "    download/ http://blabla.com /BytesBySec:MyVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Get socket number : ");
			Mess_Aide += texte(CRLF, "    download/ http://blabla.com /Socket:MyVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Or more parametrers in same time");
			Mess_Aide += texte(CRLF, "    download/ http://blabla.com /Progression:Var1 /Bytes:Var2 /BytesBySec:Var3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : server/ , ping/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// === A FAIRE ===
		// Telecharger du HTTP avec nom du fichier dans l'URI. Si nom de fichier URI non present, alors index.htm
		// Telecharger uniquement le HEAD
		// Telecharer AVEC le HEAD
		// Telecharger avec comme destination l'ecran ou dossier TEMP
		// Telecharger avec un port perso
		// === A FAIRE ===

		if (1 == 1)	// 'if Demarrage_OK = 1 then
		{
			Chaine DossierTemp_NET = ccp().CCP_Lire_Variable("CPC_TEMP.NET", 5, _CLE_).majuscules();
			Chaine Adresse_Serveur("255.255.255.255");
			Chaine Adresse_URI;
			Chaine Commande_HTTP("    ");
			Chaine Redirection;
			Chaine Redirection_REPERTOIRE;
			Chaine Redirection_MANUEL;

			int32_t POS_http = 0;
			int32_t POS_https = 0;
			int32_t POS_ftp = 0;

			int32_t POS_SRVINFO = 0;
			int32_t POS_PlusSRVINFO = 0;

			int32_t POS_Temp = 0;
			int32_t POS_Temp_Relatif = 0;

			int32_t PosOctets = 0;

			int32_t PosBytes = 0;

			int32_t PosOctetsParSec = 0;
			int32_t PosBytesBySec = 0;

			Chaine Var_Progression;
			Chaine Var_Octets;
			Chaine Var_OctetsParSec;
			Chaine VAR_Socket;

			int32_t PosProgress = Param.majuscules().cherche(" /PROGRESSION:");

			// Supprimer les espaces et tabulations
			Param = Param.sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();

			if (PosProgress > 0)
			{
				if (PosProgress > Param.cherche(","))
				{
					Var_Progression = Param.milieu(PosProgress + 14, texte(Param, " ").cherche(" ", PosProgress + 14) - (PosProgress + 14)).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

					Param += " ";

					// Supprimer le progress
					Param = texte(Param.milieu(1, PosProgress - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosProgress + 14) + 1));
				}
				else
				{
					journal(selon_langue("[CpcdosC+] Veuillez placer l'argument '/PROGRESSION' apres le path de destination ", "[CpcdosC+] Please put '/PROGRESSION' argument after path destination"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					return;
				}
			}

			int32_t PosSocket = Param.majuscules().cherche(" /SOCKET:");

			// Supprimer les espaces et tabulations
			Param = Param.sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();

			if (PosSocket > 0)
			{
				if (PosSocket > Param.cherche(","))
				{
					VAR_Socket = Param.milieu(PosSocket + 9, texte(Param, " ").cherche(" ", PosSocket + 9) - (PosProgress + 14)).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

					Param += " ";

					// Supprimer le progress
					Param = texte(Param.milieu(1, PosSocket - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosSocket + 9) + 1));
				}
				else
				{
					journal(selon_langue("[CpcdosC+] Veuillez placer l'argument '/SOCKET' apres le path de destination ", "[CpcdosC+] Please put '/SOCKET' argument after path destination"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					return;
				}
			}

			PosOctets = Param.majuscules().cherche(" /OCTETS:");
			PosBytes = Param.majuscules().cherche(" /BYTES:");

			if (PosOctets > 0 || PosBytes > 0)
			{
				if (PosOctets > Param.cherche(","))
				{
					Var_Octets = Param.milieu(PosOctets + 9, texte(Param, " ").cherche(" ", PosOctets + 9) - (PosOctets + 9)).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

					Param += " ";

					// Supprimer le octets
					Param = texte(Param.milieu(1, PosOctets - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosOctets + 9) + 1));
				}
				else if (PosBytes > Param.cherche(","))
				{
					Var_Octets = Param.milieu(PosBytes + 8, texte(Param, " ").cherche(" ", PosBytes + 8) - (PosBytes + 8)).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

					Param += " ";

					// Supprimer le bytes
					Param = texte(Param.milieu(1, PosBytes - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosBytes + 8) + 1));
				}
				else
				{
					journal(selon_langue("[CpcdosC+] Veuillez placer l'argument '/OCTETS' ou '/BYTES' apres le path de destination ", "[CpcdosC+] Please put '/OCTETS' or '/BYTES' argument after path destination"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					return;
				}
			}

			PosOctetsParSec = Param.majuscules().cherche(" /OCTETSPARSEC:");
			PosBytesBySec = Param.majuscules().cherche(" /BYTESBYSEC:");

			if (PosOctetsParSec > 0 || PosBytesBySec > 0)
			{
				if (PosOctetsParSec > Param.cherche(","))
				{
					Var_OctetsParSec = Param.milieu(PosOctetsParSec + 15, texte(Param, " ").cherche(" ", PosOctetsParSec + 15) - (PosOctetsParSec + 15)).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

					Param += " ";

					// Supprimer le OctetsParSec
					Param = texte(Param.milieu(1, PosOctetsParSec - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosOctetsParSec + 15)));
				}
				else if (PosBytesBySec > Param.cherche(","))
				{
					Var_OctetsParSec = Param.milieu(PosBytesBySec + 13, texte(Param, " ").cherche(" ", PosBytesBySec + 13) - (PosBytesBySec + 13)).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

					Param += " ";

					// Supprimer le bytesBySec
					Param = texte(Param.milieu(1, PosBytesBySec - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosBytesBySec + 13) + 1));
				}
				else
				{
					journal(selon_langue("[CpcdosC+] Veuillez placer l'argument '/OctetsParSec' ou '/BytesBySec' apres le path de destination ", "[CpcdosC+] Please put '/OctetsParSec' or '/BytesBySec' argument after path destination"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

					return;
				}
			}

			if ((Var_Progression.longueur() > 0 || Var_OctetsParSec.longueur() > 0) || Var_Octets.longueur() > 0)
			{
				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Telechargement avec : Progression '", Var_Progression, "' Vitesse '", Var_OctetsParSec, "' Recu '", Var_Octets, "' comme indicateur ...")
						: texte("[CpcdosC+] Downloading with : Progression '", Var_Progression, "' Speed '", Var_OctetsParSec, "' Reveive '", Var_Octets, "' like indicator ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			}

			// Uniquement l'entete
			POS_SRVINFO = Param.majuscules().cherche("/SRVINFO");

			// Avec l'entete
			POS_PlusSRVINFO = Param.majuscules().cherche("/+SRVINFO");

			// On veut la HEAD
			if (POS_SRVINFO > 0)
			{
				// Enlever l'argument
				Param = texte(Param.milieu(1, POS_SRVINFO - 1), Param.milieu(POS_SRVINFO + Chaine("/SRVINFO").longueur() + 1));
				Commande_HTTP = "HEAD";
			}
			else if (POS_PlusSRVINFO > 0)
			{
				// On veut la HEAD + la requete
				// Enlever l'argument
				Param = texte(Param.milieu(1, POS_PlusSRVINFO - 1), Param.milieu(POS_PlusSRVINFO + Chaine("/+SRVINFO").longueur() + 1));
				Commande_HTTP = "GET";
			}
			else
			{
				// Get normal ;)
				Commande_HTTP = "GET";
			}

			// Dossier tempoaire absolue
			POS_Temp = Param.majuscules().cherche("/TEMP:");

			// Dossier temporaire relatif a l'emplacement du fichier sur le serveur WEB
			POS_Temp_Relatif = Param.majuscules().cherche("/TEMPR:");

			// on change de dossier temporaire
			if (POS_Temp > 0)
			{

				// Recuperer le chemin
				Redirection_MANUEL = Param.milieu(POS_Temp + Chaine("/TEMP:").longueur(), Param.cherche(" ", POS_Temp) - (POS_Temp + Chaine("/TEMP:").longueur()));

				// Enlever l'argument jusqu'au prochain espace
				Param = texte(Param.milieu(1, POS_Temp - 1), Param.milieu(Param.cherche(" ", POS_Temp) + 1));
			}
			else if (POS_Temp_Relatif > 0)
			{
				// On veut la HEAD + la requete

				// Recuperer le chemin et modifier le dossier temporaire directement
				DossierTemp_NET = Param.milieu(POS_Temp_Relatif + Chaine("/TEMPR:").longueur(), Param.cherche(" ", POS_Temp_Relatif) - (POS_Temp_Relatif + Chaine("/TEMPR:").longueur()));

				// Enlever l'argument jusqu'au prochain espace
				Param = texte(Param.milieu(1, POS_Temp_Relatif - 1), Param.milieu(Param.cherche(" ", POS_Temp_Relatif) + 1));
			}
			else
			{
				// Get normal ;)
				// Commande_HTTP = "GET"
			}

			// Recuperer la position de 'HTTP://'
			POS_http = Param.majuscules().cherche("HTTP://");

			// Recuperer la position de 'HTTPS://'
			POS_https = Param.majuscules().cherche("HTTPS://");

			// Recuperer la position de 'FTP://'
			POS_ftp = Param.majuscules().cherche("FTP://");

			// C'est le protocole HTTP
			if (POS_http > 0)
			{

				Chaine URL;
				Chaine Fichier_http;
				int32_t PosPremierSLASH = 0;

				URL = Param.milieu(Chaine("HTTP://").longueur() + 1);

				// Rechercher le premier '/'
				PosPremierSLASH = URL.cherche("/");

				if (PosPremierSLASH > 0)
				{
					// Pour recuperer le nom du serveur avant l'URI (http://Serveur/blabla)
					Adresse_Serveur = URL.milieu(1, PosPremierSLASH - 1);

					// Recuperer le reste apres le premier '/'. Il est problable qu'il y a rien (http://serveur/)
					Adresse_URI = URL.milieu(PosPremierSLASH + 1);

					// Si le dernier caractere se finit par '/'
					if (Adresse_URI.longueur() > 0 && Adresse_URI.milieu(Adresse_URI.longueur()) == "/")
						Adresse_URI = Adresse_URI.milieu(1, Adresse_URI.longueur() - 1);	// On supprime le caractere

					// Recuperer le dernier element du URI
					Fichier_http = Adresse_URI.milieu(Adresse_URI.cherche_fin("/") + 1);

					// Verifier s'il finit par "?"
					if (Fichier_http.cherche("?") > 0)	// le nom de fichier avant "?"
					{

						// Si oui, on recupere ce qu'il y a AVANT
						Fichier_http = Fichier_http.milieu(1, Fichier_http.cherche("?") - 1);	// Recuperer avant "?"
					}
				}
				else
				{
					// S'il y a pas de '/' c'est qu'il y a uniquement le nom du serveur
					Adresse_Serveur = URL;
				}

				// Si y'a aucun fichier
				if (Adresse_URI.vide())
				{
					Adresse_URI = "/";
					Redirection = texte(DossierTemp_NET, "\\", Adresse_Serveur, "\\index.htm");
				}
				else
				{
					// Remplacer les '/' par '\' pour l'inscrire dans un fichier
					Redirection = texte(DossierTemp_NET, "\\", Adresse_Serveur, "\\", noyau().remplacer_Caractere(Chaine(Adresse_URI), "/", "\\"));

					// Recuperer ce qu'il y a avant "?"
					// Verifier s'il finit par "?"
					if (Redirection.cherche("?") > 0)	// le nom de fichier avant "?"
					{
						// Si oui, on recupere ce qu'il y a AVANT

						Redirection = Redirection.milieu(1, Redirection.cherche("?") - 1);	// Recuperer avant "?"
					}
				}

				// Recuperer seulement le repertoire
				Redirection_REPERTOIRE = Redirection.milieu(1, Redirection.cherche_fin("\\") - 1);

				// On check les caracteres interdits (< > ? ....)
				Redirection_REPERTOIRE = systeme().check_NomAutorise(Chaine(Redirection_REPERTOIRE), true, true, false);

				if (!Redirection_MANUEL.vide())
				{
					// Creer la structure du repertoire
					systeme().creer_Repertoire(Chaine(Redirection_MANUEL), "");
				}
				else
				{
					// Creer la structure du repertoire
					systeme().creer_Repertoire(Chaine(Redirection_REPERTOIRE), "");
				}
			}
			else if (POS_https > 0)
			{
				// C'est le protocole HTTPS
				Chaine URL;
				Chaine Fichier_http;
				int32_t PosPremierSLASH = 0;

				URL = Param.milieu(Chaine("HTTPS://").longueur() + 1);

				// Rechercher le premier '/'
				PosPremierSLASH = URL.cherche("/");

				if (PosPremierSLASH > 0)
				{
					// Pour recuperer le nom du serveur avant l'URI (http://Serveur/blabla)
					Adresse_Serveur = URL.milieu(1, PosPremierSLASH - 1);

					// Recuperer le reste apres le premier '/'. Il est problable qu'il y a rien (http://serveur/)
					Adresse_URI = URL.milieu(PosPremierSLASH + 1);

					// Si le dernier caractere se finit par '/'
					if (Adresse_URI.longueur() > 0 && Adresse_URI.milieu(Adresse_URI.longueur()) == "/")
						Adresse_URI = Adresse_URI.milieu(1, Adresse_URI.longueur() - 1);	// On supprime le caractere

					// Recuperer le dernier element du URI
					Fichier_http = Adresse_URI.milieu(Adresse_URI.cherche_fin("/") + 1);

					// Verifier s'il finit par "?"
					if (Fichier_http.cherche("?") > 0)	// le nom de fichier avant "?"
					{

						// Si oui, on recupere ce qu'il y a AVANT
						Fichier_http = Fichier_http.milieu(1, Fichier_http.cherche("?") - 1);	// Recuperer avant "?"
					}
				}
				else
				{
					// S'il y a pas de '/' c'est qu'il y a uniquement le nom du serveur
					Adresse_Serveur = URL;
				}

				// Si y'a aucun fichier
				if (Adresse_URI.vide())
				{
					Adresse_URI = "/";
					Redirection = texte(DossierTemp_NET, "\\", Adresse_Serveur, "\\index.htm");
				}
				else
				{
					// Remplacer les '/' par '\' pour l'inscrire dans un fichier
					Redirection = texte(DossierTemp_NET, "\\", Adresse_Serveur, "\\", noyau().remplacer_Caractere(Chaine(Adresse_URI), "/", "\\"));

					// Recuperer ce qu'il y a avant "?"
					// Verifier s'il finit par "?"
					if (Redirection.cherche("?") > 0)	// le nom de fichier avant "?"
					{
						// Si oui, on recupere ce qu'il y a AVANT
						Redirection = Redirection.milieu(1, Redirection.cherche("?") - 1);	// Recuperer avant "?"
					}
				}

				// Recuperer seulement le repertoire
				Redirection_REPERTOIRE = Redirection.milieu(1, Redirection.cherche_fin("\\") - 1);

				// On check les caracteres interdits (< > ? ....)
				Redirection_REPERTOIRE = systeme().check_NomAutorise(Chaine(Redirection_REPERTOIRE), true, true, false);

				if (!Redirection_MANUEL.vide())
				{
					// Creer la structure du repertoire
					systeme().creer_Repertoire(Chaine(Redirection_MANUEL), "");
				}
				else
				{
					// Creer la structure du repertoire
					systeme().creer_Repertoire(Chaine(Redirection_REPERTOIRE), "");
				}
			}
			else if (POS_ftp > 0)
			{
				// C'est le protocole FTP
				Chaine URL;
				Chaine Fichier_http;
				int32_t PosPremierSLASH = 0;

				URL = Param.milieu(Chaine("FTP://").longueur() + 1);

				// Rechercher le premier '/'
				PosPremierSLASH = URL.cherche("/");

				if (PosPremierSLASH > 0)
				{
					// Pour recuperer le nom du serveur avant l'URI (http://Serveur/blabla)
					Adresse_Serveur = URL.milieu(1, PosPremierSLASH - 1);

					// Recuperer le reste apres le premier '/'. Il est problable qu'il y a rien (http://serveur/)
					Adresse_URI = URL.milieu(PosPremierSLASH + 1);

					// Si le dernier caractere se finit par '/'
					if (Adresse_URI.longueur() > 0 && Adresse_URI.milieu(Adresse_URI.longueur()) == "/")
						Adresse_URI = Adresse_URI.milieu(1, Adresse_URI.longueur() - 1);	// On supprime le caractere

					// Recuperer le dernier element du URI
					Fichier_http = Adresse_URI.milieu(Adresse_URI.cherche_fin("/") + 1);

					// Verifier s'il finit par "?"
					if (Fichier_http.cherche("?") > 0)	// le nom de fichier avant "?"
					{

						// Si oui, on recupere ce qu'il y a AVANT
						Fichier_http = Fichier_http.milieu(1, Fichier_http.cherche("?") - 1);	// Recuperer avant "?"
					}
				}
				else
				{
					// S'il y a pas de '/' c'est qu'il y a uniquement le nom du serveur
					Adresse_Serveur = URL;
				}

				// Si y'a aucun fichier
				if (Adresse_URI.vide())
				{
					Adresse_URI = "/";
					Redirection = texte(DossierTemp_NET, "\\", Adresse_Serveur, "\\index.htm");
				}
				else
				{
					// Remplacer les '/' par '\' pour l'inscrire dans un fichier
					Redirection = texte(DossierTemp_NET, "\\", Adresse_Serveur, "\\", noyau().remplacer_Caractere(Chaine(Adresse_URI), "/", "\\"));

					// Recuperer ce qu'il y a avant "?"
					// Verifier s'il finit par "?"
					if (Redirection.cherche("?") > 0)	// le nom de fichier avant "?"
					{
						// Si oui, on recupere ce qu'il y a AVANT
						Redirection = Redirection.milieu(1, Redirection.cherche("?") - 1);	// Recuperer avant "?"
					}
				}

				// Recuperer seulement le repertoire
				Redirection_REPERTOIRE = Redirection.milieu(1, Redirection.cherche_fin("\\") - 1);

				// On check les caracteres interdits (< > ? ....)
				Redirection_REPERTOIRE = systeme().check_NomAutorise(Chaine(Redirection_REPERTOIRE), true, true, false);

				if (!Redirection_MANUEL.vide())
				{
					// Creer la structure du repertoire
					systeme().creer_Repertoire(Chaine(Redirection_MANUEL), "");
				}
				else
				{
					// Creer la structure du repertoire
					systeme().creer_Repertoire(Chaine(Redirection_REPERTOIRE), "");
				}
			}
			else
			{
				// Vous devez specifier un nom de protocole
				Message_erreur = ERRAVT("AVT_061", 0);
				journal(en_francais()
					? texte("[CpcdosC+] : ", Message_erreur, ". (http, ftp) Impossible de telecharger.")
					: texte("[CpcdosC+] : ", Message_erreur, ". (http, ftp) Unable download."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Si c'est une redirection du dossier temporaire manuel, alors on suppime le chemin d'acces
			// du debut pour le remplacer par le nouvea, tout en gardant uniquement le nom du fichier
			if (!Redirection_MANUEL.vide())
				Redirection = texte(Redirection_MANUEL, "\\", Redirection.milieu(Redirection.cherche_fin("\\") + 1));

			Redirection = Redirection.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

			if (!Commande_HTTP.vide())
			{

				if (Commande_HTTP == "GET")
				{
					if (POS_PlusSRVINFO > 0)
					{
						// Telecharger le FICHIER + INFO

						if (debogage())
							journal(selon_langue("[CpcdosC+] : Telechargement du fichier + entete des informations serveur.", "[CpcdosC+] : Downloading file + server informations header ."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

						noyau().RESEAU_INSTANCE.get_http(Adresse_Serveur, 80, Adresse_URI, Redirection, true, _CLE_, RetourVAR, Var_Progression, Var_OctetsParSec, Var_Octets, VAR_Socket);
					}
					else
					{
						// Telecharger le FICHIER uniquement

						if (debogage())
							journal(selon_langue("[CpcdosC+] : Telechargement du fichier uniquement .", "[CpcdosC+] : Downloading file only."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						noyau().RESEAU_INSTANCE.get_http(Adresse_Serveur, 80, Adresse_URI, Redirection, false, _CLE_, RetourVAR, Var_Progression, Var_OctetsParSec, Var_Octets, VAR_Socket);
					}
				}
				else if (Commande_HTTP == "HEAD")
				{
					// Telecharger l'entete seulement

					if (debogage())
						journal(selon_langue("[CpcdosC+] : Telechargement des informations serveur uniquement.", "[CpcdosC+] : Downloading server informatons only."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

					noyau().RESEAU_INSTANCE.head_http(Adresse_Serveur, 80, Adresse_URI, Redirection, _CLE_, RetourVAR);
				}
			}

			if (1 == 2)
			{
			}
		}

	}
}

// SERVEUR/  SERVER/
// Commande pour creer / stopper un serveur TCP

void _CCP_CMD__::Cmd_Serveur()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" Serveur/                   Demarre ou stoppe un serveur TCP avec un numero de port desire");
		Chaine tmp2(" Server/                    Start or stop a TCP server with your port number");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer ou stopper un serveur TCP/UDP");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Mode CCP=Interpretation en ligne de commandes CpcdosC+");
			Mess_Aide += texte(CRLF, "  Mode TEL=Interpretation en telnet depuis la console CpcdosC+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples creation d'un serveur:");
			Mess_Aide += texte(CRLF, "   - Demarrer un serveur sur le port 1234 (Mode GET par defaut):");
			Mess_Aide += texte(CRLF, "      Serveur/ /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Demarrer un serveur d'interpreteur CpcdosC+ avec le mode CCP");
			Mess_Aide += texte(CRLF, "      Serveur/ /MODE:CCP /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Demarrer un serveur Telnet avec le mode TELNET ou TEL");
			Mess_Aide += texte(CRLF, "      Serveur/ /MODE:TEL /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Demarrer un serveur de renvoi de requetes avec le mode ECHO");
			Mess_Aide += texte(CRLF, "      Serveur/ /MODE:ECHO /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Arreter un serveur via son numero de port (ex:1234):");
			Mess_Aide += texte(CRLF, "      Serveur/ /Stop:1234");
			Mess_Aide += texte(CRLF, "   - Envoyer un message a un client via son numero de port (socket 8):");
			Mess_Aide += texte(CRLF, "      Serveur/ /envoyer:1234 TCP#8=Salut toi!");
			Mess_Aide += texte(CRLF, "   - Envoyer un message a tous les clients:");
			Mess_Aide += texte(CRLF, "      Serveur/ /envoyer:1234 Salut tous le monde!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Remarque: Cette commande renvoie '1' si le serveur a bien ete cree");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ping/ , telecharger/ , client/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to start or stop a TCP/UDP server");
			Mess_Aide += texte(CRLF, "   You can also start a TCP client connection");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  CCP mode=Line command interpretation in CpcdosC+");
			Mess_Aide += texte(CRLF, "  TEL mode=Telnet interpretation under CpcdosC+ console");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples sreate a TCP server :");
			Mess_Aide += texte(CRLF, "   - Start 1 simple server on 1234 port (VAR mode by default) :");
			Mess_Aide += texte(CRLF, "      Server/ /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Start 1 simple server on 1234 port with CCP mode specified:");
			Mess_Aide += texte(CRLF, "      Server/ /MODE:CCP /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Start 1 simple server on 1234 port with TELNET or TEL mode specified:");
			Mess_Aide += texte(CRLF, "      Server/ /MODE:TELNET /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Start 1 simple echo server on 1234 port with ECHO mode specified:");
			Mess_Aide += texte(CRLF, "      Server/ /MODE:ECHO /TCP:1234");
			Mess_Aide += texte(CRLF, "   - Stopping server with his port number:");
			Mess_Aide += texte(CRLF, "      Server/ /Stop:1234");
			Mess_Aide += texte(CRLF, "   - Send message for specific connected client (socket number:8):");
			Mess_Aide += texte(CRLF, "      Server/ /send:1234 TCP#8=Hello!");
			Mess_Aide += texte(CRLF, "   - Send message for all connected client (ex:4321):");
			Mess_Aide += texte(CRLF, "      Server/ /send:1234 Hello all!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Remark: This command return '1' if server has been created.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : ping/ , download/ , client/ ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	int32_t posCMD2deSRV = 0;
	{
		// Numero de port du serveur
		int32_t Port_du_Serveur = 0;

		// Mode : RAW ou Admin
		Chaine ModeDuServeurR;

		// Resultat: 1:TCP raw , 2:TCP admin , 3:UDP raw, 23:Telnet
		int32_t Type_Serveur = 0;

		// 0:Creer serveur , 1:Envoyer , 2:Recevoir , 3:STOP
		int32_t Action = 0;

		int32_t NombreUtilisateur = 8;	// 8 par defaut

		// Donnees recu ou a envoyer
		Chaine DONNEES;

		// Arguments checker
		int32_t PosSrvMode = 0;
		int32_t Pos2pTcp = 0;
		int32_t Pos2pUdp = 0;

		int32_t Pos2PStop = 0;
		int32_t Pos2PEnvoyer = 0;
		int32_t Pos2PSend = 0;
		int32_t Pos2PRecevoir = 0;
		int32_t Pos2PReceive = 0;

		int32_t Pos2ATTENDRE = 0;
		int32_t Pos2WAIT = 0;
		double TempsAttente = 0;

		// IF Len(Param) < 4 then Goto SERVEUR_ParamDispo

		// Creation d'un serveur TCP/UDP
		Pos2pTcp = Param.majuscules().cherche("/TCP:");
		Pos2pUdp = Param.majuscules().cherche("/UDP:");

		// Mode CONSOLE ou Mode RAW (par defaut)
		PosSrvMode = Param.majuscules().cherche("/MODE:");

		// Discuter avec le buffer
		Pos2PEnvoyer = Param.majuscules().cherche("/ENVOYER:");	// Envoyer
		Pos2PSend = Param.majuscules().cherche("/SEND:");	// Envoyer
		Pos2PRecevoir = Param.majuscules().cherche("/RECEVOIR:");	// Receptionner
		Pos2PReceive = Param.majuscules().cherche("/RECEIVE:");	// Receptionner

		Pos2ATTENDRE = Param.majuscules().cherche("/ATTENDRE");	// Attendre la reception
		Pos2WAIT = Param.majuscules().cherche("/WAIT");	// Attendre la reception

		// Arreter un serveur ou client
		Pos2PStop = Param.majuscules().cherche("/STOP:");

		posCMD2deSRV = Param.majuscules().cherche("SERVEUR/");
		if (posCMD2deSRV < 1)
			posCMD2deSRV = Param.majuscules().cherche("SERVER/");

		// Verifier si les parametres ne sont pas suivit via une autre instance de 'SERVEUR/
		if (posCMD2deSRV > 0)
		{
			if (PosSrvMode >= posCMD2deSRV + 5)
				PosSrvMode = 0;
			if (Pos2PEnvoyer >= posCMD2deSRV + 8)
				Pos2PEnvoyer = 0;
			if (Pos2PSend >= posCMD2deSRV + 5)
				Pos2PSend = 0;
			if (Pos2PRecevoir >= posCMD2deSRV + 9)
				Pos2PRecevoir = 0;
			if (Pos2PReceive >= posCMD2deSRV + 8)
				Pos2PReceive = 0;
			if (Pos2pTcp >= posCMD2deSRV + 4)
				Pos2pTcp = 0;
			if (Pos2pUdp >= posCMD2deSRV + 4)
				Pos2pUdp = 0;
			if (Pos2PStop >= posCMD2deSRV + 5)
				Pos2PStop = 0;
			if (Pos2ATTENDRE >= posCMD2deSRV + 8)
				Pos2ATTENDRE = 0;
			if (Pos2WAIT >= posCMD2deSRV + 4)
				Pos2WAIT = 0;
		}

		// Envoyer les donnees
		if (Pos2PEnvoyer > 0)	// (SERVEUR/ /ENVOYER:[NoPort] Blablablabla..)
		{
			Action = 1;	// Envoyer

			// Position de l'espace entre le NoPort et les donnees
			int32_t PosEspace = Param.cherche(" ", Pos2PEnvoyer);

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2PEnvoyer + 9, PosEspace - (Pos2PEnvoyer + 9)).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());

			// Recuperer les donnees a envoyer
			DONNEES = Param.milieu(PosEspace + 1);
		}
		else if (Pos2PSend > 0)	// (SERVEUR/ /SEND:[NoPort] Blablablabla..)
		{
			Action = 1;	// Send

			// Position de l'espace entre le NoPort et les donnees
			int32_t PosEspace = Param.cherche(" ", Pos2PSend);

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2PSend + 6, PosEspace - (Pos2PSend + 6)).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());

			// Recuperer les donnees a envoyer
			DONNEES = Param.milieu(PosEspace + 1);
		}
		else if (Pos2PRecevoir > 0)	// (SERVEUR/ /RECEVOIR:[NoPort])
		{
			// Recevoir des donnees
			Action = 2;	// Recevoir

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2PRecevoir + 10).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());

			if (Pos2ATTENDRE > 0)
				TempsAttente = Param.milieu(Pos2ATTENDRE + 10).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur();
			else if (Pos2WAIT > 0)
				TempsAttente = Param.milieu(Pos2WAIT + 5).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur();

			// Si le temps est inferieur ou egale a zero, pas de pause
			if (TempsAttente <= 0)
				TempsAttente = 0;
		}
		else if (Pos2PReceive > 0)	// (SERVEUR/ /RECEIVE:[NoPort])
		{
			Action = 2;	// Recevoir

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2PReceive + 9).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());

			if (Pos2ATTENDRE > 0)
				TempsAttente = Param.milieu(Pos2ATTENDRE + 10).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur();
			else if (Pos2WAIT > 0)
				TempsAttente = Param.milieu(Pos2WAIT + 5).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur();

			// Si le temps est inferieur ou egale a zero, pas de pause
			if (TempsAttente <= 0)
				TempsAttente = 0;
		}
		else if (Pos2pTcp > 0)	// TCP
		{
			// ==== Protocole   T C P ==== (SERVEUR/ /TCP:[NoPort])
			Type_Serveur = 1;
			Action = 0;	// creer

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2pTcp + 5).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());
		}
		else if (Pos2pUdp > 0)	// UDP (SERVEUR/ /UDP:[NoPort])
		{
			// ==== Protocole   U D P ====
			Type_Serveur = 2;
			Action = 0;	// creer

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2pUdp + 5).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());
		}
		else if (Pos2PStop > 0)	// (SERVEUR/ /STOP:[NoPort])
		{
			// Arreter le serveur
			Action = 3;	// arreter

			// Recuperer le port du serveur
			Port_du_Serveur = arrondi(Param.milieu(Pos2PStop + 6).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());
		}
		else
		{
			journal(selon_langue("[CpcdosC+] Parametres disponibles : /TCP:[No Port], /UDP:[No Port] , /ENVOYER:[No Port] [TCP#[NoSocket]=] [UDP#[NoSocket]=]Donnees, /RECEVOIR:[No Port]  , /STOP:[No Port]", "[CpcdosC+] Avaiable Parameters : /TCP:[No Port], /UDP:[No Port] , /SEND:[No Port] [TCP#[NoSocket]=] [UDP#[NoSocket]=]Data, /RECEIVE:[No Port]  , /STOP:[No Port]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Mode du serveur (TCP, UDP, TCP admin (CCP) , Telnet ou Echo
		if (PosSrvMode > 0)
		{
			ModeDuServeurR = Param.milieu(PosSrvMode + 6, 3).majuscules();
			if ((ModeDuServeurR == "CCP" || ModeDuServeurR == "TEL") || ModeDuServeurR == "ECH")
			{
				// Acces a la console d'administration en CpcdosC+

				if (Type_Serveur == 3)
				{
					// Serveur d'administrateur en UDP --> A eviter!

					Message_erreur = ERRAVT("AVT_067", 0);	// UDP en admin
					journal(en_francais()
						? texte("[CpcdosC+] ", Message_erreur, ". Le TCP sera utilise.")
						: texte("[CpcdosC+] ", Message_erreur, ". TCP will be used."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}

				if (ModeDuServeurR == "CCP")
					Type_Serveur = 3;	// TCP admin (CCP)
				else if (ModeDuServeurR == "TEL")
					Type_Serveur = 4;	// TCP admin (Telnet)
				else if (ModeDuServeurR == "ECH")
					Type_Serveur = 5;	// TCP Echo
			}
			else if (ModeDuServeurR == "STD")
			{
			}
			else
			{
				// STanDard (Defaut) : Reception&Envoie des donnees via un buffer publique
				// Si le mode specifie n'existe pas
				journal(selon_langue("[CpcdosC+] Modes disponibles : STD, CCP.", "[CpcdosC+] Avaiable modes : STD, CCP."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
		}
		else
		{
			// Si aucun mode est specifie, par defaut il s'agit de STD
			ModeDuServeurR = "STD";
		}
		int32_t Resultat = 0;

		if (Action == 1)	// Envoyer
		{
			// **** Receptionner les donnees ****

			Resultat = noyau().RESEAU_INSTANCE.ENVOYER_Serveur(DONNEES, static_cast<uint32_t>(Port_du_Serveur), Auth_PID, RetourVAR);
		}
		else if (Action == 2)
		{
			// **** Receptionner les donnees ****

			if (Pos2ATTENDRE > 0 || Pos2WAIT > 0)
				Resultat = noyau().RESEAU_INSTANCE.RECEVOIR_Serveur(static_cast<uint32_t>(Port_du_Serveur), Auth_PID, RetourVAR, true, TempsAttente);
			else
				Resultat = noyau().RESEAU_INSTANCE.RECEVOIR_Serveur(static_cast<uint32_t>(Port_du_Serveur), Auth_PID, RetourVAR, false, 0);
		}
		else if (Action == 3)
		{
			// **** Arreter un serveur ****

			Resultat = noyau().RESEAU_INSTANCE.STOP_Serveur(static_cast<uint32_t>(Port_du_Serveur), Auth_PID, RetourVAR);
		}
		else if (Action == 0)
		{
			// **** Creer un serveur TCP/UDP ****

			if (((Type_Serveur == 1 || Type_Serveur == 3) || Type_Serveur == 4) || Type_Serveur == 5)
			{

				// Creer un serveur TCP
				Resultat = noyau().RESEAU_INSTANCE.Serveur_TCP(static_cast<uint32_t>(Port_du_Serveur), NombreUtilisateur, Auth_PID, Type_Serveur, RetourVAR);
			}
			else if (Type_Serveur == 2 || Type_Serveur == 6)
			{

				// Creer un serveur UDP
				Resultat = noyau().RESEAU_INSTANCE.Serveur_UDP(static_cast<uint32_t>(Port_du_Serveur), NombreUtilisateur, Auth_PID, RetourVAR);
			}
		}
		else	// Aucun
		{
		}

		if (Resultat == noyau()._DOSBOX)	// Mode DOSBOX
		{
			Message_erreur = ERRAVT("AVT_055", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_055:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] AVT_055:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == noyau()._SANS_Reseau)	// Mode sans reseau ( Mode avion )
		{
			Message_erreur = ERRAVT("AVT_072", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_072:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] AVT_072:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -2)	// Erreur config socket
		{
			Message_erreur = ERRAVT("ERR_054", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_054:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network]ERR_054: ", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -3)	// Driver manquant
		{
			Message_erreur = ERRAVT("AVT_023", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_023:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] AVT_023:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -4)	// Erreur binding
		{
			Message_erreur = ERRAVT("ERR_055", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_055:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] ERR_055", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -5)	// Erreur ecoute
		{
			Message_erreur = ERRAVT("ERR_056", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_056:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] ERR_056", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -6)	// Erreur Select()
		{
			Message_erreur = ERRAVT("ERR_057", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_057:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] ERR_057:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -7)	// Erreur ERRPIPE
		{
			Message_erreur = ERRAVT("ERR_058", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_058:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] ERR_058:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -8)	// Erreur DNS (pour client!)
		{
			Message_erreur = ERRAVT("AVT_071", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_071:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] AVT_071:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -9)	// Erreur Memoire
		{
			Message_erreur = ERRAVT("ERR_059", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_059:", Message_erreur, ". Impossible de demarrer le serveur.")
				: texte("[Network] ERR_059:", Message_erreur, ". Unable to starting server."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -10)	// Port introuvable
		{
			Message_erreur = ERRAVT("AVT_068", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_068:", Message_erreur, " (", Port_du_Serveur, ")")
				: texte("[Network] AVT_068:", Message_erreur, " (", Port_du_Serveur, ")"), dbg().Couleur_AVERTISSEMENT, DATE);
		}
		else if (Resultat == -11)	// Port deja existant
		{
			Message_erreur = ERRAVT("ERR_051", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_051:", Message_erreur)
				: texte("[Network] ERR_051:", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
		}
		else if (Resultat == -12)	// Impossible de creer d'AUTRES serveurs
		{
			Message_erreur = ERRAVT("AVT_070", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_070:", Message_erreur)
				: texte("[Network] AVT_070:", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
		}
		else
		{
			if (Action == 0)
			{
				// Serveur cree!
				journal("1", dbg().Couleur_Normal, OBLIGATOIRE, RetourVAR.texte());
			}
		}

	}
}

// CLIENT/
// Commande pour creer / stopper un client TCP/UDP

void _CCP_CMD__::Cmd_Client()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" Client/                    Etablie/Stoppe une connexion client a un serveur TCP/UDP");
		Chaine tmp2(" Client/                    Start or stop a TCP/UDP client connection");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer ou stopper un client TCP ou UDP");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples connexion a un serveur tant que client: (TCP par defaut)");
			Mess_Aide += texte(CRLF, "    - Demarrer une connexion (ex:192.168.1.7:1234):");
			Mess_Aide += texte(CRLF, "       Client/ 192.168.1.7:1234");
			Mess_Aide += texte(CRLF, "       (Cette commande renvoit un numero de TID --> A garder!!)");
			Mess_Aide += texte(CRLF, "    - Arreter la connexion (Exemple de TID 2803):");
			Mess_Aide += texte(CRLF, "       client/ /stop:2803");
			Mess_Aide += texte(CRLF, "    - Envoyer un message a un serveur (Exemple de TID 2803):");
			Mess_Aide += texte(CRLF, "       Client/ /Envoyer:2803 Bonjour serveur!");
			Mess_Aide += texte(CRLF, "    - Recevoir un message (Exemple de TID 2803):");
			Mess_Aide += texte(CRLF, "       Client/ /Recevoir:2803");
			Mess_Aide += texte(CRLF, "       ( Si le serveur a ferme la connexion, vous receverez '#DECO')");
			Mess_Aide += texte(CRLF, "    - Configurer fichier tempon pour creation d'un fichier binaire");
			Mess_Aide += texte(CRLF, "       client/ /envoyer:2803 #CFG_TMPFILE TEMP/NET/Fichier.ZIP");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Remarque: Vous pouvez stocker le numero de TID du client directement");
			Mess_Aide += texte(CRLF, "           dans une variable ex:");
			Mess_Aide += texte(CRLF, "            @#MyTIDNumber Client/ 192.168.1.7:1234");
			Mess_Aide += texte(CRLF, "            txt/ Votre numero de TID du client est %MyTIDNumber%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : serveur/ , ping/ , telecharger/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to start or stop a TCP server in CPinti");
			Mess_Aide += texte(CRLF, "   You can also start a TCP client connection");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example connection to server as TCP client:");
			Mess_Aide += texte(CRLF, "       Client/ 192.168.1.7:1234");
			Mess_Aide += texte(CRLF, "       (This command return a TID number --> Important!!)");
			Mess_Aide += texte(CRLF, "    - Stop connection  (TID example 2803):");
			Mess_Aide += texte(CRLF, "       client/ /stop:2803");
			Mess_Aide += texte(CRLF, "    - Send a message to server: (Example, TID:2803):");
			Mess_Aide += texte(CRLF, "       Client/ /Send:2803 Hello server!");
			Mess_Aide += texte(CRLF, "    - Receive a message (Exemple, TID:2803):");
			Mess_Aide += texte(CRLF, "       Client/ /Receive:2803");
			Mess_Aide += texte(CRLF, "       (If server has closed connection, you will receive '#DECO')");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Remark: You can redirect the TID number directly on a variable. Ex:");
			Mess_Aide += texte(CRLF, "            @#MyTIDNumber SERVER/ /CLIENT 192.168.1.7:1234");
			Mess_Aide += texte(CRLF, "            txt/ You TID number is %MyTIDNumber%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : Server/ , ping/ , download/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	int32_t posCMD2deCLIENT = 0;
	{
		// Numero de port du serveur
		int32_t Port_du_Serveur = 0;
		uint32_t TID_CLIENT = 0;

		// Adresse du serveur
		Chaine Adresse_du_Serveur;

		// 1:TCP , 2:TCP admin , 3:UDP
		int32_t Type_Client = 0;

		// 0:Creer client , 1:Envoyer , 2:Recevoir , 3:STOP
		int32_t Action = 0;
		// Donnees recu ou a envoyer
		Chaine DONNEES;

		// Arguments checker
		int32_t Pos2pTcp = 0;
		int32_t Pos2pUdp = 0;

		int32_t Pos2PStop = 0;
		int32_t Pos2PEnvoyer = 0;
		int32_t Pos2PSend = 0;
		int32_t Pos2PRecevoir = 0;
		int32_t Pos2PReceive = 0;

		int32_t Pos2ATTENDRE = 0;
		int32_t Pos2WAIT = 0;
		int32_t TempsAttente = 0;

		// IF Len(Param) < 4 then Goto SERVEUR_ParamDispo

		// Creation d'un client TCP/UDP
		Pos2pTcp = Param.majuscules().cherche("/TCP:");
		Pos2pUdp = Param.majuscules().cherche("/UDP:");

		// Discuter avec le buffer
		Pos2PEnvoyer = Param.majuscules().cherche("/ENVOYER:");	// Envoyer
		Pos2PSend = Param.majuscules().cherche("/SEND:");	// Envoyer
		Pos2PRecevoir = Param.majuscules().cherche("/RECEVOIR:");	// Receptionner
		Pos2PReceive = Param.majuscules().cherche("/RECEIVE:");	// Receptionner

		Pos2ATTENDRE = Param.majuscules().cherche("/ATTENDRE");	// Attendre la reception
		Pos2WAIT = Param.majuscules().cherche("/WAIT");	// Attendre la reception

		// Arreter un client
		Pos2PStop = Param.majuscules().cherche("/STOP:");

		posCMD2deCLIENT = Param.majuscules().cherche("CLIENT/");
		if (posCMD2deCLIENT < 1)
			posCMD2deCLIENT = Param.majuscules().cherche("CLIENT/");

		// Verifier si les parametres ne sont pas suivit via une autre instance de 'CLIENT/
		if (posCMD2deCLIENT > 0)
		{

			if (Pos2PEnvoyer >= posCMD2deCLIENT + 8)
				Pos2PEnvoyer = 0;
			if (Pos2PSend >= posCMD2deCLIENT + 5)
				Pos2PSend = 0;
			if (Pos2PRecevoir >= posCMD2deCLIENT + 9)
				Pos2PRecevoir = 0;
			if (Pos2PReceive >= posCMD2deCLIENT + 8)
				Pos2PReceive = 0;
			if (Pos2pTcp >= posCMD2deCLIENT + 4)
				Pos2pTcp = 0;
			if (Pos2pUdp >= posCMD2deCLIENT + 4)
				Pos2pUdp = 0;
			if (Pos2PStop >= posCMD2deCLIENT + 5)
				Pos2PStop = 0;
			if (Pos2ATTENDRE >= posCMD2deCLIENT + 8)
				Pos2ATTENDRE = 0;
			if (Pos2WAIT >= posCMD2deCLIENT + 8)
				Pos2WAIT = 0;
		}

		// ==== Protocole   T C P ==== (CLIENT/ /TCP:[NoPort])
		// Envoyer des donnees
		if (Pos2PEnvoyer > 0)	// (client/ /ENVOYER:[NoPort] Blablablabla..)
		{
			Action = 1;	// Envoyer

			// Position de l'espace entre le NoPort et les donnees
			int32_t PosEspace = Param.cherche(" ", Pos2PEnvoyer);

			// Recuperer le port du client
			TID_CLIENT = arrondi_u(Param.milieu(Pos2PEnvoyer + 9, PosEspace - (Pos2PEnvoyer + 9)).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());

			// Recuperer les donnees a envoyer
			DONNEES = Param.milieu(PosEspace + 1);
		}
		else if (Pos2PSend > 0)	// (client/ /SEND:[NoPort] Blablablabla..)
		{
			Action = 1;	// Send

			// Position de l'espace entre le NoPort et les donnees
			int32_t PosEspace = Param.cherche(" ", Pos2PSend);

			// Recuperer le port du client
			TID_CLIENT = arrondi_u(Param.milieu(Pos2PSend + 6, PosEspace - (Pos2PSend + 6)).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());

			// Recuperer les donnees a envoyer
			DONNEES = Param.milieu(PosEspace + 1);
		}
		else if (Pos2PRecevoir > 0)	// (client/ /RECEVOIR:[NoPort])
		{
			// Recevoir des donnees
			Action = 2;	// Recevoir

			// Recuperer le port du client
			TID_CLIENT = arrondi_u(Param.milieu(Pos2PRecevoir + 10).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());

			if (Pos2ATTENDRE > 0)
				TempsAttente = arrondi(Param.milieu(Pos2ATTENDRE + 10).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());
			else if (Pos2WAIT > 0)
				TempsAttente = arrondi(Param.milieu(Pos2WAIT + 5).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());

			// Si le temps est inferieur ou egale a zero, pas de pause
			if (TempsAttente <= 0)
				TempsAttente = 0;
		}
		else if (Pos2PReceive > 0)	// (client/ /RECEIVE:[NoPort])
		{
			Action = 2;	// Recevoir

			// Recuperer le port du client
			TID_CLIENT = arrondi_u(Param.milieu(Pos2PReceive + 9).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());

			if (Pos2ATTENDRE > 0)
				TempsAttente = arrondi(Param.milieu(Pos2ATTENDRE + 10).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());
			else if (Pos2WAIT > 0)
				TempsAttente = arrondi(Param.milieu(Pos2WAIT + 5).sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').valeur());

			// Si le temps est inferieur ou egale a zero, pas de pause
			if (TempsAttente <= 0)
				TempsAttente = 0;
		}
		else if (Pos2pTcp > 0)	// TCP
		{
			Type_Client = 1;
			Action = 0;	// creer

			int32_t Pos2points = Param.cherche(":", Pos2pTcp + 5);

			// Verifier si l'utilisateur a specifie un numero de port. Sinon c'est 80 par defaut.
			if (Pos2points > 0)
			{
				// Recuperer l'adresse IP/Nom du client
				Adresse_du_Serveur = Param.milieu(Pos2pTcp + 5, Pos2points - (Pos2pTcp + 5)).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();

				// Recuperer le port du client
				Port_du_Serveur = arrondi(Param.milieu(Pos2points + 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());
			}
			else
			{
				// Aucun numero de port specifie, on lui indique 80 par defaut (WEB/HTTP)
				Port_du_Serveur = 80;

				// Recuperer l'adresse IP/Nom du client
				Adresse_du_Serveur = Param.milieu(Pos2pTcp + 5).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();
			}
		}
		else if (Pos2pUdp > 0)	// UDP (client/ /UDP:[NoPort])
		{
			// ==== Protocole   U D P ====
			Type_Client = 3;
			Action = 0;	// creer

			int32_t Pos2points = Param.cherche(":", Pos2pUdp + 5);

			// Verifier si l'utilisateur a specifie un numero de port. Sinon c'est 80 par defaut.
			if (Pos2points > 0)
			{
				// Recuperer l'adresse IP/Nom du client
				Adresse_du_Serveur = Param.milieu(Pos2pUdp + 5, Pos2points - (Pos2pUdp + 5)).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();

				// Recuperer le port du client
				Port_du_Serveur = arrondi(Param.milieu(Pos2points + 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());
			}
			else
			{
				// Aucun numero de port specifie, on lui indique 80 par defaut (WEB/HTTP)
				Port_du_Serveur = 80;

				// Recuperer l'adresse IP/Nom du client
				Adresse_du_Serveur = Param.milieu(Pos2pUdp + 5).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();
			}
		}
		else if (Pos2PStop > 0)	// (client/ /STOP:[NoPort])
		{
			// Arreter le client
			Action = 3;	// arreter

			// Recuperer le TID
			TID_CLIENT = arrondi_u(Param.milieu(Pos2PStop + 6).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().valeur());
		}
		else
		{
			journal(selon_langue("[CpcdosC+] Parametres disponibles : /TCP:[Adresse IP:port], /UDP:[Adresse IP:port] , /ENVOYER:[No TID] Donnees, /RECEVOIR:[No TID], /STOP:[No TID] ", "[CpcdosC+] Avaiable Parameters : /TCP:[IP address:port], /UDP:[IP address:port] , /SEND:[No TID] Data, /RECEIVE:[No TID], /STOP:[No TID]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		int32_t Resultat = 0;

		if (Action == 1)	// Envoyer
		{
			// **** Envoyer les donnees ****

			Resultat = noyau().RESEAU_INSTANCE.ENVOYER_Client(DONNEES, static_cast<uint32_t>(Port_du_Serveur), TID_CLIENT, RetourVAR);
		}
		else if (Action == 2)
		{
			// **** Receptionner les donnees ****

			if (Pos2ATTENDRE > 0 || Pos2WAIT > 0)
				Resultat = noyau().RESEAU_INSTANCE.RECEVOIR_Client(static_cast<uint32_t>(Port_du_Serveur), TID_CLIENT, RetourVAR, true, TempsAttente);
			else
				Resultat = noyau().RESEAU_INSTANCE.RECEVOIR_Client(static_cast<uint32_t>(Port_du_Serveur), TID_CLIENT, RetourVAR, false, 0);
		}
		else if (Action == 3)
		{
			// **** Arreter un client ****

			Resultat = noyau().RESEAU_INSTANCE.STOP_Client(Adresse_du_Serveur, static_cast<uint32_t>(Port_du_Serveur), TID_CLIENT, RetourVAR);
		}
		else if (Action == 0)
		{
			// **** Creer un client TCP/UDP ****
			int32_t Resultat_ = 0;

			if (Type_Client == 1 || Type_Client == 2)
			{

				// Creer un client TCP
				Resultat_ = noyau().RESEAU_INSTANCE.Client_TCP(Adresse_du_Serveur, static_cast<uint32_t>(Port_du_Serveur), Auth_PID, RetourVAR);

				if (Resultat_ == 0)
					Resultat_ = -12;
				if (Resultat_ == 1)
					Resultat_ = noyau()._DOSBOX;
				if (Resultat_ == 2)
					Resultat_ = noyau()._SANS_Reseau;

				if (Resultat_ > 1)
				{
					// Afficher le numero de TID
					journal(texte(Resultat_), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
			else if (Type_Client == 3)
			{

				// Creer un client UDP
				Resultat_ = static_cast<int32_t>(noyau().RESEAU_INSTANCE.Client_UDP(Adresse_du_Serveur, static_cast<uint32_t>(Port_du_Serveur), Auth_PID, RetourVAR));

				if (Resultat_ == 0)
					Resultat_ = -12;
				if (Resultat_ == 1)
					Resultat_ = noyau()._DOSBOX;
				if (Resultat_ == 2)
					Resultat_ = noyau()._SANS_Reseau;

				if (Resultat_ > 1)
				{
					// Afficher le numero de TID
					journal(texte(Resultat_), Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
			}
		}
		else	// Aucun
		{
		}

		if (Resultat == noyau()._DOSBOX)	// Mode DOSBOX
		{
			Message_erreur = ERRAVT("AVT_055", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_055:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] AVT_055:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == noyau()._SANS_Reseau)	// Mode sans reseau ( Mode avion )
		{
			Message_erreur = ERRAVT("AVT_072", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_072:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] AVT_072:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -2)	// Erreur config socket
		{
			Message_erreur = ERRAVT("ERR_054", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_054:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] ERR_054:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -3)	// Driver manquant
		{
			Message_erreur = ERRAVT("AVT_023", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_023:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] AVT_023:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -4)	// Erreur binding
		{
			Message_erreur = ERRAVT("ERR_055", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_055:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] ERR_055:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -5)	// Erreur ecoute
		{
			Message_erreur = ERRAVT("ERR_056", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_056:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] ERR_056:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -6)	// Erreur Select()
		{
			Message_erreur = ERRAVT("ERR_057", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_057:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] ERR_057:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -7)	// Erreur ERRPIPE
		{
			Message_erreur = ERRAVT("ERR_058", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_058:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] ERR_058:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -8)	// Erreur DNS (pour client!)
		{
			Message_erreur = ERRAVT("AVT_071", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_071:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] AVT_071:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -9)	// Erreur Memoire
		{
			Message_erreur = ERRAVT("ERR_059", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_059:", Message_erreur, ". Impossible de demarrer le client.")
				: texte("[Network] ERR_059:", Message_erreur, ". Unable to starting client."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		else if (Resultat == -10)	// Port introuvable
		{
			Message_erreur = ERRAVT("AVT_068", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_068:", Message_erreur, " (", Port_du_Serveur, ")")
				: texte("[Network] AVT_068:", Message_erreur, " (", Port_du_Serveur, ")"), dbg().Couleur_AVERTISSEMENT, DATE);
		}
		else if (Resultat == -11)	// Port deja existant
		{
			Message_erreur = ERRAVT("ERR_051", 0);
			journal(en_francais()
				? texte("[Reseau] ERR_051:", Message_erreur)
				: texte("[Network] ERR_051:", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
		}
		else if (Resultat == -12)	// Impossible de creer d'AUTRES serveurs
		{
			Message_erreur = ERRAVT("AVT_070", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_070:", Message_erreur)
				: texte("[Network] AVT_070", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
		}
		else if (Resultat == -13)	// TID introuvable
		{
			Message_erreur = ERRAVT("AVT_069", 0);
			journal(en_francais()
				? texte("[Reseau] AVT_069:", Message_erreur, " (", TID_CLIENT, ")")
				: texte("[Network] AVT_069:", Message_erreur, " (", TID_CLIENT, ")"), dbg().Couleur_VALIDATION, DATE);
		}

		// Fin de l'operation

	}
}
