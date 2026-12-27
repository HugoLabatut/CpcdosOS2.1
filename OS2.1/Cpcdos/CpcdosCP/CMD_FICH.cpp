#include "commande.h"

// Commandes CpcdosC+ : Fichiers et dossiers
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// SUPPRIMER/  DELETE/
// Commande d'effacement de l'ecran

void _CCP_CMD__::Cmd_Supprimer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" supprimer/                 Supprimer un fichier");
		Chaine tmp2(" delete/                    Delete a file");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Supprimer'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de supprimer un fichier d'un support");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Supprimer/ MonDossier/MonFichier.log");
			Mess_Aide += texte(CRLF, "   Supprimer/ ../fichier.txt");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir que cpcdos supporte les deux formats '\\' ou '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : copier/ , deplacer/ , ouvrir/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Delete'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to delete a file from device");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += texte(CRLF, "   Delete/ MyDirectoy/MyFile.log");
			Mess_Aide += texte(CRLF, "   delete/ MyFile.cpc");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Good to know that cpcdos can support path formats '\\' or '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : copy/ , move/ , open/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	{
		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Effacement du fichier '", Param, "'")
				: texte("[CpcdosC+] Deleting file '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		// INFO DU 29/09 : Faire une suppression avec l'option securise (plus lent)
		// INDEPENDANCE DOS --> Creer la fonction de suppression de fichier depuis CPinti Core

		if (!fichier_supprimer(Param.texte()))
		{
			// ERREUR
			journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Message_erreur = ERRAVT("ERR_061", 0);
			journal(texte("[CpcdosC+] ", Message_erreur, ". '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		else
		{
			// OK
			journal("OK", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			journal(en_francais()
				? texte("[CpcdosC+] Fichier '", Param, "' a ete supprime!")
				: texte("[CpcdosC+] The file '", Param, "' has been deleted!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

	}
}

// COPIER/  COPY/
// Commande d'effacement de l'ecran

void _CCP_CMD__::Cmd_Copier()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" copier/                    Copier un fichier dans un dossier");
		Chaine tmp2(" copy/                      Copy a file in a directory");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Copier'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de copier un fichier source dans un dossier");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Parametres disponibles :");
			Mess_Aide += texte(CRLF, "    /Progression:NomDeVariable -> Stocke le pourcentage de la progression en cours");
			Mess_Aide += texte(CRLF, "    /Octets:NomDeVariable -> Stocke le nombre d'octets copie de la progression en cours");
			Mess_Aide += texte(CRLF, "    /OctetsParSec:NomDeVariable -> Stocke le nombre d'octets copie par secondes");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Copier/ MonDossier/MonFichier.log MonAutreDossier/MonFichier.log");
			Mess_Aide += texte(CRLF, "   Copier/ fichier.txt, MonDossier");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Vous pouvez recuperer le pourcentage de la progression depuis un autre thread");
			Mess_Aide += texte(CRLF, "   via une variable de niveau 5 :");
			Mess_Aide += texte(CRLF, "    Copier/ Source.txt, Destination.txt /Progression:MaVariable");
			Mess_Aide += texte(CRLF, "      --> Et durant la copie, la variable %MaVariable% contient la progression en % de la copie");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Meme chose pour le nombre d'octets copie :");
			Mess_Aide += texte(CRLF, "    Copier/ Source.txt, Destination.txt /Octets:MaVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Le nombre d'octets par secondes :");
			Mess_Aide += texte(CRLF, "    Copier/ Source.txt, Destination.txt /OctetsParSec:MaVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Ou les 2 ou 3 parametres en meme temps aussi !");
			Mess_Aide += texte(CRLF, "    Copier/ Source.txt, Destination.txt /Pogresson:Var1 /octets:Var2 /OctetsParSec:Var3");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir que cpcdos supporte les deux formats '\\' ou '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : supprimer/ , deplacer/ , ouvrir/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'copy'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to copy a source file");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Avaiable parameters :");
			Mess_Aide += texte(CRLF, "    /Progression:VariableName -> Put actual pourcentage during copy");
			Mess_Aide += texte(CRLF, "    /Bytes:VariableName -> Put bytes number during copy");
			Mess_Aide += texte(CRLF, "    /BytesBySec:VariableName -> Put number of byte copied by secondes");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += texte(CRLF, "   Copy/ MyDirectory/MyFile.log MyOtherDirectory/MyFile.log");
			Mess_Aide += texte(CRLF, "   Copy/ File.txt, MyDirectory");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  You can get pourcentage during copy from another thread with level 5 variable :");
			Mess_Aide += texte(CRLF, "    Copy/ Source.txt, Destination.txt /Progression:MyVariable");
			Mess_Aide += texte(CRLF, "      --> And during copy, variable %MyVariable% content the % of the copy");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Same thing with bytes :");
			Mess_Aide += texte(CRLF, "    Copy/ Source.txt, Destination.txt /Bytes:MyVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Count of byte by seconds :");
			Mess_Aide += texte(CRLF, "    Copy/ Source.txt, Destination.txt /BytesBySec:MyVariable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Or more parameters in same time!");
			Mess_Aide += texte(CRLF, "    Copy/ Source.txt, Destination.txt /Progression:Var1 /Bytes:Var2 /BytesBySec:Var3");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Good to know that cpcdos can support path formats '\\' or '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : delete/ , move/ , open/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		bool Resultat = false;

		int32_t PosOctets = 0;
		int32_t PosBytes = 0;

		int32_t PosOctetsParSec = 0;
		int32_t PosBytesBySec = 0;

		int32_t Priorite_copie = 0;

		Chaine Source;
		Chaine Destination;

		Chaine Var_Progression;
		Chaine Var_Octets;
		Chaine Var_OctetsParSec;
		Chaine Var_Annuler;
		bool GUI_CopyMonitor = false;
		bool Console_CopyMonitor = false;
		bool Internal_CopyWorker = false;
		Chaine Token_InternalCopyWorker(" /INTERNALCOPYWORKER");
		Chaine Console_ResultVar("CPC_SYS.IO.COPY_CUI.RESULT");
		Chaine Console_DoneVar("CPC_SYS.IO.COPY_CUI.DONE");
		Chaine Console_CancelVar("CPC_SYS.IO.COPY_CUI.CANCEL");

		int32_t PosProgress = Param.majuscules().cherche(" /PROGRESSION:");
		int32_t PosInternalCopyWorker = Param.majuscules().cherche(Token_InternalCopyWorker);
		if (PosInternalCopyWorker > 0)
		{
			Internal_CopyWorker = true;
			Param += " ";
			Param = texte(Param.milieu(1, PosInternalCopyWorker - 1), " ", Param.milieu(texte(Param, " ").cherche(" ", PosInternalCopyWorker + Token_InternalCopyWorker.longueur()) + 1));
		}

		PosProgress = Param.majuscules().cherche(" /PROGRESSION:");

		if (Param.cherche(",") <= 0)
		{
			journal(en_francais()
				? texte("[CpcdosC+] Pour cette version vous devez separer les arguments par une virgule ',' ", CRLF, "Exemple: COPIER/ FichierA, FichierB")
				: texte("[CpcdosC+] For this version, you must separate arguments by a comma ','", CRLF, "Examble: COPY/ FileA, FileB"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			return;
		}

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

		// ==== MAX ===
		if (Param.majuscules().cherche(" /PRIORITE:MAX") > 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITE:MAX") - 1);
			Priorite_copie = 3;
		}

		if (Param.majuscules().cherche(" /PRIORITY:MAX") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITY:MAX") - 1);
			Priorite_copie = 3;
		}

		// ==== STANDARD ===
		if (Param.majuscules().cherche(" /PRIORITY:STD") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITY:STD") - 1);
			Priorite_copie = 2;
		}

		if (Param.majuscules().cherche(" /PRIORITE:STD") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITE:STD") - 1);
			Priorite_copie = 2;
		}

		// ==== MINIMAL ====
		if (Param.majuscules().cherche(" /PRIORITY:MIN") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITY:MIN") - 1);
			Priorite_copie = 1;
		}

		if (Param.majuscules().cherche(" /PRIORITE:MIN") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITE:MIN") - 1);
			Priorite_copie = 1;
		}

		// ==== AUTOMATISEE SELON LE CPU ===
		if (Param.majuscules().cherche(" /PRIORITY:AUTO") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITY:AUTO") - 1);
			Priorite_copie = 0;
		}

		if (Param.majuscules().cherche(" /PRIORITE:AUTO") != 0)
		{
			Param = Param.milieu(Param.majuscules().cherche(" /PRIORITE:AUTO") - 1);
			Priorite_copie = 0;
		}

		Param = Param.sans_espaces_droite();

		if (Param.cherche(",") <= 0)
		{
			journal(en_francais()
				? texte("[CpcdosC+] Pour cette version vous devez separer les arguments par une virgule ',' ", CRLF, "Exemple: COPIER/ FichierA, FichierB")
				: texte("[CpcdosC+] For this version, you must separate arguments by a comma ','", CRLF, "Examble: COPY/ FileA, FileB"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			return;
		}

		Source = Param.milieu(1, Param.cherche(",") - 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');
		Destination = Param.milieu(Param.cherche(",") + 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');

		// Corriger les retours chariot parasites dans les chemins de fichiers
		Source = Source.sans_fin_de_ligne();
		Destination = Destination.sans_fin_de_ligne();

		if (sci().GUI_Exec && sci().GUI_Mode)
		{
			GUI_CopyMonitor = true;
			if (Var_Progression.vide())
				Var_Progression = "CPC_SYS.IO.COPY_GUI.PCT";
			if (Var_Octets.vide())
				Var_Octets = "CPC_SYS.IO.COPY_GUI.BYTES";
			if (Var_OctetsParSec.vide())
				Var_OctetsParSec = "CPC_SYS.IO.COPY_GUI.SPEED";
			Var_Annuler = "CPC_SYS.IO.COPY_GUI.CANCEL";

			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.PCT = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.BYTES = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.SPEED = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.CANCEL = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.DONE = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.RESULT = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ CPC_SYS.IO.COPY_GUI.SRC = " "\"", Source, "\""), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ CPC_SYS.IO.COPY_GUI.DST = " "\"", Destination, "\""), _CLE_, 3, 0, "");

			ccp().CpcdosCP_SHELL("CMD/ /THREAD[STD] EXE/ & %CPC.REP.KRNL%/CONFIG/ENV_GUI/COPY.CPC", _CLE_, 3, 0, "");
			// Laisser le thread GUI demarrer et s'initialiser avant de lancer la copie
			dormir(150);
			ceder(0);
		}
		else if (Internal_CopyWorker)
		{
			if (Var_Progression.vide())
				Var_Progression = "CPC_SYS.IO.COPY_CUI.PCT";
			if (Var_Octets.vide())
				Var_Octets = "CPC_SYS.IO.COPY_CUI.BYTES";
			if (Var_OctetsParSec.vide())
				Var_OctetsParSec = "CPC_SYS.IO.COPY_CUI.SPEED";
			Var_Annuler = Console_CancelVar;
		}
		else if (Affichage > 0)
		{
			Console_CopyMonitor = true;
			if (Var_Progression.vide())
				Var_Progression = "CPC_SYS.IO.COPY_CUI.PCT";
			if (Var_Octets.vide())
				Var_Octets = "CPC_SYS.IO.COPY_CUI.BYTES";
			if (Var_OctetsParSec.vide())
				Var_OctetsParSec = "CPC_SYS.IO.COPY_CUI.SPEED";
			Var_Annuler = Console_CancelVar;
		}

		if (!Internal_CopyWorker)
		{
			if (!Var_Progression.vide())
			{
				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Copie du fichier '", Source, "' a '", Destination, "' (Priorite:", Priorite_copie, ") ...")
						: texte("[CpcdosC+] File copy '", Source, "' a '", Destination, "' (Priority:", Priorite_copie, ")  ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			}
			else
			{
				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Copie du fichier '", Source, "' a '", Destination, "' avec ", Var_Progression, " comme indicateur (Priorite:", Priorite_copie, ") ...")
						: texte("[CpcdosC+] File copy '", Source, "' a '", Destination, "' with ", Var_Progression, " like indicator (Priority:", Priorite_copie, ") ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			}
		}

		if (Console_CopyMonitor)
		{
			Chaine Console_Commande;
			uint32_t Console_TotalOctets = noyau().Taille_Fichier(Chaine(Source));
			int32_t Console_Progression = 0;
			uint32_t Console_Octets = 0;
			uint32_t Console_Vitesse = 0;
			int32_t Console_PrecedentPourcent = -1;
			uint32_t Console_PrecedentOctets = 0;
			uint32_t Console_PrecedentVitesse = 0;
			int32_t Console_AttenteTicks = 0;
			Chaine Console_Barre;
			Chaine Console_Texte;
			Chaine Console_TailleTexte;
			Chaine Console_TailleTotaleTexte;
			Chaine Console_VitesseTexte;
			int32_t Console_BarreMax = 32;
			int32_t Console_BarreRemplie = 0;

			ccp().CpcdosCP_SHELL(texte("SET/ ", Var_Progression, " = 0"), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ ", Var_Octets, " = 0"), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ ", Var_OctetsParSec, " = 0"), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ ", Console_CancelVar, " = 0"), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ ", Console_ResultVar, " = 0"), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ ", Console_DoneVar, " = 0"), _CLE_, 3, 0, "");

			// Commande worker volontairement courte: les variables de suivi sont forcees cote worker.
			Console_Commande = texte("CMD/ /THREAD[STD] COPY/ ", Source, ", ", Destination, " /INTERNALCOPYWORKER");
			// Ne pas injecter /PRIORITE:* ici: le parseur copy/ interne peut perdre la virgule source,destination.

			ccp().CpcdosCP_SHELL(Chaine(Console_Commande), _CLE_, 3, 0, "");

			while (ccp().CCP_Lire_Variable(Console_DoneVar, 3, _CLE_).valeur() == 0)
			{
				Console_Progression = arrondi(ccp().CCP_Lire_Variable(Var_Progression, 3, _CLE_).valeur());
				Console_Octets = arrondi_u(ccp().CCP_Lire_Variable(Var_Octets, 3, _CLE_).valeur());
				Console_Vitesse = arrondi_u(ccp().CCP_Lire_Variable(Var_OctetsParSec, 3, _CLE_).valeur());

				if ((Console_Progression != Console_PrecedentPourcent || Console_Octets != Console_PrecedentOctets) || Console_Vitesse != Console_PrecedentVitesse)
				{
					Console_AttenteTicks = 0;
					Console_PrecedentPourcent = Console_Progression;
					Console_PrecedentOctets = Console_Octets;
					Console_PrecedentVitesse = Console_Vitesse;

					Console_BarreRemplie = arrondi(static_cast<double>(Console_Progression * Console_BarreMax) / 100);
					if (Console_BarreRemplie < 0)
						Console_BarreRemplie = 0;
					if (Console_BarreRemplie > Console_BarreMax)
						Console_BarreRemplie = Console_BarreMax;

					if (Console_BarreRemplie >= Console_BarreMax)
						Console_Barre = repeter(Console_BarreMax, '#');
					else if (Console_BarreRemplie > 0)
						Console_Barre = texte(repeter(Console_BarreRemplie, '#'), ">", repeter(Console_BarreMax - Console_BarreRemplie - 1, '-'));
					else
						Console_Barre = texte(">", repeter(Console_BarreMax - 1, '-'));

					if (Console_Octets < noyau()._KILO_OCTETS)
						Console_TailleTexte = texte(Console_Octets, " B");
					else if (Console_Octets < noyau()._MEGA_OCTETS)
						Console_TailleTexte = texte(arrondi(Console_Octets / noyau()._KILO_OCTETS), " KB");
					else if (Console_Octets < noyau()._GIGA_OCTETS)
						Console_TailleTexte = texte(arrondi(Console_Octets / noyau()._MEGA_OCTETS), " MB");
					else
						Console_TailleTexte = texte(arrondi(Console_Octets / noyau()._GIGA_OCTETS), " GB");

					if (Console_TotalOctets < noyau()._KILO_OCTETS)
						Console_TailleTotaleTexte = texte(Console_TotalOctets, " B");
					else if (Console_TotalOctets < noyau()._MEGA_OCTETS)
						Console_TailleTotaleTexte = texte(arrondi(Console_TotalOctets / noyau()._KILO_OCTETS), " KB");
					else if (Console_TotalOctets < noyau()._GIGA_OCTETS)
						Console_TailleTotaleTexte = texte(arrondi(Console_TotalOctets / noyau()._MEGA_OCTETS), " MB");
					else
						Console_TailleTotaleTexte = texte(arrondi(Console_TotalOctets / noyau()._GIGA_OCTETS), " GB");

					if (Console_Vitesse < noyau()._KILO_OCTETS)
						Console_VitesseTexte = texte(Console_Vitesse, " B/s");
					else if (Console_Vitesse < noyau()._MEGA_OCTETS)
						Console_VitesseTexte = texte(arrondi(Console_Vitesse / noyau()._KILO_OCTETS), " KB/s");
					else if (Console_Vitesse < noyau()._GIGA_OCTETS)
						Console_VitesseTexte = texte(arrondi(Console_Vitesse / noyau()._MEGA_OCTETS), " MB/s");
					else
						Console_VitesseTexte = texte(arrondi(Console_Vitesse / noyau()._GIGA_OCTETS), " GB/s");

					Console_Texte = texte("[COPY] [", Console_Barre, "] ", Console_Progression, "% - ", Console_TailleTexte, "/", Console_TailleTotaleTexte, " - ", Console_VitesseTexte, "      ");
					journal(Console_Texte, Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CR, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
				{
					Console_AttenteTicks++;
					if (Console_AttenteTicks > 400)
						break;
				}

				dormir(25);
				ceder(0);
			}

			journal("", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			if (ccp().CCP_Lire_Variable(Console_DoneVar, 3, _CLE_).valeur() == 0)
			{
				journal(selon_langue("[CpcdosC+] Worker copy console indisponible, bascule en copie directe...", "[CpcdosC+] Console copy worker unavailable, switching to direct copy..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				Resultat = noyau().Copier_Fichier(Chaine(Source), Chaine(Destination), Priorite_copie, Chaine(Var_Progression), Chaine(Var_Octets), Chaine(Var_OctetsParSec), Chaine(Var_Annuler), _CLE_);
			}
			else
				Resultat = ccp().CCP_Lire_Variable(Console_ResultVar, 3, _CLE_).valeur() == 1;
		}
		else
			Resultat = noyau().Copier_Fichier(Chaine(Source), Chaine(Destination), Priorite_copie, Chaine(Var_Progression), Chaine(Var_Octets), Chaine(Var_OctetsParSec), Chaine(Var_Annuler), _CLE_);	// Utilisation Temporaire du CRT0 FreeBasic --> DOS
		if (GUI_CopyMonitor)
		{
			if (Resultat)
				ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.RESULT = 1", _CLE_, 3, 0, "");
			else
				ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.RESULT = 0", _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL("SET/ CPC_SYS.IO.COPY_GUI.DONE = 1", _CLE_, 3, 0, "");
		}
		else if (Internal_CopyWorker)
		{
			if (Resultat)
				ccp().CpcdosCP_SHELL(texte("SET/ ", Console_ResultVar, " = 1"), _CLE_, 3, 0, "");
			else
				ccp().CpcdosCP_SHELL(texte("SET/ ", Console_ResultVar, " = 0"), _CLE_, 3, 0, "");
			ccp().CpcdosCP_SHELL(texte("SET/ ", Console_DoneVar, " = 1"), _CLE_, 3, 0, "");
		}

		if (!Resultat && !Internal_CopyWorker)
		{
			// ERREUR
			journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Message_erreur = ERRAVT("ERR_062", 0);
			journal(texte("[CpcdosC+] ", Message_erreur, ". '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		else if (!Internal_CopyWorker)
		{
			// OK
			journal("OK", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			journal(en_francais()
				? texte("[CpcdosC+] Fichier '", Param, "' a ete copie!")
				: texte("[CpcdosC+] The file '", Param, "' has been copied!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

	}
}

// RENOMMER/  RENAME/
// Commande de renommage

void _CCP_CMD__::Cmd_Renommer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" renommer/                  Renommer un fichier ou un dossier");
		Chaine tmp2(" rename/                    Rename a file or a directory");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'Renommer'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de renommer un fichier source ou un dossier");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Renommer/ MonDossier/MonFichier.log, NouveauNom.txt");
			Mess_Aide += texte(CRLF, "   Renommer/ dossier/dossier2, MonDossier");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Non disponible pour les dossiers pour cette version");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir que cpcdos supporte les deux formats '\\' ou '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : supprimer/ , deplacer/ , ouvrir/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Rename'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to rename a source file or directory");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += texte(CRLF, "   Rename/ MyDirectory/MyFile.log MyNewFile.txt");
			Mess_Aide += texte(CRLF, "   Rename/ Folder, NewFolder");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  !! Not avaiable for folder for this version !!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Good to know that cpcdos can support path formats '\\' or '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : delete/ , move/ , open/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	{
		bool Resultat = false;

		Chaine Source;
		Chaine Destination;

		Param = Param.sans_espaces_droite();

		if (Param.cherche(",") <= 0)
		{
			journal(en_francais()
				? texte("[CpcdosC+] Pour cette version vous devez separer les arguments par une virgule ',' ", CRLF, "Exemple: COPIER/ FichierA, FichierB")
				: texte("[CpcdosC+] For this version, you must separate arguments by a comma ','", CRLF, "Examble: COPY/ FileA, FileB"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });

			return;
		}

		Source = Param.milieu(1, Param.cherche(",") - 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');
		Destination = Param.milieu(Param.cherche(",") + 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Renommage du fichier '", Source, "' a '", Destination, "' ...")
				: texte("[CpcdosC+] File renaming '", Source, "' to '", Destination, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		Resultat = noyau().Renommer_Fichier(Chaine(Source), Chaine(Destination));	// Utilisation Temporaire du CRT0 FreeBasic --> DOS

		if (!Resultat)
		{
			// ERREUR
			journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Message_erreur = ERRAVT("ERR_062", 0);
			journal(texte("[CpcdosC+] ", Message_erreur, ". '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		else
		{
			// OK
			journal("OK", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			journal(en_francais()
				? texte("[CpcdosC+] Fichier '", Param, "' a ete renomme!")
				: texte("[CpcdosC+] The file '", Param, "' has been renamed!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

	}
}

// DOSSIER/  FOLDER/
// Commande de creation dossier

void _CCP_CMD__::Cmd_Dossier()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" dossier/                   Creer un repertoire");
		Chaine tmp2(" folder/                    Create a folder");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'dossier'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer un repertoire de maniere complete");
			Mess_Aide += texte(CRLF, "    par exemple si vous voulez creer le dossier A, puis le dossier B");
			Mess_Aide += texte(CRLF, "    dans A puis le dossier C dans B, vous pouvez tout specifier en 1 ligne");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples");
			Mess_Aide += texte(CRLF, "   Creer un simple repertoire dans le dossier relatif :");
			Mess_Aide += texte(CRLF, "    dossier/ MonRepertoire");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Creer le repertoire MonDossier1 puis MonDossier2 puis MonDossier3 :");
			Mess_Aide += texte(CRLF, "   Dossier/ MonDossier1/MonDossier2/MonDossier3");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir que cpcdos supporte les deux formats '\\' ou '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : supprimer/ , deplacer/ , ouvrir/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Rename'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create a new 'complete' directory");
			Mess_Aide += texte(CRLF, "    By example, if you want to create A folder, B folder in A and");
			Mess_Aide += texte(CRLF, "    C folder in B, vous can do this with 1 code line");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Examples");
			Mess_Aide += texte(CRLF, "   Create relative directory:");
			Mess_Aide += texte(CRLF, "    dossier/ MonRepertoire");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Create MyFolter1, myfolder2 and Myfolder3");
			Mess_Aide += texte(CRLF, "   Dossier/ MyFolder1/myfolder2/Myfolder3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Good to know that cpcdos can support path formats '\\' or '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : delete/ , move/ , open/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	{
		Param = Param.sans_espaces_droite();

		bool Resultat = false;
		Chaine Source = Param.sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();

		Source = systeme().check_NomAutorise(Chaine(Source), true, true, false);

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Creation du repertoire '", Source, "' ...")
				: texte("[CpcdosC+] Creating directory '", Source, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		Resultat = systeme().creer_Repertoire(Chaine(Source), "") != 0;

		if (!Resultat)
		{
			// ERREUR
			journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Message_erreur = ERRAVT("ERR_062", 0);
			journal(texte("[CpcdosC+] ", Message_erreur, ". '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		else
		{
			// OK
			journal("OK", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			journal(en_francais()
				? texte("[CpcdosC+] Le dossier '", Param, "' a ete cree!")
				: texte("[CpcdosC+] The folder '", Param, "' has been created!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

	}
}

// REP/  DIR/
// Commande de listage repertoire

void _CCP_CMD__::Cmd_Rep()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" rep/                       Lister le contenu d'un repertoire");
		Chaine tmp2(" dir/                       List directory content");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'rep'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de lister le contenu d'un repertoire");
			Mess_Aide += texte(CRLF, "    Vous pouvez lister les dossier et fichiers presents");
			Mess_Aide += texte(CRLF, "     ainsi que leur attributs.");
			Mess_Aide += texte(CRLF, "    Vous pouvez utiliser les filtres . et *");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Lister le repertoire courant :");
			Mess_Aide += texte(CRLF, "     rep/    ou    rep/ .     ou    rep/ .\\");	// "
			Mess_Aide += texte(CRLF, "   Lister le contenu d'un autre repertoire :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier1/MonDossier2");
			Mess_Aide += texte(CRLF, "   Lister les fichier avec l'extension .CPC :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier1/*.cpc");
			Mess_Aide += texte(CRLF, "   Lister les fichier qui contient 'f' :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier1/*f*.*");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Stocker la liste des fichiers/dossiers dans un tableau indexe :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier/ /L:MaVariable");
			Mess_Aide += texte(CRLF, "     --> La Liste des Fichiers ET Dossiers sont stockes dans le tableau %MaVariable()%");
			Mess_Aide += texte(CRLF, "     --> La commande retourne le nombre d'elements indexes est retourne");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Stocker la liste des Fichiers dans un tableau indexe :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier/ /F:MaVariable");
			Mess_Aide += texte(CRLF, "     --> La Liste des Fichiers sont stockes dans le tableau %MaVariable()%");
			Mess_Aide += texte(CRLF, "     --> La commande retourne le nombre d'elements indexes est retourne");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Stocker la liste des Dossiers dans un tableau indexe :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier/ /D:MaVariable");
			Mess_Aide += texte(CRLF, "     --> La Liste des Dossiers sont stockes dans le tableau %MaVariable()%");
			Mess_Aide += texte(CRLF, "     --> La commande retourne le nombre d'elements indexes est retourne");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Stocker la liste des attributs dans un tableau indexe :");
			Mess_Aide += texte(CRLF, "     Rep/ MonDossier/ /A:MaVariable");
			Mess_Aide += texte(CRLF, "     --> La Liste des attributs sont stockes dans le tableau %MaVariable()%");
			Mess_Aide += texte(CRLF, "     --> La commande retourne le nombre d'elements indexes est retourne");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Si vous voulez des informations breves, utilisez /B :");
			Mess_Aide += texte(CRLF, "     Rep/ MonRepertoire /B     or    Rep/ /B MonRepertoire");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir que cpcdos supporte les deux formats '\\' ou '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : supprimer/ , deplacer/ , ouvrir/ , dossier/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'dir'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to list the directory content");
			Mess_Aide += texte(CRLF, "    You can list files, folders and attributes");
			Mess_Aide += texte(CRLF, "    You can also use filters . and *");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  List the current directory");
			Mess_Aide += texte(CRLF, "    dir/ .   or   dir/ .\\");	// "
			Mess_Aide += texte(CRLF, "  List the content of another directory");
			Mess_Aide += texte(CRLF, "    dir/ MyFolder1/MyFolder2");
			Mess_Aide += texte(CRLF, "  List files with .CPC extention:");
			Mess_Aide += texte(CRLF, "    Rep/ MonDossier1/*.cpc");
			Mess_Aide += texte(CRLF, "  List files with 'f' in file name :");
			Mess_Aide += texte(CRLF, "    Rep/ MonDossier1/*f*.*");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Store Files/Directory in indexed array :");
			Mess_Aide += texte(CRLF, "     Dir/ MyFolder/ /L:MyVariable");
			Mess_Aide += texte(CRLF, "     --> The Files AND Directory list are stored in %MyVariable()% array");
			Mess_Aide += texte(CRLF, "     --> This command return the number of indexed elements");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Store Files in indexed array :");
			Mess_Aide += texte(CRLF, "     Dir/ MyFolder/ /F:MyVariable");
			Mess_Aide += texte(CRLF, "     --> The Files list are stored in %MyVariable()% array");
			Mess_Aide += texte(CRLF, "     --> This command return the number of indexed elements");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Store Directory in indexed array :");
			Mess_Aide += texte(CRLF, "     Dir/ MyFolder/ /D:MyVariable");
			Mess_Aide += texte(CRLF, "     --> The Directory list are stored in %MyVariable()% array");
			Mess_Aide += texte(CRLF, "     --> This command return the number of indexed elements");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Store Attributes in indexed array :");
			Mess_Aide += texte(CRLF, "     Dir/ MyFolder/ /A:MyVariable");
			Mess_Aide += texte(CRLF, "     --> The Attributes list are stored in %MyVariable()% array");
			Mess_Aide += texte(CRLF, "     --> This command return the number of indexed elements");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   If you want brief information, you can use /B :");
			Mess_Aide += texte(CRLF, "     Dir/ MyFolder /B     or    Dir/ /B MyFolder");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Good to know that cpcdos can support path formats '\\' or '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : delete/ , move/ , open/ , folder/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Param = Param.sans_espaces_droite();

		bool Affichage_Breve = false;
		Chaine Source;
		Chaine CPY_Source;

		Chaine SourceRecherche;
		Chaine Source_exe_path;

		if (Param.majuscules().cherche("/B") > 0)
		{
			// Enlever l'argument
			Param = texte(Param.milieu(1, Param.majuscules().cherche("/B") - 1), Param.milieu(Param.majuscules().cherche("/B") + 3));

			Affichage_Breve = true;
		}

		if (Param.majuscules().cherche("/L:") > 0)
		{
			// Lister les Fichier/Dossiers dans un tableau CpcdosC+
			Chaine NomVariable = Param.milieu(Param.majuscules().cherche("/L:") + 3).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
			Param = Param.milieu(1, Param.majuscules().cherche("/L:") - 1);
		}
		else if (Param.majuscules().cherche("/F:") > 0)
		{
			// Lister les Fichier dans un tableau CpcdosC+
			Chaine NomVariable = Param.milieu(Param.majuscules().cherche("/F:") + 3).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
			Param = Param.milieu(1, Param.majuscules().cherche("/F:") - 1);
		}
		else if (Param.majuscules().cherche("/D:") > 0)
		{
			// Lister les Dossiers dans un tableau CpcdosC+
			Chaine NomVariable = Param.milieu(Param.majuscules().cherche("/D:") + 3).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
			Param = Param.milieu(1, Param.majuscules().cherche("/D:") - 1);
		}
		else if (Param.majuscules().cherche("/A:") > 0)
		{
			// Lister les Attributs dans un tableau CpcdosC+
			Chaine NomVariable = Param.milieu(Param.majuscules().cherche("/A:") + 3).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
			Param = Param.milieu(1, Param.majuscules().cherche("/A:") - 1);
		}

		Source = Param.sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite();
		CPY_Source = systeme().check_NomAutorise(Chaine(Source), true, true, false);

		if (CPY_Source.cherche("\\") > 0)	// "
		{
			// Ex: REP/ Dossier\    ou   REP/ Dossier\*.*
			// --> REP/ Dossier\*.*
			SourceRecherche = Source.milieu(CPY_Source.cherche_fin("\\") + 1);	// "

			if (SourceRecherche.vide())
				SourceRecherche = "\\*.*";

			if (systeme().check_NomAutorise(Chaine(SourceRecherche), true, true, false).cherche("_") <= 0)
				SourceRecherche = "\\*.*";
			else
			{
				Source = Source.milieu(1, CPY_Source.cherche_fin("\\") - 1);
				if (SourceRecherche.cherche("\\") <= 0)
					SourceRecherche = texte("\\", SourceRecherche);
			}
		}
		else
		{
			// Ex: REP/ .
			// --> REP/ .\*.*
			if (CPY_Source.longueur() == 1)
			{
				if (CPY_Source == ".")
				{
					SourceRecherche = ".\\*.*";
					Source.vider();
				}
				else
				{
					SourceRecherche = ".\\*.*";
					Source.vider();
				}
			}
			else
			{
				// EX: REP/
				// --> REP/ *.*
				SourceRecherche = "\\*.*";
				// Source = ""
			}
		}

		// Si rien n'a ete precise
		if (Source.vide())
		{
			// Si on ne precise rien, alors c'est le dossier courant dans l'executable
			Source_exe_path = ccp().CCP_Lire_Variable("_EXE_PATH_F_", 2, _CLE_).majuscules();

			// Verifier si la variable existe
			if (Source_exe_path == Chaine(noyau()._CONTENU_IMPROPABLE).majuscules())
				Source_exe_path.vider();

			// Optimisation
			if (!Source_exe_path.vide())
			{
				Source = Source_exe_path;
				Source = systeme().check_NomAutorise(Chaine(Source_exe_path), true, true, false);

				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Recuperation du contenu du repertoire '", Source, "' avec les filtres '", SourceRecherche, "' ...")
						: texte("[CpcdosC+] Getting '", Source, "' directory content with '", SourceRecherche, "' filters ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			}
			else
			{
				Source = ".";
				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Recuperation du contenu du repertoire CPCDOS avec les filtres '", SourceRecherche, "' ...")
						: texte("[CpcdosC+] Getting CPCDOS directory content with '", SourceRecherche, "' filters ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			}
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Recuperation du contenu du repertoire '", Source, "' avec les filtres '", SourceRecherche, "' ...")
					: texte("[CpcdosC+] Getting '", Source, "' directory content with '", SourceRecherche, "' filters ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

		{
			ListeFichiers instance_FICHER_DOSSIER_;
			systeme().lister_Repertoire(Source, SourceRecherche, instance_FICHER_DOSSIER_);

			if (!instance_FICHER_DOSSIER_.Est_OK)
			{
				// ERREUR
				journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

				Message_erreur = ERRAVT("ERR_064", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, ". '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
				return;
			}
			else
			{
				int32_t TailleCH = 0;
				uint32_t TailleFichier = 0;
				uint32_t TailleFinal = 0;
				Chaine TexteTaille;
				Chaine octets;
				Chaine kilo;
				Chaine mega;
				Chaine giga;
				Chaine tera;
				Chaine Resultat_chaine;

				Chaine TexteTaille_FINAL;

				// OK

				if (!Affichage_Breve)
				{
					if (en_francais())
						Resultat_chaine += texte(" Contenu du repertoire '", Source, "' :", CRLF);
					else
						Resultat_chaine += texte(" Directory content '", Source, "' :", CRLF);
				}

				// Afficher la bonne taille (Octets, Kilos, Mega, Giga)

				if (en_francais())
				{
					octets = "o";
					kilo = "ko";
					mega = "mo";
					giga = "go";
					tera = "to";
				}
				else
				{
					octets = "b";
					kilo = "kb";
					mega = "mb";
					giga = "gb";
					tera = "tb";
				}

				for (int32_t b = 1; b <= instance_FICHER_DOSSIER_.nb_elements; b++)
				{

					if (instance_FICHER_DOSSIER_.attributs_Elements[b].EstUnDossier)
					{

						TexteTaille.vider();

						// Calculer la taille de la chaine pour enlever des espaces
						TailleCH = 8 + 1 + 3 + 16 - texte("[", instance_FICHER_DOSSIER_.liste_Elements[b], "]").longueur();

						// Ajouter le nom + l'attribut dossier
						if (!Affichage_Breve)
							Resultat_chaine += texte(" - [", instance_FICHER_DOSSIER_.liste_Elements[b], "]", repeter(TailleCH, ' '), " <D");
						else
							Resultat_chaine += texte("[", instance_FICHER_DOSSIER_.liste_Elements[b], "] <D");
					}
					else
					{
						// Calculer la taille de la chaine pour enlever des espaces
						TailleCH = 8 + 1 + 3 + 16 - instance_FICHER_DOSSIER_.liste_Elements[b].longueur();

						// Recuperer la taille du fichier et le convertir en KiloOctets
						TailleFichier = instance_FICHER_DOSSIER_.attributs_Elements[b].Taille;

						// Incrmenter la taille total
						TailleFinal += TailleFichier;

						{
							// Attribuer l'unite correspondante a la taille
							if (TailleFichier < 1)
							{
								// Fichier VIDE
								TexteTaille = texte("0 ", octets);
							}
							else
							{
								if (TailleFichier / pow(1024, 4) < 1)	// Tera
								{
									if (TailleFichier / pow(1024, 3) < 1)	// Giga
									{
										if (TailleFichier / pow(1024, 2) < 1)	// Mega
										{
											if (static_cast<double>(TailleFichier) / 1024 < 1)	// Kilo
												TexteTaille = texte(TailleFichier, " ", octets);	// OCTETS
											else
												TexteTaille = texte(texte(static_cast<double>(TailleFichier) / 1024).gauche(texte(static_cast<double>(TailleFichier) / 1024).cherche(".") + 3), " ", kilo);	// KILOS
										}
										else
											TexteTaille = texte(texte(TailleFichier / pow(1024, 2)).gauche(texte(TailleFichier / pow(1024, 2)).cherche(".") + 3), " ", mega);	// MEGA
									}
									else
										TexteTaille = texte(texte(TailleFichier / pow(1024, 3)).gauche(texte(TailleFichier / pow(1024, 3)).cherche(".") + 3), " ", giga);	// GIGA
								}
								else
									TexteTaille = texte(texte(TailleFichier / pow(1024, 4)).gauche(texte(TailleFichier / pow(1024, 4)).cherche(".") + 3), " ", tera);	// TERA
							}
						}

						// Ajouter le nom + l'attribut fichier
						if (!Affichage_Breve)
							Resultat_chaine += texte(" - ", instance_FICHER_DOSSIER_.liste_Elements[b], repeter(TailleCH, ' '), " <F");
						else
							Resultat_chaine += texte(instance_FICHER_DOSSIER_.liste_Elements[b], " <F");
					}

					// ** Ajouter les autres attributs **

					// Lecture Seule
					if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_ReadOnly)
						Resultat_chaine += ",r";

					// Cache
					if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Hidden)
						Resultat_chaine += ",h";

					// Systeme
					if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_System)
						Resultat_chaine += ",s";

					// Archive
					if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Archive)
						Resultat_chaine += ",a";

					// Normal
					if (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Normal)
						Resultat_chaine += ",n";

					// Ajouter un retour chariot
					if (!Affichage_Breve)
						Resultat_chaine += texte("> ", repeter(15 - (instance_FICHER_DOSSIER_.attributs_Elements[b].attrib_Nombre * 2 + 2), ' '), TexteTaille, CRLF);
					else
						Resultat_chaine += texte("> ", TexteTaille, CRLF);
				}

				// Attribuer l'unite correspondante a la taille
				if (TailleFinal < 1)
				{
					// Fichier VIDE
					TexteTaille_FINAL = texte("0 ", octets);
				}
				else
				{
					if (TailleFinal / pow(1024, 4) < 1)	// Tera
					{
						if (TailleFinal / pow(1024, 3) < 1)	// Giga
						{
							if (TailleFinal / pow(1024, 2) < 1)	// Mega
							{
								if (static_cast<double>(TailleFinal) / 1024 < 1)	// Kilo
									TexteTaille_FINAL = texte(TailleFinal, " ", octets);	// OCTETS
								else
									TexteTaille_FINAL = texte(texte(static_cast<double>(TailleFinal) / 1024).gauche(texte(static_cast<double>(TailleFinal) / 1024).cherche(".") + 3), " ", kilo);	// KILOS
							}
							else
								TexteTaille_FINAL = texte(texte(TailleFinal / pow(1024, 2)).gauche(texte(TailleFinal / pow(1024, 2)).cherche(".") + 3), " ", mega);	// MEGA
						}
						else
							TexteTaille_FINAL = texte(texte(TailleFinal / pow(1024, 3)).gauche(texte(TailleFinal / pow(1024, 3)).cherche(".") + 3), " ", giga);	// GIGA
					}
					else
						TexteTaille_FINAL = texte(texte(TailleFinal / pow(1024, 4)).gauche(texte(TailleFinal / pow(1024, 4)).cherche(".") + 3), " ", tera);	// TERA
				}

				if (!Affichage_Breve)
				{
					if (en_francais())
						Resultat_chaine += texte(" ", instance_FICHER_DOSSIER_.nb_dossiers, " dossier(s)" " ", instance_FICHER_DOSSIER_.nb_fichiers, " fichier(s) " " Total : ", instance_FICHER_DOSSIER_.nb_elements, " element(s) ", TexteTaille_FINAL);
					else
						Resultat_chaine += texte(" ", instance_FICHER_DOSSIER_.nb_dossiers, " folder(s)" " ", instance_FICHER_DOSSIER_.nb_fichiers, " file(s) " " Total : ", instance_FICHER_DOSSIER_.nb_elements, " element(s) ", TexteTaille_FINAL);
				}
				else
					Resultat_chaine += texte("-> D:", instance_FICHER_DOSSIER_.nb_dossiers, " F:", instance_FICHER_DOSSIER_.nb_fichiers, " T:", instance_FICHER_DOSSIER_.nb_elements, " S:", TexteTaille_FINAL);

				journal(Resultat_chaine, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
		}

	}
}

// DECOMPRESSER/  DECOMPRESS/
// Commande de decompression

void _CCP_CMD__::Cmd_Decompresser()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" decompresser/              Decompresser un fichierZIP");
		Chaine tmp2(" decompress/                Decompress an ZIP file");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'decompresser'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de decompresser un fichier ZIP, GZ ..");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   decompresser/ MonFichier.zip  (Par defaut dans le dossier TEMP)");
			Mess_Aide += texte(CRLF, "   decompresser/ MonFichier.zip MonDossier");
			Mess_Aide += texte(CRLF, "   decompresser/ dossier/MonFichier.zip MonDossier/temp");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir que cpcdos supporte les deux formats '\\' ou '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : supprimer/ , deplacer/ , ouvrir/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'Decompress'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to decompress ZIP, gz ... files");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example :");
			Mess_Aide += texte(CRLF, "   decompress/ MyFile.zip   (By default in the TEMP folder)");
			Mess_Aide += texte(CRLF, "   decompress/ MyFile.zip MyFolder");
			Mess_Aide += texte(CRLF, "   decompress/ MyFolder/MyFile.zip MyFolder/temp");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Good to know that cpcdos can support path formats '\\' or '/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : delete/ , move/ , open/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	{
		int32_t Resultat = 0;

		Chaine Source;
		Chaine Destination;

		Param = Param.sans_espaces_droite();

		if (Param.cherche(", ") > 0)
		{
			Source = Param.milieu(1, Param.cherche(", ") - 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');
			Destination = Param.milieu(Param.cherche(", ") + 2).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');
		}
		else
		{
			if (Param.cherche(" ") > 0)
			{
				Source = Param.milieu(1, Param.cherche(" ") - 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');
				Destination = Param.milieu(Param.cherche(" ") + 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite().sans_espaces_droite('\t');
			}
			else
			{
				Source = Param.sans_espaces_gauche().sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite('\t');
				Destination = "temp";
			}
		}

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Decompression du fichier '", Source, "' a '", Destination, "' ...")
				: texte("[CpcdosC+] File uncompressing '", Source, "' to '", Destination, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		Resultat = noyau().Fichier_decompress(Chaine(Source), Chaine(Destination));	// Utilisation Temporaire du CRT0 FreeBasic --> DOS

		if (Resultat < 1)
		{
			// ERREUR
			journal("0", Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			Message_erreur = ERRAVT("ERR_062", 0);
			journal(texte("[CpcdosC+] ", Message_erreur, ". '", Param, "'"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		else
		{
			// OK
			journal("OK", Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

			journal(en_francais()
				? texte("[CpcdosC+] Fichier '", Param, "' a ete decompresse!")
				: texte("[CpcdosC+] The file '", Param, "' has been uncompressed!"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}

	}
}

// OUVRIR/  OPEN/
// Commande pour ouvrir directement/simplement un fichier

void _CCP_CMD__::Cmd_Ouvrir()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" ouvrir/                    Lire simplement le contenu d'un fichier");
		Chaine tmp2(" open/                      Read only file content");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet simplement de lire le contenu d'un fichier et transferer le flux");
			Mess_Aide += texte(CRLF, "    de donnees a l'ecran ou dans une autre direction '@#, @$..'");
			Mess_Aide += texte(CRLF, "   Cette commande est aussi pratique puisse que cpcdos ouvre, lit et ferme le fichier");
			Mess_Aide += texte(CRLF, "    automatiquement.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  1er exemple simple (Affichage sur la console) :");
			Mess_Aide += texte(CRLF, "   Ouvrir/ index.htm");
			Mess_Aide += texte(CRLF, "   Ouvrir/ Dossier\\Texte.txt");
			Mess_Aide += texte(CRLF, "   Ouvrir/ C:\\Temp\\resultats.log");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  2eme exemple (Recuperation du texte -> Variable)");
			Mess_Aide += texte(CRLF, "   @#MonTexte Ouvrir/ C:\\Redaction.txt");
			Mess_Aide += texte(CRLF, "   txt/ Voici le contenu du fichier : %MonTexte%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  3eme exemple (Recuperation du texte -> Autre fichier)");
			Mess_Aide += texte(CRLF, "   @$C:\\Copie.txt Ouvrir/ C:\\Redaction.txt");
			Mess_Aide += texte(CRLF, "   txt/ Redaction.txt a ete copie!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  4eme exemple (Lire la 4eme ligne) :");
			Mess_Aide += texte(CRLF, "   Ouvrir/ texte.txt/ligne:4");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  5eme exemple (Lire la ligne qui contient 'toto') :");
			Mess_Aide += texte(CRLF, "   Ouvrir/ texte.txt /texte:toto");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ecrire/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allows simply to read a file content and get data and display");
			Mess_Aide += texte(CRLF, "    this to screen or in another direction '@#, @$ .. '");
			Mess_Aide += texte(CRLF, "   This command is also pratical, because, he open, reads, and closes files automatically.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  1st example simple (Displaying on console) :");
			Mess_Aide += texte(CRLF, "   Ouvrir/ index.htm");
			Mess_Aide += texte(CRLF, "   Ouvrir/ Directory\\Text.txt");
			Mess_Aide += texte(CRLF, "   Ouvrir/ C:\\Temp\\Results.log");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  2th exemple (Getting data -> Variable)");
			Mess_Aide += texte(CRLF, "   @#MyText Open/ C:\\Redaction.txt");
			Mess_Aide += texte(CRLF, "   txt/ This is the file content : %MyText%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  3th example (Getting data -> Other file)");
			Mess_Aide += texte(CRLF, "   @$C:\\Copy.txt Open/ C:\\Redaction.txt");
			Mess_Aide += texte(CRLF, "   txt/ Redaction.txt has been copied!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  4th example (Getting 4th line) :");
			Mess_Aide += texte(CRLF, "   Open/ text.txt /line:4 ");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  5th example (Lire la ligne qui contient 'foo') :");
			Mess_Aide += texte(CRLF, "   Open/ text.txt /text:foo");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : write/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	Param = Commande.milieu(CommPosition + TailleComm + 2).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche();
	{
		int32_t Numero_Ligne = -2;
		Chaine Text_Recherche;
		int32_t PosParam = 0;
		int32_t TailleParam = 0;
		if (Param.majuscules().cherche("/LIGNE:") > 0)
		{
			PosParam = Param.majuscules().cherche("/LIGNE:");
			Numero_Ligne = -1;
			TailleParam = 7;
		}
		else if (Param.majuscules().cherche("/LINE:") > 0)
		{
			PosParam = Param.majuscules().cherche("/LINE:");
			Numero_Ligne = -1;
			TailleParam = 6;
		}
		else if (Param.majuscules().cherche("/TEXTE:") > 0)
		{
			PosParam = Param.majuscules().cherche("/TEXTE:");
			TailleParam = 7;
		}
		else if (Param.majuscules().cherche("/TEXT:") > 0)
		{
			PosParam = Param.majuscules().cherche("/TEXT:");
			TailleParam = 6;
		}

		if (PosParam > 0)
		{
			if (Numero_Ligne == -1)	// Numero de ligne
				Numero_Ligne = arrondi(Param.milieu(PosParam + TailleParam, 8).valeur());	// Limite a 8 digits
			else if (Numero_Ligne == -2)	// Texte
				Text_Recherche = Param.milieu(PosParam + TailleParam, 24);	// Limite 24 caracteres

			Param = Param.milieu(1, PosParam - 1);
		}

		// Tester l'existence du fichier
		if (noyau().Fichier_Existe(Chaine(Param)))
		{

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] OK, Ouverture de '", Param, "' ...")
					: texte("[CpcdosC+] OK, opening of '", Param, "' ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			// doevents(_PAUSE_CRT) ' Pause CRT CPinticore

			// Lire le contenu depuis CPinti core
			Chaine Buffer_CCP = noyau().Lire_fichier_complet(Chaine(Param));

			// Cuter le contenu si le numero de ligne a ete demande
			if (Numero_Ligne > -1)
			{
				int32_t Decoupage = 1;
				int32_t Buffer_CCP_len = Buffer_CCP.longueur();
				while (Decoupage <= Numero_Ligne - 1 && Buffer_CCP_len > 0)
				{

					if (Decoupage > 1)
					{
						// S'il y a un CRLF, alors on cut !
						if (Buffer_CCP.cherche(CRLF) > 0)
							Buffer_CCP = Buffer_CCP.milieu(Buffer_CCP.cherche(CRLF) + 2);
						else if (Buffer_CCP.cherche(CR) > 0)
						{
							// Ou... s'il y a un CR
							Buffer_CCP = Buffer_CCP.milieu(Buffer_CCP.cherche(CR) + 2);
						}
						else if (Buffer_CCP.cherche(LF) > 0)
						{
							// Ou... s'il y a un LF
							Buffer_CCP = Buffer_CCP.milieu(Buffer_CCP.cherche(LF) + 2);
						}
					}

					// Jusqu'a qu'on atteingne le nombre de ligne
					if (Decoupage > Numero_Ligne - 1)
						break;

					// Nombre de lignes cutes
					Decoupage++;
					Buffer_CCP_len = Buffer_CCP.longueur();
				}

				// Puis on cute les autres lignes!
				if (Buffer_CCP.cherche(CRLF) > 0)
					Buffer_CCP = Buffer_CCP.milieu(1, Buffer_CCP.cherche(CRLF) - 1);
				else if (Buffer_CCP.cherche(CR) > 0)
					Buffer_CCP = Buffer_CCP.milieu(1, Buffer_CCP.cherche(CR) - 1);
				else if (Buffer_CCP.cherche(LF) > 0)
					Buffer_CCP = Buffer_CCP.milieu(1, Buffer_CCP.cherche(LF) - 1);
			}
			else if (Numero_Ligne == -2)
			{
				// Cuter le contenu a partir de la ligne souhaite ou le texte apparait
				int32_t Decoupage = 1;
				if (Text_Recherche.longueur() > 0)
				{
					int32_t Buffer_CCP_len = Buffer_CCP.longueur();
					while (Decoupage <= Buffer_CCP_len && Buffer_CCP_len > 0)
					{

						if (Decoupage > 1)
						{
							// S'il y a un CRLF, alors on cut !
							if (Buffer_CCP.cherche(CRLF) > 0)
								Buffer_CCP = Buffer_CCP.milieu(Buffer_CCP.cherche(CRLF) + 2);
							else if (Buffer_CCP.cherche(CR) > 0)
							{
								// Ou... s'il y a un CR
								Buffer_CCP = Buffer_CCP.milieu(Buffer_CCP.cherche(CR) + 1);
							}
							else if (Buffer_CCP.cherche(LF) > 0)
							{
								// Ou... s'il y a un LF
								Buffer_CCP = Buffer_CCP.milieu(Buffer_CCP.cherche(LF) + 1);
							}
						}

						// Des qu'il y a le texte recherche!
						if (Buffer_CCP.milieu(1, Buffer_CCP.cherche(CRLF) - 1).cherche(Text_Recherche) > 0)
							break;
						if (Buffer_CCP.milieu(1, Buffer_CCP.cherche(CR) - 1).cherche(Text_Recherche) > 0)
							break;
						if (Buffer_CCP.milieu(1, Buffer_CCP.cherche(LF) - 1).cherche(Text_Recherche) > 0)
							break;

						// Jusqu'a qu'on atteingne le nombre de ligne
						if (Decoupage > Buffer_CCP.longueur())
							break;

						// Nombre de lignes cutes
						Decoupage++;
						Buffer_CCP_len = Buffer_CCP.longueur();
					}

					// Puis on cute les autres lignes!
					if (Buffer_CCP.cherche(CRLF) > 0)
						Buffer_CCP = Buffer_CCP.milieu(1, Buffer_CCP.cherche(CRLF) - 1);
					else if (Buffer_CCP.cherche(CR) > 0)
						Buffer_CCP = Buffer_CCP.milieu(1, Buffer_CCP.cherche(CR) - 1);
					else if (Buffer_CCP.cherche(LF) > 0)
						Buffer_CCP = Buffer_CCP.milieu(1, Buffer_CCP.cherche(LF) - 1);
				}
			}

			// Recuperer la taille d fichier
			uint32_t Taille_Du_Fichier = static_cast<uint32_t>(Buffer_CCP.longueur());

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Taille ", Taille_Du_Fichier, " octets ...")
					: texte("[CpcdosC+] Size ", Taille_Du_Fichier, " bytes ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

			// Verifier si CPintiCore nous a communique une erreur
			if (Taille_Du_Fichier == 0)
			{
				// ca sert a rien de continuer si le fichier est vide
				return;
			}
			else
			{
				// Fichier OK !
				journal(Buffer_CCP, Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Fin de lecture de ", Param)
						: texte("[CpcdosC+] End reading ", Param), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

				// l'erreur interne
			}
		}
		else
		{
			// Ah bah fichier indisponible
			Message_erreur = ERRAVT("ERR_015", 0);
			journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Param, "\""), Journal{ Affichage, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}
		// Fin

	}
}

// ECRIRE/  WRITE/
// Commande pour ecrire directement/simplement un fichier

void _CCP_CMD__::Cmd_Ecrire()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" ecrire/                    Ecrire simplement dans un fichier");
		Chaine tmp2(" write/                     Write in file");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet simplement d'ecrire dans un fichier");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Parametres diponibles:");
			Mess_Aide += texte(CRLF, "   /BIN : Ecrire en mode BINaire");
			Mess_Aide += texte(CRLF, "   /APP : Ecrire en mode APPending");
			Mess_Aide += texte(CRLF, "   /APPBIN ou /BINAPP :");
			Mess_Aide += texte(CRLF, "          Ecrire binaire en mode APPending");
			Mess_Aide += texte(CRLF, "   Sans parametres : Ecriture normale");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 1 :");
			Mess_Aide += texte(CRLF, "   Ecrire/ toto.txt = Hello le monde!");
			Mess_Aide += texte(CRLF, "   Ecrire/ /APP index.htm = Vous allez bien ?");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 2 (Ajoute 1 saut de ligne) :");
			Mess_Aide += texte(CRLF, "   Ecrire/ toto.txt = Bonjour %CPC.CRLF%Ca va ?");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 3 (A partir d'une variable) :");
			Mess_Aide += texte(CRLF, "   FIX/ Mon_Contenu = Voici le contenu du fichier.");
			Mess_Aide += texte(CRLF, "   Ecrire/ toto.txt = %Mon_Contenu% Et c'est tout!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 4 (Copier le contenu d'un fichier dans un autre) :");
			Mess_Aide += texte(CRLF, "   @#Donnees Ouvrir/ Source.txt");
			Mess_Aide += texte(CRLF, "   Ecrire/ Destination.txt = %Donnees%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Autres informations :");
			Mess_Aide += texte(CRLF, "  En mode binaire, le retour chariot CRLF n'est pas ecrit en fin de ligne");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : Ouvrir/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allows write in a file.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Avaiable parameters:");
			Mess_Aide += texte(CRLF, "   /BIN : Writing in BINary mode");
			Mess_Aide += texte(CRLF, "   /APP : Writing in APPending mode");
			Mess_Aide += texte(CRLF, "   /APPBIN  or  /BINAPP :");
			Mess_Aide += texte(CRLF, "          Writing in BINary and APPending mode");
			Mess_Aide += texte(CRLF, "   Without parameters : Normal writing");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example 1 :");
			Mess_Aide += texte(CRLF, "   Write/ foo.txt = Hello everyone!");
			Mess_Aide += texte(CRLF, "   Write/ /APP foo.txt = how are you?");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example 2 (Add 1 jump line) :");
			Mess_Aide += texte(CRLF, "   Write/ foo.txt = Hello %CPC.CRLF%how are you?");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example 3 (From variable) :");
			Mess_Aide += texte(CRLF, "   SET/ My_Content = This is the file content");
			Mess_Aide += texte(CRLF, "   Write/ foo.txt = %My_Content% the end!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Example 4 (Copy the file content for another)");
			Mess_Aide += texte(CRLF, "   @#Data Open/ Source.txt");
			Mess_Aide += texte(CRLF, "   Write/ Destination.txt = %Data%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Others informations :");
			Mess_Aide += texte(CRLF, "  In binary mode, the CRLF is not included on each lines");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : open/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+][CPinti] Creation d'une nouvelle instance de CPinti pour l'ecriture de ", Param, " ...")
				: texte("[CpcdosC+][CPinti] Creating new CPinti instance for writing ", Param, " ..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		int32_t FLAG = 0;	// Par defaut (ca ecrase tout)

		int32_t PosEgECR = 0;	// 0 par defaut = ecrase tout
		int32_t PosParamFLAG[4] = {};

		Chaine Donnees;
		Chaine Nom_Fichier;
		PosEgECR = Param.majuscules().cherche("=");
		if (PosEgECR > 0)	// Tant que les parametres serons derriere le '='
		{

			PosParamFLAG[0] = Param.majuscules().cherche("/BIN ");	// Mode binaire
			PosParamFLAG[1] = Param.majuscules().cherche("/APP ");	// Mode appending
			PosParamFLAG[2] = Param.majuscules().cherche("/BINAPP ");	// Mode binaire appending
			PosParamFLAG[3] = Param.majuscules().cherche("/APPBIN ");	// Mode binaire appending

			if (PosParamFLAG[3] > 0 && PosParamFLAG[3] < PosEgECR)
			{
				Param = Param.milieu(PosParamFLAG[3] + 8);
				FLAG = 3;	// Mode binaire + appending
			}
			else if (PosParamFLAG[2] > 0 && PosParamFLAG[2] < PosEgECR)
			{
				Param = Param.milieu(PosParamFLAG[2] + 8);
				FLAG = 3;	// Mode binaire + appending
			}
			else if (PosParamFLAG[1] > 0 && PosParamFLAG[1] < PosEgECR)
			{
				Param = Param.milieu(PosParamFLAG[1] + 5);
				FLAG = 2;	// Mode appending
			}
			else if (PosParamFLAG[0] > 0 && PosParamFLAG[0] < PosEgECR)
			{
				Param = Param.milieu(PosParamFLAG[0] + 5);
				FLAG = 1;	// Mode binaire
			}
		}

		PosEgECR = Param.majuscules().cherche("=");

		// Si le signe '=' est present
		if (PosEgECR > 0)
		{
			Nom_Fichier = Param.milieu(1, PosEgECR - 1).sans_espaces_gauche().sans_espaces_droite().sans_espaces_gauche('\t');	// Recuperer le nom enlevant TAB, et espaces avant et apres

			Donnees = Param.milieu(PosEgECR + 1);

			// Si ca commence par un espace alors on le compte pas, le 2eme oui
			if (Donnees.milieu(1, 1) == " ")
				Donnees = Donnees.milieu(2);

			// Si c'est PAS en binaire, alors on ajoute le CRLF
			if (FLAG == 0 || FLAG == 2)
			{
				if (!Donnees.vide())
					Donnees += CRLF;
			}
		}
		else
		{
			// Pas de "=" on cree simplement le fichier
			Nom_Fichier = Param.milieu(1, PosEgECR - 1).sans_espaces_gauche().sans_espaces_droite().sans_espaces_gauche('\t');	// Recuperer le nom enlevant TAB, et espaces avant et apres
			Donnees.vider();
			FLAG = 0;
		}

		if (Nom_Fichier.vide())
		{
			// Avertissment
			journal(selon_langue("[CpcdosC+] Entrez un nom de fichier correct.", "[CpcdosC+] Please enter correct name file"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Ecrire les donnees depuis CPinti Core
		if (noyau().Ecrire_fichier_complet(Chaine(Nom_Fichier), Chaine(Donnees), FLAG) >= 0)
		{
			if (debogage())
				journal(selon_langue("[CpcdosC+] Ecriture terminee", "[CpcdosC+] Writting is finish"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		}
		else
		{
			// erreur
			Message_erreur = ERRAVT("ERR_053", 0);	// Erreur lors de l'ecriture du fichier
			journal(en_francais()
				? texte("[CpcdosC+] ERR_053:", Message_erreur, " Verifiez son chemin d'acces et sa disponibilitee.")
				: texte("[CpcdosC+] ERR_053:", Message_erreur, " Please verify access path and his disponibilities."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}
