#include "commande.h"

// Commandes CpcdosC+ : Console et messages
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// AIDE/  HELP/
// Commande d'aide permettant d'afficher l'aide d'une commande

void _CCP_CMD__::Cmd_Aide()
{
	Chaine Mess_Debug;
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	Mess_Debug.vider();
	if (Param.vide())
		AfficherAide = 1;	// Lister
	else
	{
		if (Param == " ")
			AfficherAide = 1;	// Lister
		else
		{
			AfficherAide = 2;	// Aide de la commande
			Commande = Param.sans_espaces_droite().sans_espaces_droite('\n').sans_espaces_droite('\r').sans_espaces_droite('\t').sans_espaces_gauche().sans_espaces_gauche('\t');
		}
	}
	if (AfficherAide == 1)
	{
		if (Param_2.majuscules().cherche("#GUI_TXTBOX:") > 0)
			Aide_Retour = Param_2;
	}
	if (en_francais())
	{
		if (AfficherAide == 1)
			Mess_Debug = "** Liste des commandes disponibles **";
		else
		{
			Mess_Debug = texte("** Aide pour la commande ", Commande, " **");
			OnCherche = Commande;
		}
	}
	else if (noyau().Utilisateur_Langage == 1)
	{
		if (AfficherAide == 1)
			Mess_Debug = "** Available commands list **";
		else
		{
			Mess_Debug = texte("** Help for ", Commande, " command **");
			OnCherche = Commande;
		}
	}
	journal(Mess_Debug, Journal{ Affichage, dbg().NonLog, dbg().Couleur_SURBRILLE, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

	// La suite revient a la commande demandee, ou a toutes
	Fini = 0;
}

// REM/
// Commentaire

void _CCP_CMD__::Cmd_Rem()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" rem/                       Ecrire un commentaire dans le code");
		Chaine tmp2(" rem/                       Write a comment in code");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'REMarque'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande n'a aucun effet, vous pouvez mettre autant de conneries");
			Mess_Aide += texte(CRLF, "   que vous-voulez!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   rem/ La ligne en dessou permet d'effacer l'ecran");
			Mess_Aide += texte(CRLF, "   ' Ceci fonctionne aussi");
			Mess_Aide += texte(CRLF, "   // Mais egalement ceci!");
			Mess_Aide += texte(CRLF, "   cls/");
			Mess_Aide += texte(CRLF, "   rem/ Bah voila c'est efface!");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'REMark'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command hasn't effect, you can put all!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   rem/ We will clean screen");
			Mess_Aide += texte(CRLF, "   ' This works also");
			Mess_Aide += texte(CRLF, "   // But also this!");
			Mess_Aide += texte(CRLF, "   cls/");
			Mess_Aide += texte(CRLF, "   txt/ Screen was cleaned");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	// Tester la syntaxe
	testCMD = ccp().CCP_Verifier_Syntaxe(Commande, CommPosition);
	if (testCMD > 10)
		return;
}

// CLS/
// Commande d'effacement de l'ecran

void _CCP_CMD__::Cmd_Cls()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" cls/                       Effacer l'ecran console LC");
		Chaine tmp2(" cls/                       Clear LC console screen");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'CLear Screen'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'effacer l'ecran de la console LC");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   txt/ Ce texte va disparaitre");
			Mess_Aide += texte(CRLF, "   cls/");
			Mess_Aide += texte(CRLF, "   txt/ Le texte a disparu");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , couleurf/ , couleurp/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'CLear Screen'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to clear LC console screen");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    LC:[FR] Ligne de Commandes [EN] Commands line (no GUI)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   txt/ This text will be deleted");
			Mess_Aide += texte(CRLF, "   cls/");
			Mess_Aide += texte(CRLF, "   txt/ Text has been deleted");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , couleurf/ , couleurp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	if (debogage())
		journal(selon_langue("[CpcdosC+] Effacement de l'ecran", "[CpcdosC+] Cleaning screen"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

	Chaine Trame_GUI_TXTBOX("#GUI_TXTBOX:");	// Textebox --> Console graphique

	// Effacer le textebox si c'est lui qui a fait la demande
	if (Param_2.cherche(Trame_GUI_TXTBOX) > 0)
	{
		int32_t Index_txtbox = arrondi(Param_2.milieu(Param_2.cherche(Trame_GUI_TXTBOX) + Trame_GUI_TXTBOX.longueur()).valeur());
		sci().INST_INIT_GUI.GUI__TEXTBOX[Index_txtbox].TEXTE.vider();
		// Reset Terminal_InputStart si mode terminal
		sci().INST_INIT_GUI.GUI__TEXTBOX[Index_txtbox].Terminal_InputStart = 0;
		sci().INST_INIT_GUI.GUI__TEXTBOX[Index_txtbox].PROP_TYPE.UserEdit_Pos = 0;
	}
	else
	{
		noyau().CONSOLE_INSTANCE.Curseur_Affiche = false;
		effacer_ecran(true);
	}
}

// TXT/
// Commande pour afficher du texte a l'ecran

void _CCP_CMD__::Cmd_Txt()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" txt/                       Ecrire du texte");
		Chaine tmp2(" txt/                       Write text");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'TeXTe'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'afficher du texte sur la console LC");
			Mess_Aide += texte(CRLF, "   ou sur une sortie redirigee " "\"" "@#Ma_Variable" "\"" " ou " "\"" "@$Mon_Fichier.abc" "\"", CRLF);
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   txt/ Hello world!");
			Mess_Aide += texte(CRLF, "   @#Toto txt/ Hello tata!");
			Mess_Aide += texte(CRLF, "   txt/ %toto%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   txt/ Salut/#R");
			Mess_Aide += texte(CRLF, "   txt/  Humain /#R");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Sortie :");
			Mess_Aide += texte(CRLF, "   Hello world!");
			Mess_Aide += texte(CRLF, "   Salut Humain");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Remarque: Utilisez \\#PAUSE a la fin de ligne pour defiler le texte");
			Mess_Aide += texte(CRLF, "            avec une touche. Et ECHAP pour tout afficher.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : fix/ , couleurf/ , couleurp/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'TeXT'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to display text on LC console");
			Mess_Aide += texte(CRLF, "   or in an directed ouput " "\"" "@#Ma_Variable" "\"" " ou " "\"" "@$Mon_Fichier.abc" "\"", CRLF);
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "    LC:[FR] Ligne de Commandes [EN] Commands line (no GUI)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   txt/ Hello world!");
			Mess_Aide += texte(CRLF, "   @#Toto txt/ Hello tata!");
			Mess_Aide += texte(CRLF, "   txt/ %toto%");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   txt/ Hi/#R");
			Mess_Aide += texte(CRLF, "   txt/  Human /#R");
			Mess_Aide += texte(CRLF, "  Results :");
			Mess_Aide += texte(CRLF, "   Hello world!");
			Mess_Aide += texte(CRLF, "   Hello world!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : fix/ , couleurf/ , couleurp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		int32_t TXT_CRLF = 0;
		int32_t TXT_Date = 0;
		int32_t TXT_Couleur = 0;

		TXT_CRLF = dbg().CRLF;
		TXT_Date = dbg().SansDate;
		TXT_Couleur = dbg().Couleur_Normal;

		if (Param.majuscules().cherche("/#ENCRYPT") > 0)
		{
			Param = Param.milieu(1, Param.majuscules().cherche("/#ENCRYPT") - 1);

			// Encrypt message
			Param = noyau().encrypt_message(Param);
		}

		if (Param.majuscules().cherche("/#R") > 0)
		{
			Param = Param.milieu(1, Param.majuscules().cherche("/#R") - 1);	// /#R pour que le texte reste sur la ligne
			TXT_CRLF = dbg().NoCRLF;
		}
		if (Param.majuscules().cherche("/#DEBUG") > 0)
		{
			Param = Param.milieu(1, Param.majuscules().cherche("/#DEBUG") - 1);	// /#DEBUG pour obtenir les info de debuggage
			TXT_Date = dbg().AvecDate;
		}
		// Recuperer les Parametres

		journal(Param, Journal{ Affichage, dbg().NonLog, TXT_Couleur, 0, TXT_CRLF, TXT_Date, dbg().SIGN_AFF, RetourVAR.texte() });

	}
}

// POS/  LOC/
// Commande de positionnement

void _CCP_CMD__::Cmd_Pos()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" pos/                       Positionne ou recupere le curseur console ou GUI");
		Chaine tmp2(" loc/                       Locate or get GUI or console cursor");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'POSitionner'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'afficher ou changer de place le curseur console en X / Y");
			Mess_Aide += texte(CRLF, "    ou votre curseur graphique quand elle est executee.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   pos/ x:10");
			Mess_Aide += texte(CRLF, "   txt/ Coucou");
			Mess_Aide += texte(CRLF, "   pos/ y:5");
			Mess_Aide += texte(CRLF, "   txt/ Coucou");
			Mess_Aide += texte(CRLF, "   pos/ x:20 y:10");
			Mess_Aide += texte(CRLF, "   txt/ Hello!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Afficher les valeurs :");
			Mess_Aide += texte(CRLF, "   pos/");
			Mess_Aide += texte(CRLF, "   pos/ x");
			Mess_Aide += texte(CRLF, "   pos/ y");
			Mess_Aide += texte(CRLF, "   pos/ x y");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , couleurf/ , couleurp/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'LOCate'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow locate your console cursor (x / y)");
			Mess_Aide += texte(CRLF, "    or your GUI console when it in execution.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   pos/ x:10");
			Mess_Aide += texte(CRLF, "   txt/ Hello");
			Mess_Aide += texte(CRLF, "   pos/ y:5");
			Mess_Aide += texte(CRLF, "   txt/ hello");
			Mess_Aide += texte(CRLF, "   pos/ x:20 y:10");
			Mess_Aide += texte(CRLF, "   txt/ Hello!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , couleurf/ , couleurp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		int32_t PosDEFINIR_X = 0;
		int32_t PosDEFINIR_Y = 0;


		int32_t PosFINAL_X = 0;
		int32_t PosFINAL_Y = 0;

		int32_t Pos_X = 0;
		int32_t Pos_Y = 0;
		int32_t Scroll_Weel = 0;
		int32_t TypeClic = 0;
		int32_t clip = 0;

		if (Param.vide())
		{
			if (sci().GUI_Exec && sci().GUI_Mode)
			{
				systeme().cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, clip);

				journal(texte("X:", Pos_X, " Y:", Pos_Y), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			else
				journal(texte("X:", curseur_colonne(), " Y:", curseur_ligne() - 1), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		PosDEFINIR_X = Param.majuscules().cherche("X:");
		PosDEFINIR_Y = Param.majuscules().cherche("Y:");

		if (PosDEFINIR_X > 0)	// Si X Present
		{
			if (PosDEFINIR_Y > 0)	// Si Y present
			{
				if (PosDEFINIR_Y > PosDEFINIR_X)	// Si Y > X
				{
					PosFINAL_X = arrondi(Param.milieu(PosDEFINIR_X + 2, Param.milieu(PosDEFINIR_X + 2).cherche(" ") - 1).valeur());
					PosFINAL_Y = arrondi(Param.milieu(PosDEFINIR_Y + 2).valeur());
				}
				else	// Si X > Y
				{
					PosFINAL_X = arrondi(Param.milieu(PosDEFINIR_X + 2).valeur());
					PosFINAL_Y = arrondi(Param.milieu(PosDEFINIR_Y + 2, Param.milieu(PosDEFINIR_Y + 2).cherche(" ") - 1).valeur());
				}
			}
			else	// Si Y non present
				PosFINAL_X = arrondi(Param.milieu(PosDEFINIR_X + 2).valeur());
		}
		else if (PosDEFINIR_Y > 0)	// Si Y present seulement
			PosFINAL_Y = arrondi(Param.milieu(PosDEFINIR_Y + 2).valeur());
		else	// Afficher les positions
		{
			PosDEFINIR_X = Param.majuscules().cherche("X");
			PosDEFINIR_Y = Param.majuscules().cherche("Y");
			if (PosDEFINIR_X > 0)
			{

				if (sci().GUI_Exec && sci().GUI_Mode)
				{
					systeme().cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, clip);

					journal(texte(Pos_X), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
					journal(texte(curseur_colonne()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			if (PosDEFINIR_Y > 0)
			{
				if (sci().GUI_Exec && sci().GUI_Mode)
				{
					systeme().cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, clip);

					journal(texte(Pos_Y), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
					journal(texte(curseur_ligne()), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			}
			return;
		}

		if (PosFINAL_X > 0)
		{
			if (PosFINAL_Y > 0)
			{
				if (sci().GUI_Exec && sci().GUI_Mode)
					souris_placer(PosFINAL_X, PosFINAL_Y, -1);
				else
					placer_curseur(PosFINAL_Y, PosFINAL_X);
			}
			else
			{
				if (sci().GUI_Exec && sci().GUI_Mode)
					souris_placer(PosFINAL_X, Pos_Y, -1);
				else
					placer_curseur(curseur_ligne(), PosFINAL_X);
			}
		}
		else
		{
			if (PosFINAL_Y > 0)
			{
				if (sci().GUI_Exec && sci().GUI_Mode)
					souris_placer(Pos_X, PosFINAL_Y, -1);
				else
					placer_curseur(PosFINAL_Y, curseur_colonne());
			}
			else
			{
				if (sci().GUI_Exec && sci().GUI_Mode)
				{
					systeme().cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, clip);

					journal(texte("X:", Pos_X, " Y:", Pos_Y), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}
				else
					journal(texte("X:", curseur_colonne(), " Y:", curseur_ligne() - 1), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

				// Si aucun parametre definir alors on affiche les deux positions sur la meme ligne
			}
		}

	}
}

// STOPK/

void _CCP_CMD__::Cmd_Stopk()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" stopk/                     Stoppe directement le kernel");
		Chaine tmp2(" stopk/                     Stop kernel.");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'stopKernel'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'arreter NET, le kernel ( en urgence )");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'CLear Screen'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to stop Kernel (With urgency)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// On affiche en mode console
		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_Resolution(0)
		ccp().CpcdosCP_SHELL("SYS/ /DEBUG = 1", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
		ccp().CpcdosCP_SHELL("SYS/ /DEBUG /CPINTICORE = 1", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
		ccp().CpcdosCP_SHELL("SYS/ /ECRAN 0", _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
		ceder(1000);

		journal(selon_langue("[CpcdosC+] Arret d'urgence du Kernel Cpcdos...!", "[CpcdosC+] Stopping cpcdos kernel..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		ceder(500000);
		journal(selon_langue("[Cpcdos] Fermeture des descripteurs de fichiers...!", "[Cpcdos] Closing file descriptor..."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		ceder(2000000);
		journal("[Cpcdos] OK, BYE!", Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		ceder(1000000);
		quitter();
		// -------------------------------------------------' CPCDOS_INSTANCE.CPintiCore_INSTANCE.Quitter_CPintiCore() -------------------------------------------------

	}
}

// COULEURC/  COLORF/
// Commande pour afficher du texte a l'ecran

void _CCP_CMD__::Cmd_Couleurc()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" couleurc/                  Changer la couleur des caracteres utf-8 ou accii");
		Chaine tmp2(" colorf/                    Change fonts colors utf-8 or ascii");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'CouleurCaracteres'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de changer la couleur des caracteres de la console LC2, LC3 et IUG");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple graphique :");
			Mess_Aide += texte(CRLF, "   CouleurC/ R:255 V:100 B:010");
			Mess_Aide += texte(CRLF, "   txt/ Je suis de couleur Orange");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Couleurc/ R:255 V:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/ Rouge/#R");
			Mess_Aide += texte(CRLF, "   couleurc/ V:255 R:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/  Vert/#R");
			Mess_Aide += texte(CRLF, "   CouleurC/ B:255 R:000 V:000");
			Mess_Aide += texte(CRLF, "   txt/  Bleu/#R");
			Mess_Aide += texte(CRLF, "   couleurC/ R:100");
			Mess_Aide += texte(CRLF, "   txt/  Violet/#R");
			Mess_Aide += texte(CRLF, "   couleurC/ V:255");
			Mess_Aide += texte(CRLF, "   txt/  Bleu clair/#R");
			Mess_Aide += texte(CRLF, "   CouleurC/ B:255");
			Mess_Aide += texte(CRLF, "   txt/  Blanc/#R");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple console EGA (4 bits) 11 par defaut :");
			Mess_Aide += texte(CRLF, "   CouleurC/ 10");
			Mess_Aide += texte(CRLF, "   Txt/ Je suis de couleur Bleue clair");
			Mess_Aide += texte(CRLF, "   Couleurc/ 15");
			Mess_Aide += texte(CRLF, "   txt/ Je suis de couleur blanche");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   0:Noir 1:Bleu 2:Vert 3:Cyan 4:Rouge 5:Magenta 6:Brun 7:Gris clair 8:Gris fonce");
			Mess_Aide += texte(CRLF, "   9:Bleu brillant 10:Vert brillant 11:Cyan brillant 12:Rouge brillant");
			Mess_Aide += texte(CRLF, "   13:Magenta brillant 14:Jaune 15:Blanc");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , couleurf/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'ColorFont'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to change font color of LC2, LC3 console and IUG(GUI)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Graphic example :");
			Mess_Aide += texte(CRLF, "   colorf/ R:255 V:100 B:010");
			Mess_Aide += texte(CRLF, "   txt/ Je suis de couleur Orange");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Colorf/ R:255 V:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/ Red/#R");
			Mess_Aide += texte(CRLF, "   colorF/ V:255 R:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/  Green/#R");
			Mess_Aide += texte(CRLF, "   colorf/ B:255 R:000 V:000");
			Mess_Aide += texte(CRLF, "   txt/  Blue/#R");
			Mess_Aide += texte(CRLF, "   colorf/ R:100");
			Mess_Aide += texte(CRLF, "   txt/  Purple/#R");
			Mess_Aide += texte(CRLF, "   colorf/ V:255");
			Mess_Aide += texte(CRLF, "   txt/  light blue/#R");
			Mess_Aide += texte(CRLF, "   ColorF/ B:255");
			Mess_Aide += texte(CRLF, "   txt/  White/#R");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  EGA Console example (4 bits) 11 by default:");
			Mess_Aide += texte(CRLF, "   colorf/ 10");
			Mess_Aide += texte(CRLF, "   Txt/ I'm in blue color");
			Mess_Aide += texte(CRLF, "   colorf/ 15");
			Mess_Aide += texte(CRLF, "   txt/ I in white color");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   0:Black 1:Blue 2:Green 3:Cyan 4:Red 5:Magenta 6:Brun 7:Ligh gray 8:Black gray");
			Mess_Aide += texte(CRLF, "   9:Light blue 10:Light green 11:Light cyan 12:Light red 13:Light magenta");
			Mess_Aide += texte(CRLF, "   14:Yellow 15:White");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , colorb/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		int32_t couleurC_R = 0;
		int32_t couleurC_V = 0;
		int32_t couleurC_B = 0;
		Chaine Test_CouleurEGA;
		Param = Param.majuscules();
		// On recherche les couleurs
		couleurC_R = Param.majuscules().cherche("R:");
		couleurC_V = Param.majuscules().cherche("V:");
		if (couleurC_V < 1)
			couleurC_V = Param.majuscules().cherche("G:");
		couleurC_B = Param.majuscules().cherche("B:");
		// Et on attribue
		if (couleurC_R > 0)
			sci().UTF8_INSTANCE.utf8_CouleurP_R = arrondi(Param.milieu(couleurC_R + 2, 3).valeur());
		if (couleurC_V > 0)
			sci().UTF8_INSTANCE.utf8_CouleurP_V = arrondi(Param.milieu(couleurC_V + 2, 3).valeur());
		if (couleurC_B > 0)
			sci().UTF8_INSTANCE.utf8_CouleurP_B = arrondi(Param.milieu(couleurC_B + 2, 3).valeur());

		// Tester si c'est une couleur EGA
		Test_CouleurEGA = Param.sans_espaces_gauche().sans_espaces_droite().sans_espaces_gauche('\t').milieu(1);
		if (!Test_CouleurEGA.vide())
			noyau().DEBUG_INSTANCE.Couleur_Normal = arrondi(Test_CouleurEGA.valeur());

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Couleurs graphiques choisies ", CRLF, " - Rouge ", sci().UTF8_INSTANCE.utf8_CouleurP_R, CRLF, " - Vert ", sci().UTF8_INSTANCE.utf8_CouleurP_V, CRLF, " - Bleu ", sci().UTF8_INSTANCE.utf8_CouleurP_B, CRLF, " - EGA ", dbg().Couleur_Normal)
				: texte("[CpcdosC+] Selected graphic color ", CRLF, " - Red ", sci().UTF8_INSTANCE.utf8_CouleurP_R, CRLF, " - Green ", sci().UTF8_INSTANCE.utf8_CouleurP_V, CRLF, " - Blue ", sci().UTF8_INSTANCE.utf8_CouleurP_B, CRLF, " - EGA ", dbg().Couleur_Normal), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		// Recuperer les Parametres
		// DEBUG(Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

	}
}

// COULEURF/  COLORB/
// Commande pour changer la couleur texte du fond

void _CCP_CMD__::Cmd_Couleurf()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" couleurf/                  Changer la couleur arriere plan de la console");
		Chaine tmp2(" colorb/                    Change background color");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'CouleurFond'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de changer la couleur de fond de la console LC");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   CouleurC/ R:255 V:100 B:010");
			Mess_Aide += texte(CRLF, "   txt/ Je suis de couleur Orange");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   couleurf/ R:255 V:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/ Rouge/#R");
			Mess_Aide += texte(CRLF, "   couleurf/ V:255 R:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/  Vert/#R");
			Mess_Aide += texte(CRLF, "   couleurf/ B:255 R:000 V:000");
			Mess_Aide += texte(CRLF, "   txt/  Bleu/#R");
			Mess_Aide += texte(CRLF, "   couleurf/ R:100");
			Mess_Aide += texte(CRLF, "   txt/  Violet/#R");
			Mess_Aide += texte(CRLF, "   couleurf/ V:255");
			Mess_Aide += texte(CRLF, "   txt/  Bleu clair/#R");
			Mess_Aide += texte(CRLF, "   couleurf/ B:255");
			Mess_Aide += texte(CRLF, "   txt/  Blanc/#R");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple console EGA (4 bits) 0 par defaut :");
			Mess_Aide += texte(CRLF, "   couleurF/ 10");
			Mess_Aide += texte(CRLF, "   Txt/ Je suis de couleur Bleue clair");
			Mess_Aide += texte(CRLF, "   couleurf/ 4");
			Mess_Aide += texte(CRLF, "   txt/ Je suis de couleur route");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   0:Noir 1:Bleu 2:Vert 3:Cyan 4:Rouge 5:Magenta 6:Brun 7:Gris clair 8:Gris fonce");
			Mess_Aide += texte(CRLF, "   9:Bleu brillant 10:Vert brillant 11:Cyan brillant 12:Rouge brillant");
			Mess_Aide += texte(CRLF, "   13:Magenta brillant 14:Jaune 15:Blanc");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , couleurc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'ColorBackground'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to change background console");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   colorf/ R:255 V:100 B:010");
			Mess_Aide += texte(CRLF, "   txt/ Je suis de couleur Orange");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   colorb/ R:255 V:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/ Red/#R");
			Mess_Aide += texte(CRLF, "   colorb/ V:255 R:000 B:000");
			Mess_Aide += texte(CRLF, "   txt/  Green/#R");
			Mess_Aide += texte(CRLF, "   colorb/ B:255 R:000 V:000");
			Mess_Aide += texte(CRLF, "   txt/  Blue/#R");
			Mess_Aide += texte(CRLF, "   colorb/ R:100");
			Mess_Aide += texte(CRLF, "   txt/  Purple/#R");
			Mess_Aide += texte(CRLF, "   colorb/ V:255");
			Mess_Aide += texte(CRLF, "   txt/  light blue/#R");
			Mess_Aide += texte(CRLF, "   colorb/ B:255");
			Mess_Aide += texte(CRLF, "   txt/  White/#R");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  EGA Console example (4 bits) 0 by default:");
			Mess_Aide += texte(CRLF, "   colorb/ 10");
			Mess_Aide += texte(CRLF, "   Txt/ I'm in blue color");
			Mess_Aide += texte(CRLF, "   colorB/ 4");
			Mess_Aide += texte(CRLF, "   txt/ I in red color");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   0:Black 1:Blue 2:Green 3:Cyan 4:Red 5:Magenta 6:Brun 7:Ligh gray 8:Black gray");
			Mess_Aide += texte(CRLF, "   9:Light blue 10:Light green 11:Light cyan 12:Light red 13:Light magenta");
			Mess_Aide += texte(CRLF, "   14:Yellow 15:White");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , colorf/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		int32_t couleurC_R = 0;
		int32_t couleurC_V = 0;
		int32_t couleurC_B = 0;

		Chaine Test_CouleurEGA;
		Param = Param.majuscules();
		// On recherche les couleurs
		couleurC_R = Param.majuscules().cherche("R:");
		couleurC_V = Param.majuscules().cherche("V:");
		if (couleurC_V < 1)
			couleurC_V = Param.majuscules().cherche("G:");
		couleurC_B = Param.majuscules().cherche("B:");
		// Et on attribue
		if (couleurC_R > 0)
			sci().UTF8_INSTANCE.utf8_CouleurF_R = arrondi(Param.milieu(couleurC_R + 2, 3).valeur());
		if (couleurC_V > 0)
			sci().UTF8_INSTANCE.utf8_CouleurF_V = arrondi(Param.milieu(couleurC_V + 2, 3).valeur());
		if (couleurC_B > 0)
			sci().UTF8_INSTANCE.utf8_CouleurF_B = arrondi(Param.milieu(couleurC_B + 2, 3).valeur());

		// Tester si c'est une couleur EGA
		Test_CouleurEGA = Param.sans_espaces_gauche().sans_espaces_droite().sans_espaces_gauche('\t').milieu(1);
		if (!Test_CouleurEGA.vide())
			noyau().DEBUG_INSTANCE.Couleur_FOND_caractere = arrondi(Test_CouleurEGA.valeur());

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Couleurs fond console choisies ", CRLF, " - Rouge ", sci().UTF8_INSTANCE.utf8_CouleurP_R, CRLF, " - Vert ", sci().UTF8_INSTANCE.utf8_CouleurP_V, CRLF, " - Bleu ", sci().UTF8_INSTANCE.utf8_CouleurP_B)
				: texte("[CpcdosC+] Selected console background color ", CRLF, " - Red ", sci().UTF8_INSTANCE.utf8_CouleurP_R, CRLF, " - Green ", sci().UTF8_INSTANCE.utf8_CouleurP_V, CRLF, " - Blue ", sci().UTF8_INSTANCE.utf8_CouleurP_B), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
		// Recuperer les Parametres
		// DEBUG(Param, Affichage, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, RetourVAR)

	}
}

// MESSAGE/  MSGBOX/
// Commande affichage d'une boite de dialogue

void _CCP_CMD__::Cmd_Message()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" message/                   Affichage une boite de dialogue graphique");
		Chaine tmp2(" msgbox/                    Display an graphical message box");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'MeSsaGe'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'afficher une boite de dialogue graphique");
			Mess_Aide += texte(CRLF, "    pour l'utilisateur. Il en existe 5 types avec 4 modes differents");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Arguments :");
			Mess_Aide += texte(CRLF, "    /Titre:Titre du message");
			Mess_Aide += texte(CRLF, "    /Erreur:Numero d'erreur");
			Mess_Aide += texte(CRLF, "    /Type:Type de message (Oui,Non,Annuler...)");
			Mess_Aide += texte(CRLF, "    /EVENEMENT:Fichier evenement");
			Mess_Aide += texte(CRLF, "    /Nom:Nom de la fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Type d'erreur associe a une icone :");
			Mess_Aide += texte(CRLF, "    - 0 : (Par defaut) Simple message");
			Mess_Aide += texte(CRLF, "    - 1 : Information");
			Mess_Aide += texte(CRLF, "    - 2 : Question");
			Mess_Aide += texte(CRLF, "    - 3 : Avertissement");
			Mess_Aide += texte(CRLF, "    - 4 : Erreur");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Evenement (Par defaut):");
			Mess_Aide += texte(CRLF, "     OK_Button_MSGBOX.click()");
			Mess_Aide += texte(CRLF, "     YES_Button_MSGBOX.click()");
			Mess_Aide += texte(CRLF, "     NO_Button_MSGBOX.click()");
			Mess_Aide += texte(CRLF, "     CANCEL_Button_MSGBOX.click()");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Type message :");
			Mess_Aide += texte(CRLF, "    - 0 : (Par defaut) ");
			Mess_Aide += texte(CRLF, "    - 1 : Boutons Oui et Non");
			Mess_Aide += texte(CRLF, "    - 2 : Boutons Oui, Non et Annuler");
			Mess_Aide += texte(CRLF, "    - 3 : Bouton OK + TexteBox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Exemple 1 - Affiche un simple message");
			Mess_Aide += texte(CRLF, "     Message/ Coucou je suis un msgbox !");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Exemple 2 - Affiche un message avec un titre + Avetissement");
			Mess_Aide += texte(CRLF, "     Message/ J'aime QUE les frites ! /TITRE:Hello /ERREUR:3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Exemple 3 - Question + Oui/Non + Evenement");
			Mess_Aide += texte(CRLF, "     Message/ Arreter l'ordi ? /ERREUR:2 /TYPE:1 /EVENEMENT:Fichier.cpc");
			Mess_Aide += texte(CRLF, "    Des que l'utilisateur va cliquer sur uns des boutons, Cpcdos");
			Mess_Aide += texte(CRLF, "    va executer la fonction CLIC() correspondant");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'MSGBOX'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fuctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to display an message box for user");
			Mess_Aide += texte(CRLF, "    There are 5 types and 4 modes");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Arguments :");
			Mess_Aide += texte(CRLF, "    /Title:Title of mesage");
			Mess_Aide += texte(CRLF, "    /Error:Error type number");
			Mess_Aide += texte(CRLF, "    /Type:Message type (yes,no,cancel..)");
			Mess_Aide += texte(CRLF, "    /EVENT:Event file");
			Mess_Aide += texte(CRLF, "    /Name:Window name");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Error type associated with an icon");
			Mess_Aide += texte(CRLF, "    - 0 : (By default) Simple message");
			Mess_Aide += texte(CRLF, "    - 1 : Information");
			Mess_Aide += texte(CRLF, "    - 2 : Question");
			Mess_Aide += texte(CRLF, "    - 3 : Caution");
			Mess_Aide += texte(CRLF, "    - 4 : Error");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Event (By default):");
			Mess_Aide += texte(CRLF, "     OK_Button_MSGBOX.click()");
			Mess_Aide += texte(CRLF, "     YES_Button_MSGBOX.click()");
			Mess_Aide += texte(CRLF, "     NO_Button_MSGBOX.click()");
			Mess_Aide += texte(CRLF, "     CANCEL_Button_MSGBOX.click()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Message type :");
			Mess_Aide += texte(CRLF, "    - 0 : (By default) ");
			Mess_Aide += texte(CRLF, "    - 1 : Yes, No buttons");
			Mess_Aide += texte(CRLF, "    - 2 : BYes, No and Cancel button");
			Mess_Aide += texte(CRLF, "    - 3 : OK button + Textbox");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Example 1 - Display an simple message");
			Mess_Aide += texte(CRLF, "     msgbox/ Hello, I'm msgbox !");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Example 2 - Display an message with title + Caution");
			Mess_Aide += texte(CRLF, "     Msgbox/ I like ONLY bananas ! /TITLE:Hello /ERROR:3");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Example 3 - Yes/No question + Event");
			Mess_Aide += texte(CRLF, "     Msgbox/ shutdown computer ? /ERROR:2 /TYPE:1 /EVENT:File.cpc");
			Mess_Aide += texte(CRLF, "    When user will click on button, cpcdos will execute");
			Mess_Aide += texte(CRLF, "    CLIC() function example");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Nettoyer les blancs

		int32_t FR_Titre = 0;
		int32_t FR_Erreur = 0;
		int32_t FR_Type = 0;
		int32_t FR_EV = 0;
		int32_t FR_Nom = 0;
		Chaine STR_FR_Titre;
		Chaine STR_FR_Erreur;
		Chaine STR_FR_Type;
		Chaine STR_FR_EV;
		Chaine STR_FR_Nom;

		int32_t EN_Titre = 0;
		int32_t EN_Erreur = 0;
		int32_t EN_Type = 0;
		int32_t EN_EV = 0;
		int32_t EN_Nom = 0;
		Chaine STR_EN_Titre;
		Chaine STR_EN_Erreur;
		Chaine STR_EN_Type;
		Chaine STR_EN_EV;
		Chaine STR_EN_Nom;

		Chaine STR_Titre;
		Chaine STR_Erreur;
		Chaine STR_Type;
		Chaine STR_EV;
		Chaine STR_Nom;
		Chaine STR_Message;

		int32_t Suite_msg = 0;

		STR_FR_Titre = "/TITRE:";
		STR_EN_Titre = "/TITLE:";
		STR_FR_Erreur = "/ERREUR:";
		STR_EN_Erreur = "/ERROR:";
		STR_FR_Type = "/TYPE:";
		STR_EN_Type = "/TYPE:";
		STR_FR_EV = "/EVENEMENT:";
		STR_EN_EV = "/EVENT:";
		STR_FR_Nom = "/NOM:";
		STR_EN_Nom = "/NAME:";

		Param = Param.sans_espaces_droite().sans_espaces_droite('\t').sans_espaces_gauche().sans_espaces_gauche('\t');

		Suite_msg = Param.cherche(" /");
		STR_Message = Param.milieu(1, Suite_msg - 1);

		FR_Titre = Param.majuscules().cherche(STR_FR_Titre);
		FR_Erreur = Param.majuscules().cherche(STR_FR_Erreur);
		FR_Type = Param.majuscules().cherche(STR_FR_Type);
		FR_EV = Param.majuscules().cherche(STR_FR_EV);
		FR_Nom = Param.majuscules().cherche(STR_FR_Nom);

		EN_Titre = Param.majuscules().cherche(STR_EN_Titre);
		EN_Erreur = Param.majuscules().cherche(STR_EN_Erreur);
		EN_Type = Param.majuscules().cherche(STR_EN_Type);
		EN_EV = Param.majuscules().cherche(STR_EN_EV);
		EN_Nom = Param.majuscules().cherche(STR_EN_Nom);

		// *** T I T R E ***

		if (FR_Titre > 0)
		{
			int32_t Suite = Param.cherche(" /", FR_Titre);

			FR_Titre += STR_FR_Titre.longueur();

			if (Suite > 0)
				STR_Titre = Param.milieu(FR_Titre, Suite - FR_Titre);	// Capturer jusqu'au prochain ' /'
			else
				STR_Titre = Param.milieu(FR_Titre);
		}
		else if (EN_Titre > 0)
		{
			int32_t Suite = Param.cherche(" /", EN_Titre);

			EN_Titre += STR_EN_Titre.longueur();

			if (Suite > 0)
				STR_Titre = Param.milieu(EN_Titre, Suite - EN_Titre);	// Capturer jusqu'au prochain ' /'
			else
				STR_Titre = Param.milieu(EN_Titre);
		}

		// *** E R R E U R ***

		if (FR_Erreur > 0)
		{
			int32_t Suite = Param.cherche(" /", FR_Erreur);

			FR_Erreur += STR_FR_Erreur.longueur();

			if (Suite > 0)
				STR_Erreur = Param.milieu(FR_Erreur, Suite - FR_Erreur);	// Capturer jusqu'au prochain ' /'
			else
				STR_Erreur = Param.milieu(FR_Erreur);
		}
		else if (EN_Erreur > 0)
		{
			int32_t Suite = Param.cherche(" /", EN_Erreur);

			EN_Erreur += STR_EN_Erreur.longueur();

			if (Suite > 0)
				STR_Erreur = Param.milieu(EN_Erreur, Suite - EN_Erreur);	// Capturer jusqu'au prochain ' /'
			else
				STR_Erreur = Param.milieu(EN_Erreur);
		}

		// *** T Y P E ***

		if (FR_Type > 0)
		{
			int32_t Suite = Param.cherche(" /", FR_Type);

			FR_Type += STR_FR_Type.longueur();

			if (Suite > 0)
				STR_Type = Param.milieu(FR_Type, Suite - FR_Type);	// Capturer jusqu'au prochain ' /'
			else
				STR_Type = Param.milieu(FR_Type);
		}
		else if (EN_Type > 0)
		{
			int32_t Suite = Param.cherche(" /", EN_Type);

			EN_Type += STR_EN_Type.longueur();

			if (Suite > 0)
				STR_Type = Param.milieu(EN_Type, Suite - EN_Type);	// Capturer jusqu'au prochain ' /'
			else
				STR_Type = Param.milieu(EN_Type);
		}

		// *** E V E N E M E N T ***

		if (FR_EV > 0)
		{
			int32_t Suite = Param.cherche(" /", FR_EV);

			FR_EV += STR_FR_EV.longueur();

			if (Suite > 0)
				STR_EV = Param.milieu(FR_EV, Suite - FR_EV);	// Capturer jusqu'au prochain ' /'
			else
				STR_EV = Param.milieu(FR_EV);
		}
		else if (EN_EV > 0)
		{
			int32_t Suite = Param.cherche(" /", EN_EV);

			EN_EV += STR_EN_EV.longueur();

			if (Suite > 0)
				STR_EV = Param.milieu(EN_EV, Suite - EN_EV);	// Capturer jusqu'au prochain ' /'
			else
				STR_EV = Param.milieu(EN_EV);
		}

		// *** N O M ***

		if (FR_Nom > 0)
		{
			int32_t Suite = Param.cherche(" /", FR_Nom);

			FR_Nom += STR_FR_Nom.longueur();

			if (Suite > 0)
				STR_Nom = Param.milieu(FR_Nom, Suite - FR_Nom);	// Capturer jusqu'au prochain ' /'
			else
				STR_Nom = Param.milieu(FR_Nom);
		}
		else if (EN_Nom > 0)
		{
			int32_t Suite = Param.cherche(" /", EN_Nom);

			EN_Nom += STR_EN_Nom.longueur();

			if (Suite > 0)
				STR_Nom = Param.milieu(EN_Nom, Suite - EN_Nom);	// Capturer jusqu'au prochain ' /'
			else
				STR_Nom = Param.milieu(EN_Nom);
		}

		sci().creer_Msgbox(STR_Nom, STR_Message, STR_Titre, arrondi(STR_Erreur.valeur()), arrondi(STR_Type.valeur()), STR_EV, _CLE_);

		// Scope
		// Dim handle_num 	as Integer
		// Dim Arguments 	as String = STR_Message

		// Concatener les arguments selon ce qui a ete ecrit
		// if NOT STR_Titre = "" Then 	Arguments += "," & STR_Titre
		// if NOT STR_Erreur = "" Then Arguments += "," & STR_Erreur
		// if NOT STR_Type = "" Then 	Arguments += "," & STR_Type
		// if NOT STR_EV = "" Then 	Arguments += "," & STR_EV
		// if NOT STR_Nom = "" Then 	Arguments += "," & STR_Nom

		// Pour recuperer le numero de PID si le @# a ete definit
		// if NOT CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour = "" Then
		// CpcdosCP_SHELL("@#" & CPCDOS_INSTANCE.DEBUG_INSTANCE.LeRetour & " txt/ /F:Gui.MsgBox(" & Arguments & ")", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		// Else
		// CpcdosCP_SHELL("txt/ /F:Gui.MsgBox(" & Arguments & ")", _CLE_, NIVEAU_CCP, Param_1, Param_2)
		// End if

		// End Scope

	}
}
