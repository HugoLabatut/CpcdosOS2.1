#include "noyau.h"

// Loading screen

// Creation	2 Mai 2019
// Update	2 Mai 2019

uint32_t __Noyau_Cpcdos_OSx__::Initialiser_BootScreen(bool Type_rsc, const Chaine& source, uint32_t PID_system)
{
	// Cette fonction va initialiser le module
	// Type_rsc 		-> TRUE:Sequences d'images FALSE:Video MPEG/AVI
	// nom			-> Nom du package de ressources
	// PID_system 	-> Numero du processus systeme "hebergeur"

	journal(selon_langue("[Initialiser_BootScreen] Demarrage du module boot screen ...", "[Initialiser_BootScreen] Starting boot screen module ..."), dbg().Couleur_VALIDATION, DATE | OBLIGATOIRE);

	Chaine bs_gui;
	Chaine bs_scr_res;
	int32_t bs_scr_bit_val = 0;

	// Lire le fichier de configuration
	ccp().CpcdosCP_SHELL(texte("EXE/ ", source, "\\config.cpc"), systeme()._MAIN_CLE, 5, 0, "");

	// Lire les variables
	bs_gui = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.gui", 5, systeme()._MAIN_CLE).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

	if (bs_gui == "1" || bs_gui == "TRUE")
	{
		bs_scr_res = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.scr_res", 5, systeme()._MAIN_CLE).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

		// Corriger avant les crashs
		if (bs_scr_res.longueur() < 7)
			bs_scr_res = "800x600";
		if (bs_scr_res.longueur() > 9)
			bs_scr_res = "800x600";

		// *** ADAPTER l'AFFICHAGE ***
		bool CEST_BON = false;
		Chaine Resolution = bs_scr_res.majuscules();
		int32_t Res_X = arrondi(Resolution.milieu(1, Resolution.cherche("X") - 1).valeur());
		int32_t Res_Y = arrondi(Resolution.milieu(Resolution.cherche("X") + 1).valeur());

		for (int32_t boucle_1 = 1; boucle_1 <= 2; boucle_1++)
		{

			// 2eme essaie, avec 800x600
			if (boucle_1 == 2)
			{
				Res_X = 800;
				Res_Y = 600;
			}

			for (int32_t boucle_2 = 1; boucle_2 <= 2; boucle_2++)
			{
				// if boucle_2 = 1 then bs_scr_bit_val = 32
				if (boucle_2 == 1)
					bs_scr_bit_val = 24;
				if (boucle_2 == 2)
					bs_scr_bit_val = 16;

				if (systeme().test_Resolution(Res_X, Res_Y, bs_scr_bit_val))
					CEST_BON = true;
				if (CEST_BON)
					break;
			}

			if (CEST_BON)
				break;
		}

		// Si l'affichage est compatible
		if (CEST_BON)
		{
			// Changer de resolution d'ecran
			int32_t resultat_init = sci().Initialiser_ECRAN(Res_X, Res_Y, bs_scr_bit_val);

			// Si la resolution est bonne
			if (resultat_init == 1)
			{
				// Charger les images/video MPEG/AVI
				int32_t resultat = noyau().Load_Ressources(Type_rsc, source, Res_X, Res_Y);

				if (resultat == 0)
				{
					// OK tout est charge

					journal(en_francais()
						? texte("[Initialiser_BootScreen] Creation du thread boot screen anime PID:", PID_system, "...")
						: texte("[Initialiser_BootScreen] Creating animated boot screen thread PID:", PID_system, "..."), dbg().Couleur_AVERTISSEMENT, DATE);

					Local<_STRUCT_THREAD_Cpcdos_OSx__> INSTANCE_STRUCT_THREAD;

					// Remplir la structure du thread de la console
					INSTANCE_STRUCT_THREAD.Nom = "Thread_bootscreen";	// Nom du thread
					INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(Animation);	// Adresse memoire
					INSTANCE_STRUCT_THREAD.PROC_ID = PID_system;	// PID du processus parent
					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_FAIBLE;	// Priorite thread
					INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;

					// Creer le thread grace a la structure ci-dessus
					noyau().Thread_BootScreen = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}
				else
				{
					// Et continuer le chargement du systeme pendant que ce thread s'occupe d'animer l'ecran
					// Probleme !
					return static_cast<uint32_t>(resultat);
				}
			}
			else
			{
				// Probleme !
				return 2;
				// resultat_init
			}
		}
		else
		{
			// Probleme !
			return 2;
			// CEST_BON
		}
	}
	else
	{
		journal(selon_langue("[Initialiser_BootScreen] Les parametres n'autorisent pas le boot screen.", "[Initialiser_BootScreen] The settings do not allow the boot screen."), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
		// GUI = 1
	}
	return 0;
}

int32_t __Noyau_Cpcdos_OSx__::Load_Ressources(bool /*Type_rsc*/, const Chaine& source, int32_t /*Res_X*/, int32_t /*Res_Y*/)
{
	// Cette fonction va permettre de charger en RAM les elements graphiques sans utiliser le module SCI de Cpcdos
	// Type_rsc 	-> TRUE:Sequences d'images FALSE:Video MPEG/AVI
	// nom		-> Nom du package de ressources

	entrer_section_critique();

	Chaine bs_fps;
	Chaine bs_size;
	Chaine bs_begin;
	Chaine bs_loop;

	bs_fps = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.fps", 5, systeme()._MAIN_CLE).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();
	bs_size = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.size", 5, systeme()._MAIN_CLE).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();
	bs_begin = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.begin", 5, systeme()._MAIN_CLE).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();
	bs_loop = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.loop", 5, systeme()._MAIN_CLE).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

	afficher("Boot screen is loading");

	// Charger l'image et recuperer son ID
	const int32_t fin1 = arrondi(bs_size.valeur());
	for (int32_t b = 0; b <= fin1; b++)
		noyau().LoadSCR_Sequence[b] = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(texte(source, "\\img_", b, ".png"), 1111);

	sortir_section_critique();

	return 0;
}

int32_t Animation(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	// Cette procedure va animer l'ecran

	// ============= PUBLIC VARIABLES =============
	Chaine bs_fps;
	Chaine bs_size;
	Chaine bs_begin;
	Chaine bs_loop;
	int32_t fram_opa = 0;
	int32_t Largeur = 0;
	int32_t Hauteur = 0;
	Chaine Degrade;

	int32_t DepassementX = 0;
	int32_t DepassementY = 0;
	int32_t PosX = 0;
	int32_t PosY = 0;

	Largeur = systeme().Memoire_MAP.Recuperer_BITMAP_x(noyau().LoadSCR_Sequence[0]);
	Hauteur = systeme().Memoire_MAP.Recuperer_BITMAP_y(noyau().LoadSCR_Sequence[0]);
	int32_t Res_X = systeme().get_Resolution_X();
	int32_t Res_Y = systeme().get_Resolution_Y();

	bs_fps = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.fps", 5, systeme()._MAIN_CLE);
	bs_size = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.size", 5, systeme()._MAIN_CLE);
	bs_begin = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.begin", 5, systeme()._MAIN_CLE);
	bs_loop = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.loop", 5, systeme()._MAIN_CLE);
	Degrade = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.darkening", 5, systeme()._MAIN_CLE);
	fram_opa = arrondi(ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.frames_opacity", 5, systeme()._MAIN_CLE).valeur());

	// Corriger pour eviter les crashs
	if (bs_fps.longueur() < 1)
		bs_fps = "1";
	if (bs_fps.longueur() > 3)
		bs_fps = "1";
	if (bs_fps.valeur() < 1)
		bs_fps = "1";

	if (bs_size.longueur() < 1)
		bs_size = "1";
	if (bs_size.longueur() > 3)
		bs_size = "1";
	if (bs_size.valeur() < 1)
		bs_size = "1";

	if (bs_begin.longueur() < 1)
		bs_begin = "0";
	if (bs_begin.longueur() > 3)
		bs_begin = "0";

	if (bs_loop.longueur() < 1)
		bs_loop = "0";
	if (bs_loop.longueur() > 3)
		bs_loop = "0";

	if (Degrade.valeur() < 1)
		Degrade = "0";
	if (Degrade.valeur() > 3)
		Degrade = "3";

	if (fram_opa <= 0)
		fram_opa = 255;
	if (fram_opa > 255)
		fram_opa = 255;

	// Obtenir le nombre de micro-secondes qui separe par images
	int32_t Temps = arrondi(1000000 / bs_fps.valeur());
	bool Tour_fait = false;
	int32_t AlphaCalc = 0;

	// Debut de bouclage
	int32_t seqimage = arrondi(bs_begin.valeur());
	// ============= PUBLIC VARIABLES =============

	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;

	journal(selon_langue("[BootScreen] Animation boot screen ... REGARDEZ-MOI COMME JE SUIS BEAU !", "[BootScreen] Boot screen animation ... LOOK AT ME LIKE I'M BEAUTIFUL !"), dbg().Couleur_OK, DATE | OBLIGATOIRE);

	ecran_pages(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);

	// doevents(0)
	while (EN_VIE)
	{
		if (Etat_Thread == noyau().__ARRETE)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_ARRET)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_PAUSE)	// Mettre en pause/Sauter le code
			continue;
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
			continue;
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{

			{
				// ********* D E B U T  ********

				ecran_verrouiller();
				// Laisser le curseur eteint
				souris_placer(0, 0, 0);

				// Premier tour OK
				if (seqimage >= bs_size.valeur())
					Tour_fait = true;

				// Reboucler une fois le premier tout fait
				if (Tour_fait)
				{

					// Si ca atteint la taille maximale
					if (seqimage >= bs_size.valeur())
					{

						// On reboucle a la zone de boucle
						seqimage = arrondi(bs_loop.valeur());
					}
				}

				// Afficher l'image
				PosX = arrondi(static_cast<double>(Res_X) / 2 - static_cast<double>(Largeur) / 2);
				PosY = arrondi(static_cast<double>(Res_Y) / 2 - static_cast<double>(Hauteur) / 2);

				// S'il y a un depassement
				if (Largeur > Res_X)
				{
					DepassementX = arrondi(static_cast<double>(abs(Largeur - Res_X)) / 2);
					PosX = 0;
				}
				if (Hauteur > Res_Y)
				{
					DepassementY = arrondi(static_cast<double>(abs(Hauteur - Res_Y)) / 2);
					PosY = 0;
				}

				if (Degrade == "0")	// 0 : Degrade pour personne
					AlphaCalc = 255;
				if (Degrade == "2")	// 2 : Degrade pour la fin
					AlphaCalc = 255;

				if (AlphaCalc > 255)
					AlphaCalc = 255;

				if (AlphaCalc == 255)
				{
					if (fram_opa >= 255)
						systeme().Memoire_MAP.Dessiner_ecran(noyau()._PAGE_VIDEO_WORK, noyau().LoadSCR_Sequence[seqimage], PosX, PosY, DepassementX, DepassementY, Largeur - DepassementX, Hauteur - DepassementY);
					else
						systeme().Memoire_MAP.Dessiner_ecran(noyau()._PAGE_VIDEO_WORK, noyau().LoadSCR_Sequence[seqimage], PosX, PosY, DepassementX, DepassementY, Largeur - DepassementX, Hauteur - DepassementY, true, fram_opa);
				}
				else
					systeme().Memoire_MAP.Dessiner_ecran(noyau()._PAGE_VIDEO_WORK, noyau().LoadSCR_Sequence[seqimage], PosX, PosY, DepassementX, DepassementY, Largeur - DepassementX, Hauteur - DepassementY, true, AlphaCalc);

				// incrementer le canal alpha maniere exponentielle
				AlphaCalc += 10;

				ecran_deverrouiller();

				ecran_basculer(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);

				if (AlphaCalc < 200)
				{
					entrer_section_critique();
					dormir(60);
					sortir_section_critique();
				}
				else
					ceder(static_cast<uint32_t>(Temps));

				// Incrementer
				seqimage++;

				// ********* F I N  *********
			}
		}

		Etat_Thread = cpinti::gestionnaire_tache::cpinti_etat_thread(1, thread_struct.PROC_ID, thread_struct.THREAD_ID);

		// doevents(0)
	}

	journal(selon_langue("[BootScreen] Animation de fermeture ...", "[BootScreen] Closing animation ..."), dbg().Couleur_Normal, DATE | OBLIGATOIRE);

	// **** Quitter le thread avec une animation de disparition ****
	AlphaCalc = 255;
	entrer_section_critique();

	if (Degrade == "0")	// 0 : Degrade pour personne
		AlphaCalc = 0;
	if (Degrade == "1")	// 1 : Degrade pour le debut uniquement
		AlphaCalc = 0;

	for (int32_t Boucle = 0; Boucle <= 255; Boucle++)
	{
		AlphaCalc -= Boucle;
		if (AlphaCalc < 0)
		{
			AlphaCalc = 0;
			break;
		}

		ecran_verrouiller();
		effacer_ecran();
		systeme().Memoire_MAP.Dessiner_ecran(noyau()._PAGE_VIDEO_WORK, noyau().LoadSCR_Sequence[seqimage], PosX, PosY, DepassementX, DepassementY, Largeur - DepassementX, Hauteur - DepassementY, true, AlphaCalc);
		// put (PosX, PosY), CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Recuperer_BITMAP_PTR(CPCDOS_INSTANCE.LoadSCR_Sequence(seqimage)), (DepassementX, DepassementY)-(Largeur-DepassementX, Hauteur-DepassementY), ALPHA, AlphaCalc
		ecran_deverrouiller();

		ecran_basculer(noyau()._PAGE_VIDEO_WORK, noyau()._PAGE_VIDEO_MAIN);

		dormir(100);

		seqimage++;
		// Si ca atteint la taille maximale
		if (seqimage >= bs_size.valeur())
		{

			// On reboucle a la zone de boucle
			seqimage = arrondi(bs_loop.valeur());
		}
	}
	sortir_section_critique();

	journal(selon_langue("[BootScreen] OK, Fermeture du thread boot screen !", "[BootScreen] OK, Closing boot screen thread !"), dbg().Couleur_OK, OBLIGATOIRE);

	return noyau().__THREAD_OK;
}
