#include "commande.h"

// Commandes CpcdosC+ : Variables, fonctions et conditions
// Une methode par commande, appelee par _CCP_CMD__.Executer() (CCP_CMD.cpp)
// Ecrit a l'origine dans CpcdosCP_SHELL(), par Sebastien FAVIER

// FIX/  SET/
// Commande pour fixer une variable CpcdosC+

void _CCP_CMD__::Cmd_Set()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" fix/                       Cree ou modifie une variable ou de(s) tableau(x)");
		Chaine tmp2(" set/                       Create or modify a variable or array(s)");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'FIXer'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer ou modifier une variable ou de(s) tableau(x)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   fix/ Ma_Variable = Johann");
			Mess_Aide += texte(CRLF, "   txt/ Salut %Ma_variable% !");
			Mess_Aide += texte(CRLF, "  Supprimer une variable/tableau:");
			Mess_Aide += texte(CRLF, "   fix/ /S Ma_variable");
			Mess_Aide += texte(CRLF, "  Poser une question a l'utilisateur:");
			Mess_Aide += texte(CRLF, "   fix/ /q Ma_Variable");
			Mess_Aide += texte(CRLF, "  Attendre la pression d'une touche (bloquant) :");
			Mess_Aide += texte(CRLF, "   fix/ /atouche Ma_Variable");
			Mess_Aide += texte(CRLF, "  Recuperer le contenu du buffer du clavier (non bloquant)");
			Mess_Aide += texte(CRLF, "   fix/ /touche Ma_Variable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple tableau :");
			Mess_Aide += texte(CRLF, "   fix/ Mon_Tableau[0] = Toto");
			Mess_Aide += texte(CRLF, "   fix/ Mon_Tableau[1] = Tata");
			Mess_Aide += texte(CRLF, "   fix/ Mon_Tableau[2] = titi");
			Mess_Aide += texte(CRLF, "   txt/ Contenu du tableau 1:%Mon_Tableau[0]% 2:%Mon_Tableau[1]% 3:%Mon_Tableau[2]% ");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Sortie :");
			Mess_Aide += texte(CRLF, "   Contenu du tableau 1:Toto 2:Tata 3:titi");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " A savoir: Les nom de variables contenant " "\"" "_, ., -, $, /, \\, (, ), [, ], ~, &, #, ^, @" "\"" " sont autorises");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , ccp/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create a variable or array(s)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Simple exemple :");
			Mess_Aide += texte(CRLF, "   set/ My_Variable = Johann");
			Mess_Aide += texte(CRLF, "   txt/ Hi %My_variable% !");
			Mess_Aide += texte(CRLF, "  Delete variable/array:");
			Mess_Aide += texte(CRLF, "   set/ /S My_variable");
			Mess_Aide += texte(CRLF, "  Asking user :");
			Mess_Aide += texte(CRLF, "   set/ /q My_Variable");
			Mess_Aide += texte(CRLF, "   Wait key press (Blocking):");
			Mess_Aide += texte(CRLF, "   set/ /wkey My_Variable");
			Mess_Aide += texte(CRLF, "   Ckeck keyboard buffer content (no blocking):");
			Mess_Aide += texte(CRLF, "   set/ /key My_Variable");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple tableau :");
			Mess_Aide += texte(CRLF, "   set/ My_Array[0] = Toto");
			Mess_Aide += texte(CRLF, "   set/ My_Array[1] = Tata");
			Mess_Aide += texte(CRLF, "   set/ My_Array[2] = titi");
			Mess_Aide += texte(CRLF, "   txt/ Array content 1:%My_Array[0]% 2:%My_Array[1]% 3:%My_Array[2]% ");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Results :");
			Mess_Aide += texte(CRLF, "   Array content 1:Toto 2:Tata 3:titi");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " To know: Variable names contenting " "\"" "_, ., -, $, /, \\, (, ), [, ], ~, &, #, ^, @" "\"" " are authorized");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , ccp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;

	{
		bool RapidAdd = false;
		int32_t PosPP = 0;
		int32_t PosMM = 0;
		int32_t PosEgale = 0;	// 587
		int32_t PosSupprimer = 0;	// 571
		int32_t PosATouche_EN = 0;
		int32_t PosTouche_EN = 0;
		int32_t PosQuestion = 0;
		int32_t PosATouche = 0;
		int32_t PosTouche = 0;

		int32_t index = 0;

		Chaine Nom_Variable_a_FIXER;
		Chaine Donnees_Variables_de_FIX;

		PosEgale = Param.cherche("=");

		PosPP = Param.majuscules().cherche("++");	// Ajouter +1 a une variable
		PosMM = Param.majuscules().cherche("--");	// Ajouter -1 a une variable
		if (PosPP > 0 || PosMM > 0)
			RapidAdd = true;

		PosQuestion = Param.majuscules().cherche("/Q");	// Poser une question a l'utilisateur
		if (PosQuestion > 0)
		{
			if (Param.majuscules().cherche("/Q ") > 0)
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosQuestion < PosEgale)	// et qu'il soit apres le /s
					{
						if (Param.majuscules().cherche(" /Q ") > PosQuestion)
						{
							Message_erreur = ERRAVT("AVT_056", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
					else
						PosQuestion = 0;
				}
			}
			else
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosQuestion < PosEgale)	// et qu'il soit apres le /s
					{
						Message_erreur = ERRAVT("AVT_049", 0);
						journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
					else
						PosQuestion = 0;
				}
			}
		}

		PosATouche = Param.majuscules().cherche("/ATOUCHE");	// Attendre la pression d'une touche
		if (PosATouche > 0)
		{
			if (Param.majuscules().cherche("/ATOUCHE ") > 0)
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosATouche < PosEgale)	// et qu'il soit apres le /s
					{
						if (Param.majuscules().cherche(" /ATOUCHE ") > PosATouche)
						{
							Message_erreur = ERRAVT("AVT_056", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
					else
						PosATouche = 0;
				}
			}
			else
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosATouche < PosEgale)	// et qu'il soit apres le /s
					{
						Message_erreur = ERRAVT("AVT_049", 0);
						journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
					else
						PosATouche = 0;
				}
			}
		}

		PosTouche = Param.majuscules().cherche("/TOUCHE");	// Ckecker le contenu du buffer
		if (PosTouche > 0)
		{
			if (Param.majuscules().cherche("/TOUCHE ") > 0)
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosTouche < PosEgale)	// et qu'il soit apres le /TOUCHE
					{
						if (Param.majuscules().cherche(" /TOUCHE ") > PosTouche)
						{
							Message_erreur = ERRAVT("AVT_056", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
					else
						PosTouche = 0;
				}
			}
			else
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosTouche < PosEgale)	// et qu'il soit apres le /s
					{
						Message_erreur = ERRAVT("AVT_049", 0);
						journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
					else
						PosTouche = 0;
				}
			}
		}

		PosATouche_EN = Param.majuscules().cherche("/WKEY");	// Attendre la pression d'une touche
		if (PosATouche_EN > 0)
		{
			if (Param.majuscules().cherche("/WKEY ") > 0)
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosATouche_EN < PosEgale)	// et qu'il soit apres le /WKEY
					{
						if (Param.majuscules().cherche(" /WKEY ") > PosATouche_EN)
						{
							Message_erreur = ERRAVT("AVT_056", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
					else
						PosATouche_EN = 0;
				}
			}
			else
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosATouche_EN < PosEgale)	// et qu'il soit apres le /s
					{
						Message_erreur = ERRAVT("AVT_049", 0);
						journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
					else
						PosATouche_EN = 0;
				}
			}
		}

		PosTouche_EN = Param.majuscules().cherche("/KEY");	// Ckecker le contenu du buffer
		if (PosTouche_EN > 0)
		{
			if (Param.majuscules().cherche("/KEY ") > 0)
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosTouche_EN < PosEgale)	// et qu'il soit apres le /KEY
					{
						if (Param.majuscules().cherche(" /KEY ") > PosTouche_EN)
						{
							Message_erreur = ERRAVT("AVT_056", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
					else
						PosTouche_EN = 0;
				}
			}
			else
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosTouche_EN < PosEgale)	// et qu'il soit apres le /s
					{
						Message_erreur = ERRAVT("AVT_049", 0);
						journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
					else
						PosTouche_EN = 0;
				}
			}
		}

		PosSupprimer = Param.majuscules().cherche("/S");	// Supprimer une variable
		if (PosSupprimer > 0)
		{
			if (Param.majuscules().cherche("/S ") > 0)
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosSupprimer < PosEgale)	// et qu'il soit apres le /s
					{
						if (Param.majuscules().cherche(" /S ") > PosSupprimer)
						{
							Message_erreur = ERRAVT("AVT_049", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
					else
						PosSupprimer = 0;
				}
			}
			else
			{
				if (PosEgale > 0)	// si = est present
				{
					if (PosEgale > PosSupprimer)
					{
						Message_erreur = ERRAVT("AVT_049", 0);
						journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
						return;
					}
					else
						PosSupprimer = 0;
				}
			}
		}

		// Gerer le probleme de placement du signe '='
		if (PosEgale > 0)
		{
			if (Param.cherche("=") > 0)
			{
				if (Param.cherche("=") > PosEgale)
				{
					Message_erreur = ERRAVT("AVT_048", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
			else
			{
				Message_erreur = ERRAVT("AVT_048", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
		}

		// Si l'utilisateur rentre tard le soir d'une soiree bien arrosee et
		// completement torche entre une commande du type :
		// fix/ /s mariable = contenu wtf
		if (PosEgale > PosSupprimer)
		{
			if (PosEgale > 0)
			{
				if (PosSupprimer > 0)
				{
					Message_erreur = ERRAVT("AVT_049", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
		}

		if (PosEgale > PosQuestion)
		{
			if (PosEgale > 0)
			{
				if (PosQuestion > 0)
				{
					Message_erreur = ERRAVT("AVT_048", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
		}

		if (PosEgale > PosTouche)
		{
			if (PosEgale > 0)
			{
				if (PosTouche > 0)
				{
					Message_erreur = ERRAVT("AVT_048", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
		}

		if (PosEgale > PosATouche)
		{
			if (PosEgale > 0)
			{
				if (PosATouche > 0)
				{
					Message_erreur = ERRAVT("AVT_048", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
		}

		if (PosEgale > PosTouche_EN)
		{
			if (PosEgale > 0)
			{
				if (PosTouche_EN > 0)
				{
					Message_erreur = ERRAVT("AVT_048", 0);
					journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
					return;
				}
			}
		}

		// Si variable++ variable--
		if (PosEgale < 1 && PosATouche < 1 && PosTouche_EN < 1 && PosQuestion < 1 && PosSupprimer < 1)
		{
			if (RapidAdd)
			{
				double VariableCalc = 0;
				Chaine VariableCalc_STR;

				// Il s'agit d'un ++
				if (PosPP > 0)
				{
					VariableCalc_STR = Param.milieu(1, PosPP - 1).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
					if (VariableCalc_STR.longueur() > 0)
					{
						VariableCalc = ccp().CCP_Lire_Variable(VariableCalc_STR, Niveau_2, _CLE_).valeur();

						VariableCalc += 1;

						Retour_CMD = ccp().CpcdosCP_SHELL(texte("SET/ ", VariableCalc_STR, " = ", VariableCalc), _CLE_, Niveau_2, Param_1, Chaine(Param_2));
					}
					else
						journal(en_francais()
							? texte("[CpcdosC+] Impossible d'additionner. " "\"", Commande, "\"" ".")
							: texte("[CpcdosC+] Unable to add " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });

					return;
				}
				else if (PosMM > 0)
				{
					// Il s'agit d'un --
					VariableCalc_STR = Param.milieu(1, PosMM - 1).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
					if (VariableCalc_STR.longueur() > 0)
					{
						VariableCalc = ccp().CCP_Lire_Variable(VariableCalc_STR, Niveau_2, _CLE_).valeur();

						VariableCalc -= 1;

						Retour_CMD = ccp().CpcdosCP_SHELL(texte("SET/ ", VariableCalc_STR, " = ", VariableCalc), _CLE_, Niveau_2, Param_1, Chaine(Param_2));
					}
					else
						journal(en_francais()
							? texte("[CpcdosC+] Impossible de soustraire. " "\"", Commande, "\"" ".")
							: texte("[CpcdosC+] Unable to substract. " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				}

				return;
			}
			else
			{
				Message_erreur = ERRAVT("AVT_083", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
		}

		if (PosTouche > 0 || PosTouche_EN > 0)
		{
			// Si on veut juste le contenu du buffer
			Chaine VariableQuestion;
			Chaine KeyBuffer;

			if (PosTouche > 0)
				VariableQuestion = Param.milieu(PosTouche + 8).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
			else if (PosTouche_EN > 0)
				VariableQuestion = Param.milieu(PosTouche + 5).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
			else
			{
				journal("[CpcdosC+] ERR IND_1.", Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			KeyBuffer = lire_clavier();

			if (KeyBuffer.vide())
				KeyBuffer = "\\#NULL";

			Retour_CMD = ccp().CpcdosCP_SHELL(texte("SET/ ", VariableQuestion, " = ", KeyBuffer), _CLE_, Niveau_2, Param_1, Chaine(Param_2));

			return;
		}

		if ((PosQuestion > 0 || PosATouche > 0) || PosATouche_EN > 0)
		{
			// Si un veut une reponse de la part de l'utilisateur
			// Si on est en graphique, un messagebox apparait, si on est en console le message console apparait
			Chaine VariableQuestion;

			// On recupere la variable en supprimant les espace et TABs
			if (PosATouche > 0)
				VariableQuestion = Param.milieu(PosATouche + 9).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
			else if (PosATouche_EN > 0)
				VariableQuestion = Param.milieu(PosATouche_EN + 6).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
			else if (PosQuestion > 0)
				VariableQuestion = Param.milieu(PosQuestion + 3).sans_espaces_gauche('\t').sans_espaces_gauche().sans_espaces_droite().sans_espaces_droite('\r').sans_espaces_droite('\n');
			else
			{
				journal("[CpcdosC+] ERR IND_2.", Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// Faire sorte que quand on est en mode console, si une 2eme application
			// utilise cette commande, elle se met en pause.
			noyau().CONSOLE_INSTANCE.FIXQuestion = VariableQuestion;
			noyau().CONSOLE_INSTANCE.FIXQuestion_TOCK = 0;
			noyau().CONSOLE_INSTANCE.FIXQuestion_CLE_ = _CLE_;
			noyau().CONSOLE_INSTANCE.FIXQuestion_NIVEAU_CCP = NIVEAU_CCP;
			noyau().CONSOLE_INSTANCE.FIXQuestion_Param_1 = Param_1;
			noyau().CONSOLE_INSTANCE.FIXQuestion_Param_2 = Param_2;

			// Vider le contenu du buffer
			noyau().CONSOLE_INSTANCE.Buffer_commande.vider();
			noyau().CONSOLE_INSTANCE.Curseur_Pos = 0;
			noyau().CONSOLE_INSTANCE.Saisie_Taille = 0;

			{
				// Creer une instance de _STRUCT_THREAD_Cpcdos_OSx__, remplir le donnees
				uint32_t _TID_Console_QUESTION = 0;
				Local<_STRUCT_THREAD_Cpcdos_OSx__> INSTANCE_STRUCT_THREAD;
				// Remplir la structure
				INSTANCE_STRUCT_THREAD.Nom = "THREAD__GetTouche";	// Nom du thread
				INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(THREAD__GetTouche);	// Adresse memoire
				INSTANCE_STRUCT_THREAD.PROC_ID = Auth_PID;	// PID du processus parent
				INSTANCE_STRUCT_THREAD.OS_ID = noyau().get_id_OS();	// ID de l'OS
				INSTANCE_STRUCT_THREAD.THREAD_ID = Auth_TID;
				INSTANCE_STRUCT_THREAD.USER_ID = noyau().get_id_Utilisateur();	// ID de l'user
				INSTANCE_STRUCT_THREAD.KERNEL_ID = Auth_Kernel;	// ID du kernel

				INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_ASSEZ_HAUTE;
				INSTANCE_STRUCT_THREAD.handle = 0;	// Argument pour CPinti Core
				INSTANCE_STRUCT_THREAD.ARG_CP = nullptr;	// Argument pour CPinti Core
				INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
				INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
				INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
				INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
				INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;
				INSTANCE_STRUCT_THREAD.ARG_6 = nullptr;

				if (PosQuestion > 0)
				{
					INSTANCE_STRUCT_THREAD.ARG_1 = reinterpret_cast<void*>(2);
					INSTANCE_STRUCT_THREAD.Nom += "_QUESTION";
				}
				else if (PosATouche > 0 || PosATouche_EN > 0)
				{
					INSTANCE_STRUCT_THREAD.ARG_1 = reinterpret_cast<void*>(1);
					INSTANCE_STRUCT_THREAD.Nom += "_KEY";
				}

				INSTANCE_STRUCT_THREAD.ARG_2 = reinterpret_cast<void*>(curseur_colonne());	// Position curseur X
				INSTANCE_STRUCT_THREAD.ARG_3 = reinterpret_cast<void*>(curseur_ligne());	// Position curseur Y

				{
					// Creer le thread temporaire grace a la structure ci-dessus
					_TID_Console_QUESTION = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
					// On bloque le thread tant que FIXQuestion n'est pas null
					while (noyau().CONSOLE_INSTANCE.FIXQuestion == VariableQuestion)
						ceder(50000);

					// On ferme le thread qui a permi taper sur la console
					noyau().Fermer_thread(Auth_PID, _TID_Console_QUESTION, false);

				}

			}

			return;
		}

		if (PosEgale > 0)
		{
			int32_t PtitSautNomValide = 0;
			int32_t PremiereParenthese = 0;
			int32_t DeuxiemeParenthese = 0;
			// Si on arrive la, c'est que le placement de '=' est OK! :-)
			// Recuperer le nom de variable
			Nom_Variable_a_FIXER = Param.milieu(1, PosEgale - 1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();	// Supprimer ESPACES et tabulations

			// Verifier caractere par caractere s'il respecte le nom de variable type cpcdosc+
			for (int32_t BoucleChercherValideNomVariable = 1; BoucleChercherValideNomVariable <= 255; BoucleChercherValideNomVariable++)
			{
				PtitSautNomValide = 0;
				if (BoucleChercherValideNomVariable == 35)	// #
					PtitSautNomValide = 1;
				if (BoucleChercherValideNomVariable == 36)	// $
					PtitSautNomValide = 1;
				if (BoucleChercherValideNomVariable == 38)	// &
					PtitSautNomValide = 1;
				if (BoucleChercherValideNomVariable == 40)	// (
					PtitSautNomValide = 1;
				if (BoucleChercherValideNomVariable == 41)	// )
					PtitSautNomValide = 1;
				if (BoucleChercherValideNomVariable >= 45)
				{
					if (BoucleChercherValideNomVariable <= 57)
						PtitSautNomValide = 1;	// - . / 0 1 2 3 4 5 6 7 8 9
				}
				if (BoucleChercherValideNomVariable >= 64)
				{
					if (BoucleChercherValideNomVariable <= 95)
						PtitSautNomValide = 1;	// @, A-Z (majuscule), [, \, ], ^
				}
				if (BoucleChercherValideNomVariable >= 97)
				{
					if (BoucleChercherValideNomVariable <= 122)
						PtitSautNomValide = 1;	// a-z (minuscules)
				}
				if (BoucleChercherValideNomVariable == 126)	// ~
					PtitSautNomValide = 1;
				// Si 1 seule des 2 parentheses est presente
				if (PtitSautNomValide == 0)
				{
					if ((Nom_Variable_a_FIXER.majuscules().cherche(" A ") > 0 || Nom_Variable_a_FIXER.majuscules().cherche(" TO ") > 0) || Nom_Variable_a_FIXER.majuscules().cherche("..") > 0)
					{
					}
					else
					{
						if (Nom_Variable_a_FIXER.cherche(caractere(BoucleChercherValideNomVariable)) > 0)
						{
							Message_erreur = ERRAVT("AVT_048", 0);
							if (en_francais())
							{
								journal(texte("[CpcdosC+] ", Message_erreur, ". Caractere invalide '", caractere(BoucleChercherValideNomVariable), "'. Commande:" "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
								return;
							}
							else
							{
								journal(texte("[CpcdosC+] ", Message_erreur, ". Invalid character '", caractere(BoucleChercherValideNomVariable), "' Command:" "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
								return;
							}
						}
					}
				}
			}

			// Si c'est un tableau et ce qui a entre les parentheses n'est pas un chiffres
			// mais une varaible, alors on remplace ce nom de variable par son contenu
			PremiereParenthese = Nom_Variable_a_FIXER.cherche("[");

			if (PremiereParenthese > 0)
			{
				DeuxiemeParenthese = Nom_Variable_a_FIXER.cherche("]");
				// Si la premiere parenthese '[' est bien avant la deuxieme ']'
				if (PremiereParenthese >= DeuxiemeParenthese)
				{
					Message_erreur = ERRAVT("AVT_073", 0);
					journal(en_francais()
						? texte("[AVT_073]:", Message_erreur, " votre nom de variable '", Nom_Variable_a_FIXER, "'")
						: texte("[AVT_073]:", Message_erreur, " your variable name '", Nom_Variable_a_FIXER, "'"), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourVAR.texte());
					return;
				}
			}

			// Maintenant qu'on a le nom de variable recupere, on recupere ce qu'il y a apres '='
			Donnees_Variables_de_FIX = Param.milieu(PosEgale + 1);

			// S'il y a 1 espace, alors le conderer comme un espacement sur la syntaxe
			// le 2eme sera pris en compte s'il est aussi present
			if (Donnees_Variables_de_FIX.milieu(1, 1) == " ")
				Donnees_Variables_de_FIX = Donnees_Variables_de_FIX.milieu(2);

			if ((Nom_Variable_a_FIXER.majuscules().cherche(" A ") > 0 || Nom_Variable_a_FIXER.majuscules().cherche(" TO ") > 0) || Nom_Variable_a_FIXER.majuscules().cherche("..") > 0)
			{

				int32_t PremierNombre = 0;
				int32_t DeuxiemeNombre = 0;
				int32_t NombreBoucle = 0;

				int32_t Crochet_1 = Nom_Variable_a_FIXER.cherche("[");
				int32_t Crochet_2 = Nom_Variable_a_FIXER.cherche_fin("]");

				int32_t Jusqu_A = Nom_Variable_a_FIXER.majuscules().cherche(" A ");
				int32_t Jusqu_TO = Nom_Variable_a_FIXER.majuscules().cherche(" TO ");
				int32_t Jusqu_3PTS = Nom_Variable_a_FIXER.majuscules().cherche("..");

				if (Jusqu_A > 0)
				{
					// En enlevant les espaces et tab
					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_A - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_A + 2 + 1, Crochet_2 - (Jusqu_A + 2 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}
				else if (Jusqu_TO > 0)
				{

					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_TO - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_TO + 3 + 1, Crochet_2 - (Jusqu_TO + 3 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}
				else if (Jusqu_3PTS > 0)
				{

					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_3PTS - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_3PTS + 1 + 1, Crochet_2 - (Jusqu_3PTS + 1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}

				Nom_Variable_a_FIXER = Nom_Variable_a_FIXER.milieu(1, Crochet_1 - 1).sans_espaces_droite().sans_espaces_droite('\t').sans_espaces_gauche().sans_espaces_gauche('\t');
				NombreBoucle = DeuxiemeNombre - PremierNombre;

				// Si il a mis du genre [5 a 20]
				if (NombreBoucle > 0)
				{
					for (int32_t Index_Boucle = PremierNombre; Index_Boucle <= DeuxiemeNombre; Index_Boucle++)
					{
						// Creer en boucle le tableau mais avec le contenu souhaite !
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10), CRLF, " - Taille:", Donnees_Variables_de_FIX.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
								: texte("[CpcdosC+] Creating variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(Auth_PID, 10), CRLF, " - Size:", Donnees_Variables_de_FIX.longueur(), " bytes", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						index = ccp().Gest_variables_ENREG(texte(Nom_Variable_a_FIXER, "[", Index_Boucle, "]"), Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]")
								: texte("[CpcdosC+] Creating variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					}
				}
				else if (NombreBoucle < 0)
				{
					// Si il a mis du genre [20 a 5]
					for (int32_t Index_Boucle = DeuxiemeNombre; Index_Boucle <= PremierNombre; Index_Boucle++)
					{
						// Creer en boucle le tableau mais avec le contenu souhaite !
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10), CRLF, " - Taille:", Donnees_Variables_de_FIX.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
								: texte("[CpcdosC+] Creating variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(Auth_PID, 10), CRLF, " - Size:", Donnees_Variables_de_FIX.longueur(), " bytes", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						index = ccp().Gest_variables_ENREG(texte(Nom_Variable_a_FIXER, "[", PremierNombre - (Index_Boucle - DeuxiemeNombre), "]"), Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]")
								: texte("[CpcdosC+] Creating variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					}
				}
				else
				{
					journal(selon_langue("[CpcdosC+] L'index du tableau ne peut etre nul.", "[CpcdosC+] Index array can't be null."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					return;
				}
				return;
			}

			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Creation de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10), CRLF, " - Taille:", Donnees_Variables_de_FIX.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
					: texte("[CpcdosC+] Creating variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(Auth_PID, 10), CRLF, " - Size:", Donnees_Variables_de_FIX.longueur(), " bytes", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			index = ccp().Gest_variables_ENREG(Nom_Variable_a_FIXER, Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Creation de la variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]")
					: texte("[CpcdosC+] Creating variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			return;
		}
		else if (PosSupprimer > 0)
		{
			// Si le Parametre /S est present, on supprime la variable
			// Recuperer le nom de variable
			Nom_Variable_a_FIXER = Param.milieu(PosSupprimer + 3).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();

			// On supprime d'un element a un autre
			if ((Nom_Variable_a_FIXER.majuscules().cherche(" A ") > 0 || Nom_Variable_a_FIXER.majuscules().cherche(" TO ") > 0) || Nom_Variable_a_FIXER.majuscules().cherche("..") > 0)
			{

				int32_t PremierNombre = 0;
				int32_t DeuxiemeNombre = 0;
				int32_t NombreBoucle = 0;

				int32_t Crochet_1 = Nom_Variable_a_FIXER.cherche("[");
				int32_t Crochet_2 = Nom_Variable_a_FIXER.cherche_fin("]");

				int32_t Jusqu_A = Nom_Variable_a_FIXER.majuscules().cherche(" A ");
				int32_t Jusqu_TO = Nom_Variable_a_FIXER.majuscules().cherche(" TO ");
				int32_t Jusqu_3PTS = Nom_Variable_a_FIXER.majuscules().cherche("..");

				if (Jusqu_A > 0)
				{
					// En enlevant les espaces et tab
					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_A - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_A + 2 + 1, Crochet_2 - (Jusqu_A + 2 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}
				else if (Jusqu_TO > 0)
				{

					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_TO - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_TO + 3 + 1, Crochet_2 - (Jusqu_TO + 3 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}
				else if (Jusqu_3PTS > 0)
				{

					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_3PTS - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_3PTS + 1 + 1, Crochet_2 - (Jusqu_3PTS + 1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}

				Nom_Variable_a_FIXER = Nom_Variable_a_FIXER.milieu(1, Crochet_1 - 1).sans_espaces_droite().sans_espaces_droite('\t').sans_espaces_gauche().sans_espaces_gauche('\t');
				NombreBoucle = DeuxiemeNombre - PremierNombre;

				Donnees_Variables_de_FIX = "\\#NULL";

				// Si il a mis du genre [5 a 20]
				if (NombreBoucle > 0)
				{
					for (int32_t Index_Boucle = PremierNombre; Index_Boucle <= DeuxiemeNombre; Index_Boucle++)
					{
						// Creer en boucle le tableau mais avec le contenu souhaite !
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Suppression de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(Auth_PID, 28), "] -> 0x", Chaine::hexa(Auth_PID, 7), CRLF, " - Buffer:", Commande.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
								: texte("[CpcdosC+] Deleting variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(Auth_PID, 28), "] -> 0x", Chaine::hexa(Auth_PID, 7), CRLF, " - Buffer:", Commande.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						if (ccp().Gest_variables_Suppr(texte(Nom_Variable_a_FIXER, "[", Index_Boucle, "]"), NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID) == 0)
						{
							Message_erreur = ERRAVT("AVT_008", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Nom_Variable_a_FIXER, "\"" " dans " "\"", Commande, "\""), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
				}
				else if (NombreBoucle < 0)
				{
					// Si il a mis du genre [20 a 5]
					for (int32_t Index_Boucle = DeuxiemeNombre; Index_Boucle <= PremierNombre; Index_Boucle++)
					{
						// Creer en boucle le tableau mais avec le contenu souhaite !
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Kernel > Suppression de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(Auth_PID, 28), "] -> 0x", Chaine::hexa(Auth_PID, 7), CRLF, " - Buffer:", Commande.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
								: texte("[CpcdosC+] Kernel > Deleting variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(Auth_PID, 28), "] -> 0x", Chaine::hexa(Auth_PID, 7), CRLF, " - Buffer:", Commande.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						if (ccp().Gest_variables_Suppr(texte(Nom_Variable_a_FIXER, "[", PremierNombre - (Index_Boucle - DeuxiemeNombre), "]"), NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID) == 0)
						{
							Message_erreur = ERRAVT("AVT_008", 0);
							journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Nom_Variable_a_FIXER, "\"" " dans " "\"", Commande, "\""), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
							return;
						}
					}
				}
				else
				{
					journal(selon_langue("[CpcdosC+] L'index du tableau ne peut etre nul.", "[CpcdosC+] Index array can't be null."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					return;
				}
				return;
			}

			if (Nom_Variable_a_FIXER.cherche(" ") > 0)	// Il y a des espaces!
			{
				Message_erreur = ERRAVT("AVT_049", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Commande, "\"" "."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}

			// On supprime tout le tableau ---> Il faut connaitre la taille :/ (son debut et sa fin))
			// IF INSTR(Nom_Variable_a_FIXER, "[]") > 0 Then

			// Nom de variable recupere, maintenant on la supprime!
			if (debogage())
				journal(en_francais()
					? texte("[CpcdosC+] Suppression de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(Auth_PID, 28), "] -> 0x", Chaine::hexa(Auth_PID, 7), CRLF, " - Buffer:", Commande.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
					: texte("[CpcdosC+] Deleting variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(Auth_PID, 28), "] -> 0x", Chaine::hexa(Auth_PID, 7), CRLF, " - Buffer:", Commande.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (ccp().Gest_variables_Suppr(Nom_Variable_a_FIXER, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID) == 0)
			{
				Message_erreur = ERRAVT("AVT_008", 0);
				journal(texte("[CpcdosC+] ", Message_erreur, " " "\"", Nom_Variable_a_FIXER, "\"" " dans " "\"", Commande, "\""), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
				return;
			}
		}
		else
		{
			Nom_Variable_a_FIXER = Param.milieu(1).sans_espaces_gauche().sans_espaces_gauche('\t').sans_espaces_droite();	// Supprimer ESPACES et tabulations

			if ((Nom_Variable_a_FIXER.majuscules().cherche(" A ") > 0 || Nom_Variable_a_FIXER.majuscules().cherche(" TO ") > 0) || Nom_Variable_a_FIXER.majuscules().cherche("..") > 0)
			{

				int32_t PremierNombre = 0;
				int32_t DeuxiemeNombre = 0;
				int32_t NombreBoucle = 0;

				int32_t Crochet_1 = Nom_Variable_a_FIXER.cherche("[");
				int32_t Crochet_2 = Nom_Variable_a_FIXER.cherche_fin("]");

				int32_t Jusqu_A = Nom_Variable_a_FIXER.majuscules().cherche(" A ");
				int32_t Jusqu_TO = Nom_Variable_a_FIXER.majuscules().cherche(" TO ");
				int32_t Jusqu_3PTS = Nom_Variable_a_FIXER.majuscules().cherche("..");

				if (Jusqu_A > 0)
				{
					// En enlevant les espaces et tab
					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_A - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_A + 2 + 1, Crochet_2 - (Jusqu_A + 2 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}
				else if (Jusqu_TO > 0)
				{

					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_TO - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_TO + 3 + 1, Crochet_2 - (Jusqu_TO + 3 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}
				else if (Jusqu_3PTS > 0)
				{

					PremierNombre = arrondi(Nom_Variable_a_FIXER.milieu(Crochet_1 + 1, Jusqu_3PTS - (Crochet_1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());

					DeuxiemeNombre = arrondi(Nom_Variable_a_FIXER.milieu(Jusqu_3PTS + 1 + 1, Crochet_2 - (Jusqu_3PTS + 1 + 1)).sans_espaces_droite('\t').sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().valeur());
				}

				Nom_Variable_a_FIXER = Nom_Variable_a_FIXER.milieu(1, Crochet_1 - 1).sans_espaces_droite().sans_espaces_droite('\t').sans_espaces_gauche().sans_espaces_gauche('\t');
				NombreBoucle = DeuxiemeNombre - PremierNombre;

				Donnees_Variables_de_FIX = "\\#NULL";

				// Si il a mis du genre [5 a 20]
				if (NombreBoucle > 0)
				{
					for (int32_t Index_Boucle = PremierNombre; Index_Boucle <= DeuxiemeNombre; Index_Boucle++)
					{
						// Creer en boucle le tableau mais avec le contenu souhaite !
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10), CRLF, " - Taille:", Donnees_Variables_de_FIX.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
								: texte("[CpcdosC+] Creating variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(Auth_PID, 10), CRLF, " - Size:", Donnees_Variables_de_FIX.longueur(), " bytes", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						index = ccp().Gest_variables_ENREG(texte(Nom_Variable_a_FIXER, "[", Index_Boucle, "]"), Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]")
								: texte("[CpcdosC+] Creating variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					}
				}
				else if (NombreBoucle < 0)
				{
					// Si il a mis du genre [20 a 5]
					for (int32_t Index_Boucle = DeuxiemeNombre; Index_Boucle <= PremierNombre; Index_Boucle++)
					{
						// Creer en boucle le tableau mais avec le contenu souhaite !
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10), CRLF, " - Taille:", Donnees_Variables_de_FIX.longueur(), " octets", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID)
								: texte("[CpcdosC+] Creating variable ", Nom_Variable_a_FIXER, CRLF, " - CleID:", Auth_PID, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(Auth_PID, 10), CRLF, " - Size:", Donnees_Variables_de_FIX.longueur(), " bytes", CRLF, " - Niveau:", NIVEAU_CCP, CRLF, " - idKernel:", Auth_Kernel, CRLF, " - idOS:", Auth_OS, CRLF, " - idUtilisateur:", Auth_Utilisateur, CRLF, " - PID:", Auth_PID, CRLF, " - TID:", Auth_TID), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Action, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
						index = ccp().Gest_variables_ENREG(texte(Nom_Variable_a_FIXER, "[", PremierNombre - (Index_Boucle - DeuxiemeNombre), "]"), Donnees_Variables_de_FIX, NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
						if (debogage())
							journal(en_francais()
								? texte("[CpcdosC+] Creation de la variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]")
								: texte("[CpcdosC+] Creating variable [OK] -> [0x", Chaine::hexa(static_cast<uint32_t>(index), 8), "]"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_VALIDATION, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					}
				}
				else
				{
					journal(selon_langue("[CpcdosC+] L'index du tableau ne peut etre nul.", "[CpcdosC+] Index array can't be null."), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
					return;
				}
				return;
			}
		}

	}
}

// DECLARER/  DECLARE/
// Commande pour declarer une fonction CpcdosC+

void _CCP_CMD__::Cmd_Declarer()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" declarer/                  Declare une fonction CpcdosC+ a un niveau choisis");
		Chaine tmp2(" declare/                   Declare CpcdosC+ function with a level");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'DECLARER'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de declarer une fonction CpcdosC+ avec un niveau de");
			Mess_Aide += texte(CRLF, "    visibilite (publicite) personnalisable.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 1 (Visible partout) :");
			Mess_Aide += texte(CRLF, "   declarer/ Un_Exemple() : niveau(5)");
			Mess_Aide += texte(CRLF, "   Fonction/ Un_exemple()");
			Mess_Aide += texte(CRLF, "      retour/ Toto!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += texte(CRLF, "   Txt/ /F:Un_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : Toto!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 2(Visible que pour l'application) :");
			Mess_Aide += texte(CRLF, "   declarer/ Un_Exemple() : niveau(2)");
			Mess_Aide += texte(CRLF, "   Fonction/ Un_exemple()");
			Mess_Aide += texte(CRLF, "      txt/ Je suis dans ma fonction!");
			Mess_Aide += texte(CRLF, "      retour/ Voila c'est finis!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += texte(CRLF, "   Txt/ /F:Un_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : Je suis dans ma fonction!");
			Mess_Aide += texte(CRLF, "            Voila c'est finis!");
			Mess_Aide += CRLF;
			// Mess_Aide &= CRLF & "  Exemple 3 (Declarer depuis l'exterieur)"
			// Mess_Aide &= CRLF & "   ccp/ /fix.niveau = 2"
			// Mess_Aide &= CRLF & "   declarer/ Un_Exemple():MonProgramme.cpc"
			// Mess_Aide &= CRLF & "   Txt/ /F:Un_Exemple()"
			// Mess_Aide &= CRLF
			// Mess_Aide &= CRLF & "  Exemple 4 (Avec 2 arguments)"
			// Mess_Aide &= CRLF & "   ccp/ /fix.niveau = 2"
			// Mess_Aide &= CRLF & "   declarer/ Additionner(Valeur1, Valeur2)"
			// Mess_Aide &= CRLF & "   Fonction/ Additionner(Valeur1, Valeur2)"
			// Mess_Aide &= CRLF & "      retour/ /C(Valeur1 + Valeur2)"
			// Mess_Aide &= CRLF & "   Fin/ fonction"
			// Mess_Aide &= CRLF & "   Txt/ Resultat /F:Additionner(5, 2)"
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : Resultat 7");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , ccp/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to declare CpcdosC+ function");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 1 (public method) :");
			Mess_Aide += texte(CRLF, "   declare/ My_Exemple() : level(5)");
			Mess_Aide += texte(CRLF, "   Function/ My_Exemple()");
			Mess_Aide += texte(CRLF, "      Return/ Foo!");
			Mess_Aide += texte(CRLF, "   End/ Function");
			Mess_Aide += texte(CRLF, "   Txt/ /F:My_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Display : Foo!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 2(Public for current application only) :");
			Mess_Aide += texte(CRLF, "   ccp/ /set.level = 2");
			Mess_Aide += texte(CRLF, "   declare/ My_Exemple() : level(2)");
			Mess_Aide += texte(CRLF, "   Fonction/ My_Exemple()");
			Mess_Aide += texte(CRLF, "      txt/ I'm in my function!");
			Mess_Aide += texte(CRLF, "      return/ tada!!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += texte(CRLF, "   Txt/ /F:My_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : I'm in my function!");
			Mess_Aide += texte(CRLF, "            tada!!");
			Mess_Aide += CRLF;
			// Mess_Aide &= CRLF & "  Exemple 3 (Declarer from extern)"
			// Mess_Aide &= CRLF & "   ccp/ /set.level = 2"
			// Mess_Aide &= CRLF & "   declare/ My_Exemple():MyProgram.cpc"
			// Mess_Aide &= CRLF & "   Txt/ /F:My_Exemple()"
			// Mess_Aide &= CRLF
			// Mess_Aide &= CRLF & "  Exemple 4 (With 2 arguments)"
			// Mess_Aide &= CRLF & "   ccp/ /set.level = 2"
			// Mess_Aide &= CRLF & "   Declare/ Addition(Value1, Value2)"
			// Mess_Aide &= CRLF & "   Fonction/ Addition(Value1, Value2)"
			// Mess_Aide &= CRLF & "      retourner/ /C(Value1 + Value2)"
			// Mess_Aide &= CRLF & "   End/ function"
			// Mess_Aide &= CRLF & "   Txt/ Results /F:Addition(5, 2)"
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : Results 7");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , ccp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		int32_t Position_Fonction = 1;
		int32_t Position_1erParenthese = Param.cherche("(");
		int32_t Position_2emParenthese = Param.cherche(")");

		Chaine NomFonction = Param.milieu(Position_Fonction, Position_1erParenthese - Position_Fonction);

		Chaine Arguments = Param.milieu(Position_1erParenthese + 1, Position_2emParenthese - (Position_1erParenthese + 1));
		int32_t Pos_Virgule_DEBUT = 0;
		int32_t Pos_Virgule_FIN = 0;

		int32_t Boucle = 0;
		for (Boucle = 1; Boucle <= ccp().MEMOIRE_CCP._MAX_FONCTION_PUBLIC; Boucle++)
		{

			if (NomFonction.longueur() > 0)
			{
				// Si le nom de fonction est deja declare
				if (ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle].majuscules() == NomFonction.majuscules())
				{

					int32_t Boucle_ARGS = 0;

					// Verifier le nombre d'arguments
					for (Boucle_ARGS = 0; Boucle_ARGS <= ccp().MEMOIRE_CCP._MAX_FONCTION_ARGS; Boucle_ARGS++)
					{
						// Recuperer les positions
						Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1;
						Pos_Virgule_FIN = Arguments.cherche(",", Pos_Virgule_DEBUT);

						// Verifier la presence d'une vigule
						if (Pos_Virgule_FIN == 0)
						{
							if (Boucle_ARGS == 0)	// Aucun arguments
								break;
							break;
						}
					}

					// Si ca correspond au meme nombre d'arguments
					if (ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[Boucle] == Boucle_ARGS)
					{
						// ALORS C'EST LA MEME FONCTION, MAIS QU'ON REMPLACE !

						journal(en_francais()
							? texte("[CpcdosC+] Redefinition de fonction pour ", NomFonction, "() avec ", Boucle_ARGS, " arguments.")
							: texte("[CpcdosC+] Fonction redefinition for ", NomFonction, "() with ", Boucle_ARGS, " arguments."), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourVAR.texte());
						break;
					}
				}
			}

			if (ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle].vide())
				break;
		}

		// Push le name
		ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle] = NomFonction.majuscules();

		// On recupere le nombre d'arguments
		Pos_Virgule_DEBUT = 0;
		Pos_Virgule_FIN = 0;

		for (int32_t Boucle_ARGS = 0; Boucle_ARGS <= ccp().MEMOIRE_CCP._MAX_FONCTION_ARGS; Boucle_ARGS++)
		{
			// Recuperer les positions
			Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1;
			Pos_Virgule_FIN = Arguments.cherche(",", Pos_Virgule_DEBUT);

			// Verifier la presence d'une vigule
			if (Pos_Virgule_FIN == 0)
			{
				if (Boucle_ARGS == 0)	// Aucun arguments
					break;
				// Ah .. C'est finis mon gros ;)
				ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[Boucle] = Boucle_ARGS;	// Nombre d'arguments
				break;
			}
		}

		// Il y a 1 argument
		if (!Arguments.vide())
			ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[Boucle]++;

		// ON recupere le chemin d'acces de la fonction
		ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_SRC[Boucle] = ccp().Gest_variables_LIRE("_EXE_PATH_", 2, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);

		// On recherche le niveau de publicite.
		// REMARQUE: Niveau 2 et 1 ne peuvent etre definit puisse que par defaut
		// les fonctions sont deja au niveau 2 et le 1 le voit.
		if (Param.cherche(":") < Param.majuscules().cherche("NIVEAU(5)") || Param.cherche(":") < Param.majuscules().cherche("LEVEL(5)"))
			ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle] = 5;
		else if (Param.cherche(":") < Param.majuscules().cherche("NIVEAU(4)") || Param.cherche(":") < Param.majuscules().cherche("LEVEL(4)"))
			ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle] = 4;
		else if (Param.cherche(":") < Param.majuscules().cherche("NIVEAU(3)") || Param.cherche(":") < Param.majuscules().cherche("LEVEL(3)"))
			ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle] = 3;
		else if (Param.cherche(":") < Param.majuscules().cherche("NIVEAU(2)") || Param.cherche(":") < Param.majuscules().cherche("LEVEL(2)"))	// par defaut
			ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle] = 2;
		else if (Param.cherche(":") < Param.majuscules().cherche("NIVEAU(1)") || Param.cherche(":") < Param.majuscules().cherche("LEVEL(1)"))	// Inutile!
		{
			ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle] = 3;
			Message_erreur = ERRAVT("AVT_064", 0);
			journal(en_francais()
				? texte("[CpcdosC+] ", Message_erreur, ". Definition automatique sur niveau 3. Nom de la fonction : ", NomFonction, ".")
				: texte("[CpcdosC+] ", Message_erreur, ". Automatic definition to level 3. Function name : ", NomFonction, "."), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourVAR.texte());
		}

		// La VM CCPC a une copie de cette table
		ccpc_k_declare(Boucle, ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle].donnees, ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[Boucle], ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle], ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_SRC[Boucle].donnees);

		if (debogage())
		{
			journal(en_francais()
				? texte("[CpcdosC+] Inscription de la fonction '", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle], "()' en memoire. ", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[Boucle], " argument(s). Niveau : ", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle], ". Source d'importation : '", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_SRC[Boucle], "'. [OK]")
				: texte("[CpcdosC+] Registration function '", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle], "()' in memory. ", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_ARG[Boucle], " argument(s). Level : ", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_NIV[Boucle], ". Importation source : '", ccp().MEMOIRE_CCP.TAB_FONCTION_CCP_SRC[Boucle], "'. [OK]"), dbg().Couleur_VALIDATION);
			journal(texte("(", Auth_Kernel, ", ", Auth_OS, ", ", Auth_Utilisateur, ", ", Auth_PID, ", ", Auth_TID, ")"), dbg().Couleur_VALIDATION);
		}

	}
}

// FONCTION/  FUNCTION/
// Commande pour declarer une fonction CpcdosC+

void _CCP_CMD__::Cmd_Fonction()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" fonction/                  Declare une fonction CpcdosC+ a un niveau choisis");
		Chaine tmp2(" function/                  Declare CpcdosC+ function with a level");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'FONCTION'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de creer une fonction");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple:");
			Mess_Aide += texte(CRLF, "   Fonction/ Ma_Fonction()");
			Mess_Aide += texte(CRLF, "      Retourne/ Bonjour!");
			Mess_Aide += texte(CRLF, "   Fin/ Ma_Fonction");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   txt/ /F:Ma_Fonction()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : Declarer/ , exe/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to create a function");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple:");
			Mess_Aide += texte(CRLF, "   Function/ My_Function()");
			Mess_Aide += texte(CRLF, "      return/ Hello!");
			Mess_Aide += texte(CRLF, "   end/ function");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   txt/ /F:My_Function()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : Declare/ , exe/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Retour_CMD = texte("FONCTION:", Param);

	}
}

// RETOUR/  RETURN/
// Commande pour declarer une fonction CpcdosC+

void _CCP_CMD__::Cmd_Retour()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" retour/                    Retourner une valeur depuis une fonction CpcdosC+");
		Chaine tmp2(" return/                    Return value from CpcdosC+ function");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'RETOUR'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet de retourner une valeur non type");
			Mess_Aide += texte(CRLF, "    depuis une fonction CpcdosC+");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 1 :");
			Mess_Aide += texte(CRLF, "   Fonction/ Un_exemple()");
			Mess_Aide += texte(CRLF, "      retour/ Toto!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += texte(CRLF, "   Txt/ /F:Un_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : Toto!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 2 :");
			Mess_Aide += texte(CRLF, "   Fonction/ Un_exemple()");
			Mess_Aide += texte(CRLF, "      txt/ Je suis dans ma fonction!");
			Mess_Aide += texte(CRLF, "      retour/ Voila c'est finis!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += texte(CRLF, "   Txt/ /F:Un_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : txt/ , ccp/, declarer/");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to declare CpcdosC+ function");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 1 :");
			Mess_Aide += texte(CRLF, "   Function/ My_Exemple()");
			Mess_Aide += texte(CRLF, "      Return/ Foo!");
			Mess_Aide += texte(CRLF, "   End/ Function");
			Mess_Aide += texte(CRLF, "   Txt/ /F:My_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Display : Foo!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple 2 :");
			Mess_Aide += texte(CRLF, "   Fonction/ My_Exemple()");
			Mess_Aide += texte(CRLF, "      txt/ I'm in my function!");
			Mess_Aide += texte(CRLF, "      return/ tada!!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += texte(CRLF, "   Txt/ /F:My_Exemple()");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Affiche : I'm in my function!");
			Mess_Aide += texte(CRLF, "            tada!!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : txt/ , ccp/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	if (Lire_Param(Param_1, Param_2) == 0)
		return;
	{
		Retour_CMD = texte("FONCTION-RETOUR:", Param);

	}
}

// SI/  IF/

void _CCP_CMD__::Cmd_Si()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" si/                        Condition sur deux expresssions");
		Chaine tmp2(" if/                        Condition with two expressions");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'SI'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'executer du code sous une condition seulement");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Conditions disponible :");
			Mess_Aide += texte(CRLF, "   =  (Egale)                 N=  ou  !=  (Pas egale)");
			Mess_Aide += texte(CRLF, "   >  (Superieur)             N>  ou  !>  (Pas superieur)");
			Mess_Aide += texte(CRLF, "   <  (Inferieur)             N<  ou  !<  (Pas inferieur)");
			Mess_Aide += texte(CRLF, "   >= (Superieur ou egale)    N>= ou  !>= (Pas superieur ou egale)");
			Mess_Aide += texte(CRLF, "   <= (Inferieur ou egale)    N<= ou  !<= (Pas Inferieur ou egale)");
			Mess_Aide += texte(CRLF, "   ~= (Contient)\t\t\t  N~= ou  !~= (Ne contient pas)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple (Mono ligne):");
			Mess_Aide += texte(CRLF, "   si/ " "\"" "%Valeur1%" "\"" " = " "\"" "5" "\"" " alors: txt/ Ok!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple (Multiligne):");
			Mess_Aide += texte(CRLF, "   si/ " "\"" "5" "\"" " = " "\"" "%Valeur2%" "\"" " alors:");
			Mess_Aide += texte(CRLF, "     txt/ Ok!");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "   fin/ si");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple (Monoligne avec sinon):");
			Mess_Aide += texte(CRLF, "   si/ " "\"" "%Valeur1%" "\"" " = " "\"" "5" "\"" " alors: txt/ Ok! sinon:txt/ Faux!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple (Multiligne):");
			Mess_Aide += texte(CRLF, "   si/ " "\"" "5" "\"" " = " "\"" "%Valeur2%" "\"" " alors:");
			Mess_Aide += texte(CRLF, "     txt/ Ok!");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "   sinon:");
			Mess_Aide += texte(CRLF, "     txt/ Faux!");
			Mess_Aide += texte(CRLF, "     txt/ pas bien!");
			Mess_Aide += texte(CRLF, "   fin/ si");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple (Multiligne/mono):");
			Mess_Aide += texte(CRLF, "   si/ " "\"" "%Valeur1%" "\"" " = " "\"" "5" "\"" " alors:");
			Mess_Aide += texte(CRLF, "     txt/ Ok!");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "   sinon: txt/ C'est bon!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple (Mono ligne/Multiligne):");
			Mess_Aide += texte(CRLF, "   si/ " "\"" "%Valeur1%" "\"" " = " "\"" "5" "\"" " alors:txt/ Ok!");
			Mess_Aide += texte(CRLF, "   sinon:");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "     txt/ Okai");
			Mess_Aide += texte(CRLF, "   fin/ si");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'IF'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to execute code under condition only");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Avaiable conditions :");
			Mess_Aide += texte(CRLF, "   =  (Equal)                 N=  ou  !=  (Not equal)");
			Mess_Aide += texte(CRLF, "   >  (upper)                 N>  ou  !>  (Not upper)");
			Mess_Aide += texte(CRLF, "   <  (lower)                 N<  ou  !<  (Not lower)");
			Mess_Aide += texte(CRLF, "   >= (upper ou equal)        N>= ou  !>= (Not upper ou equal)");
			Mess_Aide += texte(CRLF, "   <= (lower ou equal)        N<= ou  !<= (Not lower ou equal)");
			Mess_Aide += texte(CRLF, "   ~= (Content)\t\t\t  \t  N~= ou  !~= (Not content)");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  1.Example (Mono ligne):");
			Mess_Aide += texte(CRLF, "   if/ " "\"" "%Value1%" "\"" " = " "\"" "5" "\"" " then: txt/ Ok!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  2.Simple example (Multiligne):");
			Mess_Aide += texte(CRLF, "   if/ " "\"" "5" "\"" " = " "\"" "%Value2%" "\"" " then:");
			Mess_Aide += texte(CRLF, "     txt/ Ok!");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "   fin/ if");
			Mess_Aide += CRLF;
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  3.Example (Monoligne with else):");
			Mess_Aide += texte(CRLF, "   if/ " "\"" "%Value1%" "\"" " = " "\"" "5" "\"" " then: txt/ Ok! else:txt/ Faux!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  4.Example (Multiligne):");
			Mess_Aide += texte(CRLF, "   if/ " "\"" "5" "\"" " = " "\"" "%Value2%" "\"" " then:");
			Mess_Aide += texte(CRLF, "     txt/ Ok!");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "   else:");
			Mess_Aide += texte(CRLF, "     txt/ Faux!");
			Mess_Aide += texte(CRLF, "     txt/ pas bien!");
			Mess_Aide += texte(CRLF, "   fin/ if");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  5.Example (Multiligne/mono):");
			Mess_Aide += texte(CRLF, "   if/ " "\"" "%Value1%" "\"" " = " "\"" "5" "\"" " then:");
			Mess_Aide += texte(CRLF, "     txt/ Ok!");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "   else: txt/ C'est bon!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  6.Example (Mono ligne/Multiligne):");
			Mess_Aide += texte(CRLF, "   if/ " "\"" "%Value1%" "\"" " = " "\"" "5" "\"" " then:txt/ Ok!");
			Mess_Aide += texte(CRLF, "   else:");
			Mess_Aide += texte(CRLF, "     txt/ C'est bon!");
			Mess_Aide += texte(CRLF, "     txt/ Okai");
			Mess_Aide += texte(CRLF, "   fin/ if");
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
		// AJOUTER : <> Different de

		int32_t SI_ResultatCondition = 0;	// VRAIS / FAUX
		int32_t SI_NonVAL = 0;
		int32_t SI_RecupASCII_1 = 0;
		int32_t SI_RecupASCII_2 = 0;

		int32_t LA_Condition = 0;
		int32_t Taille_Condition = 0;

		int32_t SI_PosEgale = 0;	// x = y
		int32_t SI_PosPasEgale = 0;	// x N= y

		int32_t SI_PosContient = 0;	// x ~= y
		int32_t SI_PosContientPas = 0;	// x N~= y

		int32_t SI_PosSuperieur = 0;	// x > y
		int32_t SI_PosInferieur = 0;	// x < x

		int32_t SI_PosEgaleSuperieur = 0;	// x => x
		int32_t SI_PosEgaleInferieur = 0;	// x =< x

		int32_t SI_PosPasSuperieur = 0;	// x N> x
		int32_t SI_PosPasInferieur = 0;	// x N< x

		int32_t SI_PosPasEgaleSuperieur = 0;	// x N=> x  ou
		int32_t SI_PosPasEgaleInferieur = 0;	// x N=< x  ou

		int32_t SI_PosAlors = 0;	// alors:   ou   then:
		int32_t SI_PosAlorsREV = 0;	// alors:   ou   then:
		int32_t SI_Alors_T = 0;
		int32_t SI_PosSinon = 0;	// sinon:   ou   else:
		int32_t SI_Sinon_T = 0;

		int32_t SI_POSGuil_EXP_1 = 0;
		int32_t SI_POSGuil_EXP_2 = 0;

		Chaine SI_Expression_1;	// x
		Chaine SI_Expression_2;	// y

		SI_PosAlors = Param.majuscules().cherche("ALORS:");
		SI_Alors_T = 5;
		if (SI_PosAlors <= 0)
		{
			SI_PosAlors = Param.majuscules().cherche("THEN:");
			SI_Alors_T = 4;
		}

		SI_PosAlorsREV = Param.majuscules().cherche_fin("ALORS:");
		if (SI_PosAlorsREV <= 0)
			SI_PosAlorsREV = Param.majuscules().cherche_fin("THEN:");
		if (SI_PosAlors == SI_PosAlorsREV)
		{
			// Si il y a que 1 seul ALORS:, alors on s'approprie le SINON: si present
			// Sinon il sera reserve pour le prochain SI/
			SI_PosSinon = Param.majuscules().cherche("SINON:");
			SI_Sinon_T = 5;
			if (SI_PosSinon <= 0)
			{
				SI_PosSinon = Param.majuscules().cherche("ELSE:");
				SI_Sinon_T = 4;
			}
		}

		SI_PosEgale = Param.cherche(" = ");
		if (SI_PosEgale == 0)
			SI_PosEgale = Param.cherche(" == ");

		SI_PosPasEgale = Param.cherche(" N= ");
		if (SI_PosPasEgale <= 0)	// Nouveau
			SI_PosPasEgale = Param.cherche(" != ");

		SI_PosSuperieur = Param.cherche(" > ");
		SI_PosInferieur = Param.cherche(" < ");
		SI_PosEgaleSuperieur = Param.cherche(" >= ");
		SI_PosEgaleInferieur = Param.cherche(" <= ");

		SI_PosContient = Param.cherche(" ~= ");
		SI_PosContientPas = Param.cherche(" N~= ");
		if (SI_PosContientPas <= 0)	// Nouveau
			SI_PosContientPas = Param.cherche(" !~= ");

		SI_PosPasSuperieur = Param.cherche(" N> ");	// Ancien
		if (SI_PosPasSuperieur <= 0)	// Nouveau
			SI_PosPasSuperieur = Param.cherche(" !> ");

		SI_PosPasInferieur = Param.cherche(" N< ");	// Ancien
		if (SI_PosPasInferieur <= 0)	// Nouveau
			SI_PosPasInferieur = Param.cherche(" !< ");

		SI_PosPasEgaleSuperieur = Param.cherche(" N>= ");	// Ancien
		if (SI_PosPasEgaleSuperieur <= 0)	// Nouvea
			SI_PosPasEgaleSuperieur = Param.cherche(" !>= ");

		SI_PosPasEgaleInferieur = Param.cherche(" N<= ");	// Ancien
		if (SI_PosPasEgaleInferieur <= 0)	// Nouveau
			SI_PosPasEgaleInferieur = Param.cherche(" !<= ");

		// Si un autre condition est presente apres le alors:
		if (SI_PosAlors > 0)
		{
			if (SI_PosAlors < SI_PosEgale)
				SI_PosEgale = 0;
			if (SI_PosAlors < SI_PosPasEgale)
				SI_PosPasEgale = 0;
			if (SI_PosAlors < SI_PosContient)
				SI_PosContient = 0;
			if (SI_PosAlors < SI_PosContientPas)
				SI_PosContientPas = 0;
			if (SI_PosAlors < SI_PosSuperieur)
				SI_PosSuperieur = 0;
			if (SI_PosAlors < SI_PosInferieur)
				SI_PosInferieur = 0;
			if (SI_PosAlors < SI_PosEgaleSuperieur)
				SI_PosEgaleSuperieur = 0;
			if (SI_PosAlors < SI_PosEgaleInferieur)
				SI_PosEgaleInferieur = 0;
			if (SI_PosAlors < SI_PosPasSuperieur)
				SI_PosPasSuperieur = 0;
			if (SI_PosAlors < SI_PosPasInferieur)
				SI_PosPasInferieur = 0;
			if (SI_PosAlors < SI_PosPasEgaleSuperieur)
				SI_PosPasEgaleSuperieur = 0;
			if (SI_PosAlors < SI_PosPasEgaleInferieur)
				SI_PosPasEgaleInferieur = 0;
		}

		if (SI_PosContientPas > 0)	// !~=
		{
			LA_Condition = SI_PosContientPas;
			Taille_Condition = 5;
		}
		else if (SI_PosPasEgaleInferieur > 0)	// !<=
		{
			LA_Condition = SI_PosPasEgaleInferieur;
			Taille_Condition = 5;
		}
		else if (SI_PosPasEgaleSuperieur > 0)	// !>=
		{
			LA_Condition = SI_PosPasEgaleSuperieur;
			Taille_Condition = 5;
		}
		else if (SI_PosPasSuperieur > 0)	// !>
		{
			LA_Condition = SI_PosPasSuperieur;
			Taille_Condition = 4;
		}
		else if (SI_PosPasInferieur > 0)	// !<
		{
			LA_Condition = SI_PosPasInferieur;
			Taille_Condition = 4;
		}
		else if (SI_PosContient > 0)	// ~=
		{
			LA_Condition = SI_PosContient;
			Taille_Condition = 3;
		}
		else if (SI_PosSuperieur > 0)	// >
		{
			LA_Condition = SI_PosSuperieur;
			Taille_Condition = 3;
		}
		else if (SI_PosInferieur > 0)	// <
		{
			LA_Condition = SI_PosInferieur;
			Taille_Condition = 3;
		}
		else if (SI_PosEgaleInferieur > 0)	// <=
		{
			LA_Condition = SI_PosEgaleInferieur;
			Taille_Condition = 3;
		}
		else if (SI_PosEgaleSuperieur > 0)	// >=
		{
			LA_Condition = SI_PosEgaleSuperieur;
			Taille_Condition = 3;
		}
		else if (SI_PosEgale > 0)	// =
		{
			LA_Condition = SI_PosEgale;
			Taille_Condition = 3;
		}
		else if (SI_PosPasEgale > 0)	// !=
		{
			LA_Condition = SI_PosPasEgale;
			Taille_Condition = 4;
		}
		else
		{
			Message_erreur = ERRAVT("AVT_018", 0);
			journal(texte("CpcdosC+ :", Message_erreur, ". --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Recuperer les expressions entre le debut , '=' puis 'alors:'
		SI_Expression_1 = Param.milieu(1, LA_Condition - 1);
		SI_Expression_2 = Param.milieu(LA_Condition + Taille_Condition, SI_PosAlors - (LA_Condition + Taille_Condition));

		// On recupere la position du premier " et le deuxieme " pour la PREMIERE expression
		SI_POSGuil_EXP_1 = SI_Expression_1.cherche("\"");	// guillemet de gauche
		SI_POSGuil_EXP_2 = SI_Expression_1.cherche_fin("\"");	// guillemet de droit

		if (((SI_POSGuil_EXP_1 < 0 || SI_POSGuil_EXP_2 < 0) || SI_POSGuil_EXP_1 == SI_POSGuil_EXP_2) || SI_POSGuil_EXP_1 > SI_POSGuil_EXP_2)
		{

			// Erreur de guillemets
			Message_erreur = ERRAVT("AVT_017", 0);
			journal(texte("CpcdosC+ :", Message_erreur, ". --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// *** Recuperer la premiere expression finale ***
		SI_Expression_1 = SI_Expression_1.milieu(SI_POSGuil_EXP_1 + 1, SI_POSGuil_EXP_2 - SI_POSGuil_EXP_1 - 1);

		// On recupere la position du premier " et le deuxieme " pour la DEUXIEME expression
		SI_POSGuil_EXP_1 = SI_Expression_2.cherche("\"");	// guillemet de gauche
		SI_POSGuil_EXP_2 = SI_Expression_2.cherche_fin("\"");	// guillemet de droit

		// *** Recuperer la deuxieme expression finale ***
		SI_Expression_2 = SI_Expression_2.milieu(SI_POSGuil_EXP_1 + 1, SI_POSGuil_EXP_2 - SI_POSGuil_EXP_1 - 1);

		SI_NonVAL = 0;
		int32_t SI_Expression_1_len = SI_Expression_1.longueur();
		int32_t SI_Expression_2_len = SI_Expression_2.longueur();
		// Chercher la presence d'une chaine de caractere (et/ou avec exp numerique) ou d'un expression numerique seulement
		for (int32_t SI_BoucleNB = 1; SI_BoucleNB <= SI_Expression_1_len; SI_BoucleNB++)
		{
			SI_RecupASCII_1 = SI_Expression_1.code(SI_BoucleNB);	// Recuperer 1 caractere par 1
			if (SI_RecupASCII_1 < 48)	// Si plus petit que zero en ASCII
			{
				SI_NonVAL = 1;
				break;	// Pas besoin de chercher plus.On optimise
			}
			else if (SI_RecupASCII_1 > 57)	// Si plus grand que 9 en ASCII
			{
				SI_NonVAL = 1;
				break;	// Pas besoin de chercher plus.On optimise
			}
		}

		for (int32_t SI_BoucleNB = 1; SI_BoucleNB <= SI_Expression_2_len; SI_BoucleNB++)
		{
			SI_RecupASCII_2 = SI_Expression_2.code(SI_BoucleNB);	// Recuperer 1 caractere par 1

			if (SI_RecupASCII_2 < 48)	// Si plus petit que zero en ASCII
			{
				SI_NonVAL = 1;
				break;	// Pas besoin de chercher plus.On optimise
			}
			else if (SI_RecupASCII_2 > 57)	// Si plus grand que 9 en ASCII
			{
				SI_NonVAL = 1;
				break;	// Pas besoin de chercher plus.On optimise
			}
		}

		// Tests conditionnels
		if (SI_PosContient > 0)
		{
			if (SI_Expression_1.cherche(SI_Expression_2) > 0)	// ~=
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosContientPas > 0)
		{
			if (SI_Expression_1.cherche(SI_Expression_2) > 0)	// ~=
				SI_ResultatCondition = 0;
			else
				SI_ResultatCondition = 1;
		}
		else if (SI_PosPasEgaleInferieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() > SI_Expression_2.valeur())	// !<=
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosPasEgaleSuperieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() < SI_Expression_2.valeur())	// !>=
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosPasSuperieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() <= SI_Expression_2.valeur())	// !>
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosPasInferieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() >= SI_Expression_2.valeur())	// !<
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosSuperieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() > SI_Expression_2.valeur())	// >
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosInferieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() < SI_Expression_2.valeur())	// <
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosEgaleInferieur > 0)
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() <= SI_Expression_2.valeur())	// <=
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosEgaleSuperieur > 0)	// >=
		{
			if (SI_NonVAL == 1)
				journal(en_francais()
					? texte("CpcdosC+ : Presence de caracteres non numeriques. --> ", Commande)
					: texte("CpcdosC+ : Presence of non-numeric characters. --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });
			if (SI_Expression_1.valeur() >= SI_Expression_2.valeur())	// >=
				SI_ResultatCondition = 1;
			else
				SI_ResultatCondition = 0;
		}
		else if (SI_PosEgale > 0)	// =
		{

			if (SI_NonVAL == 1)	// Si il a pas que des chiffres
			{
				if (SI_Expression_1 == SI_Expression_2)	// Chaine
					SI_ResultatCondition = 1;
				else
					SI_ResultatCondition = 0;
			}
			else	// Si il y a que des chiffres numeriques
			{
				if (SI_Expression_1.valeur() == SI_Expression_2.valeur())	// Valeur
					SI_ResultatCondition = 1;
				else
					SI_ResultatCondition = 0;
			}
		}
		else if (SI_PosPasEgale > 0)	// !=
		{
			if (SI_NonVAL == 1)	// Si il a pas que des chiffres
			{
				if (SI_Expression_1 != SI_Expression_2)	// Chaine
					SI_ResultatCondition = 1;
				else
					SI_ResultatCondition = 0;
			}
			else	// Si il y a que des chiffres numeriques
			{
				if (SI_Expression_1.valeur() != SI_Expression_2.valeur())	// Valeur
					SI_ResultatCondition = 1;
				else
					SI_ResultatCondition = 0;
			}
		}
		else
		{
			Message_erreur = ERRAVT("AVT_018", 0);
			journal(texte("CpcdosC+ :", Message_erreur, ". --> ", Commande), Journal{ Affichage, dbg().NonLog, dbg().Couleur_AVERTISSEMENT, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Si le 'alors:' ou 'then:' est manquant alors on renvoie la valeur de la condition
		if (SI_PosAlors <= 0)
		{
			journal(texte(SI_ResultatCondition), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().SansDate, dbg().SIGN_AFF, RetourVAR.texte() });
			return;
		}

		// Test final
		if (SI_ResultatCondition == 1)
		{
			// La condition est VRAIE
			Chaine Commande_A_Executer;
			if (SI_PosSinon > 0)	// Si le ALORS: ou THEN: et SINON: ou ELSE: sont present sur la meme ligne
				Commande_A_Executer = Param.milieu(SI_PosAlors + SI_Alors_T + 1, SI_PosSinon - (SI_PosAlors + SI_Alors_T + 1));
			else	// s'il y a seulement ALORS:
				Commande_A_Executer = Param.milieu(SI_PosAlors + SI_Alors_T + 1);
			if (Commande_A_Executer.longueur() > 3)	// Taille minimale d'une commande
			{
				Chaine TestRetouuReuuh;
				// On execute la commande CCP apres le alors

				TestRetouuReuuh = ccp().CpcdosCP_SHELL(Chaine(Commande_A_Executer), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));
				if (TestRetouuReuuh.majuscules().cherche("ALLER/ ") > 0)
				{
					Retour_CMD = TestRetouuReuuh;
					return;
				}
			}
			else
			{
				// Sinon on va chercher en mode multiligne
				Retour_CMD = "SI:ALORS";
				return;
			}
		}
		else if (SI_ResultatCondition == 0)
		{
			// La condition est FAUSSE

			Chaine Commande_A_Executer;
			if (SI_PosSinon > 0)	// Si SINON: sur la meme ligne
			{
				Commande_A_Executer = Param.milieu(SI_PosSinon + SI_Sinon_T + 1);

				if (Commande_A_Executer.longueur() > 3)	// Taille minimale d'une commande
				{
					// On execute la commande CCP apres le alors
					ccp().CpcdosCP_SHELL(Chaine(Commande_A_Executer), _CLE_, NIVEAU_CCP, Param_1, Chaine(Param_2));

					return;
				}
			}
			else
			{
				// Sinon on va chercher en mode multiligne
				if (Param.milieu(SI_PosAlors + SI_Alors_T + 1).longueur() > 3)
					Retour_CMD = "SI:FAUX";
				else
					Retour_CMD = "SI:SINON";
			}
		}

	}
}

// FIN/  END/
// Fin d'une fonction

void _CCP_CMD__::Cmd_Fin()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" fin/                       Delimite les conditions / fonctions");
		Chaine tmp2(" end/                       Condition / function delimiter");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'FIN'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet simplement de delimiter la fin d'une fonction");
			Mess_Aide += texte(CRLF, "   ou d'une condition");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples :");
			Mess_Aide += texte(CRLF, "   si/ 1 = 1 alors:");
			Mess_Aide += texte(CRLF, "      Txt/ Vrais");
			Mess_Aide += texte(CRLF, "   fin/ si");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Fonction/ Ma_Fonction()");
			Mess_Aide += texte(CRLF, "     txt/ Coucou!");
			Mess_Aide += texte(CRLF, "   Fin/ fonction");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Fenetre/ Ma_fenetre");
			Mess_Aide += texte(CRLF, "     ... {voir la syntaxe fenetre/)");
			Mess_Aide += texte(CRLF, "   fin/ fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Voir aussi : Exe/ , SI/ , Fonction/");
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'FIN'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow simply to delimit condition or function");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemples :");
			Mess_Aide += texte(CRLF, "   if/ 1 = 1 then:");
			Mess_Aide += texte(CRLF, "      Txt/ Vrais");
			Mess_Aide += texte(CRLF, "   end/ if");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   Function/ Ma_Fonction()");
			Mess_Aide += texte(CRLF, "     txt/ Coucou!");
			Mess_Aide += texte(CRLF, "   end/ function");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "   window/ my_window");
			Mess_Aide += texte(CRLF, "     ... {see window/ syntax)");
			Mess_Aide += texte(CRLF, "   fin/ fenetre");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " See also : Exe/ , IF/ , Function/");
			Mess_Aide += CRLF;
		}
		Afficher_Aide();
		return;
	}
	Chaine tmp3("");
	if (Lire_Param(0, tmp3) == 0)
		return;
	{
		Param = Param.sans_espaces_droite().sans_espaces_gauche('\t').sans_espaces_gauche().majuscules();

		if (Param.majuscules().cherche("SI") > 0 && Param.longueur() == 2)
		{
			Retour_CMD = "SI:FIN";
			return;
		}
		else if (Param.majuscules().cherche("IF") > 0 && Param.longueur() == 2)
		{
			Retour_CMD = "SI:FIN";
			return;
		}

		if (Param.majuscules().cherche("FONCTION") > 0)
		{
			Retour_CMD = "FONCTION:FIN";
			return;
		}
		else if (Param.majuscules().cherche("FUNCTION") > 0)
		{
			Retour_CMD = "FONCTION:FIN";
			return;
		}

		if (Param.majuscules().cherche("FENETRE") > 0)
		{
			Retour_CMD = "IUG:FENETRE_FIN";
			return;
		}
		else if (Param.majuscules().cherche("WINDOW") > 0)
		{
			Retour_CMD = "IUG:FENETRE_FIN";
			return;
		}

		if (Param.majuscules().cherche("BOUTON") > 0)
		{
			Retour_CMD = "IUG:BOUTON_FIN";
			return;
		}
		if (Param.majuscules().cherche("BUTTON") > 0)
		{
			Retour_CMD = "IUG:BOUTON_FIN";
			return;
		}

		if (Param.majuscules().cherche("IMAGEBOX") > 0)
		{
			Retour_CMD = "IUG:PICTUREBOX_FIN";
			return;
		}

		if (Param.majuscules().cherche("PICTUREBOX") > 0)
		{
			Retour_CMD = "IUG:PICTUREBOX_FIN";
			return;
		}

		if (Param.majuscules().cherche("TEXTEBLOC") > 0)
		{
			Retour_CMD = "IUG:TEXTEBLOC_FIN";
			return;
		}
		else if (Param.majuscules().cherche("TEXTBLOCK") > 0)
		{
			Retour_CMD = "IUG:TEXTEBLOC_FIN";
			return;
		}

		if (Param.majuscules().cherche("TEXTEBOX") > 0)
		{
			Retour_CMD = "IUG:TEXTEBOX_FIN";
			return;
		}
		else if (Param.majuscules().cherche("TEXTBOX") > 0)
		{
			Retour_CMD = "IUG:TEXTEBOX_FIN";
			return;
		}

		if (Param.majuscules().cherche("BARREPROGRESSION") > 0)
		{
			Retour_CMD = "IUG:PROGRESSBAR_FIN";
			return;
		}
		else if (Param.majuscules().cherche("PROGRESSBAR") > 0)
		{
			Retour_CMD = "IUG:PROGRESSBAR_FIN";
			return;
		}

		if (Param.majuscules().cherche("CHECKBOX") > 0)
		{
			Retour_CMD = "IUG:CHECKBOX_FIN";
			return;
		}

		if (Param.majuscules().cherche("EXPLORER") > 0)
		{
			Retour_CMD = "IUG:EXPLORER_FIN";
			return;
		}

		if (Param.majuscules().cherche("LISTBOX") > 0)
		{
			Retour_CMD = "IUG:LISTBOX_FIN";
			return;
		}

	}
}

// STOP/
// Arreter la lecture d'un fichier CpcdosC+

void _CCP_CMD__::Cmd_Stop()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" stop/                      Met fin a la lecture d'un fichier .CPC");
		Chaine tmp2(" stop/                      Ending .CPC file");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  'STOP'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet simplement de mettre fin a la lecture d'un");
			Mess_Aide += texte(CRLF, "   fichier CpcdosC+.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   Txt/ Cette ligne sera affichee");
			Mess_Aide += texte(CRLF, "   Stop/");
			Mess_Aide += texte(CRLF, "   Txt/ Cette ligne ne sera jamais affichee");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " Voir aussi : exe/ , stopk/");
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  'STOP'");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow simply to stop CpcdosC+ file execution.");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple :");
			Mess_Aide += texte(CRLF, "   txt/ This line will be displayed");
			Mess_Aide += texte(CRLF, "   stop/");
			Mess_Aide += texte(CRLF, "   txt/ This line will never be deplayed");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, " See also : exe/ , stopk/");
		}
		Afficher_Aide();
		return;
	}
	Chaine tmp3("");
	if (Lire_Param(0, tmp3) == 0)
		return;
	Retour_CMD = "STOP:FIN";
}

// ALLER/  GOTO/
// Commande pour atteindre un label code

void _CCP_CMD__::Cmd_Aller()
{
	if (AfficherAide == 1)
	{
		Chaine tmp1(" aller/                     Atteindre un label dans un code en execution");
		Chaine tmp2(" goto/                      Go to at specified label in code in execution");
		Ajouter_Aide(tmp1, tmp2);
		return;
	}
	if (AfficherAide == 2)
	{
		if (en_francais())
		{
			Mess_Aide += texte(CRLF, "  Fonctionnalitee :");
			Mess_Aide += texte(CRLF, "   Cette commande permet d'atteindre un label specifie dans le code");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   txt/ Coucou");
			Mess_Aide += texte(CRLF, "   aller/ MonLabel");
			Mess_Aide += texte(CRLF, "   txt/ Ca va ?");
			Mess_Aide += texte(CRLF, "  :MonLabel:");
			Mess_Aide += texte(CRLF, "   txt/ Aurevoir");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Sortie :");
			Mess_Aide += texte(CRLF, "   Coucou");
			Mess_Aide += texte(CRLF, "   Aurevoir");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Voir aussi : exe/ ");
			Mess_Aide += CRLF;
		}
		else if (noyau().Utilisateur_Langage == 1)
		{
			Mess_Aide += texte(CRLF, "  Fonctionnality :");
			Mess_Aide += texte(CRLF, "   This command allow to go to in a specified label in your code");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Exemple simple :");
			Mess_Aide += texte(CRLF, "   txt/ Hello");
			Mess_Aide += texte(CRLF, "   aller/ MyLabel");
			Mess_Aide += texte(CRLF, "   txt/ How are you?");
			Mess_Aide += texte(CRLF, "  :MonLabel:");
			Mess_Aide += texte(CRLF, "   txt/ Bye!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  Results :");
			Mess_Aide += texte(CRLF, "   Hello");
			Mess_Aide += texte(CRLF, "   Bye!");
			Mess_Aide += CRLF;
			Mess_Aide += texte(CRLF, "  See also : exe/ ");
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
				? texte("[CpcdosC+] Saut vers :", Param, ":")
				: texte("[CpcdosC+] Jump to :", Param, ":"), Journal{ Affichage, dbg().NonLog, dbg().Couleur_Normal, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, RetourVAR.texte() });

		Retour_CMD = texte("ALLER/ ", Param);	// on renvoie ca a la boucle while de la lecture

	}
}
