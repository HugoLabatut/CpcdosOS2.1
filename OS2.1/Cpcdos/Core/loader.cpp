#include "noyau.h"

// Cle d'authentification des donnees en niveau.
// ex :
// 1010000100011011001011101101  (28bits)
// 1010 ^4     0001 ^4 0001 ^4         1011001011101 ^16
// \ ID kernel \ ID OS \ ID utilisateur \ PID

static int32_t INDEX_CMD_Exec_ARG = 0;
static Chaine CMD_Exec_ARG[18];

int32_t __CPCDOS_INIT_1(int32_t)
{
	journal(texte("[0x", Chaine::hexa(reinterpret_cast<uint32_t>(reinterpret_cast<void*>(__CPCDOS_INIT_1)), 8), "] Starting cpcdos osx kernel ..."), dbg().Couleur_VALIDATION, OBLIGATOIRE);

	// Mettre a jour les disques presents
	systeme().update_drives();

	// Afficher les disques presents
	systeme().Display_all_drives();

	ZERO_FILL = repeter(128, '\000');

	// Definir repertoires
	noyau()._REPERTOIRE_EXEC = texte(repertoire_programme(), "\\");
	noyau()._REPERTOIRE_NOYAU = texte(repertoire_courant(), "\\");

	{
		int32_t boucleARG = 0;
		while (true)
		{
			// Recuperer 1 argument par 1
			Chaine Argument = ligne_commande(boucleARG).sans_espaces_gauche();

			afficher(texte("Argument : ", Argument, "."));
			dormir(200);

			// S'il y n'y a plus d'arguments, alors on arrete
			if (Argument.longueur() == 0)
				break;

			// Sans le serveur TELNET au demarrage
			if (Argument.majuscules() == "/NOTELNET")
				noyau().SANS_Telnet = true;
			if (Argument.majuscules() == "/SANSTELNET")
				noyau().SANS_Telnet = true;

			// Avec le debugger com
			if (Argument.majuscules() == "/DEBUGCOM1")
				noyau().AVEC_debug_COM1 = true;
			if (Argument.majuscules() == "/DEBUGCOM2")
				noyau().AVEC_debug_COM2 = true;
			if (Argument.majuscules() == "/DEBUGCOM3")
				noyau().AVEC_debug_COM3 = true;
			if (Argument.majuscules() == "/DEBUGCOM4")
				noyau().AVEC_debug_COM4 = true;

			// Avec le serveur CCP
			if (Argument.majuscules() == "/SRVCCP")
				noyau().AVEC_ccp = true;

			// Logger dans le fichier DEBUG.LOG
			if (Argument.majuscules() == "/LOG")
				noyau().LOGGER_AU_DEMARRAGE = true;
			if (Argument.majuscules() == "/LOGALL")
			{
				noyau().LOGGER_AU_DEMARRAGE = true;
				noyau().LOGGER_TOUT_AU_DEMARRAGE = true;
			}

			// Sans ligne de debugage Cpcdos ET CPinti Core
			if (Argument.majuscules() == "/NODBG")
				noyau().PAS_DE_LIGNES_BOOT = true;
			if (Argument.majuscules() == "/SANSDBG")
				noyau().PAS_DE_LIGNES_BOOT = true;

			// Sans reseau
			if (Argument.majuscules() == "/NONET")
				noyau().SANS_Reseau = true;
			if (Argument.majuscules() == "/SANSRESEAU")
				noyau().SANS_Reseau = true;

			// Mode DosBox
			if (Argument.majuscules() == "/DOSBOX")
				noyau().AVEC_DosBox = true;
			if (Argument.majuscules() == "/NONET")
				noyau().AVEC_DosBox = true;
			if (Argument.majuscules() == "/NONETWORK")
				noyau().AVEC_DosBox = true;

			// Debug/Console uniquement (Sans evolution graphiques)
			if (Argument.majuscules() == "/NOGUI")
				noyau().NOGUI = true;
			if (Argument.majuscules() == "/NONIUG")
				noyau().NOGUI = true;

			// Commandes CpcdosC+
			if (Argument.majuscules().cherche("/CCP:") > 0)
			{
				INDEX_CMD_Exec_ARG++;
				CMD_Exec_ARG[INDEX_CMD_Exec_ARG] = Argument.milieu(6);
			}
			boucleARG++;
		}
	}

	journal(texte("__CPCDOS_INIT_1() [0x", Chaine::hexa(reinterpret_cast<uint32_t>(reinterpret_cast<void*>(__CPCDOS_INIT_1)), 8), "]"), dbg().Couleur_VALIDATION, OBLIGATOIRE);

	journal(selon_langue("[__CPCDOS_INIT_1] Multitache", "[__CPCDOS_INIT_1] Multitasking"), dbg().Couleur_Action, DATE | OBLIGATOIRE);

	entrer_section_critique();
	cpinti::gestionnaire_tache::initialiser_Multitache();
	sortir_section_critique();

	journal(selon_langue("[__CPCDOS_INIT_1] Interception d'exceptions ", "[__CPCDOS_INIT_1] Exeptions interception"), dbg().Couleur_Action, DATE | OBLIGATOIRE);

	// cpinti.interception.initialise_interception_exception()

	// Mettre a jour les informations de CPU
	Maj_CPUINFO();
	pause_demarrage(1000);	// Laisser l'utilisateur visualiser

	// Mettre a jours les informations BIOS APM
	Maj_APM_info();
	pause_demarrage(1000);	// Laisser l'utilisateur visualiser

	journal(en_francais()
		? texte("* Le systeme s'est initialise correctement. ID_KERNEL:", noyau().get_id_kernel(), " [0x", Chaine::hexa(noyau().get_id_kernel(), 4), "] - BUILD:", _VERSION_BUILD)
		: texte("* System has been initialized correctly. ID_KERNEL:", noyau().get_id_kernel(), " [0x", Chaine::hexa(noyau().get_id_kernel(), 4), "] - BUILD:", _VERSION_BUILD), dbg().Couleur_VALIDATION);

	intro();

	entrer_section_critique();

	journal(selon_langue("[__CPCDOS_INIT_1] Test du CPU ... ", "[__CPCDOS_INIT_1] CPU testing ... "), dbg().Couleur_VALIDATION, SUITE | DATE | OBLIGATOIRE);
	journal("[OK] ", dbg().Couleur_Action, OBLIGATOIRE);

	journal(selon_langue("[__CPCDOS_INIT_1] Noyau en execution.", "[__CPCDOS_INIT_1] Kernel in execution."), dbg().Couleur_VALIDATION, DATE | OBLIGATOIRE);

	sortir_section_critique();

	__CPCDOS_INIT_2(0);

	return 0;
}

int32_t __CPCDOS_INIT_2(int32_t)
{
	// Structure du processus
	Local<_STRUCT_PROCESSUS_Cpcdos_OSx__> INSTANCE_STRUCT_PROCES;

	// Structure du thread
	Local<_STRUCT_THREAD_Cpcdos_OSx__> INSTANCE_STRUCT_THREAD;


	journal(texte("__CPCDOS_INIT_2() [0x", Chaine::hexa(reinterpret_cast<uint32_t>(reinterpret_cast<void*>(__CPCDOS_INIT_2)), 8), "]"), dbg().Couleur_VALIDATION, OBLIGATOIRE);

	// Logguer TOUT
	if (noyau().LOGGER_AU_DEMARRAGE)
		systeme().set_DBG_DEBUG(2);	// Activer le debug LOG cpcdos
	else if (noyau().LOGGER_TOUT_AU_DEMARRAGE)
	{
		systeme().set_DBG_DEBUG(2);	// Activer le debug LOG cpcdos
		systeme().set_CPINTI_DEBUG(2);	// Activer le debug LOG cpinticore
	}

	{
		// Generer un identifiant kernel
		noyau().Generer_id_kernel();

		journal(texte("* Le systeme s'est initialise correctement. ID_KERNEL:", noyau().get_id_kernel(), " [0x", Chaine::hexa(noyau().get_id_kernel(), 4), "] - BUILD:", _VERSION_BUILD), dbg().Couleur_VALIDATION);

		// Recuperer les chemin des repertoires du noyau
		_REPERTOIRE_ET_NOYAU = systeme().get_ExeEnCours(0);
		_REPERTOIRE_DU_NOYAU_ = systeme().get_ExeEnCours(1);

		// Messages reseaux
		noyau()._PING_MESSAGE = texte(noyau()._NOM_OS, " [Cpcdos OS ", _VERSION_MAJEUR, " ", _VERSION_MINEUR, "]");
		noyau()._USER_AGENT = noyau()._PING_MESSAGE;
		noyau()._HTTP_VERSION = "HTTP/1.0";

		// Mettre a jour la memoire actuelle
		systeme().Update_memoire();

		// Creer un nouveau processus
		journal(texte(" * Creation du processus systeme '", systeme()._MAIN_PROCESSUS_NOM, "'..."), dbg().Couleur_SURBRILLE);
		pause_multitache(100000);

		// Remplir la structure
		INSTANCE_STRUCT_PROCES.Nom = systeme()._MAIN_PROCESSUS_NOM;	// Nom du processus
		INSTANCE_STRUCT_PROCES.PROC_ID_PARENT = 0;	// PID du processus parent (qui l'a cree)
		INSTANCE_STRUCT_PROCES.THREAD_ID_PARENT = 0;	// TID du thread parent (qui l'a cree)
		INSTANCE_STRUCT_PROCES.OS_ID = 0;	// ID de l'OS
		INSTANCE_STRUCT_PROCES.USER_ID = 0;	// ID de l'user

		// Creer le processus
		systeme()._MAIN_PROCESSUS = noyau().Creer_processus(INSTANCE_STRUCT_PROCES);

		journal(texte("  -> ", systeme()._MAIN_PROCESSUS, " [0x", Chaine::hexa(systeme()._MAIN_PROCESSUS, 4), "]"), dbg().Couleur_VALIDATION);

		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_DBG_DEBUG(2)
		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.set_CPINTI_DEBUG(2)

		// ScreenRes 1024, 768, 32
		// Color RGB(255,255,255), RGB(0, 0, 0)
		// cls

		// Dim Fichier_PE as string = "APP_WORK.EXE"
		// Creer une instance de _STRUCT_THREAD_Cpcdos_OSx__, remplir le donnees
		// Dim INSTANCE_STRUCT_THREAD as _STRUCT_THREAD_Cpcdos_OSx__
		// INSTANCE_STRUCT_THREAD.Nom 		= "_WIN32PE_ASYNC_"  & _CLE_ & "~" & CPCDOS_INSTANCE.get_id_PID(_CLE_) & "~" & LTRIM(Fichier_PE)
		// INSTANCE_STRUCT_THREAD.Fonction = cast(any ptr, @Wrapper_THREAD)
		// INSTANCE_STRUCT_THREAD.PROC_ID 	= CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAIN_PROCESSUS
		// INSTANCE_STRUCT_THREAD.OS_ID	= 0		' ID de l'OS
		// INSTANCE_STRUCT_THREAD.USER_ID	= 0	' ID de l'user
		// INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_MOYENNE
		// INSTANCE_STRUCT_THREAD.ARG_CP 	= cast(any ptr, 13)

		// INSTANCE_STRUCT_THREAD.ARG_1 	= NULL
		// INSTANCE_STRUCT_THREAD.ARG_1 	= malloc(sizeof(Fichier_PE))
		// memcpy(INSTANCE_STRUCT_THREAD.ARG_1, cast(any ptr, @Fichier_PE), sizeof(Fichier_PE))

		// INSTANCE_STRUCT_THREAD.ARG_2 = NULL
		// INSTANCE_STRUCT_THREAD.ARG_3 = NULL
		// INSTANCE_STRUCT_THREAD.ARG_4 = NULL
		// INSTANCE_STRUCT_THREAD.ARG_5 = NULL

		// CPCDOS_INSTANCE.Creer_thread(INSTANCE_STRUCT_THREAD)
		// doevents(100000)

		ceder(10000);

		// Creer un nouveau thread
		journal(texte(" * Creation du thread systeme '", systeme()._MAIN_THREAD_NOM, "'..."), dbg().Couleur_SURBRILLE);
		pause_multitache(100000);

		// Remplir la structure
		INSTANCE_STRUCT_THREAD.Nom = systeme()._MAIN_THREAD_NOM;	// Nom du thread
		INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(Thread_SYSTEM);	// Adresse memoire
		INSTANCE_STRUCT_THREAD.PROC_ID = systeme()._MAIN_PROCESSUS;	// PID du processus parent
		INSTANCE_STRUCT_THREAD.OS_ID = noyau().get_id_OS();	// ID de l'OS
		INSTANCE_STRUCT_THREAD.USER_ID = noyau().get_id_Utilisateur();	// ID de l'user
		INSTANCE_STRUCT_THREAD.KERNEL_ID = noyau().get_id_kernel();	// ID du kernel

		INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_TRES_FAIBLE;
		INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
		INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
		INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
		INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
		INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;

		// Creer le thread grace a la structure ci-dessus
		systeme()._MAIN_THREAD = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);

		ceder(10000);

		journal(texte("  -> ", systeme()._MAIN_THREAD, " [0x", Chaine::hexa(systeme()._MAIN_THREAD, 4), "]"), dbg().Couleur_VALIDATION);

		// Generer un cle d'authentification unique du thread et de son processus
		journal(" * Generation d'une cle numerique d'authentification du systeme ...", dbg().Couleur_SURBRILLE);
		pause_multitache(100000);
		systeme()._MAIN_CLE = noyau().Generer_cle(noyau().get_id_kernel(), noyau().get_id_OS(), noyau().get_id_Utilisateur(), systeme()._MAIN_PROCESSUS, systeme()._MAIN_THREAD);

		journal(texte("  -> ", systeme()._MAIN_CLE, " [0x", Chaine::hexa(systeme()._MAIN_CLE, 10), "]"), dbg().Couleur_VALIDATION);

		journal("* Initialisation du moteur CpcdosC+ ... ", dbg().Couleur_Action, SUITE);
		journal("[OK]", dbg().Couleur_VALIDATION);

		// Initialiser le moteur CpcdosC+
		ccp()._INIT_CpcdosCP_CMD();

	}

	ceder(1000);

	// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- D E B U T    D U    P R O G R A M M E -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

	{
		uint32_t _PID_Console = 0;

		// ************* Creer un SERVEUR TELNET dans un autre processus *************

		// if CPCDOS_INSTANCE.AVEC_ccp = FALSE AND CPCDOS_INSTANCE.SANS_Telnet = FALSE AND CPCDOS_INSTANCE.SANS_Reseau = FALSE AND CPCDOS_INSTANCE.AVEC_DosBox = FALSE Then

		// DIM _PID_Telnet as uinteger = CPCDOS_INSTANCE.Creer_processus("Processus_TELNET")

		// ' *** Generer une cle d'authentification avec ce processus
		// Dim _CLE_Telnet as double = CPCDOS_INSTANCE.Generer_cle(CPCDOS_INSTANCE.get_id_kernel(), CPCDOS_INSTANCE.get_id_OS(), CPCDOS_INSTANCE.get_id_Utilisateur(), _PID_Telnet, 0)

		// ' **** Puis l'executer depuis le SHELL CpcdosC+
		// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("Serveur/ /tcp:23 /mode:telnet", _CLE_Telnet, 5, 0, "")

		// ' ***************************************************************************
		// ' ************ Creer un SERVEUR CPCDOSC+ dans un autre processus ************
		// ' ***************************************************************************

		// ELSEif CPCDOS_INSTANCE.AVEC_ccp = FALSE AND CPCDOS_INSTANCE.SANS_Telnet = FALSE AND CPCDOS_INSTANCE.SANS_Reseau = FALSE AND CPCDOS_INSTANCE.AVEC_DosBox = FALSE Then

		// DIM _PID_AdminCCP as uinteger = CPCDOS_INSTANCE.Creer_processus("Processus_AdminCCP")

		// ' *** Generer une cle d'authentification avec ce processus
		// Dim _CLE_AdminCCP as double = CPCDOS_INSTANCE.Generer_cle(CPCDOS_INSTANCE.get_id_kernel(), CPCDOS_INSTANCE.get_id_OS(), CPCDOS_INSTANCE.get_id_Utilisateur(), _PID_AdminCCP, 0)

		// ' **** Puis l'executer depuis le SHELL CpcdosC+
		// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("Serveur/ /tcp:23 /mode:ccp", _CLE_AdminCCP, 5, 0, "")

		// End if

		// ************* FIXER les principales variables *************

		// Verifier si le LFN est installe
		dossier_supprimer("1.2.3");
		if (!dossier_creer("1.2.3"))
		{
			journal(selon_langue("[KRNL_LDR] Le LFN est desactive, SFN sera applique mais vous aurez des restrictions et des incompatibilites sur les chemins d'acces et nom de fichiers long.", "[KRNL_LDR] Le LFN is disable, SFN will be applied, but you will have restrictions, and some incompatibilities  with long path access and files names."), dbg().Couleur_AVERTISSEMENT);
			ccp().CpcdosCP_SHELL("FIX/ CPC_LFN = 0", systeme()._MAIN_CLE, 5, 0, "");
		}
		else
		{
			journal(selon_langue("[KRNL_LDR] LFN active!", "[KRNL_LDR] LFN enable!"), en_francais() ? dbg().Couleur_AVERTISSEMENT : dbg().Couleur_VALIDATION);
			ccp().CpcdosCP_SHELL("FIX/ CPC_LFN = 1", systeme()._MAIN_CLE, 5, 0, "");
			dossier_supprimer("1.2.3");
		}

		if (!noyau().AVEC_DosBox)
			ccp().CpcdosCP_SHELL("ping/ 127.0.0.1", systeme()._MAIN_CLE, 5, 0, "");

		{
			// ************* Creer une instance de CONSOLE dans un autre processus *************

			journal(selon_langue("[KRNL_LDR] Creation du processus de la console...", "[KRNL_LDR] Creating console process..."), dbg().Couleur_Action, DATE);
			// Remplir la structure
			INSTANCE_STRUCT_PROCES.Nom = "Processus_CONSOLE";	// Nom du processus
			INSTANCE_STRUCT_PROCES.PROC_ID_PARENT = 0;	// PID du processus parent (qui l'a cree)
			INSTANCE_STRUCT_PROCES.THREAD_ID_PARENT = systeme()._MAIN_THREAD;	// TID du thread parent (qui l'a cree)
			INSTANCE_STRUCT_PROCES.OS_ID = 0;	// ID de l'OS
			INSTANCE_STRUCT_PROCES.USER_ID = 0;	// ID de l'user

			// Creer le processus
			_PID_Console = noyau().Creer_processus(INSTANCE_STRUCT_PROCES);

			journal(en_francais()
				? texte("[KRNL_LDR] Creation du thread console dans le PID:", _PID_Console, "...")
				: texte("[KRNL_LDR] Creating console thread in the PID:", _PID_Console, "..."), dbg().Couleur_AVERTISSEMENT);

			// Remplir la structure du thread de la console
			INSTANCE_STRUCT_THREAD.Nom = "Thread_CONSOLE";	// Nom du thread
			INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(THREAD__MAIN_Console);	// Adresse memoire
			INSTANCE_STRUCT_THREAD.PROC_ID = _PID_Console;	// PID du processus parent
			INSTANCE_STRUCT_THREAD.KERNEL_ID = noyau().get_id_kernel();	// ID du kernel
			INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_FAIBLE;
			INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;

			// Creer le thread grace a la structure ci-dessus
			noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
		}

		journal(en_francais()
			? texte("[KRNL_LDR] Creation du thread console dans le PID:", _PID_Console, "...")
			: texte("[KRNL_LDR] Creating console thread in the PID:", _PID_Console, "..."), dbg().Couleur_AVERTISSEMENT);

		// Arrive ici, c'est que le systeme a initialise correctement cpinti, gestionnaires et memoires
		if (en_francais())
		{
			journal("[CPCDOS] CPinti core initialise avec succes!", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
			journal("[CPCDOS] Memoire, scope virtuel et gestionnaire des processus & threads initialise avec succes!", dbg().Couleur_Action, DATE | OBLIGATOIRE);
			journal("[CPCDOS] Execution du loader depuis le SHELL CCP...", dbg().Couleur_Action, DATE | OBLIGATOIRE);
		}
		else
		{
			journal("[CPCDOS] CPinti core initialised with succes!", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
			journal("[CPCDOS] Memory, virtual scope and process&thread manager intialised with success!", dbg().Couleur_Action, DATE | OBLIGATOIRE);
			journal("[CPCDOS] Loader executing from CCP SHELL...", dbg().Couleur_Action, DATE | OBLIGATOIRE);
		}

		pause_multitache(2500000);	// On attend 2,5 secondes avant de continuer ;)

		// Mettre a jour la liste des OS pour recuperer le boot screen
		noyau().update_OS_LISTE();

		// Initialiser le module de l'ecran de chargement anime depuis le processus systeme
		noyau().Initialiser_BootScreen(true, texte("OS\\", noyau()._LISTE__OS_BOOTSCREEN, "\\boot"), systeme()._MAIN_PROCESSUS);

		pause_multitache(100000);	// On attend 100 ms

		ccp().CpcdosCP_SHELL("EXE/ KRNL\\KRNL.CPC", systeme()._MAIN_CLE, 5, 0, "");

		noyau().UNIQUE = noyau().Lire_fichier_complet("DRIVERS\\NETWORK\\UNIQUE.TXT");
		noyau().UNIQUE = noyau().remplacer_Caractere(Chaine(noyau().UNIQUE), " ", ".");

		if (noyau().AVEC_debug_COM1)
			ccp().CpcdosCP_SHELL("SYS/ /DEBUG /COM1:1", systeme()._MAIN_CLE, 5, 0, "");
		else if (noyau().AVEC_debug_COM2)
			ccp().CpcdosCP_SHELL("SYS/ /DEBUG /COM2:1", systeme()._MAIN_CLE, 5, 0, "");
		else if (noyau().AVEC_debug_COM3)
			ccp().CpcdosCP_SHELL("SYS/ /DEBUG /COM3:1", systeme()._MAIN_CLE, 5, 0, "");
		else if (noyau().AVEC_debug_COM4)
			ccp().CpcdosCP_SHELL("SYS/ /DEBUG /COM4:1", systeme()._MAIN_CLE, 5, 0, "");

		{
			Chaine Valeurs;
			journal(selon_langue("[CPCDOS] Affectation des attributs de fichier & dossier [F,D,r,h,s,a,n] ... ", "[CPCDOS] File & directory attributes assignment [F,D,r,h,s,a,n] ..."), dbg().Couleur_Action, SUITE | OBLIGATOIRE);

			systeme().Attributs_IO_INSTANCE.attrib_ReadOnly = static_cast<int8_t>(arrondi(ccp().CCP_Lire_Variable("CPC_SYS.IO.ReadOnly", 5, systeme()._MAIN_CLE).valeur()));
			systeme().Attributs_IO_INSTANCE.attrib_Hidden = static_cast<int8_t>(arrondi(ccp().CCP_Lire_Variable("CPC_SYS.IO.Hidden", 5, systeme()._MAIN_CLE).valeur()));
			systeme().Attributs_IO_INSTANCE.attrib_System = static_cast<int8_t>(arrondi(ccp().CCP_Lire_Variable("CPC_SYS.IO.System", 5, systeme()._MAIN_CLE).valeur()));
			systeme().Attributs_IO_INSTANCE.attrib_Archive = static_cast<int8_t>(arrondi(ccp().CCP_Lire_Variable("CPC_SYS.IO.Archive", 5, systeme()._MAIN_CLE).valeur()));
			systeme().Attributs_IO_INSTANCE.attrib_Directory = static_cast<int8_t>(arrondi(ccp().CCP_Lire_Variable("CPC_SYS.IO.Directory", 5, systeme()._MAIN_CLE).valeur()));
			systeme().Attributs_IO_INSTANCE.attrib_Normal = static_cast<int8_t>(arrondi(ccp().CCP_Lire_Variable("CPC_SYS.IO.Normal", 5, systeme()._MAIN_CLE).valeur()));

			Valeurs = texte("r:0x", Chaine::hexa(static_cast<uint32_t>(systeme().Attributs_IO_INSTANCE.attrib_ReadOnly)), "," "h:0x", Chaine::hexa(static_cast<uint32_t>(systeme().Attributs_IO_INSTANCE.attrib_Hidden)), "," "s:0x", Chaine::hexa(static_cast<uint32_t>(systeme().Attributs_IO_INSTANCE.attrib_System)), "," "a:0x", Chaine::hexa(static_cast<uint32_t>(systeme().Attributs_IO_INSTANCE.attrib_Archive)), "," "D:0x", Chaine::hexa(static_cast<uint32_t>(systeme().Attributs_IO_INSTANCE.attrib_Directory)), "," "n:0x", Chaine::hexa(static_cast<uint32_t>(systeme().Attributs_IO_INSTANCE.attrib_Normal)));

			journal(texte("[", Valeurs, "] [OK]"), dbg().Couleur_VALIDATION, OBLIGATOIRE);
		}

		// Executer les commandes entre en argument du demarrage de Cpcdos
		{
			if (INDEX_CMD_Exec_ARG > 0)
			{
				journal(en_francais()
					? texte(" * Execution des '", INDEX_CMD_Exec_ARG, "' arguments d'entre CpcdosC+ ...")
					: texte(" * Executing '", INDEX_CMD_Exec_ARG, "' CpcdosC+ entry arguments..."), dbg().Couleur_SURBRILLE);

				int32_t BoucleCMD = 1;
				while (true)
				{
					Chaine CommandeCpcdosCP(CMD_Exec_ARG[BoucleCMD]);

					BoucleCMD++;
					if (CommandeCpcdosCP.longueur() > 2)	// Aucune commande font en dessous de 3 caracteres
					{

						ceder(100000);	// 100 ms entre chaque

						// On execute
						ccp().CpcdosCP_SHELL(Chaine(CommandeCpcdosCP), systeme()._MAIN_CLE, 5, 0, "");
					}
					else
					{
						// S'il n'y a plus de commandes, on quitte
						break;
					}

					// Si on depasse le tableau, on quitte
					if (BoucleCMD > 16)
						break;
				}
			}
		}
	}

	// Ici on considere que le kernel a demarre, on peut donc afficher les lignes correctement
	noyau().PAS_DE_LIGNES_BOOT = false;

	// Afficher l'invite de la console
	noyau().CONSOLE_INSTANCE.Modifie = true;

	// Verifier s'il y a 1 ou plus de processus en cours, sinon on stoppe le systeme
	while (cpinti::gestionnaire_tache::cpinti_get_nombre_processus() != 0)
		ceder(100000);	// 100 ms

	journal("", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE);	// Mes 10 ans
	journal(" - - - - - - - - - - - - - - ", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE);	// Mes 10 ans
	journal("", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE);	// Mes 10 ans

	journal(selon_langue("[Cpcdos] Aucun processus en cours. Arret du noyau...", "[Cpcdos] No process in execution. Stopping kernel..."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);

	ceder(500000);

	// Faire une methode pour arreter le noyau proprement
	journal(selon_langue("[Cpcdos] Fermeture des descripteurs de fichiers...!", "[Cpcdos] Closing file descriptor..."), dbg().Couleur_Action, DATE | OBLIGATOIRE);

	ceder(1000000);

	entrer_section_critique();
	journal("[Cpcdos] OK, BYE!", dbg().Couleur_VALIDATION, DATE | OBLIGATOIRE);
	ceder(1000000);

	return 0;
}

void* Thread_Updater(void*)
{
	void* resultat = nullptr;
	uint32_t compteur = 0;
	bool EN_VIE = true;

	bool Switch = false;

	{
		// ********* D E B U T  *********
		while (EN_VIE)
		{

			ceder(50000);	// 50 ms

			if (!Switch)
				Switch = true;
			else if (Switch)
			{
				// doevents(_PAUSE_CRT) ' Pause CRT CPinticore
				// doevents(100)
				// Mettre a jour la memoire restante
				// Checker le systeme d'eventuels corrections
				// '''''''''''CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_ckecker(CPCDOS_INSTANCE.get_id_kernel())
				Switch = false;

				// doevents(200)
				systeme().Update_memoire();
				compteur++;
				if (compteur > 2)
				{
					// Mettre a jour l'heure du systeme
					systeme().get_RTC();

					compteur = 0;
				}
			}
		}
		// ********* F I N  *********

	}

	resultat = nullptr;

	journal(selon_langue("[Cpcdos] ATTENTION, le thread 'Thread_Updater' s'est arrete ! Le systeme peut devenir instable.", "[Cpcdos] CAUTION, thread 'Thread_Updater' has been stopped! System can be instable."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);
	return resultat;
}

int32_t Thread_SYSTEM(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	int32_t resultat = 0;
	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;

	double TEMPS_ACTUEL = 0;
	int32_t TEMPS_ACTUEL_SEC = systeme().get_Secondes();
	int32_t TEMPS_PRECEDENT_SEC = TEMPS_ACTUEL_SEC;
	double TEMPS_PRECEDENT = chrono();

	while (EN_VIE)
	{
		// Liberer le CPU
		ceder(50000);	// 50 ms

		// Verifier l'etat du thread declare dans CPinti Core
		Etat_Thread = cpinti::gestionnaire_tache::cpinti_etat_thread(1, thread_struct.PROC_ID, thread_struct.THREAD_ID);
		if (Etat_Thread == noyau().__EN_ARRET)	// Arreter le thread
			EN_VIE = false;
		if (Etat_Thread == noyau().__EN_PAUSE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{
			{
				// ********* DEBUT CODE DU THREAD EN COURS D'EXECUTION *********

				TEMPS_ACTUEL = chrono();
				TEMPS_ACTUEL_SEC = systeme().get_Secondes();

				// 1 Seconde
				if (TEMPS_ACTUEL_SEC - TEMPS_PRECEDENT_SEC >= 1)
				{
					TEMPS_PRECEDENT_SEC = TEMPS_ACTUEL_SEC;
					if (noyau().TIMING_1SEC)
						noyau().TIMING_1SEC = false;
					else
						noyau().TIMING_1SEC = true;
				}

				// 500 millisecondes
				if (fabs(TEMPS_ACTUEL - TEMPS_PRECEDENT) >= 0.5)
				{
					TEMPS_PRECEDENT = TEMPS_ACTUEL;
					if (noyau().TIMING_500MS)
						noyau().TIMING_500MS = false;
					else
						noyau().TIMING_500MS = true;
				}

				// ********* DEBUT CODE DU THREAD EN COURS D'EXECUTION *********
			}
		}
	}

	resultat = 0;

	journal(selon_langue("[Cpcdos] ATTENTION, le thread 'Thread_SYSTEM' s'est arrete ! Le systeme peut devenir instable.", "[Cpcdos] CAUTION, thread 'Thread_SYSTEM' has been stopped! System can be instable."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);

	noyau().Fermer_thread(thread_struct.PROC_ID, thread_struct.THREAD_ID, false);
	return resultat;
}

void intro()
{
	// Cette procedure SUB permet d'afficher le logo cpcdos et reste en pause 1 seconde
	afficher("                                                         ");
	afficher("   _____              _____                ");
	afficher("  / ____|            |  __ \\               ");
	afficher(" | |     _ __   ___  | |  | | ___  ___     ");
	afficher(" | |    | '_ \\ / __| | |  | |/ _ \\/ __|    ");
	afficher(" | |____| |_) | (__  | |__| | (_) \\__ \\    ");
	afficher("  \\_____| .__/ \\___| |_____/ \\___/|___/    ");
	afficher("        | |                                ");
	afficher("        |_|                       ");
	afficher("                             ");
	afficher("    CPCDOS OSx                                    ");
	afficher("                       Cree pour concevoir des OS ");
	afficher("                            Created to develop OS ");
	afficher(" Version :                                        ");
	afficher(texte("  - Date        : ", _VERSION_DATEV));
	afficher(texte("  - Kernel base : OS", _VERSION_MAJEUR, " ", _VERSION_MINEUR, " ", _VERSION_ETAT));
	afficher(texte("  - CPinti core : ", _VERSION_CPINTI));
	afficher(texte("  - CpcdosC+    : ", _VERSION_CCP));
	afficher(texte("  - Console     : ", _VERSION_CONSOLE));
	afficher(texte("  - SCI & GUI   : ", _VERSION_SCI));

	pause_demarrage(1000);
}

extern "C" void cpc_CX_APM_MODE(uint32_t apm_mode)
{
	CX_APM_MODE = static_cast<uint8_t>(static_cast<int8_t>(apm_mode));
}

extern "C" void cpc_COLOR(int32_t police, int32_t fond)
{
	couleurs_texte(police, fond);
	afficher("");
}

extern "C" void cpc_SCREEN(int32_t resolution)
{
	if (ecran_pixels() != nullptr)
	{
		ecran_mode(0);
		ecran_mode(resolution);
	}

	// if CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE Then
	// if CPCDOS_INSTANCE.SYSTEME_INSTANCE.test_Resolution(800, 600, 16) = true Then
	// Screen 800, 600, 16
	// Dim image As Any Ptr ' = ImageCreate( 799, 599, RGB(0, 128, 255), 16)
	// Put (0, 0), image, Pset
	// image = CPCDOS_INSTANCE.SYSTEME_INSTANCE.charger_PNG("CRASH.PNG", 16, 0)
	// print "PNG OK " & varptr(image)
	// DEBUG("PNG OK " & varptr(image), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, "")
	// Put (0, 0), image, Alpha
	// print "PNG OK 2"
	// DEBUG("PNG OK 2 ", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, "")
	// ImageDestroy image
	// print "Destroy OK"
	// DEBUG("Destroy OK", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_AVERTISSEMENT, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, "")
	// End if
	// End if
}
