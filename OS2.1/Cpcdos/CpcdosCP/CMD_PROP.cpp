#include "commande.h"

// Commandes CpcdosC+ : Proprietes des objets graphiques
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// .TITRE  .TITLE

void _CCP_CMD__::Cmd_Prop_Titre()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> Titre              Donner un titre a une fenetre");
		Chaine tmp2("  GUI -> Title              Put title on Window");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Titre'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique t-elle qu'une fenetre, permet de nommer la barre de titre de la fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Title'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, as window");
			Mess_Aide += texte(CRLF, "    allow to name title bar of window");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_TITRE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .NOM  .NAME

void _CCP_CMD__::Cmd_Prop_Nom()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> nom                Nom du processus / objet");
		Chaine tmp2("  GUI -> name               Process / Object name");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Nom'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de nommer le nom du processus si vous creez une fenetre");
			Mess_Aide += texte(CRLF, "    ou bien le nom d'instance si c'est un objet");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Title'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to name");
			Mess_Aide += texte(CRLF, "    your process if it's a window, and instance name if it's an object.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_NOM=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .TEXTE  .TEXT

void _CCP_CMD__::Cmd_Prop_Texte()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> texte              Texte graphique de l'objet");
		Chaine tmp2("  GUI -> text               Graphic text object");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Texte'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet d'inclure du texte dans une propriete le supportant.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/' 'imagebox'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Text'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to include");
			Mess_Aide += texte(CRLF, "    text in your graphical object who support this.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_TEXTE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .PID

void _CCP_CMD__::Cmd_Prop_Pid()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> pid                Numero du processus parent/hote");
		Chaine tmp2("  GUI -> pid                Parent/host process number");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.ProcessusIDentification'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de selectionner un processus parent. Ceci vous permet");
			Mess_Aide += texte(CRLF, "    d'heberger votre fenetre graphique.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre est NUL :");
			Mess_Aide += texte(CRLF, "   - Pour une fenetre, il prendra le numero de PID parent du thread executif");
			Mess_Aide += texte(CRLF, "   - Pour un objet, IDEM, mais seulement si le nuemro de handle correspond a la fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.ProcessIDentification'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to select");
			Mess_Aide += texte(CRLF, "    parent process. This allow you to hosting your window.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is NULL");
			Mess_Aide += texte(CRLF, "   - For a window, it takes executive thread PID parent number.");
			Mess_Aide += texte(CRLF, "   - For an object, IDEM, but only if handle number match with window handle.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_PID=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .HANDLE

void _CCP_CMD__::Cmd_Prop_Handle()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> handle             Numero du processus parent/hote");
		Chaine tmp2("  GUI -> handle             Parent/host process number");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Handle'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de preciser sous quel numero de handle l'objet devra");
			Mess_Aide += texte(CRLF, "    etre heberge. Fonctionne uniquement si le numero handle correspond a une fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre est NUL :");
			Mess_Aide += texte(CRLF, "   - Pour une fenetre, elle meme heberge sur le handle du bureau");
			Mess_Aide += texte(CRLF, "   - Pour un objet, une erreur se produira. Un objet doit etre heberge dans une fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Handle'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to select");
			Mess_Aide += texte(CRLF, "    handle window (for hosting objects). Works only if handle number match with a window.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is NULL");
			Mess_Aide += texte(CRLF, "   - For a window, her will hosted on desktop handle.");
			Mess_Aide += texte(CRLF, "   - For an object, an error will occur. An object must hosted on window.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_HANDLE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .VALEUR  .VALUE

void _CCP_CMD__::Cmd_Prop_Valeur()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> Valeur             Valeur attendu d'un objet");
		Chaine tmp2("  GUI -> Value              Expected object value");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Valeur'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de preciser une valeur attendue");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre est NULL ou non indiquee, par defaut elle sera a '0'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'BarreProgression/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/ , fenetre/ , bouton/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Value'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to put");
			Mess_Aide += texte(CRLF, "    an expected value");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is NULL, the value will be to '0'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'ProgressBar/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/ , button/ , window/ ");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:VALEUR=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .PARAMETRES  .PARAMETERS

void _CCP_CMD__::Cmd_Prop_Parametres()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> type               Type de fenetre graphique");
		Chaine tmp2("  GUI -> type               Graphic window type");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Parametres'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet d'ajouter des parametres a la creation d'un objet ou fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voici les differents type de fenetres:");
			Mess_Aide += texte(CRLF, "   - TYPE:1 : Fenetre normale (PAR DEFAUT)");
			Mess_Aide += texte(CRLF, "   - TYPE:2 : Fenetre sans le conteneur visible ");
			Mess_Aide += texte(CRLF, "   - TYPE:3 : Fenetre sans le bitmap de titre visible");
			Mess_Aide += texte(CRLF, "   - TYPE:4 : Fenetre sans le conteneur et le bitmap de titre visible");
			Mess_Aide += texte(CRLF, "   - TYPE:5 : Fenetre sans barre de titre");
			Mess_Aide += texte(CRLF, "   - TYPE:6 : Fenetre sans barre de titre et sans conteneur visible");
			Mess_Aide += texte(CRLF, "   - BORD:1    : Bordure autour de la fenetre. (PAR DEFAUT)");
			Mess_Aide += texte(CRLF, "   - BORD:0    : Sans bordure autour de la fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Pour un picturebox:");
			Mess_Aide += texte(CRLF, "   - IMGAUTO:0 : Affichage normale (PAR DEFAUT)");
			Mess_Aide += texte(CRLF, "   - IMGAUTO:1 : Affichage avec les dimentions du picturebox qui s'adaptent a l'image.");
			Mess_Aide += texte(CRLF, "   - IMGAUTO:2 : Affichage avec les dimentions de l'image qui s'adaptend au picturebox.");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Parameters'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    parameters for object or window.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  This is type of window.");
			Mess_Aide += texte(CRLF, "   - TYPE:1 : Normal window (BY DEFAULT)");
			Mess_Aide += texte(CRLF, "   - TYPE:2 : Window without visible contener.");
			Mess_Aide += texte(CRLF, "   - TYPE:3 : Window without bitmap tible visible.");
			Mess_Aide += texte(CRLF, "   - TYPE:4 : Window without visible contener and visible bitmap.");
			Mess_Aide += texte(CRLF, "   - TYPE:5 : Window without title bar.");
			Mess_Aide += texte(CRLF, "   - TYPE:6 : Window without title bar and without visible contener.");
			Mess_Aide += texte(CRLF, "   - BORD:1    : Border arround window. (BY DEFAULT)");
			Mess_Aide += texte(CRLF, "   - BORD:0    : Without border arround window.");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  For a picturebox");
			Mess_Aide += texte(CRLF, "   - IMGAUTO:0 : Normal displaying (BY DEFAULT)");
			Mess_Aide += texte(CRLF, "   - IMGAUTO:1 : Displaying with picturebox dimentions who adapts with image dimentions.");
			Mess_Aide += texte(CRLF, "   - IMGAUTO:2 : Displaying with image dimentions who adapts with picturebox dimentions.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_TYPE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .COULEURFENETRE  .WINDOWCOLOR

void _CCP_CMD__::Cmd_Prop_Couleurfenetre()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> couleurfenetre     Couleur de la fenetre");
		Chaine tmp2("  GUI -> windowcolor        Window color");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.CouleurFenetre'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la couleur de la fenetre de maniere general en RVB.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, la fenetre sera de couleur grise/blanche.");
			Mess_Aide += texte(CRLF, "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:");
			Mess_Aide += texte(CRLF, "    CouleurFenetre = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.WindowColor'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    a general window color in RGB.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be gray/white color. ");
			Mess_Aide += texte(CRLF, "  You must specify RGB color type with 3 digit for each. ex: ");
			Mess_Aide += texte(CRLF, "   WindowColor = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "   Even if color is zero, you must specify 3 digits '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_COULEURFENETRE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .COULEURFOND  .BACKCOLOR

void _CCP_CMD__::Cmd_Prop_Couleurfond()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> couleurfond        Couleur du conteneur de la fenetre");
		Chaine tmp2("  GUI -> windowcolor        Window container color");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.CouleurFond'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la couleur du fond du conteneur de la fenetre.");
			Mess_Aide += texte(CRLF, "    Le conteneur c'est la ou vont se trouver vos objets graphiques");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, le fond sera de couleur grise.");
			Mess_Aide += texte(CRLF, "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:");
			Mess_Aide += texte(CRLF, "    CouleurFenetre = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.WindowColor'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    The color of the window of container.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be gray color. ");
			Mess_Aide += texte(CRLF, "  You must specify RGB color type with 3 digit for each. ex: ");
			Mess_Aide += texte(CRLF, "   WindowColor = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "   Even if color is zero, you must specify 3 digits '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_COULEURFOND=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .COULEURTITRE  .TITLECOLOR

void _CCP_CMD__::Cmd_Prop_Couleurtitre()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> couleurtitre       Couleur du titre de la fenetre");
		Chaine tmp2("  GUI -> windowcolor        Color of title of the windows");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.CouleurTitre'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la couleur des caracteres du titre de la fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, le fond sera de couleur grise.");
			Mess_Aide += texte(CRLF, "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:");
			Mess_Aide += texte(CRLF, "    CouleurTitre = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.TitleColor'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the color of title in window title bar.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be black. ");
			Mess_Aide += texte(CRLF, "  You must specify RGB color type with 3 digit for each. ex: ");
			Mess_Aide += texte(CRLF, "   TitleColor = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "   Even if color is zero, you must specify 3 digits '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_COULEURTITRE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .COULEURTEXTE  .TEXTCOLOR

void _CCP_CMD__::Cmd_Prop_Couleurtexte()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> couleurtexte       Couleur du titre de la fenetre");
		Chaine tmp2("  GUI -> textcolor          Color of title of the windows");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.CouleurTitre'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la couleur des caracteres du texte de l'objet");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, le fond sera de couleur grise.");
			Mess_Aide += texte(CRLF, "  Vous devez specifier un code de couleur du type RVB avec 3 chiffres pour chaque. Ex:");
			Mess_Aide += texte(CRLF, "    CouleurTexte = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "  Meme si la couleur est zero, vous devez specifier 3 chiffres '000'");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.TitleColor'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the color of text in gui object.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be black. ");
			Mess_Aide += texte(CRLF, "  You must specify RGB color type with 3 digit for each. ex: ");
			Mess_Aide += texte(CRLF, "   TextColor = " "\"" "120,050,000" "\"");
			Mess_Aide += texte(CRLF, "   Even if color is zero, you must specify 3 digits '000'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_COULEURTEXTE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .ICONE  .ICON

void _CCP_CMD__::Cmd_Prop_Icone()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> icone              Icone de la fenetre");
		Chaine tmp2("  GUI -> icon               Window icon");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.ICONE'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir une icone representative a la fenetre");
			Mess_Aide += texte(CRLF, "   Format PNG, BMP et JPG accepte! Les dimentions recommandes est de 16x16");
			Mess_Aide += texte(CRLF, "   Si votre icone ne respecte pas ces dimentions, Cpcdos va l'ajuster automatiquement. ");
			Mess_Aide += texte(CRLF, "    Oui.. chaque jours, 1 developpeurs sur 3 est touche par de la flemardise..  moi en particulier :P");
			Mess_Aide += texte(CRLF, "    et oui, une maladie la plus dangereuse au monde #StopFlemardise.com");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, ou que l'icone n'est pas disponible l'icone");
			Mess_Aide += texte(CRLF, "   par defaut sera ICO_DEF.PNG.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.ICON'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the icon of your window. PNG, JPG and BMP formats are accepted! The recommanded");
			Mess_Aide += texte(CRLF, "    resolution is 16x16. If this resolution is not respected, Cpcdos will");
			Mess_Aide += texte(CRLF, "    re-work automatically for adapting your icon.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, your window will use default icon ICO_DEF.PNG");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:ICONE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .IMGTITRE  .TITLEIMG

void _CCP_CMD__::Cmd_Prop_Imgtitre()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> imgtitre           Image de fond de la barre de titre");
		Chaine tmp2("  GUI -> titleimg           background image of title");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.IMGTITRE'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir votre image de la barre de titre de fond");
			Mess_Aide += texte(CRLF, "    de votre fenetre.");
			Mess_Aide += texte(CRLF, "   Format PNG, BMP et JPG sont acceptes!");

			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, la barre sera transparente.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.TITLEIMG'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the image background of your title bar of you window.");
			Mess_Aide += texte(CRLF, "    PNG, JPG and BMP formats are accepted!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, the title bar will be transparently");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:IMGTITRE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .IMAGE

void _CCP_CMD__::Cmd_Prop_Image()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> image              Image du conteneur");
		Chaine tmp2("  GUI -> image              Container image");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.IMAGE'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir votre image du conteneur de votre objet ou ");
			Mess_Aide += texte(CRLF, "    de votre fenetre.");
			Mess_Aide += texte(CRLF, "   Format PNG, BMP et JPG sont acceptes!");

			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, le conteneur reste neutre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.IMAGE'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the image in your container for your objects or your window");
			Mess_Aide += texte(CRLF, "    PNG, JPG and BMP formats are accepted!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, container remains neutral.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:IMAGE=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .OPACITE  .OPACITY

void _CCP_CMD__::Cmd_Prop_Opacite()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> opacite            Opacite(Alpha) de l'objet/fenetre");
		Chaine tmp2("  GUI -> opacity            Window/object opacity");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.OPACITE'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la transparence de votre fenetre ou objet");
			Mess_Aide += texte(CRLF, "    de votre fenetre.");
			Mess_Aide += texte(CRLF, "     Valeurs 0:Transparent <--> 255:Opaque");

			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, il sera par defaut a 255");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.OPACITY'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    transparency of your window or gui elements");
			Mess_Aide += texte(CRLF, "     Values 0:Transparent <--> 255:Opaque");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, the default value is 255");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_ALPHA=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .PX

void _CCP_CMD__::Cmd_Prop_Px()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> px                 Position horizontale");
		Chaine tmp2("  GUI -> px                 Horizontal position");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.PositionX'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la position horizontale de la fenetre sur la zone");
			Mess_Aide += texte(CRLF, "    horizontale de l'ecran, ou votre object sur la zone horizontale de la fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, la fenetre sera place de maniere recursif.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.PositionX'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the horizontal position of your window in horizontal screen area");
			Mess_Aide += texte(CRLF, "    or an object position in the horizontal area of the window.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be positioned in a recursive position.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);
		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_PX=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .PY

void _CCP_CMD__::Cmd_Prop_Py()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> py                 Position verticale");
		Chaine tmp2("  GUI -> py                 Vertical position");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.PositionY'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la position verticale de la fenetre sur la zone");
			Mess_Aide += texte(CRLF, "    verticale de l'ecran, ou votre object sur la zone verticale de la fenetre.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, la fenetre sera place de maniere recursif.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.PositionX'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the vertical position of your window in vertical screen area");
			Mess_Aide += texte(CRLF, "    or an object position in the vertical area of the window.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be positioned in a recursive position.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_PY=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .TX  .SX

void _CCP_CMD__::Cmd_Prop_Tx()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> tx                 Taille horizontale");
		Chaine tmp2("  GUI -> sx                 Horizontal size");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.TailleX'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la taille horizontale de votre fenetre ou objet.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, la fenetre sera taillee a '100' pixels");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.SizeX'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the horizontal size of your window or your object.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be sized at '100' pixels");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_TX=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .TY  .SY

void _CCP_CMD__::Cmd_Prop_Ty()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> ty                 Taille verticale");
		Chaine tmp2("  GUI -> sy                 Vertical size");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.TailleY'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de choisir la taille verticale de votre fenetre ou objet.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce parametre n'est pas specifie, la fenetre taillee a '150' pixels");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Voir la commande 'fenetre/'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.SizeY'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to choice");
			Mess_Aide += texte(CRLF, "    the vertical size of your window, or object");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this parameter is not specified, window will be sized at '150' pixels");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   -> Seeing 'window/' command");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_TY=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}

// .EVENEMENT  .EVENT

void _CCP_CMD__::Cmd_Prop_Evenement()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1("  IUG -> evenement          Fichier contenant les fonctions d'evenements");
		Chaine tmp2("  GUI -> event              File with events functions");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  '.Evenement'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande utilisable uniquement pendant l'incription d'une propriete");
			Mess_Aide += texte(CRLF, "    graphique, permet de definir le fichier source contenant les fonctions evenementielles.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Un evenement est une interaction graphique ou automatique entre les objets");
			Mess_Aide += texte(CRLF, "   et l'utilisateur. Par exemple des que l'utilisateur clique sur un bouton,");
			Mess_Aide += texte(CRLF, "   nomme 'MonBouton' avec la propriete .EVENEMENT definit sur 'MonFichier.cpc', il cherchera la ligne");
			Mess_Aide += texte(CRLF, "   'FONCTION/ MonBouton.CLIC()' dans le fichier 'MonFichier.cpc'.");
			Mess_Aide += texte(CRLF, "   si cette fonction n'est pas trouve, le programme continue son execution.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Si ce propriete n'est pas specifie, aucun evenement sera donc possible !");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : picturebox/ , textebox/ , textebloc/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  '.Event'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command usable only during registering graphic properties, allow to define");
			Mess_Aide += texte(CRLF, "    source file, with event content function.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  An event is a graphic ou automatic interaction between objects and user. Example");
			Mess_Aide += texte(CRLF, "   when user clic on a button called 'MyButton' with .EVENT propertie defined to 'MyFile.cpc',");
			Mess_Aide += texte(CRLF, "   he search this line 'FUNCTION/ MyButton.CLIC()' in 'MyFile.cpc'.");
			Mess_Aide += texte(CRLF, "   If this file is not found, program continue execution.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  If this propertie is not specified, no event will be possible! ");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : picturebox/ , textbox/ , textbloc/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		// Retourner le contenu des quotes des proprietes graphiques
		Chaine Retour_quotes = ccp().get_DonneesQuotesPROP_GUI(Param);
		if (Param.cherche("\"") <= 0)
			Retour_quotes = texte("#@#RETOUR-VAL#", dbg().LeRetour);

		// Verifier qu'il n'y a pas eu d'erreurs
		if (Retour_quotes != "-1~#ERR")
			Retour_CMD = texte("IUG:PROP_EVENEMENT=", Retour_quotes);
		else
		{
			Message_erreur = ERRAVT("AVT_065", 0);
			journal(texte("[CpcdosC+] AVT_065 : ", Message_erreur, ". Commande:", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
		}

	}
}
