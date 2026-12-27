#include "noyau.h"

// Gestionnaire graphique

// Par Sebastien FAVIER
// Reecriture le 13/10/2016
// Mise a jour le 14/12/2017

// 27-01-2021	: AJOUT du support explorer + desktop
// 14-14-2017	: AJOUT du support multi-OS.
// 22-11-2017 	: AJOUT du support d'interaction evenementielle de la barre de progression
// 26-10-2017	: AJOUT du support d'interaction evenementielle du TexteBox
// 15-09-2017	: Correction des evenements mouseleave et mousemove
// 21-08-2017	: Ajout du systeme de suppression des objets + debug
// 06-07-2017	: Ajout des evenements MouseEnter MouseLeave MouseMove Click KeyPress
// 21-06-2017	: Adaptation de init_gui pour les modification des proprietes graphiques
// 23-05-2017	: Ajout du support du CLIC gauche et droit sur les imagesbox
// 19-05-2017	: Readaptation du PNG et le picturebox

int32_t _SCI_Cpcdos_OSx__::Initialiser_GUI__ImGUI(int32_t /*Arg1*/, const Chaine& RetourVAR_, double Cle)
{
	entrer_section_critique();

	int32_t Test_Resolution = 0;
	int32_t var_SCR_BIT = 0;
	uint32_t tmpOSID = 0;

	Chaine var_SCR_RES;

	RetourVAR = RetourVAR_;

	tmpOSID = noyau().get_id_OS(Cle);

	this->_CLE_ = Cle;

	// Definit le nouvel ID os depuis la CLE
	set_OSid(static_cast<int32_t>(tmpOSID));

	// Valider l'execution depuis ID os
	sci().GUI_Exec_os[static_cast<int32_t>(tmpOSID)] = true;

	if (en_francais())
		journal(texte("[GUI] Initialisation de la GUI [OS:", tmpOSID, " 0x", Chaine::hexa(Cle, 8), "]."), dbg().Couleur_Action, DATE | OBLIGATOIRE);
	else
		journal(texte("[GUI] GUI Initialisation [OS:", tmpOSID, " 0x", Chaine::hexa(Cle, 8), "]."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);

	// Recupere la resolution dans les variables utilisateurs
	var_SCR_RES = ccp().CCP_Lire_Variable("SCR_RES", 4, Cle).majuscules();
	var_SCR_BIT = arrondi(ccp().CCP_Lire_Variable("SCR_BIT", 4, Cle).valeur());

	journal(texte("[GUI] ", var_SCR_RES, " ", var_SCR_BIT, " bits"), dbg().Couleur_Action, OBLIGATOIRE);

	// Tester et initialiser la resolution d'ecran
	Test_Resolution = Initialiser_ECRAN(var_SCR_RES, var_SCR_BIT);

	sci().GUI_Mode = false;
	sci().GUI_Exec = false;

	journal(texte("[GUI] Return ", Test_Resolution), dbg().Couleur_OK, OBLIGATOIRE);

	if (Test_Resolution > 0)
	{
		ccp().CpcdosCP_SHELL("@#ImGUI__Thread cmd/ /thread[MAX] exe/ /Win32 tests/imgui.exe", Cle, 4, 0, "");
	}

	return Test_Resolution;
}

int32_t _SCI_Cpcdos_OSx__::Initialiser_GUI(int32_t /*Arg1*/, const Chaine& RetourVAR_, double Cle)
{
	// Cette fonction va permettre d'initialiser l'interface graphique
	// Declarer les variables

	entrer_section_critique();

	int32_t Test_Resolution = 0;
	int32_t var_SCR_BIT = 0;
	uint32_t tmpKernelID = 0;
	uint32_t tmpOSID = 0;
	uint32_t tmpTID = 0;
	uint32_t tmpPID = 0;
	uint32_t tmpUSERID = 0;

	Chaine var_SCR_RES;

	RetourVAR = RetourVAR_;

	tmpKernelID = noyau().get_id_kernel(Cle);
	tmpOSID = noyau().get_id_OS(Cle);
	tmpTID = noyau().get_id_TID(Cle);
	tmpPID = noyau().get_id_PID(Cle);
	tmpUSERID = noyau().get_id_Utilisateur(Cle);

	this->_CLE_ = Cle;

	// Definit le nouvel ID os depuis la CLE
	set_OSid(static_cast<int32_t>(tmpOSID));

	// Valider l'execution depuis ID os
	sci().GUI_Exec_os[static_cast<int32_t>(tmpOSID)] = true;

	if (en_francais())
		journal(texte("[GUI] Initialisation de la GUI [OS:", tmpOSID, " 0x", Chaine::hexa(Cle, 8), "]."), dbg().Couleur_Action, DATE | OBLIGATOIRE);
	else
		journal(texte("[GUI] GUI Initialisation [OS:", tmpOSID, " 0x", Chaine::hexa(Cle, 8), "]."), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);

	// Recupere la resolution dans les variables utilisateurs
	var_SCR_RES = ccp().CCP_Lire_Variable("SCR_RES", 4, Cle).majuscules();
	var_SCR_BIT = arrondi(ccp().CCP_Lire_Variable("SCR_BIT", 4, Cle).valeur());

	journal(texte("[GUI] ", var_SCR_RES, " ", var_SCR_BIT, " bits"), dbg().Couleur_Action, OBLIGATOIRE);

	// Tester et initialiser la resolution d'ecran
	Test_Resolution = Initialiser_ECRAN(var_SCR_RES, var_SCR_BIT);

	journal(texte("[GUI] Return ", Test_Resolution), dbg().Couleur_OK, OBLIGATOIRE);

	if (Test_Resolution > 0)
	{
		// Charger le fond d'ecran
		Chaine var_SCR_IMG = ccp().CCP_Lire_Variable("SCR_IMG", 3, Cle);
		charger_Fond(var_SCR_IMG, static_cast<int32_t>(tmpTID + 1024));

		charger_Curseurs_properties();

		charger_Curseurs(static_cast<int32_t>(tmpTID + 1024));

		sci().screen_collision_left = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.screen_collision_left", 3, Cle).valeur());
		sci().screen_collision_right = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.screen_collision_right", 3, Cle).valeur());
		sci().screen_collision_top = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.screen_collision_top", 3, Cle).valeur());
		sci().screen_collision_down = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.screen_collision_down", 3, Cle).valeur());

		// L'afficher sur l'ecran
		ecran_basculer(3, 2);
		ecran_basculer(3, 1);

		sortir_section_critique();

		// Creer un nouveau processus
		journal(" ", dbg().Couleur_SURBRILLE, OBLIGATOIRE, RetourVAR_.texte());

		journal(selon_langue("[GUI] Creation du Processus SCI ...", "[GUI] Creating SCI Process ..."), dbg().Couleur_Normal, DATE | OBLIGATOIRE, RetourVAR.texte());

		Local<_STRUCT_PROCESSUS_Cpcdos_OSx__> INSTANCE_STRUCT_PROCESS;

		// Remplir la structure
		INSTANCE_STRUCT_PROCESS.Nom = "SCI_PROCESSUS";	// Nom du processus
		INSTANCE_STRUCT_PROCESS.PROC_ID_PARENT = tmpPID;	// PID du processus parent (qui l'a cree)
		INSTANCE_STRUCT_PROCESS.THREAD_ID_PARENT = tmpTID;	// TID du thread parent (qui l'a cree)
		INSTANCE_STRUCT_PROCESS.OS_ID = tmpOSID;	// ID de l'OS
		INSTANCE_STRUCT_PROCESS.USER_ID = tmpUSERID;	// ID de l'user

		// Creer le processus
		sci().PID_SCI = noyau().Creer_processus(INSTANCE_STRUCT_PROCESS);

		{
			// 3 nouveaux threads

			// Thread blittage buffer video
			journal(en_francais()
				? texte("[GUI] Creation du thread 'THREAD_Screen_Video' dans le processus (PID:", sci().PID_SCI, ") ...")
				: texte("[GUI] Creating 'THREAD_Screen_Video' thread in process (PID:", sci().PID_SCI, ")..."), dbg().Couleur_Normal, DATE | OBLIGATOIRE, RetourVAR.texte());

			Local<_STRUCT_THREAD_Cpcdos_OSx__> INSTANCE_STRUCT_THREAD;

			// Remplir la structure
			INSTANCE_STRUCT_THREAD.Nom = "THREAD_Screen_Video";	// Nom du thread
			INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(THREAD_Screen_Video);	// Adresse memoire
			INSTANCE_STRUCT_THREAD.PROC_ID = PID_SCI;	// PID du processus parent
			INSTANCE_STRUCT_THREAD.OS_ID = tmpOSID;	// ID de l'OS
			INSTANCE_STRUCT_THREAD.USER_ID = tmpUSERID;	// ID de l'user
			INSTANCE_STRUCT_THREAD.KERNEL_ID = tmpKernelID;	// ID du kernel

			INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_MOYENNE;
			INSTANCE_STRUCT_THREAD.ARG_CP = nullptr;	// Argument pour CPinti Core

			INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_6 = nullptr;

			// Creer le thread
			sci().TID_SCI = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);

			// Thread interaction utilisateur et creations
			journal(en_francais()
				? texte("[GUI] Creation du thread 'THREAD_SCI' dans le processus (PID:", sci().PID_SCI, ") ...")
				: texte("[GUI] Creating 'THREAD_SCI' thread in process (PID:", sci().PID_SCI, ")..."), dbg().Couleur_Normal, DATE | OBLIGATOIRE, RetourVAR.texte());

			// Remplir la structure
			INSTANCE_STRUCT_THREAD.Nom = "THREAD_SCI";	// Nom du thread
			INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(THREAD__SCI);	// Adresse memoire
			INSTANCE_STRUCT_THREAD.PROC_ID = PID_SCI;	// PID du processus parent
			INSTANCE_STRUCT_THREAD.OS_ID = tmpOSID;	// ID de l'OS
			INSTANCE_STRUCT_THREAD.USER_ID = tmpUSERID;	// ID de l'user
			INSTANCE_STRUCT_THREAD.KERNEL_ID = tmpKernelID;	// ID du kernel

			INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_HAUTE;
			INSTANCE_STRUCT_THREAD.ARG_CP = nullptr;	// Argument pour CPinti Core
			INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_6 = nullptr;

			// Creer le thread
			sci().TID_SCI = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);

			// Thread d'actualisation des elements graphiques (Heure, FPS, CPU, RAM ...)
			journal(en_francais()
				? texte("[GUI] Creation du thread 'THREAD_RefreshGUI_Elements' dans le processus (PID:", sci().PID_SCI, ") ...")
				: texte("[GUI] Creating 'THREAD_RefreshGUI_Elements' thread in process (PID:", sci().PID_SCI, ")..."), dbg().Couleur_Normal, DATE | OBLIGATOIRE, RetourVAR.texte());

			// Remplir la structure
			INSTANCE_STRUCT_THREAD.Nom = "THREAD_RefreshGUI_Elements";	// Nom du thread
			INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(THREAD_RefreshGUI_Elements);	// Adresse memoire
			INSTANCE_STRUCT_THREAD.PROC_ID = PID_SCI;	// PID du processus parent
			INSTANCE_STRUCT_THREAD.OS_ID = tmpOSID;	// ID de l'OS
			INSTANCE_STRUCT_THREAD.USER_ID = tmpUSERID;	// ID de l'user
			INSTANCE_STRUCT_THREAD.KERNEL_ID = tmpKernelID;	// ID du kernel

			INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_HAUTE;
			INSTANCE_STRUCT_THREAD.ARG_CP = nullptr;	// Argument pour CPinti Core
			INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;
			INSTANCE_STRUCT_THREAD.ARG_6 = nullptr;

			// Creer le thread
			sci().TID_SCI = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
		}
		ecran_deverrouiller();

		// Actualiser tout
		ActualiserGUI(0, 0);
		return 1;
	}
	else
	{
		sortir_section_critique();
		return 0;
	}
}

void _SCI_Cpcdos_OSx__::IUG_Updater(int32_t Type_IUG, int32_t index, int32_t index_PID)
{
	// Cette fonction permet de mettre a jour les "objets" qui doivent etre reactualises

	ecran_verrouiller();

	if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[index_PID].Identification_Objet.OS_id)
	{
		if (!sci().INST_INIT_GUI.GUI__FENETRE[index_PID].PROP_TYPE.Ferme && !sci().INST_INIT_GUI.GUI__FENETRE[index_PID].PROP_TYPE.Reduit)
		{
			if (Type_IUG == sci().GUI_TYPE.Fenetre)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_Fenetre(index);	// Actualiser si focus
			}
			else if (Type_IUG == sci().GUI_TYPE.Bouton)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_Bouton(index, index_PID);	// Actualiser si focus
			}
			else if (Type_IUG == sci().GUI_TYPE.PictureBox)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_PictureBox(index, index_PID);	// Actualiser si focus
				else
				{
					// IF this.MULTI_PICTUREBOX = TRUE then
					// Creer_PictureBox(index, index_PID) 'Actualiser si focus
					// ActualiserGUI(1, this.INST_INIT_GUI.POSITION(1))
					// End if
				}
			}
			else if (Type_IUG == sci().GUI_TYPE.TextBlock)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_TextBlock(index, index_PID);	// Actualiser si focus
			}
			else if (Type_IUG == sci().GUI_TYPE.TextBox)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_TextBox(index, index_PID);	// Actualiser si focus
			}
			else if (Type_IUG == sci().GUI_TYPE.ProgressBar)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_ProgressBar(index, index_PID);	// Actualiser si focus
			}
			else if (Type_IUG == sci().GUI_TYPE.Explorer)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_Explorer(index, index_PID);	// Actualiser si focus
			}
			else if (Type_IUG == sci().GUI_TYPE.Listbox)
			{
				if (INST_INIT_GUI.POSITION[1] == index_PID)
					Creer_ListBox(index, index_PID);	// Actualiser si focus
			}
			else
			{
			}
			// fenetre visible ?
		}
	}

	ecran_deverrouiller();
}

int32_t _SCI_Cpcdos_OSx__::CPC__GUI_Init_obj(int32_t Type_De_GUI, CPCDOS_GUI_INIT__& _Proprietes, uint32_t Cle, bool /*Modification_GUI*/, int32_t _INDEX_MODIF_)
{
	int32_t resultat = 0;
	// Cette fonction permet de creer un objet proprement en identifiant le type de creation
	// Type_De_GUI :
	// .Fenetre
	// .PictureBox
	// .TextBlock
	// .TextBox

	// Renvoie le numero de PID

	int32_t _INDEX_ = 0;

	ecran_verrouiller();

	// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= FENETRE =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (Type_De_GUI == GUI_TYPE.Fenetre)
	{
		// Si le handle est superieur a 0, donc verifier si ce handle existe!
		if (_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle != 0)
		{
			if (_INDEX_MODIF_ == 0)
			{
				for (int32_t _BOUCLE_ = 1; _BOUCLE_ <= noyau()._MAX_GUI_FENETRE; _BOUCLE_++)
				{
					if (_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle == INST_INIT_GUI.GUI__FENETRE[_BOUCLE_].Identification_Objet.Handle)
					{
						// Obtenir l'emplacement memoire libre
						_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

						break;
					}
				}

				// Verifier si le PID parent a ete trouve
				if (_INDEX_ == 0)
				{
					journal(en_francais()
						? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle, " est introuvable!")
						: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());

					resultat = -1;
					ecran_deverrouiller();
					return resultat;
				}
			}
		}

		if (_INDEX_MODIF_ > 0)
		{
			_INDEX_ = _INDEX_MODIF_;

			// Recuperer l'ancien handle
			_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle = INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle;

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__FENETRE[_INDEX_] = _Proprietes.TEMP_GUI__FENETRE;
		}
		else
		{
			// *** PROCESSUS ***
			// Recuperer le PID (processus) parent qui heberge la fenetre
			_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.PID_PARENT = noyau().get_id_PID(Cle);

			// Recuperer le NOM de ce processus grace a son PID
			_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Proc_PARENT = noyau().get_Nom_Processus(_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.PID_PARENT);

			// *** THREAD ***
			// Recuperer le TID (thread) parent qui execute cette fenetre
			_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.TID_PARENT = noyau().get_id_TID(Cle);

			// Recuperer le PID du processus parent qui heberge la fenetre grace a son TID
			_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Thread_PARENT = noyau().get_Nom_Thread(_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.TID_PARENT);

			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Associer son numero de handle unique de la fenetre
			_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// SI c'est un taskbar
			if (_Proprietes.TEMP_GUI__FENETRE.PROP_TYPE.TaskBar > 0)
				sci().TaskBar_List_win = _INDEX_;

			// /!\ Transferer les proprietes temporaires dans les proprietes definitives /!
			INST_INIT_GUI.GUI__FENETRE[_INDEX_] = _Proprietes.TEMP_GUI__FENETRE;

			// Mettre la fenetre au premier plan
			Changer_PremierPlan_OrdreFenetrale(_INDEX_);
		}

		// Lui donner son index
		_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Index_ENFANT = _INDEX_;

		// Creer l'objet
		_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle = static_cast<uint32_t>(Creer_Fenetre(_INDEX_));

		resultat = static_cast<int32_t>(_Proprietes.TEMP_GUI__FENETRE.Identification_Objet.Handle);

		// Sil y a une taskbar
		if (sci().TaskBar_List_win > 0)
		{
			if (sci().TaskBar_List_win != _INDEX_)	// Et que c'est pas elle m�me
			{
				// On actualise le contenu de la taskbar
				ActualiserGUI(1, sci().TaskBar_List_win);
			}
		}
	}
	else if (Type_De_GUI == GUI_TYPE.Bouton)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= Bouton  =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;
		// Verifier si le processus (PID) existe!
		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__BOUTON[_INDEX_] = _Proprietes.TEMP_GUI__BOUTON;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__BOUTON[_INDEX_] = _Proprietes.TEMP_GUI__BOUTON;
		}

		// Creer l'objet
		_Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Handle = static_cast<uint32_t>(Creer_Bouton(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(_Proprietes.TEMP_GUI__BOUTON.Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.PictureBox)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= PICTURE BOX =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;

		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_] = _Proprietes.TEMP_GUI__PICTUREBOX;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Index_ENFANT = _INDEX_;

			// INFO DU 05/09
			// A REVOIR !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			// Verifier s'il a besoin d'un thread pour actualiser son contenu
			if (_Proprietes.TEMP_GUI__PICTUREBOX.IUG_UPDATER > 0)
			{
				// DEBUG("**** ID:" & _Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)

				// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_TYPE	(_Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID) = CPCDOS_INSTANCE.SCI_INSTANCE.GUI_TYPE.PictureBox
				// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_PID	(_Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID) = _INDEX_Fenetre_
				// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_Index	(_Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID) = _INDEX_

				// DEBUG("TYPE:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_TYPE	(_Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID) & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// DEBUG("PID:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_PID	(_Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID) & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)
				// DEBUG("IND:" & CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_Index	(_Proprietes.TEMP_GUI__PICTUREBOX.IMG_ID) & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_Normal, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, this.RetourVAR)

				if (debogage())
					journal(en_francais()
						? texte("[CpcdosC+] Creation du thread du PictureBox [" "_CPCDOS_THREAD_PICTUREBOX~", _Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle, "] ...")
						: texte("[CpcdosC+] Creating PictureBox thread [" "_CPCDOS_THREAD_PICTUREBOX~", _Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle, "] ..."), dbg().Couleur_Normal, DATE, RetourVAR.texte());

				if (ccp().CCP_Lire_Variable("CPC_GUI.PICTUREBOX.MULTI_THREAD.NO_FOCUS", 3, Cle).valeur() == 1)
					sci().MULTI_PICTUREBOX = true;
				else
					sci().MULTI_PICTUREBOX = false;

				{
					Local<_STRUCT_THREAD_Cpcdos_OSx__> INSTANCE_STRUCT_THREAD;

					// Remplir la structure
					INSTANCE_STRUCT_THREAD.Nom = texte("_CPCDOS_THREAD_PICTUREBOX~", _Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Proc_PARENT);
					INSTANCE_STRUCT_THREAD.Fonction = reinterpret_cast<void*>(THREAD_IUG_PICTUREBOX);	// Adresse memoire de la fonction
					INSTANCE_STRUCT_THREAD.PROC_ID = INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.PID_PARENT;	// PID uint
					INSTANCE_STRUCT_THREAD.OS_ID = noyau().get_id_OS();	// ID de l'OS
					INSTANCE_STRUCT_THREAD.USER_ID = noyau().get_id_Utilisateur(Cle);	// ID de l'user
					INSTANCE_STRUCT_THREAD.KERNEL_ID = noyau().get_id_kernel(Cle);	// ID du kernel

					INSTANCE_STRUCT_THREAD.THREAD_ID = INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.TID_PARENT;	// TID
					INSTANCE_STRUCT_THREAD.handle = INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle;	// Handle
					INSTANCE_STRUCT_THREAD.Priorite = _PRIORITE_THRD_TRES_FAIBLE;
					INSTANCE_STRUCT_THREAD.ARG_CP = nullptr;	// Argument pour CPinti Core
					INSTANCE_STRUCT_THREAD.ARG_1 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_2 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_3 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_4 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_5 = nullptr;
					INSTANCE_STRUCT_THREAD.ARG_6 = nullptr;

					// Creer le thread
					_Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle = noyau().Creer_thread(INSTANCE_STRUCT_THREAD);
				}

				if (debogage())
					journal(selon_langue("[CpcdosC+] Demande creation thread PictureBox envoye!", "[CpcdosC+] PictureBox thread creation, in creating!"), dbg().Couleur_Normal, DATE, RetourVAR.texte());
			}
			else
			{
				// doevents(500000)
				// Associer son handle a celui du processus parent
				_Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());
			}

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_] = _Proprietes.TEMP_GUI__PICTUREBOX;
		}

		// Creer l'objet
		_Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle = static_cast<uint32_t>(Creer_PictureBox(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(_Proprietes.TEMP_GUI__PICTUREBOX.Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.TextBlock)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= TEXT BLOCK =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;

		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_] = _Proprietes.TEMP_GUI__TEXTBLOCK;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_] = _Proprietes.TEMP_GUI__TEXTBLOCK;
		}

		// Creer l'objet
		_Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle = static_cast<uint32_t>(Creer_TextBlock(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(_Proprietes.TEMP_GUI__TEXTBLOCK.Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.TextBox)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= TEXT BOX =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;

		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__TEXTBOX.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__TEXTBOX.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__TEXTBOX.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__TEXTBOX[_INDEX_] = _Proprietes.TEMP_GUI__TEXTBOX;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__TEXTBOX.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__TEXTBOX.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__TEXTBOX[_INDEX_] = _Proprietes.TEMP_GUI__TEXTBOX;
		}

		// Creer l'objet
		INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Handle = static_cast<uint32_t>(Creer_TextBox(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.ProgressBar)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= Progress Bar =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;

		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_] = _Proprietes.TEMP_GUI__PROGRESSBAR;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__PROGRESSBAR.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__PROGRESSBAR.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_] = _Proprietes.TEMP_GUI__PROGRESSBAR;
		}

		// Creer l'objet
		INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Handle = static_cast<uint32_t>(Creer_ProgressBar(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.Checkbox)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= Progress Bar =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;

		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__CHECKBOX.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__CHECKBOX.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__CHECKBOX.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__CHECKBOX[_INDEX_] = _Proprietes.TEMP_GUI__CHECKBOX;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__CHECKBOX.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__CHECKBOX.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__CHECKBOX[_INDEX_] = _Proprietes.TEMP_GUI__CHECKBOX;
		}

		// Creer l'objet
		INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.Handle = static_cast<uint32_t>(Creer_CheckBox(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.Explorer)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= Explorer  =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;
		// Verifier si le processus (PID) existe!
		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__EXPLORER[_INDEX_] = _Proprietes.TEMP_GUI__EXPLORER;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__EXPLORER[_INDEX_] = _Proprietes.TEMP_GUI__EXPLORER;
		}

		// Creer l'objet
		_Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Handle = static_cast<uint32_t>(Creer_Explorer(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(_Proprietes.TEMP_GUI__EXPLORER.Identification_Objet.Handle);
	}
	else if (Type_De_GUI == GUI_TYPE.Listbox)
	{
		// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= Listbox  =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

		int32_t _INDEX_Fenetre_ = 0;
		// Verifier si le processus (PID) existe!
		for (_INDEX_Fenetre_ = 1; _INDEX_Fenetre_ <= noyau()._MAX_GUI_FENETRE; _INDEX_Fenetre_++)
		{
			if (_Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_Fenetre_].Identification_Objet.Handle)
			{
				if (_INDEX_MODIF_ == 0)
				{
					// Obtenir l'emplacement memoire libre
					_INDEX_ = get_Emplacement_Libre(Type_De_GUI);
				}
				else
					_INDEX_ = _INDEX_MODIF_;

				break;
			}
		}

		// Verifier si le PID a ete trouve
		if (_INDEX_ == 0)
		{
			journal(en_francais()
				? texte("[GUI] Le handle fenetre parent ", _Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Handle, " est introuvable!")
				: texte("[GUI] Parent window handle ", _Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Handle, " is missing !"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE, RetourVAR.texte());
			resultat = -1;
			ecran_deverrouiller();
			return resultat;
		}

		if (_INDEX_MODIF_ > 0)
		{
			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__LISTBOX[_INDEX_] = _Proprietes.TEMP_GUI__LISTBOX;
		}
		else
		{
			// Obtenir l'emplacement memoire libre
			_INDEX_ = get_Emplacement_Libre(Type_De_GUI);

			// Lui donner son numero d'index
			_Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Index_ENFANT = _INDEX_;

			// Associer son handle a celui du processus parent
			_Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Handle = static_cast<uint32_t>(noyau().Generer_Handle());

			// Transferer les proprietes temporaires dans les proprietes definitives
			INST_INIT_GUI.GUI__LISTBOX[_INDEX_] = _Proprietes.TEMP_GUI__LISTBOX;
		}

		// Creer l'objet
		_Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Handle = static_cast<uint32_t>(Creer_ListBox(_INDEX_, _INDEX_Fenetre_));

		// Transferer le handle
		resultat = static_cast<int32_t>(_Proprietes.TEMP_GUI__LISTBOX.Identification_Objet.Handle);
	}

	ecran_deverrouiller();
	return resultat;
}

int32_t _SCI_Cpcdos_OSx__::CPC__GUI_SUPPRIMER_bitmaps_fenetre(int32_t _INDEX_FENETRE_, bool clean_memory, bool reset_id, bool /*objets*/)
{
	// permet de supprimer tous les bitmaps d'une fenetre

	int32_t compteur = 0;
	if (debogage())
		journal(en_francais()
			? texte("[IUG] Suppression des bitmaps de la fenetre '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom, "' (Handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Handle, " PID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.PID_PARENT, ") ...")
			: texte("[GUI] Deleting window bitmaps '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom, "' (Handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Handle, " PID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.PID_PARENT, ") ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

	// Suppression des bitmaps de la fenetre
	if (clean_memory)
	{
		// compteur += CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Supprimer_BITMAP_byhandle(this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).Identification_Objet.Handle)

		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Supprimer_BITMAP(this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_CLOSE_IMG_ID)
		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Supprimer_BITMAP(this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_CLOSE_ORG_IMG_ID)
		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Supprimer_BITMAP(this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).ICONE_IMG_ID)
		// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Supprimer_BITMAP(this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).ICONE_ORG_IMG_ID)
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE_IMG_ID);
	}

	// remise a zero des ID
	if (reset_id)
	{
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_CLOSE_IMG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_CLOSE_ORG_IMG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_SIZEUP_IMG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_SIZEDOWN_IMG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_SIZEDOWN_IMG_ORG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_REDUCT_IMG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).BT_REDUCT_IMG_ORG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).ICONE_IMG_ID = 0
		// this.INST_INIT_GUI.GUI__FENETRE(_INDEX_FENETRE_).ICONE_ORG_IMG_ID = 0
		INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE_IMG_ID = 0;
	}

	return compteur;
}

int32_t _SCI_Cpcdos_OSx__::CPC__GUI_SUPPRIMER_fenetre(int32_t _INDEX_FENETRE_)
{
	int32_t resultat = 0;
	// Evenement WindowClosing
	Chaine Fichier_Event;
	Chaine Fenetre_Nom;
	double Fenetre_CLE = 0;

	if (!INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement.vide())
	{
		Fichier_Event = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement;
		Fenetre_Nom = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom;
		Fenetre_CLE = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_;
		ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_Event, ":=##/F:", Fenetre_Nom, ".WindowClosing()"), Fenetre_CLE, 2, 0, "");
	}

	ecran_verrouiller();

	if (debogage())
		journal(en_francais()
			? texte("[IUG] Suppression de la fenetre '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom, "' (Handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Handle, " PID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.PID_PARENT, ") par une action utilisateur ...")
			: texte("[GUI] Deleting window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom, "' (Handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Handle, " PID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.PID_PARENT, ") by user action ..."), dbg().Couleur_Action, DATE, RetourVAR.texte());

	// Supprimer l'objet concerne
	resultat = sci().CPC__GUI_SUPPRIMER_obj(GUI_TYPE.Fenetre, _INDEX_FENETRE_);

	// Si l'interface graphique est executee
	if (sci().GUI_Mode)
	{
		if (debogage())
			journal(selon_langue("[IUG]  Actualisation graphique ", "[GUI] Graphic actualisation"), dbg().Couleur_Action, DATE, RetourVAR.texte());

		// Et actualiser l'interface graphique
		sci().ActualiserGUI(0, 0);
	}

	ecran_deverrouiller();

	// Evenement WindowClosed
	if (!Fichier_Event.vide())
		ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_Event, ":=##/F:", Fenetre_Nom, ".WindowClosed()"), Fenetre_CLE, 2, 0, "");
	return resultat;
}

int32_t _SCI_Cpcdos_OSx__::CPC__GUI_SUPPRIMER_obj(int32_t Type_De_GUI, int32_t _INDEX_)
{
	int32_t resultat = 0;
	// Cette fonction permet de supprimer un objet graphique/Proprietes de la memoire
	// supprimer aussi de l'ordre fenetrale

	if (Type_De_GUI == GUI_TYPE.Fenetre)
	{
		if (INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Nom.vide())
			return resultat;
		if (debogage())
		{
			if (en_francais())
			{
				journal(texte("[SCI] Suppression de la fenetre '", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Nom, "' handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle, " CleID:'", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet._CLE_, "' associe au processus '", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.TID_PARENT, " handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle_PARENT, ") ... "), dbg().Couleur_Action, DATE, RetourVAR.texte());
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS > 0)
					journal(texte("[SCI] Suppression de(s) ", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS, " objets instancies(s)..."), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}
			else
			{
				journal(texte("[SCI] Deleting window '", INST_INIT_GUI.GUI__FENETRE[_INDEX_].TITRE, "' handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle, " CleID:'", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet._CLE_, "' associe au processus '", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.TID_PARENT, " handle:", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle_PARENT, ") ... "), dbg().Couleur_Action, DATE, RetourVAR.texte());
				if (INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS > 0)
					journal(texte("[SCI] Deleting ", INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS, " instancied objects..."), dbg().Couleur_Action, DATE, RetourVAR.texte());
			}

			// Si c'etait une fenetre prioritaire, on la delete
			if (sci().priority_window == _INDEX_)
				sci().priority_window = 0;

			// On s'assure qu'elle ne reviendra pas!
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].PROP_TYPE.IsPriority = false;

			// Suppression des bitmaps
			systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_IMG_ID);
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_IMG_ID = 0;
			systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_ORG_IMG_ID);
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_ORG_IMG_ID = 0;

			systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_IMG_ID);
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_IMG_ID = 0;
			systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_ORG_IMG_ID);
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_ORG_IMG_ID = 0;

			systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].TITRE_IMG_ID);
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].TITRE_IMG_ID = 0;
		}

		if (INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS > 0)
		{
			for (int32_t Boucle = 1; Boucle <= noyau()._MAX_GUI___OBJS; Boucle++)
			{
				if (INST_INIT_GUI.GUI__BOUTON[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.Bouton, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__PICTUREBOX[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.PictureBox, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__TEXTBLOCK[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.TextBlock, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__TEXTBOX[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.TextBox, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__PROGRESSBAR[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.ProgressBar, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__CHECKBOX[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.Checkbox, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__EXPLORER[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.Explorer, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
				if (INST_INIT_GUI.GUI__LISTBOX[Boucle].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle)
				{
					CPC__GUI_SUPPRIMER_obj(GUI_TYPE.Listbox, Boucle);

					// Desincrementer le nombre d'objets present dans la fenetre parent
					INST_INIT_GUI.GUI__FENETRE[_INDEX_].Nombre_OBJETS--;
				}
			}
		}

		for (int32_t index_free = 1; index_free <= noyau()._MAX_GUI___OBJS; index_free++)
			INST_INIT_GUI.GUI__FENETRE[_INDEX_].Ordre_OBJETS[index_free].vider();

		int32_t PID_Fenetre = static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.PID_PARENT);
		int32_t Handle_Fenetre = static_cast<int32_t>(INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle_PARENT);
		double CLE_Fenetre = INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet._CLE_;
		Chaine NomFenetre(INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Nom);
		Chaine PROC_Fenetre(INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Proc_PARENT);

		// Vider toutes les proprietes de la fenetre
		INST_INIT_GUI.GUI__FENETRE[_INDEX_] = NULL_GUI__FENETRE;

		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression de la fenetre '", NomFenetre, "' CleID:", CLE_Fenetre, " associe au processus '", PROC_Fenetre, "' (PID:", PID_Fenetre, " handle:", Handle_Fenetre, ") [OK]")
				: texte("[SCI] Deleting window '", NomFenetre, "' KeyID:", CLE_Fenetre, " associed to the process '", PROC_Fenetre, "' (PID:", PID_Fenetre, " handle:", Handle_Fenetre, ") [OK]"), dbg().Couleur_OK, DATE, RetourVAR.texte());

		// Elements a actualiser
		// IF CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.GUI__FENETRE(_INDEX_).IUG_UPDATER > 0 Then
		// CPCDOS_INSTANCE.SCI_INSTANCE.INST_INIT_GUI.RefreshGUI_Elements_FENETRE -= 1
		// End if

		// Suppression des bitmaps
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_IMG_ID);
		INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_ORG_IMG_ID);
		INST_INIT_GUI.GUI__FENETRE[_INDEX_].BT_CLOSE_ORG_IMG_ID = 0;

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_IMG_ID);
		INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_ORG_IMG_ID);
		INST_INIT_GUI.GUI__FENETRE[_INDEX_].ICONE_ORG_IMG_ID = 0;

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__FENETRE[_INDEX_].TITRE_IMG_ID);
		INST_INIT_GUI.GUI__FENETRE[_INDEX_].TITRE_IMG_ID = 0;
	}
	else if (Type_De_GUI == GUI_TYPE.Bouton)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression du bouton '", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Fenetre_PARENT, "' (PID:", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting button '", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Fenetre_PARENT, "' (PID:", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__BOUTON[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_BOUTON--;

		// Supprimer les anciennes images!
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_ID);
		INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_ORG_ID);
		INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_ORG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_SURVOLE_ID);
		INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_SURVOLE_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_SURVOLE_ORG_ID);
		INST_INIT_GUI.GUI__BOUTON[_INDEX_].IMG_SURVOLE_ORG_ID = 0;

		// Vider toutes les proprietes du bouton
		INST_INIT_GUI.GUI__BOUTON[_INDEX_] = NULL_GUI__BOUTON;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.PictureBox)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression de l'imagebox '", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting picturebox '", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_PICTUREBOX--;

		// Suppression des bitmaps
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].IMG_ID);
		INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].IMG_ORG_ID);
		INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].IMG_ORG_ID = 0;

		// Vider toutes les proprietes du picturebox
		INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_] = NULL_GUI__PICTUREBOX;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.TextBlock)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression du textebloc '", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting textblock '", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a rafraichir
		if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBLOCK--;

		// Vider toutes les proprietes du textblock
		INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_] = NULL_GUI__TEXTBLOCK;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.TextBox)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression du textebox '", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting textbox '", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_TEXTBOX--;

		// Suppression des bitmaps
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].IMG_ID);
		INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].IMG_ORG_ID);
		INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].IMG_ORG_ID = 0;

		// Vider toutes les proprietes du textbox
		INST_INIT_GUI.GUI__TEXTBOX[_INDEX_] = NULL_GUI__TEXTBOX;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.ProgressBar)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression de la barre de progression '", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting progress bar '", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_PROGRESSBAR--;

		// Suppression des bitmaps
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IMG_ID);
		INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IMG_prog_ID);
		INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IMG_prog_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IMG_ORG_ID);
		INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].IMG_ORG_ID = 0;

		// Vider toutes les proprietes de la PROGRESSBAR
		INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_] = NULL_GUI__PROGRESSBAR;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.Checkbox)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression du CheckBox '", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting checkbox '", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Proc_PARENT, "' (PID:", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_CHECKBOX--;

		// Suppression des bitmaps
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IMG_ID);
		INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IMG_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IMG_fond_ID);
		INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IMG_fond_ID = 0;
		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IMG_ORG_ID);
		INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].IMG_ORG_ID = 0;

		// Vider toutes les proprietes de la PROGRESSBAR
		INST_INIT_GUI.GUI__CHECKBOX[_INDEX_] = NULL_GUI__CHECKBOX;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.Explorer)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression du explorer '", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Fenetre_PARENT, "' (PID:", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting explorer '", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Fenetre_PARENT, "' (PID:", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_EXPLORER--;

		// Supprimer les anciennes images!
		if (INST_INIT_GUI.GUI__EXPLORER[_INDEX_].NB_ICONE > 0)
		{
			// Delete les icones 1 par 1
			for (int32_t ico_index = 0; ico_index <= INST_INIT_GUI.GUI__EXPLORER[_INDEX_].NB_ICONE - 1; ico_index++)
			{
				systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_ICONE_ID[ico_index]);
				INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_ICONE_ID[ico_index] = 0;
			}
		}

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_BUFFER_ID);
		INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_BUFFER_ID = 0;

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_SELECTEUR_ID);
		INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_SELECTEUR_ID = 0;

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_SCROLL_ID);
		INST_INIT_GUI.GUI__EXPLORER[_INDEX_].IMG_SCROLL_ID = 0;

		// Vider toutes les proprietes du bouton
		INST_INIT_GUI.GUI__EXPLORER[_INDEX_] = NULL_GUI__EXPLORER;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}
	else if (Type_De_GUI == GUI_TYPE.Listbox)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SCI] Suppression du listbox '", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Nom, "' CleID:'", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet._CLE_, "' associe a la fenetre '", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Fenetre_PARENT, "' (PID:", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.TID_PARENT, ") ... ")
				: texte("[SCI] Deleting listbox '", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Nom, "' KeyID:'", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet._CLE_, "' associed to the window'", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Fenetre_PARENT, "' (PID:", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.PID_PARENT, " TID:", INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.TID_PARENT, ") ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR.texte());

		// Elements a actualiser
		if (sci().INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IUG_UPDATER > 0)
			sci().INST_INIT_GUI.RefreshGUI_Elements_LISTBOX--;

		// Supprimer les anciennes images!
		if (INST_INIT_GUI.GUI__LISTBOX[_INDEX_].NB_ICONE > 0)
		{
			// Delete les icones 1 par 1
			for (int32_t ico_index = 0; ico_index <= INST_INIT_GUI.GUI__LISTBOX[_INDEX_].NB_ICONE - 1; ico_index++)
			{
				systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_ICONE_ID[ico_index]);
				INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_ICONE_ID[ico_index] = 0;
			}
		}

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_BUFFER_ID);
		INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_BUFFER_ID = 0;

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_SELECTEUR_ID);
		INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_SELECTEUR_ID = 0;

		systeme().Memoire_MAP.Supprimer_BITMAP(INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_SCROLL_ID);
		INST_INIT_GUI.GUI__LISTBOX[_INDEX_].IMG_SCROLL_ID = 0;

		// Vider toutes les proprietes du bouton
		INST_INIT_GUI.GUI__LISTBOX[_INDEX_] = NULL_GUI__LISTBOX;

		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR.texte());
	}

	return 1;
}

int32_t _SCI_Cpcdos_OSx__::get_Emplacement_Libre(int32_t Type_De_GUI)
{
	// Cette fonction permet d'obtenir un emplacement memoire de type 'index'
	// afin de creer un objet

	if (Type_De_GUI == GUI_TYPE.Fenetre)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_FENETRE; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__FENETRE[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.Bouton)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_BOUTON; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__BOUTON[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.PictureBox)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_PICTUREBOX; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__PICTUREBOX[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.TextBlock)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_TEXTBLOCK; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__TEXTBLOCK[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.TextBox)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_TEXTBOX; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__TEXTBOX[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.ProgressBar)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_PROGRESSBAR; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__PROGRESSBAR[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.Checkbox)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_PROGRESSBAR; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__CHECKBOX[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.Explorer)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_EXPLORER; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__EXPLORER[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}
	else if (Type_De_GUI == GUI_TYPE.Listbox)
	{
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_LISTBOX; _INDEX_++)
		{
			// Si aucun nom de processus est specifie alors l'emplacement est libre
			if (INST_INIT_GUI.GUI__LISTBOX[_INDEX_].Identification_Objet.Handle == 0)
				return _INDEX_;
		}
	}

	return 0;
}

int32_t _SCI_Cpcdos_OSx__::get_NombreOSenCours()
{
	// Cette fonction permet de connaitre le nombre d'OS en cours

	return NombreOSEnCours;
}

void _SCI_Cpcdos_OSx__::set_NombreOSenCours(int32_t Nombre)
{
	// Cette fonction permet de connaitre le nombre d'OS en cours

	NombreOSEnCours = Nombre;
}

double _SCI_Cpcdos_OSx__::get_CLE()
{
	// Cette fonction permet de connaitre le nombre d'OS en cours

	return _CLE_;
}

void _SCI_Cpcdos_OSx__::set_CLE(double Nombre)
{
	// Cette fonction permet de connaitre le nombre d'OS en cours

	int32_t tmpOSID = 0;

	_CLE_ = Nombre;

	// Recuperer le ID de l'OS depus le noyau
	tmpOSID = static_cast<int32_t>(noyau().get_id_OS(Nombre));
	set_OSid(tmpOSID);
}

int32_t _SCI_Cpcdos_OSx__::get_OSid()
{
	// Cette fonction permet de connaitre le nombre d'OS en cours

	return OS_id;
}

void _SCI_Cpcdos_OSx__::set_OSid(int32_t Num_ID)
{
	// Cette fonction permet de connaitre le nombre d'OS en cours

	OS_id = Num_ID;
}

int32_t _SCI_Cpcdos_OSx__::Interaction_SOURIS_FENETRE(int32_t Pos_X, int32_t Pos_Y, int32_t Type_Clic)
{
	// Cette fonction permet de savoir sur quelle fenetre l'utilisateur a clique
	// Renvoie le PID

	// Ce qui permet de savoir si on peut executer un ev si la souris est hors de la fenetre
	bool EV_HorsFenetre = false;

	bool Evenement_Sur_Objet = false;
	int32_t _INDEX_FENETRE_ = 0;
	int32_t NoDeplacer = 0;
	double _CLE_OBJ_ = 0;
	Chaine Evenement_A_Executer;
	Chaine Nom_Objet;
	Chaine Fichier_evenement;

	for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_FENETRE; _INDEX_++)
	{
		_INDEX_FENETRE_ = INST_INIT_GUI.POSITION[_INDEX_];

		// Sil y a fenetre prioritaire dans l'OS alors se fixer dessus
		if (sci().priority_window > 0)
		{
			if (sci().get_OSid() == INST_INIT_GUI.GUI__FENETRE[sci().priority_window].Identification_Objet.OS_id)
			{
				if (!INST_INIT_GUI.GUI__FENETRE[sci().priority_window].Identification_Objet.Nom.vide())
				{
					INST_INIT_GUI.GUI__FENETRE[sci().priority_window].PROP_TYPE.Reduit = false;
					_INDEX_FENETRE_ = sci().priority_window;
				}
				else
					sci().priority_window = 0;
			}
			else
				sci().priority_window = 0;
		}

		if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Reduit)
			continue;

		if (sci().get_OSid() == INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.OS_id)
		{
			// Sil y a une fenetre prioritaire. NE PLUS interagir avec les autres elements du bureau

			// Si la position de la souris est superieur au bord gauche ET inferieur au bord droit (Relatif a l'odre fenetrale)
			if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X && Pos_X < INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X)
			{
				// Si la position de la souris est superieur au bord haut ET inferieur au bord bas (Relatif a l'odre fenetrale)
				if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE && Pos_Y < INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_Y)
				{
					// L'utiliateur a clique dans la fenetre!

					if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 4)) != 0)
					{
						// if ClicElementTaskBar = false Then
						if (_INDEX_FENETRE_ != sci().DESKTOPMODE_Index_Fenetre)
						{
							// Mettre cette fenetre au premier plan seulement en cas de clic :)
							if (Fenetre_FOCUS(0) != _INDEX_FENETRE_)
							{
								Fenetre_FOCUS(_INDEX_FENETRE_);
								NoDeplacer = 1;
							}
							else
								NoDeplacer = 0;
						}
						// End if

						bool ClicElementTaskBar = false;
						if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.TaskBar > 0)
						{
							if (!sci().TaskBar_clic)
							{
								sci().TaskBar_clic = true;
								// On parourt tous les elements de la barre des taches jusqu'a tomber sur celui ou la souris se trouve.
								for (int32_t indexage = 0; indexage <= _MAX_Taskbar_Elements; indexage++)
								{
									// S'il clique dans l'espace X
									if (Pos_X > sci().TaskBar_px[indexage] && Pos_X < sci().TaskBar_px[indexage] + sci().TaskBar_sx[indexage])
									{
										// Puis dans l'espace Y
										if (Pos_Y > sci().TaskBar_py[indexage] && Pos_Y < sci().TaskBar_py[indexage] + sci().TaskBar_sy[indexage])
										{
											// L'utilisateur a clique dans un element de la taskbar!

											ClicElementTaskBar = true;

											if (INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].PROP_TYPE.Reduit)
											{
												journal(en_francais()
													? texte("[SCI] Restauration de la fenetre (", sci().TaskBar_index_Position[indexage], ") '", INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].TITRE, "' depuis la barre des taches.")
													: texte("[SCI] Window restauration (", sci().TaskBar_index_Position[indexage], ") '", INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].TITRE, "' from the taskbar. "), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

												// Si elle etait pas focus, hop on la restaure!
												INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].PROP_TYPE.Reduit = false;
												Fenetre_FOCUS(sci().TaskBar_index_Position[indexage]);

												ActualiserGUI(0, 0);
											}
											else if (INST_INIT_GUI.POSITION[2] == sci().TaskBar_index_Position[indexage])
											{
												journal(en_francais()
													? texte("[SCI] Reduction de la fenetre (", sci().TaskBar_index_Position[indexage], ") '", INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].TITRE, "' dans la barre des taches.")
													: texte("[SCI] Window minimization (", sci().TaskBar_index_Position[indexage], ") '", INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].TITRE, "' to the taskbar. "), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

												// Si la fenetre est deja FOCUS et pas reduite
												// Hop on reduit la fenetre dans la barre des taches
												INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].PROP_TYPE.Reduit = true;
												ActualiserGUI(0, 0);
											}
											else
											{
												journal(en_francais()
													? texte("[SCI] Focus de la fenetre (", sci().TaskBar_index_Position[indexage], ") '", INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].TITRE, "' dans la barre des taches.")
													: texte("[SCI] Window focus (", sci().TaskBar_index_Position[indexage], ") '", INST_INIT_GUI.GUI__FENETRE[sci().TaskBar_index_Position[indexage]].TITRE, "' to the taskbar. "), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

												// Focuser la fenetre
												Fenetre_FOCUS(sci().TaskBar_index_Position[indexage]);
												ActualiserGUI(0, 0);
											}

											break;
										}
									}
								}
							}
							if (ClicElementTaskBar)
								return 1;
						}

						if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.TYPE_OBJ <= 3)
						{
							if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fermable)
							{
								// ==== On ferme la fenetre par le bouton X ====

								if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_POS == 3)	// Droite
								{
									// X
									if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X) && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X)
									{
										// Y
										if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X)
										{
											// On supprime la fenetre
											sci().CPC__GUI_SUPPRIMER_fenetre(_INDEX_FENETRE_);
											NoDeplacer = 1;
											CLIC_PRESS_TITLE = true;
											return 1;
										}
									}
								}
								else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_POS == 2)	// Centre
								{
									// X
									if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 - static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X)
									{
										// Y
										if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X)
										{
											// On supprime la fenetre
											sci().CPC__GUI_SUPPRIMER_fenetre(_INDEX_FENETRE_);
											NoDeplacer = 1;
											CLIC_PRESS_TITLE = true;
											return 1;
										}
									}
								}
								else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_POS == 1)	// Gauche
								{
									// X
									if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X)
									{
										// Y
										if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_CLOSE_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_CLOSE_X)
										{
											// On supprime la fenetre
											sci().CPC__GUI_SUPPRIMER_fenetre(_INDEX_FENETRE_);
											NoDeplacer = 1;
											CLIC_PRESS_TITLE = true;
											return 1;
										}
									}
								}
							}

							if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Sizeable)
							{
								if (!INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.SizeUP)
								{
									// ==== On agrandit la fenetre par le bouton du milieu ====

									if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_POS == 3)	// Droite
									{
										// X
										if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X) && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X)
										{
											// Y
											if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X)
											{
												// on agrandit la fenetre!
												Sizing_window_button(true, _INDEX_FENETRE_);
												NoDeplacer = 1;
												CLIC_PRESS_TITLE = true;
												return 1;
											}
										}
									}
									else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_POS == 2)	// Centre
									{
										// X
										if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 - static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X)
										{
											// Y
											if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X)
											{
												// on agrandit la fenetre!
												Sizing_window_button(true, _INDEX_FENETRE_);
												NoDeplacer = 1;
												CLIC_PRESS_TITLE = true;
												return 1;
											}
										}
									}
									else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_POS == 1)	// Gauche
									{
										// X
										if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X)
										{
											// Y
											if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEUP_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEUP_X)
											{
												// on agrandit la fenetre!
												Sizing_window_button(true, _INDEX_FENETRE_);
												NoDeplacer = 1;
												CLIC_PRESS_TITLE = true;
												return 1;
											}
										}
									}
								}
								else
								{
									// ==== On retrecit la fenetre par le bouton du milieu ====

									if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_POS == 3)	// Droite
									{
										// X
										if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X) && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X)
										{
											// Y
											if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X)
											{
												// on retrecit la fenetre!
												Sizing_window_button(false, _INDEX_FENETRE_);
												NoDeplacer = 1;
												CLIC_PRESS_TITLE = true;
												return 1;
											}
										}
									}
									else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_POS == 2)	// Centre
									{
										// X
										if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 - static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X)
										{
											// Y
											if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X)
											{
												// on retrecit la fenetre!
												Sizing_window_button(false, _INDEX_FENETRE_);
												NoDeplacer = 1;
												CLIC_PRESS_TITLE = true;
												return 1;
											}
										}
									}
									else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_POS == 1)	// Gauche
									{
										// X
										if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X)
										{
											// Y
											if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_SIZEDOWN_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_SIZEDOWN_X)
											{
												// on retrecit la fenetre!
												Sizing_window_button(false, _INDEX_FENETRE_);
												NoDeplacer = 1;
												CLIC_PRESS_TITLE = true;
												return 1;
											}
										}
									}
								}
								// if sizeable
							}

							if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Reductable)
							{
								// ==== On reduit la fenetre ====
								if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_POS == 3)	// Droite
								{
									// X
									if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X) && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X)
									{
										// Y
										if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X)
										{
											// on reduit la fenetre!
											if (debogage())
												journal(en_francais()
													? texte("[SCI] Reduction de la fenetre (", _INDEX_FENETRE_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE, "' depuis bouton reduction, dans la barre des taches.")
													: texte("[SCI] Window minimization (", _INDEX_FENETRE_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE, "' from minimize button, to the taskbar."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
											// Si la fenetre est deja FOCUS et pas reduite
											// Hop on reduit la fenetre dans la barre des taches
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Reduit = true;
											ActualiserGUI(0, 0);
											NoDeplacer = 1;
											CLIC_PRESS_TITLE = true;
											return 1;
										}
									}
								}
								else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_POS == 2)	// Centre
								{
									// X
									if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 - static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X) / 2 + static_cast<double>(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X) / 2 + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X)
									{
										// Y
										if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X)
										{
											// on reduit la fenetre!
											if (debogage())
												journal(en_francais()
													? texte("[SCI] Reduction de la fenetre (", _INDEX_FENETRE_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE, "' depuis bouton reduction, dans la barre des taches.")
													: texte("[SCI] Window minimization (", _INDEX_FENETRE_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE, "' from minimize button, to the taskbar."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
											// Si la fenetre est deja FOCUS et pas reduite
											// Hop on reduit la fenetre dans la barre des taches
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Reduit = true;
											ActualiserGUI(0, 0);
											NoDeplacer = 1;
											CLIC_PRESS_TITLE = true;
											return 1;
										}
									}
								}
								else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_POS == 1)	// Gauche
								{
									// X
									if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X && Pos_X <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X)
									{
										// Y
										if (Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_BT_REDUCT_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_BT_REDUCT_X)
										{
											// on reduit la fenetre!
											if (debogage())
												journal(en_francais()
													? texte("[SCI] Reduction de la fenetre (", _INDEX_FENETRE_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE, "' depuis bouton reduction, dans la barre des taches.")
													: texte("[SCI] Window minimization (", _INDEX_FENETRE_, ") '", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].TITRE, "' from minimize button, to the taskbar."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
											// Si la fenetre est deja FOCUS et pas reduite
											// Hop on reduit la fenetre dans la barre des taches
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Reduit = true;
											ActualiserGUI(0, 0);
											NoDeplacer = 1;
											CLIC_PRESS_TITLE = true;
											return 1;
										}
									}
								}
								// if reductable
							}
							// Si l'objet est de type 0, 1, 2, 3
						}
					}
					else
						sci().TaskBar_clic = false;

					if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Sizeable_ANGL)
					{
						// L'utilisateur reste appuye sur la zone de resize
						if (Pos_X >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X - systeme().CURSEUR_Resize_zone_X && Pos_X < INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_X)
						{
							if (Pos_Y > INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_Y - systeme().CURSEUR_Resize_zone_Y && Pos_Y < INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y + INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_Y)
							{
								int32_t Souris_X = 0;
								int32_t Souris_Y = 0;
								int32_t Scroll_Weel = 0;
								int32_t TypeClic = 0;
								int32_t Clip = 0;

								INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Sizeable_ANGL_display = true;

								// Si l'utilisateur a encore le bouton presse = deplacement
								systeme().cpc_GetMouse(Souris_X, Souris_Y, Scroll_Weel, TypeClic, Clip);

								if (TypeClic == 1)	// Clic gauche
								{
									ecran_verrouiller();
									entrer_section_critique();

									INST_INIT_GUI.REDIMENTIONNEMENT = _INDEX_FENETRE_;

									// Retrecir la fenetre si agrandie
									if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.SizeUP)
									{
										// Sizing_window_button(false, this.INST_INIT_GUI.DEPLACEMENT)

										// Fenetre_FOCUS(this.INST_INIT_GUI.DEPLACEMENT)
									}

									// this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.REDIMENTIONNEMENT).Siz_X = this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.REDIMENTIONNEMENT).Pos_X - Souris_X
									// this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.REDIMENTIONNEMENT).Siz_Y = Souris_Y + this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.REDIMENTIONNEMENT).Pos_Y

									// Actualiser l'affichage derriere la fentre puis capturer dans un buffer
									ActualiserGUI(2, INST_INIT_GUI.REDIMENTIONNEMENT);

									sortir_section_critique();
									ecran_deverrouiller();

									ecran_basculer(1, 2);
								}
								else
								{
									// this.INST_INIT_GUI.RELATIF_X = this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.DEPLACEMENT).POS_X + this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.DEPLACEMENT).SIZ_X
									// this.INST_INIT_GUI.RELATIF_Y = this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.DEPLACEMENT).POS_Y + this.INST_INIT_GUI.GUI__FENETRE(this.INST_INIT_GUI.DEPLACEMENT).SIZ_Y

									// Flip 3, 1
									// ActualiserGUI(0, 0)
									INST_INIT_GUI.REDIMENTIONNEMENT = 0;
									INST_INIT_GUI.RELATIF_X = 0;
									INST_INIT_GUI.RELATIF_Y = 0;
								}

								break;
							}
						}
					}

					// Clic barre de titre
					if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.TYPE_OBJ <= 3 && INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Deplacable == -1 && NoDeplacer == 0 && Pos_Y >= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y - INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].SIZ_TITRE && Pos_Y <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y)
					{
						int32_t Souris_X = 0;
						int32_t Souris_Y = 0;
						int32_t Scroll_Weel = 0;
						int32_t TypeClic = 0;
						int32_t Clip = 0;

						// doevents(0)

						// Si l'utilisateur a encore le bouton presse = deplacement
						systeme().cpc_GetMouse(Souris_X, Souris_Y, Scroll_Weel, TypeClic, Clip);

						ecran_verrouiller();
						entrer_section_critique();

						if (TypeClic == 1)	// Clic gauche
						{
							INST_INIT_GUI.DEPLACEMENT = _INDEX_FENETRE_;

							// Retrecir la fenetre si agrandie
							if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].PROP_TYPE.SizeUP)
							{
								Sizing_window_button(false, INST_INIT_GUI.DEPLACEMENT);
								INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].POS_X = arrondi(Souris_X - static_cast<double>(INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].SIZ_X) / 2);
								INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].POS_Y = arrondi(Souris_Y - static_cast<double>(INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].SIZ_TITRE) / 2);
								Fenetre_FOCUS(INST_INIT_GUI.DEPLACEMENT);
							}

							// Actualiser l'affichage derriere la fentre puis capturer dans un buffer
							ActualiserGUI(2, INST_INIT_GUI.DEPLACEMENT);

							ecran_basculer(1, 2);

							INST_INIT_GUI.RELATIF_X = Souris_X - INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].POS_X;
							INST_INIT_GUI.RELATIF_Y = Souris_Y - INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].POS_Y;
						}
						else if (TypeClic == 2)
						{
							if (debogage())
								journal(texte("[SCI] Right clic on title bar on ", INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

							// Creer menu contextuel
							sci().creer_ContextMenu(Souris_X - 1, Souris_Y - 1, INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.OBJ_context_menu);

							sortir_section_critique();
							ecran_deverrouiller();

							CLIC_PRESS_TITLE = true;

							return 1;
						}
						else
						{
							// Flip 3, 1
							// ActualiserGUI(0, 0)
							INST_INIT_GUI.DEPLACEMENT = 0;
							INST_INIT_GUI.RELATIF_X = 0;
							INST_INIT_GUI.RELATIF_Y = 0;
						}

						sortir_section_critique();
						ecran_deverrouiller();

						// CORRECTION BUG 25-JAN-2020 :
						// Fenetre arriere plan qui passait au dessus de la fenetre focus lors du clic
						// sur la barre de titre
						break;
					}
					else
					{
						// Clic DANS la fenetre

						// Voir si la souris qui a clique se trouve dans un objet.
						// la recherche s'effectue dans l'ordre de creation des objets,
						// du plus recent au plus vieux, et selon le nombre d'objets present.

						_CLE_OBJ_ = 0;
						Nom_Objet.vider();
						Fichier_evenement.vider();
						Evenement_Sur_Objet = false;

						// ** E V E N E M E N T S  O B J E T   G R A P H I Q U E S **
						int32_t _INDEX__ORDRE_OBJET = 0;

						if (CLIC_PRESS_TITLE)
							return 1;

						for (int32_t _IN_ORDR_OBJ_ = 0; _IN_ORDR_OBJ_ <= INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Nombre_OBJETS; _IN_ORDR_OBJ_++)
						{
							_INDEX__ORDRE_OBJET = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Nombre_OBJETS - _IN_ORDR_OBJ_;

							// *** Correctif crash trouve par Guillaume 21 JUIN 2019 (Ligne 1296 'Chercher le numero d'index') ***
							if (_INDEX__ORDRE_OBJET < 1 || _INDEX__ORDRE_OBJET > INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Nombre_OBJETS)
								break;

							// Chercher le numero d'index
							if (!INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Ordre_OBJETS[_INDEX__ORDRE_OBJET].vide())
							{
								Chaine NomOrdreObjet(INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Ordre_OBJETS[_INDEX__ORDRE_OBJET]);

								Chaine The_Objet = NomOrdreObjet.milieu(1, NomOrdreObjet.cherche(":") - 1);
								int32_t The_Objet_index = arrondi(NomOrdreObjet.milieu(NomOrdreObjet.cherche(":") + 1).valeur());

								if (debogage())
									journal(texte("[SCI] Search GUI element ", The_Objet, "(", The_Objet_index, ") Type_Clic:", Type_Clic, "."), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());

								// locate 1, 1
								// Color RGB(255,255,255), RGB(0, 0, 0)

								// ** B O U T O N      B O U T O N ** ----------------------------------------------------

								if (The_Objet == "BOUTON")
								{
									Fichier_evenement = INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__BOUTON[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__BOUTON[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__BOUTON[The_Objet_index].POS_X, INST_INIT_GUI.GUI__BOUTON[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__BOUTON[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__BOUTON[The_Objet_index].SIZ_Y))
										{
											Chaine Retour_STR;

											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un bouton
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.Bouton;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												// Actualiser graphiquement le bouton pour l'effet de "pression"
												Creer_Bouton(The_Objet_index, _INDEX_FENETRE_);

												if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.EV_Click)
												{
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression = false;

													// Actualiser graphiquement le bouton pour l'effet de "pression"
													Creer_Bouton(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (!INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (!INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Survole)
													{
														if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.EV_MouseEnter)
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
															{
																if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																{
																	// Black LIST EVENT !
																	sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																	if (debogage())
																		journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																}
															}
														}

														// L'objet est en cours de survole
														INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Survole = true;

														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.Bouton;
														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

														// Actualiser graphiquement le bouton pour l'effet de "pression"
														Creer_Bouton(The_Objet_index, _INDEX_FENETRE_);

														// On quitte cette boucle
														break;
													}
												}

												// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

												if (!INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
													{
														if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.EV_MouseMove)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}

													// L'objet est en cours de survole
													INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Survole = true;

													// On quitte cette boucle
													break;
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le bouton pour l'effet de "pression"
											Creer_Bouton(The_Objet_index, _INDEX_FENETRE_);

											if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__BOUTON[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}

											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// Actualiser graphiquement le bouton pour l'effet de "pression"
											Creer_Bouton(The_Objet_index, _INDEX_FENETRE_);

											// On quitte cette boucle
											break;
										}
									}
								}
								else if (The_Objet == "PICTUREBOX")
								{
									// ** P I C T U R E B O X    P I C T U R E B O X ** ----------------------------------------------------

									// Ajouter MOUSE_ENTER --> Lors ce que la souris ENTRE dans l'objet
									// Ajouter quand on relache le bouton du clic
									// Ajouter quand on entre en restant CLIQU�
									// Ajouter quand sort en restant CLIQU�
									// Ajouter quand on est dedans et le bouton relach�

									Fichier_evenement = INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].POS_X, INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].SIZ_Y))
										{
											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un picturebox
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.PictureBox;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.EV_Click)
												{
													// Si l'utilisateur clique avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Pression = false;

													// Actualiser graphiquement le bouton pour l'effet de "pression"
													Creer_PictureBox(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (!INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Survole)
												{
													if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.EV_MouseEnter)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}

													// L'objet est en cours de survole
													INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Survole = true;

													INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.PictureBox;
													INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

													// On quitte cette boucle
													// exit for
													continue;
												}

												// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

												if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.EV_MouseMove)
												{
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												// L'objet est en cours de survole
												INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Survole = true;

												// On quitte cette boucle
												// exit for
												continue;
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le bouton pour l'effet de "pression"
											Creer_PictureBox(The_Objet_index, _INDEX_FENETRE_);
											if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__PICTUREBOX[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												// Si la souris de l'utilisateur sort de l'objet (MouseLeave)

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}

											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// On quitte cette boucle
											break;
										}
									}
								}
								else if (The_Objet == "TEXTBLOCK")
								{
									// **  T E X T E B L O C     T E X T E B L O C   ** ----------------------------------------------------

									Fichier_evenement = INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].POS_X, INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].SIZ_Y))
										{
											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un picturebox
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.TextBlock;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												// Actualiser graphiquement le bouton pour l'effet de "pression"
												Creer_TextBlock(The_Objet_index, _INDEX_FENETRE_);

												if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.EV_Click)
												{
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression = false;

													// Actualiser graphiquement le bouton pour l'effet de "pression"
													Creer_TextBlock(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (!INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (!INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Survole)
													{
														if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.EV_MouseEnter)
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
															{
																if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																{
																	// Black LIST EVENT !
																	sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																	if (debogage())
																		journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																}
															}
														}

														// L'objet est en cours de survole
														INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Survole = true;

														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.TextBlock;
														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

														// On quitte cette boucle
														break;
													}
												}

												// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

												if (!INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.EV_MouseMove)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}

													// L'objet est en cours de survole
													INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Survole = true;

													// On quitte cette boucle
													break;
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le bouton pour l'effet de "pression"
											Creer_TextBlock(The_Objet_index, _INDEX_FENETRE_);

											if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__TEXTBLOCK[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// On quitte cette boucle
											break;
										}
									}
								}
								else if (The_Objet == "TEXTBOX")
								{
									// **  T E X T E B O X     T E X T E B O X   ** ----------------------------------------------------

									Fichier_evenement = INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Fichier_evenement;

									// Infos du picturebox concerne
									_CLE_OBJ_ = INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].Identification_Objet._CLE_;
									Nom_Objet = INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].Identification_Objet.Nom;

									if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].POS_X, INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].SIZ_Y))
									{
										// Pour pas que la fenetre soit aussi comprise
										Evenement_Sur_Objet = true;

										// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

										if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
										{
											// On indique qu'on FOCUS un Textbox
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.TextBox;

											// Avec son index
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

											// Nouveau clic (bouton vient d'etre appuye) : reinitialiser la selection
											if ((Type_Clic & 1) != 0)
											{
												if (!INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression)
												{
													sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].Sel_Ancre = -1;
													sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].Sel_Debut = -1;
													sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].Sel_Fin = -1;
												}
											}

											INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression = true;

											INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

											if ((Type_Clic & 1) != 0)
											{
												// Donner position X et Y de la souris pour estimer la position du curseur d'edition du textebox
												sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pos_User_New = true;
												sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Move_Keyb = false;
												sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pos_User_Mouse_X = Pos_X;
												sci().INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pos_User_Mouse_Y = Pos_Y;

												// Actualiser graphiquement le textebox pour l'effet de ""
												Creer_TextBox(The_Objet_index, _INDEX_FENETRE_);
											}

											// CORRECTION 03/12/2019 : Cette ligne est ici sinon textebox Freez� car pas fichier events
											if (!Fichier_evenement.vide())
											{
												if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.EV_Click)
												{
													// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}
											}

											if ((Type_Clic & 2) != 0)
											{
												// Creer menu contextuel
												sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.OBJ_context_menu);

												return 1;
											}

											// On quitte cette boucle
											break;
										}
										else
										{
											// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

											if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression)
											{
												INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression = false;

												// Actualiser graphiquement le bouton pour l'effet de "pression"
												Creer_TextBox(The_Objet_index, _INDEX_FENETRE_);

												// CORRECTION 03/12/2019 : Cette ligne est ici sinon textebox Freez� car pas fichier events
												if (!Fichier_evenement.vide())
												{
													if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}
											}

											// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

											if (!INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
											{
												if (!INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Survole)
												{
													// CORRECTION 03/12/2019 : Cette ligne est ici sinon textebox Freez� car pas fichier events
													if (!Fichier_evenement.vide())
													{
														if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.EV_MouseEnter)
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
															{
																if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																{
																	// Black LIST EVENT !
																	sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																	if (debogage())
																		journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																}
															}
														}
													}

													// L'objet est en cours de survole
													INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Survole = true;

													INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.TextBox;
													INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

													// On quitte cette boucle
													break;
												}
											}

											// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

											if (!INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
											{
												// CORRECTION 03/12/2019 : Cette ligne est ici sinon textebox Freez� car pas fichier events
												if (!Fichier_evenement.vide())
												{
													if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.EV_MouseMove)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// L'objet est en cours de survole
												INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Survole = true;

												// On quitte cette boucle
												break;
											}
										}
									}

									// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

									if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression)
									{
										INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Pression = false;

										// Actualiser graphiquement le bouton pour l'effet de "pression"
										Creer_TextBox(The_Objet_index, _INDEX_FENETRE_);

										// CORRECTION 03/12/2019 : Cette ligne est ici sinon textebox Freez� car pas fichier events
										if (!Fichier_evenement.vide())
										{
											if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}
									}

									// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

									if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Survole)
									{
										INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.Survole = false;

										// CORRECTION 03/12/2019 : Cette ligne est ici sinon textebox Freez� car pas fichier events
										if (!Fichier_evenement.vide())
										{
											if (INST_INIT_GUI.GUI__TEXTBOX[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												// Si la souris de l'utilisateur sort de l'objet (MouseLeave)

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}
										// Efface toutes traces
										INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
										INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

										// On quitte cette boucle
										break;
									}
								}
								else if (The_Objet == "PROGRESSBAR")
								{
									// **   B A R R E   P R O G R E S S I O N   ** ----------------------------------------------------

									Fichier_evenement = INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].POS_X, INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].SIZ_Y))
										{
											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un PROGRESSBAR
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.ProgressBar;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												// Actualiser graphiquement le textebox pour l'effet de ""
												Creer_ProgressBar(The_Objet_index, _INDEX_FENETRE_);

												if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.EV_Click)
												{
													// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression = false;

													// Actualiser graphiquement le bouton pour l'effet de "pression"
													Creer_ProgressBar(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (!INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (!INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Survole)
													{
														if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.EV_MouseEnter)
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
															{
																if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																{
																	// Black LIST EVENT !
																	sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																	if (debogage())
																		journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																}
															}
														}

														// L'objet est en cours de survole
														INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Survole = true;

														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.ProgressBar;
														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

														// On quitte cette boucle
														break;
													}
												}

												// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

												if (!INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.EV_MouseMove)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}

													// L'objet est en cours de survole
													INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Survole = true;

													// On quitte cette boucle
													break;
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le bouton pour l'effet de "pression"
											Creer_ProgressBar(The_Objet_index, _INDEX_FENETRE_);

											if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__PROGRESSBAR[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												// Si la souris de l'utilisateur sort de l'objet (MouseLeave)

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// On quitte cette boucle
											break;
										}
									}
								}
								else if (The_Objet == "CHECKBOX")
								{
									// **   C H E C K B O X    C H E C K B O X   ** ----------------------------------------------------

									Fichier_evenement = INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].POS_X, INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].SIZ_Y))
										{
											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un checkbox
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.Checkbox;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												// Actualiser graphiquement le checkbox pour l'effet de ""
												Creer_CheckBox(The_Objet_index, _INDEX_FENETRE_);

												if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.EV_Click)
												{
													// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression = false;

													if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].VALEUR > 0)
														INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].VALEUR = 0;
													else
														INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].VALEUR = 1;

													// Actualiser graphiquement le checkbox pour l'effet de "pression"
													Creer_CheckBox(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (!INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (!INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Survole)
													{
														if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.EV_MouseEnter)
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
															{
																if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																{
																	// Black LIST EVENT !
																	sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																	if (debogage())
																		journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																}
															}
														}

														// L'objet est en cours de survole
														INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Survole = true;

														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.Checkbox;
														INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

														// Actualiser graphiquement le checkbox pour l'effet de "pression"
														Creer_CheckBox(The_Objet_index, _INDEX_FENETRE_);

														// On quitte cette boucle
														break;
													}
												}

												// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

												if (!INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
												{
													if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.EV_MouseMove)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}

													// L'objet est en cours de survole
													INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Survole = true;

													// On quitte cette boucle
													break;
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le bouton pour l'effet de "pression"
											Creer_CheckBox(The_Objet_index, _INDEX_FENETRE_);

											if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__CHECKBOX[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// Actualiser graphiquement le checkbox pour l'effet de "pression"
											Creer_CheckBox(The_Objet_index, _INDEX_FENETRE_);

											// On quitte cette boucle
											break;
										}
									}
								}
								else if (The_Objet == "EXPLORER")
								{
									// ** E X P L O R E U R    E X P L O R E R ** ----------------------------------------------------

									Fichier_evenement = INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].POS_X, INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].SIZ_Y))
										{
											Chaine Retour_STR;

											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un explorer
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.Explorer;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												// Actualiser graphiquement l'explorer pour l'effet de "pression"
												// if this.INST_INIT_GUI.GUI__EXPLORER(The_Objet_index).PROP_TYPE.DESKTOPMODE = false Then
												// Actualiser graphiquement le bouton pour l'effet de "survole"
												INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].obj_doevent_press++;

												if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].obj_doevent_press > 5)
												{
													INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].obj_doevent_press = 0;
													Creer_Explorer(The_Objet_index, _INDEX_FENETRE_);
												}
												// End if

												if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.EV_Click)
												{
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression = false;

													// Actualiser graphiquement le bouton pour l'effet de "pression"
													Creer_Explorer(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (sci().Fenetre_FOCUS(0) == _INDEX_FENETRE_)
												{
													if (!INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
													{
														if (!INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Survole)
														{
															if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.EV_MouseEnter)
															{
																if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
																{
																	if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																	{
																		// Black LIST EVENT !
																		sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																		if (debogage())
																			journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																	}
																}
															}

															// L'objet est en cours de survole
															INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Survole = true;

															INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.Explorer;
															INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

															if (!INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.DESKTOPMODE)
															{
																// Actualiser graphiquement le bouton pour l'effet de "survole"
																Creer_Explorer(The_Objet_index, _INDEX_FENETRE_);
															}

															// On quitte cette boucle
															break;
														}
													}

													// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

													if (!INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
													{
														if (false)	// Desactiver l'event mousemove de
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
															{
																if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.EV_MouseMove)
																{
																	if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																	{
																		// Black LIST EVENT !
																		sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																		if (debogage())
																			journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																	}
																}
															}
														}

														// L'objet est en cours de survole
														INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Survole = true;

														// Actualiser graphiquement le explorer pour l'effet de "pression"
														if (!INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.DESKTOPMODE)
														{
															// Actualiser graphiquement le bouton pour l'effet de "survole"

															INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].obj_doevent_survole++;

															if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].obj_doevent_survole > 4)
															{
																INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].obj_doevent_survole = 0;
																Creer_Explorer(The_Objet_index, _INDEX_FENETRE_);
															}
														}

														// On quitte cette boucle
														break;
													}
													// IF FOCUS
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le explorer pour l'effet de "pression"
											Creer_Explorer(The_Objet_index, _INDEX_FENETRE_);

											if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}

											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// Actualiser graphiquement le explorer pour l'effet de "pression"
											if (!INST_INIT_GUI.GUI__EXPLORER[The_Objet_index].PROP_TYPE.DESKTOPMODE)
											{
												// Actualiser graphiquement le bouton pour l'effet de "survole"
												Creer_Explorer(The_Objet_index, _INDEX_FENETRE_);
											}

											// On quitte cette boucle
											break;
										}
									}
								}
								else if (The_Objet == "LISTBOX")
								{
									// ** L I S T B O X          L I S T B O X ** ----------------------------------------------------

									Fichier_evenement = INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Fichier_evenement;

									if (!Fichier_evenement.vide())
									{
										// Infos du picturebox concerne
										_CLE_OBJ_ = INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].Identification_Objet._CLE_;
										Nom_Objet = INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].Identification_Objet.Nom;

										if (Interaction_TOUCHE(Pos_X, Pos_Y, _INDEX_FENETRE_, INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].POS_X, INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].POS_Y, INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].SIZ_X, INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].SIZ_Y))
										{
											Chaine Retour_STR;

											// Pour pas que la fenetre soit aussi comprise
											Evenement_Sur_Objet = true;

											// *** EVENEMENT : Si l'utilisateur clique dans l'objet graphique avec sa souris (CLICK) ***

											if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
											{
												// On indique qu'on FOCUS un Listbox
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.Listbox;

												// Avec son index
												INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = The_Objet_index;

												INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression = true;

												INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression_Bouton = Type_Clic;

												// Actualiser graphiquement le listbox pour l'effet de "pression"
												// if this.INST_INIT_GUI.GUI__LISTBOX(The_Objet_index).PROP_TYPE.DESKTOPMODE = false Then
												// Actualiser graphiquement le bouton pour l'effet de "survole"
												Creer_ListBox(The_Objet_index, _INDEX_FENETRE_);
												// End if

												int32_t SELECTIONNE_index = INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].SELECTIONNE_index;
												Chaine SELECTIONNE_str(INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].SELECTIONNE_str);

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Selected(2)")) <= 0)
												{
													// Si l'utilisateur selectionne (bouton enfonce) un element
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Selected(", SELECTIONNE_str, ",", SELECTIONNE_index, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Selected(2);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Selected(2)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.EV_Click)
												{
													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click(1)")) <= 0)
													{
														// Si l'utilisateur clique (bouton enfonce) avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click(1);");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}

													if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Click()")) <= 0)
													{
														if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Click()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
														{
															// Black LIST EVENT !
															sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Click();");
															if (debogage())
																journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Click()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
														}
													}
												}

												if ((Type_Clic & 2) != 0)
												{
													// Creer menu contextuel
													sci().creer_ContextMenu(Pos_X - 1, Pos_Y - 1, INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.OBJ_context_menu);

													return 1;
												}

												// On quitte cette boucle
												break;
											}
											else
											{
												// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

												if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression)
												{
													INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression = false;

													// Actualiser graphiquement le bouton pour l'effet de "pression"
													Creer_ListBox(The_Objet_index, _INDEX_FENETRE_);

													if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
													{
														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
														{
															// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression_Bouton, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}

														if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
														{
															if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
															{
																// Black LIST EVENT !
																sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
																if (debogage())
																	journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
															}
														}
													}
												}

												// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans l'objet pour la premiere fois (MouseEnter) ***

												if (sci().Fenetre_FOCUS(0) == _INDEX_FENETRE_)
												{
													if (!INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
													{
														if (!INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Survole)
														{
															if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.EV_MouseEnter)
															{
																if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter()")) <= 0)
																{
																	if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseEnter()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																	{
																		// Black LIST EVENT !
																		sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseEnter();");
																		if (debogage())
																			journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseEnter()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																	}
																}
															}

															// L'objet est en cours de survole
															INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Survole = true;

															INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = GUI_TYPE.Listbox;
															INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = The_Objet_index;

															if (!INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.DESKTOPMODE)
															{
																// Actualiser graphiquement le bouton pour l'effet de "survole"
																Creer_ListBox(The_Objet_index, _INDEX_FENETRE_);
															}

															// On quitte cette boucle
															break;
														}
													}

													// *** EVENEMENT : Si l'utilisateur se deplace DANS le controle (MouseMove) ***

													if (!INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Fichier_evenement.vide())
													{
														if (false)	// Desactiver l'event mousemove de
														{
															if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove()")) <= 0)
															{
																if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.EV_MouseMove)
																{
																	if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseMove()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
																	{
																		// Black LIST EVENT !
																		sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseMove();");
																		if (debogage())
																			journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseMove()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
																	}
																}
															}
														}

														// L'objet est en cours de survole
														INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Survole = true;

														// Actualiser graphiquement le listbox pour l'effet de "pression"
														if (!INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.DESKTOPMODE)
														{
															// Actualiser graphiquement le bouton pour l'effet de "survole"
															Creer_ListBox(The_Objet_index, _INDEX_FENETRE_);
														}

														// On quitte cette boucle
														break;
													}
													// IF FOCUS
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur a finit de cliquer sur l'objet ***

										if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression)
										{
											INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Pression = false;

											// Actualiser graphiquement le listbox pour l'effet de "pression"
											Creer_ListBox(The_Objet_index, _INDEX_FENETRE_);

											if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.EV_MouseClick)
											{
												// Si l'utilisateur clique (bouton relache) avec nimporte quel bouton de la souris (MouseClick) ou (Click(Valeur))
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick(1);");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}

												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick()")) <= 0)
												{
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseClick()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseClick();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseClick()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}
										}

										// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus l'objet (MouseLeave) ***

										if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Survole)
										{
											INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.Survole = false;

											if (INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.EV_MouseLeave)
											{
												if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave()")) <= 0)
												{
													// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
													if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
													{
														// Black LIST EVENT !
														sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":MouseLeave();");
														if (debogage())
															journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":MouseLeave()"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
													}
												}
											}

											// Efface toutes traces
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;

											// Actualiser graphiquement le listbox pour l'effet de "pression"
											if (!INST_INIT_GUI.GUI__LISTBOX[The_Objet_index].PROP_TYPE.DESKTOPMODE)
											{
												// Actualiser graphiquement le bouton pour l'effet de "survole"
												Creer_ListBox(The_Objet_index, _INDEX_FENETRE_);
											}

											// On quitte cette boucle
											break;
										}
									}

									// Scope des differents objets
								}
							}

							// Next _INDEX__ORDRE_OBJET
						}

						// ** E V E N E M E N T S  F E N E T R E S  G R A P H I Q U E S ** ------------------------------

						// Si aucuns des objets a eu une interaction alors on va question la fenetre! ;-)
						if (!Evenement_Sur_Objet)
						{
							Fichier_evenement = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom;

								// *** EVENEMENT : Si l'utilisateur clique dans la fenetre avec sa souris (CLICK) ***

								if ((((Type_Clic & 1) | (Type_Clic & 2)) | (Type_Clic & 3)) != 0)
								{
									// On indique qu'on FOCUS un picturebox
									INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_TYPE = sci().GUI_TYPE.Fenetre;

									// Avec son index
									INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_FOCUS_INDEX = _INDEX_FENETRE_;

									Evenement_A_Executer = "Click";

									if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.EV_Click)
									{
										if (debogage())
											journal(en_francais()
												? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'.")
												: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

										// Si l'utilisateur clique avec nimporte quel bouton de la souris (Click) ou (Click(Valeur))
										ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "(", Type_Clic, ")"), _CLE_OBJ_, 2, 0, "");

										if (debogage())
										{
											if (en_francais())
											{
												journal(texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALEUR) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
												journal(texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
											}
											else
											{
												journal(texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "(VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
												journal(texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
											}
										}

										ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

										if (debogage())
											journal(en_francais()
												? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
												: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
									}
								}
								else
								{
									// *** EVENEMENT : Si l'utilisateur ENTRE la souris dans la fenetre pour la premiere fois (MouseEnter) ***

									if (!INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement.vide())
									{
										if (!INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole)
										{
											Evenement_A_Executer = "MouseEnter";

											if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.EV_MouseEnter)
											{
												if (debogage())
													journal(en_francais()
														? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
														: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

												ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

												if (debogage())
													journal(en_francais()
														? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
														: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
											}
											// L'objet est en cours de survole
											INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole = true;
										}
									}

									// *** EVENEMENT : Si l'utilisateur se deplace DANS la fenetre (MouseMove) ***

									if (!INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement.vide())
									{
										Evenement_A_Executer = "MouseMove";

										if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.EV_MouseMove)
										{
											if (debogage())
											{
												journal(en_francais()
													? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
													: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
											}

											ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

											if (debogage())
												journal(en_francais()
													? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
													: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
										}
										// L'objet est en cours de survole
										INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole = true;
									}
								}
							}
							// If Evenement_Sur_Objet = FALSE Then
						}

						// doevents(0)

						break;	// une fois qu'on a clique dedans, ca sert a rien de chercher plus loin

						// Clique a l'interieur de la fenetre (Hors de la barre de titre)
					}
				}
				else
					EV_HorsFenetre = true;
			}
			else
				EV_HorsFenetre = true;

			// *** EVENEMENT : Si l'utilisateur SORT/Ne survole des objets (MouseLeave) ***
			if (!Evenement_Sur_Objet)
			{
				int32_t OBJET_SURVOLE_INDEX__TMP = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX;
				if (OBJET_SURVOLE_INDEX__TMP > 0)
				{
					// Si le picturebox n'a pas eu sa souris qui a "leave" on force son execution evenementielle
					if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.Bouton)
					{
						if (INST_INIT_GUI.GUI__BOUTON[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__BOUTON[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__BOUTON[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__BOUTON[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__BOUTON[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__BOUTON[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.PictureBox)
					{
						// Si le bouton n'a pas eu sa souris qui a "leave" on force son execution evenementielle
						if (INST_INIT_GUI.GUI__PICTUREBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__PICTUREBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__PICTUREBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__PICTUREBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__PICTUREBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__PICTUREBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.TextBlock)
					{
						// Si le bouton n'a pas eu sa souris qui a "leave" on force son execution evenementielleI
						if (INST_INIT_GUI.GUI__TEXTBLOCK[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__TEXTBLOCK[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__TEXTBLOCK[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__TEXTBLOCK[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__TEXTBLOCK[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__TEXTBLOCK[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
							// Survole = TRUE
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.TextBox)
					{
						// Si le textebox n'a pas eu sa souris qui a "leave" on force son execution evenementielleI
						if (INST_INIT_GUI.GUI__TEXTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__TEXTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__TEXTBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__TEXTBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__TEXTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__TEXTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
							// Survole = TRUE
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.ProgressBar)
					{
						if (INST_INIT_GUI.GUI__PROGRESSBAR[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__PROGRESSBAR[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__PROGRESSBAR[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__PROGRESSBAR[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__PROGRESSBAR[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__PROGRESSBAR[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
							// Survole = TRUE
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.Checkbox)
					{
						if (INST_INIT_GUI.GUI__CHECKBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__CHECKBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__CHECKBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__CHECKBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__CHECKBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__CHECKBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
							// Survole = TRUE
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.Explorer)
					{
						if (INST_INIT_GUI.GUI__EXPLORER[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__EXPLORER[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__EXPLORER[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__EXPLORER[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__EXPLORER[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__EXPLORER[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
						}
					}
					else if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE == GUI_TYPE.Listbox)
					{
						if (INST_INIT_GUI.GUI__LISTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole)
						{
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_INDEX = 0;
							INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].OBJET_SURVOLE_TYPE = 0;

							Fichier_evenement = INST_INIT_GUI.GUI__LISTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Fichier_evenement;

							// Si l'evenement existe
							if (!Fichier_evenement.vide())
							{
								_CLE_OBJ_ = INST_INIT_GUI.GUI__LISTBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet._CLE_;
								Nom_Objet = INST_INIT_GUI.GUI__LISTBOX[OBJET_SURVOLE_INDEX__TMP].Identification_Objet.Nom;

								INST_INIT_GUI.GUI__LISTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.Survole = false;

								Evenement_A_Executer = "MouseLeave";

								if (INST_INIT_GUI.GUI__LISTBOX[OBJET_SURVOLE_INDEX__TMP].PROP_TYPE.EV_MouseLeave)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".", Evenement_A_Executer, "()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ", Evenement_A_Executer, "() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
						}
						// .OBJET_SURVOLE_TYPE
					}
					// IF OBJET_SURVOLE_INDEX__TMP > 0 Then
				}
			}

			// *** EVENEMENT : Si l'utilisateur SORT/Ne survole plus la fenetre (MouseLeave) ***

			if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole)
			{
				INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole = false;
				// Si on est bien HORS de la fenetre, qu'il n'y a eu aucun evenements avec les objets et qu'un EV est dispo
				if (EV_HorsFenetre)
				{
					if (!Evenement_Sur_Objet)
					{
						Fichier_evenement = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Fichier_evenement;

						// Si l'evenement existe
						if (!Fichier_evenement.vide())
						{
							_CLE_OBJ_ = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet._CLE_;
							Nom_Objet = INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.Nom;

							if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole)
							{
								INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.Survole = false;

								if (INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].PROP_TYPE.EV_MouseClick)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> MouseLeave() Source '", Fichier_evenement, "'.")
											: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> MouseLeave() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

									// Si la souris de l'utilisateur sort de l'objet (MouseLeave)
									ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".MouseLeave()"), _CLE_OBJ_, 2, 0, "");

									if (debogage())
										journal(en_francais()
											? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> MouseLeave() Source '", Fichier_evenement, "'.")
											: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> MouseLeave() Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
								}
							}
						}
					}
				}
			}
			// CLE !
		}
	}

	return 1;
}

bool _SCI_Cpcdos_OSx__::Interaction_TOUCHE(int32_t Pos_Souris_X, int32_t Pos_Souris_Y, int32_t _INDEX_FENETRE_, int32_t POSITION_X, int32_t POSITION_Y, int32_t TAILLE_X, int32_t TAILLE_Y)
{
	// Cette fonction permet de savoir si le pointage graphique est pointe DANS le conteneur ENFANT du conteneur PARENT
	// ( exemple, si l'utilisateur clique sur un bouton, ca permet de savoir si le curseur se trouve a l'interieur)

	// Pos_Souris_X	: Position X du pointage.
	// Pos_Souris_X	: Position Y du pointage.
	// _INDEX_FENETRE_: index de la fenetre.
	// POSITION_X	: Position X de l'axe origine X du conteneur.
	// POSITION_X	: Position X de l'axe origine X du conteneur.
	// TAILLE_X		: Taille X du conteneur.
	// TAILLE_Y		: Taille Y de conteneur.

	// Retourne
	// TRUE : Le pointage est dans l'objet
	// FALSE: Le pointage est HORS de l'objet

	// Position X > (Position X de la fenetre + Position X de l'objet DANS la fenetre)
	// ET
	// Position X < (Position X de la fenetre + Position X de l'objet + Taille X de l'objet )
	if (Pos_Souris_X > INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + POSITION_X && Pos_Souris_X < INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_X + POSITION_X + TAILLE_X)
	{
		// L'utilisateur a clique dans le conteneur de l'objet qui correspond a l'axe X

		// Position Y > (Position Y de la fenetre (+taille titre) + Position Y de l'objet DANS la fenetre)
		// ET
		// Position Y < (Position Y de la fenetre (+taille titre) + Position Y de l'objet + Taille Y de l'objet )
		if (Pos_Souris_Y > INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y + POSITION_Y && Pos_Souris_Y < INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].POS_Y + POSITION_Y + TAILLE_Y)
		{
			// L'utilisateur a clique dans le conteneur de l'objet qui correspond a l'axe Y

			return true;
		}
	}
	return false;
}

int32_t _SCI_Cpcdos_OSx__::Fenetre_FOCUS(int32_t INDEX_FENETRE)
{
	int32_t resultat = 0;
	// Cette fonction permet d'afficher au premier plan la fenetre choisie

	ecran_verrouiller();

	// Verifier s'il y a un fenetre prioritaire, si oui on la laisse focus
	if (INDEX_FENETRE > 0)
	{
		if (sci().priority_window > 0)
		{
			if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.OS_id)
			{
				if (!INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom.vide())
					INDEX_FENETRE = sci().priority_window;
				else
					sci().priority_window = 0;
			}
			else
			{
				// Si l'os ID n'est pas la bonne, on l'enleve
				sci().priority_window = 0;
			}
		}
	}

	if (INDEX_FENETRE > 0)
	{
		if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.OS_id)
		{
			// Mettre cette fenetre au premier plan si c'est pas la meme
			if (INST_INIT_GUI.POSITION[1] != INDEX_FENETRE)
			{
				Changer_PremierPlan_OrdreFenetrale(INDEX_FENETRE);
			}
			ActualiserGUI(0, INDEX_FENETRE);
		}
		resultat = 1;
	}
	else
		resultat = INST_INIT_GUI.POSITION[1];

	ecran_deverrouiller();
	return resultat;
}

bool _SCI_Cpcdos_OSx__::Sizing_window_button(bool SizeUP, int32_t INDEX_FENETRE)
{
	// Cette fonction permet d'agrandir ou de retrecir la taille de la fenetre
	// SizeUP : TRUE = FAIRE agrandir
	// FALSE = FAIRE retrecir
	// Renvoie false si probleme

	if (SizeUP)	// On va AGRANDIR
	{
		// Sauvegarder les positions originales
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_X_ORG = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_X;
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_Y_ORG = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_Y;

		// Sauvegarder les tailles originales
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_X_ORG = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_X;
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_Y_ORG = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_Y;

		// Recuperer la taille de l'ecran
		int32_t Resolution_X = systeme().get_Resolution_X();
		int32_t Resolution_Y = systeme().get_Resolution_Y();

		// Preparer le full screen!
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_X = arrondi(0 + ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.fullscreen_left", 3, _CLE_).valeur());
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_Y = arrondi(0 + ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.fullscreen_top", 3, _CLE_).valeur());
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_X = arrondi(Resolution_X - ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.fullscreen_right", 3, _CLE_).valeur());
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_Y = arrondi(Resolution_Y - ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.fullscreen_down", 3, _CLE_).valeur());
	}
	else	// On va RETRECIR
	{
		// Restaurer les position originales
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_X = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_X_ORG;
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_Y = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].POS_Y_ORG;

		// Restaurer les tailles originales
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_X = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_X_ORG;
		INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_Y = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_Y_ORG;
	}

	INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.SizeUP = SizeUP;

	Chaine Fichier_evenement(INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.Fichier_evenement);

	// Si l'evenement existe
	if (!Fichier_evenement.vide())
	{
		double _CLE_OBJ_ = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_;
		Chaine Nom_Objet(INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom);

		if (INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.EV_Resize)
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> Resize(VALEUR) Source '", Fichier_evenement, "'.")
					: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> Resize(VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":Resize(1)")) <= 0)
			{
				if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".Resize(", SizeUP, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
				{
					// Black LIST EVENT !
					sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":Resize(1);");
					if (debogage())
						journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":Resize(1)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
				}
			}

			if (debogage())
				journal(en_francais()
					? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> Resize(VALEUR) Source '", Fichier_evenement, "'.")
					: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> Resize(VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}
	}

	// Executer l'evenement ResizeEnd
	Sizing_window_ending(INDEX_FENETRE);

	Fenetre_FOCUS(INDEX_FENETRE);

	return true;
}

bool _SCI_Cpcdos_OSx__::Sizing_window_ending(int32_t INDEX_FENETRE)
{
	// Cette fonction permet d'executer l'evenement du ResizeEnd()

	// Recuperer les dimensions
	int32_t Siz_X = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_X;
	int32_t Siz_Y = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].SIZ_Y;

	Chaine Fichier_evenement(INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.Fichier_evenement);

	// Si l'evenement existe
	if (!Fichier_evenement.vide())
	{
		double _CLE_OBJ_ = INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet._CLE_;
		Chaine Nom_Objet(INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].Identification_Objet.Nom);

		if (INST_INIT_GUI.GUI__FENETRE[INDEX_FENETRE].PROP_TYPE.EV_Resize)
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Appel d'un evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ResizeEnd(VALEUR,VALEUR) Source '", Fichier_evenement, "'.")
					: texte("[SCI] Calling graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ResizeEnd(VALUE,VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());

			if (sci().Event_Liste_Noire.cherche(texte(Fichier_evenement, "->", Nom_Objet, ":ResizeEnd(2)")) <= 0)
			{
				if (ccp().CpcdosCP_SHELL(texte("##FONCTION=:", Fichier_evenement, ":=##/F:", Nom_Objet, ".ResizeEnd(", Siz_X, ",", Siz_Y, ")"), _CLE_OBJ_, 2, 0, "") == "ERR_050")
				{
					// Black LIST EVENT !
					sci().Event_Liste_Noire += texte(Fichier_evenement, "->", Nom_Objet, ":ResizeEnd(2);");
					if (debogage())
						journal(texte("[SCI] BLACK LIST EVENT ", Fichier_evenement, "->", Nom_Objet, ":ResizeEnd(2)"), dbg().Couleur_Action, DATE, sci().RetourVAR.texte());
				}
			}

			if (debogage())
				journal(en_francais()
					? texte("[SCI] FIN de l'evenement graphique (", Nom_Objet, " CLE:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ResizeEnd(VALEUR,VALEUR) Source '", Fichier_evenement, "'.")
					: texte("[SCI] END graphical event (", Nom_Objet, " KEY:", Chaine::hexa(_CLE_OBJ_, 8), ") --> ResizeEnd(VALUE,VALUE) Source '", Fichier_evenement, "'."), dbg().Couleur_Action, DATE, RetourVAR.texte());
		}
	}

	// Auto-resize des TextBox console (enfant de cette fenetre) pour suivre la taille de la fenetre
	for (int32_t _ar_tb = 0; _ar_tb <= noyau()._MAX_GUI_TEXTBOX; _ar_tb++)
	{
		if (INST_INIT_GUI.GUI__TEXTBOX[_ar_tb].Identification_Objet.Index_FNT_PARENT == INDEX_FENETRE)
		{
			if (INST_INIT_GUI.GUI__TEXTBOX[_ar_tb].Initialisation_OK)
			{
				int32_t _ar_newSX = Siz_X - INST_INIT_GUI.GUI__TEXTBOX[_ar_tb].POS_X - 4;
				int32_t _ar_newSY = Siz_Y - INST_INIT_GUI.GUI__TEXTBOX[_ar_tb].POS_Y - 4;
				if (_ar_newSX > 0 && _ar_newSY > 0)
				{
					INST_INIT_GUI.GUI__TEXTBOX[_ar_tb].SIZ_X = _ar_newSX;
					INST_INIT_GUI.GUI__TEXTBOX[_ar_tb].SIZ_Y = _ar_newSY;
					Creer_TextBox(_ar_tb, INDEX_FENETRE);
				}
			}
		}
	}

	return true;
}

int32_t _SCI_Cpcdos_OSx__::DeplacerFenetre_TO_POS(int32_t POS_X, int32_t POS_Y)
{
	// Cette fonction permet de deplacer la fenetre via la souris

	if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].Identification_Objet.OS_id)
	{
		// Modifier la position X et Y
		INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].POS_X = POS_X;
		INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.DEPLACEMENT].POS_Y = POS_Y;

		// Appliquer une correction
		sci().Collision_correction(INST_INIT_GUI.DEPLACEMENT);

		// Redessiner la fenetre
		Creer_Fenetre(INST_INIT_GUI.DEPLACEMENT);
	}

	return 1;
}

int32_t _SCI_Cpcdos_OSx__::DeplacerFenetre_TO_SIZE(int32_t SIZE_X, int32_t SIZE_Y)
{
	// Cette fonction permet de resize la fenetre via la souris

	if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].Identification_Objet.OS_id)
	{
		if (SIZE_X < 50)
			SIZE_X = 50;
		if (SIZE_Y < 10)
			SIZE_Y = 10;

		// Modifier la position X et Y
		INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].SIZ_X = SIZE_X + 5;
		INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].SIZ_Y = SIZE_Y + 5;

		// Corriger la taille selon les donnees utilisateur
		if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Minimal_size_X > 0)
		{
			if (SIZE_X < INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Minimal_size_X)
				INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].SIZ_X = INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Minimal_size_X;
		}

		if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Minimal_size_Y > 0)
		{
			if (SIZE_Y < INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Minimal_size_Y)
				INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].SIZ_Y = INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Minimal_size_Y;
		}

		if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Maximal_size_X > 0)
		{
			if (SIZE_X > INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Maximal_size_X)
				INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].SIZ_X = INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Maximal_size_X;
		}

		if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Maximal_size_Y > 0)
		{
			if (SIZE_Y > INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Maximal_size_Y)
				INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].SIZ_Y = INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].PROP_TYPE.Maximal_size_Y;
		}

		// Forcer a reloader les bitmaps
		INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.REDIMENTIONNEMENT].design_Image_LOADED = false;

		// Redessiner la fenetre
		Creer_Fenetre(INST_INIT_GUI.REDIMENTIONNEMENT);
	}

	return 1;
}

int32_t _SCI_Cpcdos_OSx__::ActualiserGUI(int32_t ModeActu, int32_t index)
{
	// Cette fonction permet d'actualiser graphiquement la GUI
	// ModeActu :
	// 0 	: Actualise TOUT!
	// 1 	: Actualise la fenetre indique dans index
	// 2		: Actualise TOUT sauf la fenetre undique dans index
	// 3		: Actualise uniquement via le buffer 2

	entrer_section_critique();

	if (ModeActu == 0)	// Actualise TOUT!
	{
		// Copier le fond d'ecran vers le buffer principal
		ecran_basculer(2, 1);

		// Afficher les fenetre relatif a l'ordre fenetrale
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_FENETRE; _INDEX_++)
		{
			if (INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_] == DESKTOPMODE_Index_Fenetre)
				continue;

			if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].PROP_TYPE.Reduit)
				continue;
			if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].PROP_TYPE.Ferme)
				continue;

			if (INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_] != 0 && INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle != 0)
			{
				if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.OS_id)
				{
					Creer_Fenetre(INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);

					// Si le handle correspond a la fenetre, alors on trace le PictureBox
					for (int32_t b = 1; b <= noyau()._MAX_GUI_PICTUREBOX; b++)
					{
						if (INST_INIT_GUI.GUI__PICTUREBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__PICTUREBOX[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_PictureBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace le Bouton
					for (int32_t b = 1; b <= noyau()._MAX_GUI_BOUTON; b++)
					{
						if (INST_INIT_GUI.GUI__BOUTON[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__BOUTON[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_Bouton(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace le Textebloc
					for (int32_t b = 1; b <= noyau()._MAX_GUI_TEXTBLOCK; b++)
					{
						if (INST_INIT_GUI.GUI__TEXTBLOCK[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__TEXTBLOCK[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_TextBlock(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace le Textebox
					for (int32_t b = 1; b <= noyau()._MAX_GUI_TEXTBOX; b++)
					{
						if (INST_INIT_GUI.GUI__TEXTBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__TEXTBOX[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_TextBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace la progressbar
					for (int32_t b = 1; b <= noyau()._MAX_GUI_PROGRESSBAR; b++)
					{
						if (INST_INIT_GUI.GUI__PROGRESSBAR[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__PROGRESSBAR[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_ProgressBar(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace le Checkbox
					for (int32_t b = 1; b <= noyau()._MAX_GUI_CHECKBOX; b++)
					{
						if (INST_INIT_GUI.GUI__CHECKBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__CHECKBOX[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_CheckBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace l'explorer
					for (int32_t b = 1; b <= noyau()._MAX_GUI_EXPLORER; b++)
					{
						if (INST_INIT_GUI.GUI__EXPLORER[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__EXPLORER[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_Explorer(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Si le handle correspond a la fenetre, alors on trace le listbox
					for (int32_t b = 1; b <= noyau()._MAX_GUI_LISTBOX; b++)
					{
						if (INST_INIT_GUI.GUI__LISTBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__LISTBOX[b].Identification_Objet.Handle_PARENT != 0)
						{
							Creer_ListBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
						}
					}

					// Afficher la taskbar si disponible
					if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].PROP_TYPE.TaskBar > 0)
						Display_Taskbar(INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
				}
			}
		}
	}
	else if (ModeActu == 1)	// Actualiser uniquement un objet d'une fenetre
	{
	}
	else if (ModeActu == 2)	// Actualise tout sauf la fenetre indique dans index
	{
		// Copier le fond d'ecran vers le buffer principal
		ecran_basculer(2, 1);

		// Afficher les fenetre relatif a l'ordre fenetrale
		for (int32_t _INDEX_ = 1; _INDEX_ <= noyau()._MAX_GUI_FENETRE; _INDEX_++)
		{
			if (INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_] == DESKTOPMODE_Index_Fenetre)
				continue;

			if (INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].PROP_TYPE.Reduit)
				continue;

			if (INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_] != 0 && INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle != 0)
			{
				if (INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_] != index)	// Si c'est pas la fenetre
				{
					if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.OS_id)
					{
						Creer_Fenetre(INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);

						// Si le PID correspond a la fenetre, alors on trace le bouton
						for (int32_t b = 1; b <= noyau()._MAX_GUI_BOUTON; b++)
						{
							if (INST_INIT_GUI.GUI__BOUTON[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__BOUTON[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_Bouton(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}

						// Si le PID correspond a la fenetre, alors on trace le PictureBox
						for (int32_t b = 1; b <= noyau()._MAX_GUI_PICTUREBOX; b++)
						{
							if (INST_INIT_GUI.GUI__PICTUREBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__PICTUREBOX[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_PictureBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}

						// Si le PID correspond a la fenetre, alors on trace le Textbox
						for (int32_t b = 1; b <= noyau()._MAX_GUI_TEXTBLOCK; b++)
						{
							if (INST_INIT_GUI.GUI__TEXTBLOCK[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__TEXTBLOCK[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_TextBlock(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}

						// Si le PID correspond a la fenetre, alors on trace la progressbar
						for (int32_t b = 1; b <= noyau()._MAX_GUI_PROGRESSBAR; b++)
						{
							if (INST_INIT_GUI.GUI__PROGRESSBAR[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__PROGRESSBAR[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_ProgressBar(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}

						// Si le PID correspond a la fenetre, alors on trace le checkbox
						for (int32_t b = 1; b <= noyau()._MAX_GUI_CHECKBOX; b++)
						{
							if (INST_INIT_GUI.GUI__CHECKBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__CHECKBOX[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_CheckBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}

						// Si le PID correspond a la fenetre, alors on trace le Explorer
						for (int32_t b = 1; b <= noyau()._MAX_GUI_EXPLORER; b++)
						{
							if (INST_INIT_GUI.GUI__EXPLORER[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__EXPLORER[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_Explorer(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}

						// Si le PID correspond a la fenetre, alors on trace le listbox
						for (int32_t b = 1; b <= noyau()._MAX_GUI_LISTBOX; b++)
						{
							if (INST_INIT_GUI.GUI__LISTBOX[b].Identification_Objet.Handle_PARENT == INST_INIT_GUI.GUI__FENETRE[INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]].Identification_Objet.Handle && INST_INIT_GUI.GUI__LISTBOX[b].Identification_Objet.Handle_PARENT != 0)
							{
								Creer_ListBox(b, INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - _INDEX_]);
							}
						}
					}
				}
			}
		}
	}
	else if (ModeActu == 3)	// Actualise uniquement via le buffer 2
	{
		// Copier le fond d'ecran vers le buffer principal
		ecran_basculer(2, 1);
	}

	sortir_section_critique();

	return 1;
}

bool _SCI_Cpcdos_OSx__::Display_Taskbar(int32_t index_fenetre)
{
	// Cette fonction permet d'afficher la barre de taches au dessus des objets d'une fenetre dediee

	// Verifier si c'est autorise
	if (INST_INIT_GUI.GUI__FENETRE[index_fenetre].PROP_TYPE.TaskBar > 0)
	{
		// ------------ TASKBAR ------------

		// Recuperer le nom de fichier du fond d'ecran du menu contextuel
		Chaine Image_Normal = ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.NORMAL", 3, _CLE_);
		Chaine Image_Focus = ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.FOCUS", 3, _CLE_);

		// Position de la barre des taches
		int32_t Pos_X = arrondi(INST_INIT_GUI.GUI__FENETRE[index_fenetre].POS_X + ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.POS_X", 3, _CLE_).valeur());
		int32_t Pos_Y = arrondi(INST_INIT_GUI.GUI__FENETRE[index_fenetre].POS_Y + ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.POS_Y", 3, _CLE_).valeur());

		// Taille de la barre des taches
		int32_t Size_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.SIZ_X", 3, _CLE_).valeur());
		int32_t Size_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.SIZ_Y", 3, _CLE_).valeur());

		if (Size_X > INST_INIT_GUI.GUI__FENETRE[index_fenetre].SIZ_X)
			Size_X = INST_INIT_GUI.GUI__FENETRE[index_fenetre].SIZ_X;
		if (Size_Y > INST_INIT_GUI.GUI__FENETRE[index_fenetre].SIZ_Y)
			Size_Y = INST_INIT_GUI.GUI__FENETRE[index_fenetre].SIZ_Y;

		// ------------ PAR ITEMS ------------

		// Taille max du texte

		// Position du texte
		int32_t Pos_Text_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.POS_TEXT_X", 3, _CLE_).valeur());
		int32_t Pos_Text_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.POS_TEXT_Y", 3, _CLE_).valeur());

		// Position de l'icone
		int32_t Pos_Icon_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.POS_ICON_X", 3, _CLE_).valeur());
		int32_t Pos_Icon_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.POS_ICON_Y", 3, _CLE_).valeur());

		// Taille de l'icone
		int32_t Siz_Icon_X = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.SIZ_ICON_X", 3, _CLE_).valeur());
		int32_t Siz_Icon_Y = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.SIZ_ICON_Y", 3, _CLE_).valeur());

		// Taille des elements de la barre des taches
		int32_t Size_X_item = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.SIZ_ITEM_X", 3, _CLE_).valeur());
		int32_t Size_Y_item = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.SIZ_ITEM_Y", 3, _CLE_).valeur());

		// Couleur des elements textuels
		int32_t Couleur_FNT_R = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.TEXT_R", 3, _CLE_).valeur());
		int32_t Couleur_FNT_V = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.TEXT_G", 3, _CLE_).valeur());
		int32_t Couleur_FNT_B = arrondi(ccp().CCP_Lire_Variable("CPC_GUI.TASKBAR.TEXT_B", 3, _CLE_).valeur());

		if (sci().TaskBar_Standard_ID < 1)
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Display_Taskbar() Chargement image taskbar normal de ", Image_Normal)
					: texte("[SCI] Display_Taskbar() Loading normal taskbar image from de ", Image_Normal), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Charger l'image et recuperer son ID
			sci().TaskBar_Standard_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image_Normal), 123);
			systeme().Memoire_MAP.ReSize_BITMAP(sci().TaskBar_Standard_ID, Size_X_item, Size_Y_item);

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Display_Taskbar() ", Image_Normal, " --> id:", sci().TaskBar_Standard_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(sci().TaskBar_Standard_ID)), "]")
					: texte("[SCI] Display_Taskbar() ", Image_Normal, " --> id:", sci().TaskBar_Standard_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(sci().TaskBar_Standard_ID)), "]"), dbg().Couleur_VALIDATION, DATE, RetourVAR.texte());
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Display_Taskbar() image taskbar normal de ", Image_Normal, " deja chargee")
					: texte("[SCI] Display_Taskbar() normal taskbar image ", Image_Normal, " already loaded"), dbg().Couleur_OK, DATE, RetourVAR.texte());
		}

		if (sci().TaskBar_Focus_ID < 1)
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Display_Taskbar() Chargement image taskbar focus de", Image_Focus)
					: texte("[SCI] Display_Taskbar() Loading focus taskbar image from de ", Image_Focus), dbg().Couleur_Action, DATE, RetourVAR.texte());

			// Charger l'image et recuperer son ID
			sci().TaskBar_Focus_ID = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(Image_Focus), 123);
			systeme().Memoire_MAP.ReSize_BITMAP(sci().TaskBar_Focus_ID, Size_X_item, Size_Y_item);

			if (debogage())
				journal(en_francais()
					? texte("[SCI] Display_Taskbar() ", Image_Focus, " --> id:", sci().TaskBar_Focus_ID, " charge en memoire a l'adresse [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(sci().TaskBar_Focus_ID)), "]")
					: texte("[SCI] Display_Taskbar() ", Image_Focus, " --> id:", sci().TaskBar_Focus_ID, " loaded in memory at address [0x", adresse(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(sci().TaskBar_Focus_ID)), "]"), dbg().Couleur_VALIDATION, DATE, RetourVAR.texte());
		}
		else
		{
			if (debogage())
				journal(en_francais()
					? texte("[SCI] Display_Taskbar() image taskbar normal de ", Image_Focus, " deja chargee")
					: texte("[SCI] Display_Taskbar() normal taskbar image ", Image_Focus, " already loaded"), dbg().Couleur_OK, DATE, RetourVAR.texte());
		}

		if (INST_INIT_GUI.GUI__FENETRE[index_fenetre].PROP_TYPE.TaskBar == 1)
		{
			// Horizontale

			int32_t indexage = 0;
			int32_t Positionnement_X = 1;
			for (int32_t boucle = 0; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
			{
				// Pas la peine d'afficher plus si y'en a deja assez !
				if (indexage > sci()._MAX_Taskbar_Elements)
					break;

				// Si c'est pas une taskbar, ni un desktop
				if (INST_INIT_GUI.GUI__FENETRE[boucle].PROP_TYPE.TaskBar == 0 && (INST_INIT_GUI.GUI__FENETRE[boucle].PROP_TYPE.DESKTOPMODE ? -1 : 0) == 0)
				{
					if (!INST_INIT_GUI.GUI__FENETRE[boucle].PROP_TYPE.NoTaskBar)
					{
						if (!INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Nom.vide())
						{
							// Recuperer tous les elements pour creer un item

							// ID de l'icone de fenetre deja charge
							int32_t Icone_Fenetre_ID = 0;

							if (INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_IMG_Resized_TaskBar > 0)
							{
								// S'il y a deja un profil avec une icone traitee, on prend celle la !
								Icone_Fenetre_ID = INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_IMG_Resized_TaskBar;
							}
							else
							{
								// Sinon on prend l'originale
								Icone_Fenetre_ID = INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_IMG_ID;

								int32_t tmp_sx = systeme().Memoire_MAP.Recuperer_BITMAP_x(Icone_Fenetre_ID);
								int32_t tmp_sy = systeme().Memoire_MAP.Recuperer_BITMAP_y(Icone_Fenetre_ID);

								// Si sa taille est differente a ce que l'utilisateur souhaite
								if (systeme().Memoire_MAP.Recuperer_BITMAP_x(Icone_Fenetre_ID) != Siz_Icon_X || systeme().Memoire_MAP.Recuperer_BITMAP_y(Icone_Fenetre_ID) != Siz_Icon_Y)
								{
									if (debogage())
										journal(en_francais()
											? texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] Taille icone differente (", tmp_sx, "x", tmp_sy, ") resizing en (", Siz_Icon_X, "x", Siz_Icon_Y, ").")
											: texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] Size different icon (", tmp_sx, "x", tmp_sy, ") resizing to (", Siz_Icon_X, "x", Siz_Icon_Y, ")."), dbg().Couleur_AVERTISSEMENT, DATE, RetourVAR.texte());

									// On la resize et on l'enregistre
									INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_IMG_Resized_TaskBar = systeme().Memoire_MAP.ReSize_BITMAP_NewID(Icone_Fenetre_ID, Siz_Icon_X, Siz_Icon_Y);

									// Et on le recupere
									Icone_Fenetre_ID = INST_INIT_GUI.GUI__FENETRE[boucle].ICONE_IMG_Resized_TaskBar;

									if (debogage())
									{
										if (Icone_Fenetre_ID > 0)
											journal(texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] Ok ! ICONE_IMG_Resized_TaskBar : ", Icone_Fenetre_ID), dbg().Couleur_AVERTISSEMENT, DATE, RetourVAR.texte());
										else
											journal(texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] [ERROR] ! ICONE_IMG_Resized_TaskBar : ", Icone_Fenetre_ID), dbg().Couleur_ERREUR, DATE, RetourVAR.texte());
									}
								}
							}

							// Titre de la fenetre
							Chaine Titre_Fenetre(INST_INIT_GUI.GUI__FENETRE[boucle].TITRE);
							if (Titre_Fenetre.longueur() > 12)
								Titre_Fenetre = texte(Titre_Fenetre.milieu(1, 9), "...");

							// Si la fenetre est FOCUS ou non, l'apparence ne sera pas la meme
							bool Focus_Fenetre = false;
							if (INST_INIT_GUI.POSITION[1] == boucle)
								Focus_Fenetre = true;
							else
								Focus_Fenetre = false;

							if (debogage())
								journal(texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] Buffer_drawing(0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()), 8), ") ", Pos_X + Positionnement_X, ",", Pos_Y, " ", Size_X_item, ",", Size_Y_item), dbg().Couleur_Action, DATE, RetourVAR.texte());

							sci().TaskBar_index_Position[indexage] = boucle;
							sci().TaskBar_px[indexage] = Pos_X + Positionnement_X;
							sci().TaskBar_py[indexage] = Pos_Y;

							sci().TaskBar_sx[indexage] = Size_X_item;
							sci().TaskBar_sy[indexage] = Size_Y_item;

							indexage++;

							if (Focus_Fenetre)
							{
								// Image de l'item selected
								systeme().Memoire_MAP.Dessiner_ecran(TaskBar_Focus_ID, Pos_X + Positionnement_X, Pos_Y, 0, 0, Size_X_item, Size_Y_item);
							}
							else
							{
								// Image de l'item non selected
								systeme().Memoire_MAP.Dessiner_ecran(TaskBar_Standard_ID, Pos_X + Positionnement_X, Pos_Y, 0, 0, Size_X_item, Size_Y_item);
							}

							// Ajouter l'icone de l'application
							systeme().Memoire_MAP.Dessiner_ecran(Icone_Fenetre_ID, Pos_X + Positionnement_X + Pos_Icon_X, Pos_Y + Pos_Icon_Y, 0, 0, Size_X_item, Size_Y_item);

							// Ajouter le nom de l'application
							systeme().Memoire_MAP.Ecrire_ecran(Chaine(Titre_Fenetre), 8, Pos_X + Positionnement_X + Pos_Text_X, Pos_Y + Pos_Text_Y, Couleur_FNT_R, Couleur_FNT_V, Couleur_FNT_B);

							if (debogage())
								journal(en_francais()
									? texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] Fin du dessin")
									: texte("[SCI] Display_Taskbar() [0x", Chaine::hexa(_CLE_), "] End drawing"), dbg().Couleur_Action, DATE, RetourVAR.texte());

							Positionnement_X += Size_X_item + 5;
						}
					}
				}
			}

			return true;
		}
		else if (INST_INIT_GUI.GUI__FENETRE[index_fenetre].PROP_TYPE.TaskBar == 2)
		{
			// Verticale

			return true;
		}
	}

	// Pas de barre des taches dans l'OS !

	return false;
}

int32_t _SCI_Cpcdos_OSx__::Changer_PremierPlan_OrdreFenetrale(int32_t NouvelleFenetre)
{
	// Cette fonction permet de mettre la fenetre indique au premier plan

	if (get_OSid() == INST_INIT_GUI.GUI__FENETRE[NouvelleFenetre].Identification_Objet.OS_id)
	{
		if (INST_INIT_GUI.POSITION[1] != NouvelleFenetre)
		{
			// Chercher et supprimer l'ancienne position
			int32_t Debut = 0;
			for (Debut = 0; Debut <= noyau()._MAX_GUI_FENETRE; Debut++)
			{
				if (INST_INIT_GUI.POSITION[Debut] == NouvelleFenetre)
				{
					for (int32_t ORDRE = Debut; ORDRE <= noyau()._MAX_GUI_FENETRE; ORDRE++)
						INST_INIT_GUI.POSITION[Debut] = INST_INIT_GUI.POSITION[Debut + 1];
				}
			}

			// Deplacer l'ordre fenetrale pour liberer la position 1
			for (int32_t ORDRE = 0; ORDRE <= noyau()._MAX_GUI_FENETRE - 1; ORDRE++)	// Correction : Ajout du -1 le 08/03/2019
				INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - ORDRE] = INST_INIT_GUI.POSITION[noyau()._MAX_GUI_FENETRE - (ORDRE + 1)];

			// Et definir la position 1 pour CETTE fenetre ;)
			INST_INIT_GUI.POSITION[1] = NouvelleFenetre;
		}
	}

	return 1;
}

int32_t _SCI_Cpcdos_OSx__::Interaction_SOURIS_OBJ(int32_t /*Index_Fenetre*/)
{
	// Cette fonction permet de savoir sur quelle objet l'utilisateur a clique
	// Renvoie le PID

	// For boucle as integer 1 to _MAX_GUI_

	return 1;
}

void _SCI_Cpcdos_OSx__::Collision_correction(int32_t Index_Fenetre)
{
	// Cette fonction permet de corriger la sortie d'ecran relatif a des coordonnees programmes dans WIN_SCR.CPC

	if (sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].PROP_TYPE.Collision)
	{
		// ***** Collision aux abords de l'ecran *****

		int32_t Taille_X_ecran = systeme().get_Resolution_X();
		int32_t Taille_Y_ecran = systeme().get_Resolution_Y();

		// Gauche
		if (sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_X <= -sci().screen_collision_left)
			sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_X = -sci().screen_collision_left;

		// Haut
		if (sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_Y <= -sci().screen_collision_top)
			sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_Y = -sci().screen_collision_top;

		// Droite
		if (sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_X + sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].SIZ_X > Taille_X_ecran + sci().screen_collision_right)
			sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_X = Taille_X_ecran + sci().screen_collision_right - sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].SIZ_X;

		// Bas
		if (sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_Y + sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].SIZ_Y > Taille_Y_ecran + sci().screen_collision_down)
			sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].POS_Y = Taille_Y_ecran + sci().screen_collision_down - sci().INST_INIT_GUI.GUI__FENETRE[Index_Fenetre].SIZ_Y;

		// Collision
	}
}
