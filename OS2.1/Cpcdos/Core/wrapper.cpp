#include "noyau.h"

extern "C" int32_t cpc_create_gui_objet(int32_t Windowhandle, int32_t context_ID, int32_t obj_type, int32_t pos_x, int32_t pos_y, int32_t siz_x, int32_t siz_y, const char* text, const char* class_name, const char* image, const char* parameters);
extern "C" int32_t cpc_mouse_state_lck(int32_t param, int32_t id_context);
extern "C" bool cpc_set_mouse(int32_t PX, int32_t PY, bool Visible);
extern "C" bool cpc_set_mouse_lck(int32_t PX, int32_t PY, bool Visible, int32_t id_context);
extern "C" int32_t cpc_get_key();
extern "C" int32_t cpc_get_key_lck(int32_t id_context);
extern "C" int32_t cpc_Blitter(int32_t ID);
extern "C" int32_t cpc_create_viewport(int32_t ID, int32_t TailleX, int32_t TailleY);
extern "C" int32_t cpc_Creer_Contexte(int32_t TailleX, int32_t TailleY);
extern "C" void* cpc_get_viewport_ptr(int32_t ID_bitmap);
extern "C" void* cpc_Obtenir_Zone_Contexte(int32_t ID);
extern "C" void cpc_CCP_Exec_Commande(const char* Commande, int32_t niveau);
extern "C" char* cpc_CCP_Exec_Commande_ret(const char* Commande, int32_t niveau);
extern "C" char* cpc_CCP_Lire_Variable(const char* NomVariable, int32_t niveau);
extern "C" void cpc_CCP_Exec_Commande_CLE(const char* Commande, int32_t niveau, double cle);
extern "C" char* cpc_CCP_Lire_Variable_CLE(const char* NomVariable, int32_t niveau, double cle);
extern "C" int32_t cpc_CCP_Exec_Thread_cpc(const char* Chemin, int32_t Priorite);
extern "C" char* cpc_Exec_en_cours(int32_t ARG);
extern "C" void cpc_cpinti_debug_cpinticore(const char* Texte, int32_t NiveauAlerte);
extern "C" void cpc_cpinti_debug_plus_cpinticore(const char* Evenement, int32_t Ecran, int32_t DansLeLOG, int32_t Prio, int32_t Retour, int32_t CRetLF, int32_t AfficherDate, int32_t Complements, const char* Fichier);
extern "C" int32_t cpc_cpinti_Fichier_Existe(const char* Chemin);
extern "C" uint32_t cpc_cpinti_Taille_Fichier(const char* Chemin);
extern "C" uint32_t cpc_cpinti_Lire_Fichier_complet(const char* Chemin, const char* Mode, char* retour_str);
extern "C" void cpc_cpinti_sleep_us(uint32_t Temps_us);
extern "C" void cpc_cpinti_sleep_ms(uint32_t Temps_ms);
extern "C" void cpc_cpinti_sleep_sec(uint32_t Temps_sec);
extern "C" uint32_t cpc_Thread_En_Cours();
extern "C" bool cpc_supprimer_Thread(uint32_t TID, bool force);
extern "C" void cpc_doevents(uint32_t temps);
extern "C" void cpc_EntrerSectionCritique();
extern "C" void cpc_SortirSectionCritique();
// Wrapper des fonctions interne de Cpcdos OSx pour du code externe ---> CPinti Core
// Par Sebastien FAVIER

// Creation 		04-05-2016
// Mise a jour 	23-07-2019

// ============================ Fonctions publiques/wrapped =============================

static int32_t ACU = 0;
static double temps_precedent = 1;

extern "C" int32_t cpc_create_gui_objet(int32_t Windowhandle, int32_t context_ID, int32_t obj_type, int32_t pos_x, int32_t pos_y, int32_t siz_x, int32_t siz_y, const char* text, const char* class_name, const char* image, const char* parameters)
{
	// Cette fonction permet de creer des elements graphique depuis le C/C++

	if (obj_type == sci().GUI_TYPE.Fenetre)
	{
		// Create Window

		journal(texte("cpc_create_gui_objet() - Creating Window '", text, "'"), dbg().Couleur_Action, DATE | OBLIGATOIRE);
		journal(texte(" - class           : '", class_name, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Win position    : '", pos_x, "x", pos_y, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Size            : '", siz_x, "x", siz_y, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Image           : '", image, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Parameters      : '", parameters, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);

		// gui.create_window(name, title, pos_x, pos_y, siz_x, siz_y, parameters, win_rgb, title_rgb, opacity)
		ccp().CpcdosCP_SHELL(texte("set/ window_Handle = /F:gui.create_window(", class_name, ",", text, ",", pos_x, ",", pos_y, ",", siz_x, ",", siz_y, ",", parameters, ",255;255;255,050;050;050,220)"), sci()._CLE_, 3, 0, "");
		int32_t Window_handle = arrondi(ccp().CCP_Lire_Variable("window_Handle", 3, sci()._CLE_).valeur());

		// Ajouter le context ID a la fenetre
		if (Window_handle > 0 && context_ID > 0)
		{
			for (int32_t index = 0; index <= noyau()._MAX_GUI_FENETRE; index++)
			{
				if (sci().INST_INIT_GUI.GUI__FENETRE[index].Identification_Objet.Handle == static_cast<uint32_t>(Window_handle))
				{
					sci().INST_INIT_GUI.GUI__FENETRE[index].Identification_Objet.context_id = context_ID;
					break;
				}
			}

			Chaine str_class_name = texte("viewport_", class_name);
			Chaine str_image = texte("#", Windowhandle);	// Numero de bitmap ID
			Chaine str_parameters = texte("UDP:1 ", parameters);

			char* tmp_class_name = str_class_name.donnees;
			char* tmp_image = str_image.donnees;
			char* tmp_parameters = str_parameters.donnees;

			journal(texte("cpc_create_gui_objet() - Creating viewport into picturebox '", text, "'"), dbg().Couleur_Action, DATE | OBLIGATOIRE);
			cpc_create_gui_objet(Window_handle, context_ID, sci().GUI_TYPE.PictureBox, 0, 0, siz_x, siz_y, text, tmp_class_name, tmp_image, tmp_parameters);
		}
		return Window_handle;
	}
	else if (obj_type == sci().GUI_TYPE.Bouton)
	{
	}
	else if (obj_type == sci().GUI_TYPE.PictureBox)
	{
		// Create button
		// Create Picturebox

		// Create Window

		journal(texte("cpc_create_gui_objet() - Creating Picturebox '", text, "'"), dbg().Couleur_Action, DATE | OBLIGATOIRE);
		journal(texte(" - class           : '", class_name, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Position        : '", pos_x, "x", pos_y, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Size            : '", siz_x, "x", siz_y, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Image           : '", image, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);
		journal(texte(" - Parameters      : '", parameters, "'"), dbg().Couleur_OK, DATE | OBLIGATOIRE);

		// gui.create_window(name, title, pos_x, pos_y, siz_x, siz_y, parameters, win_rgb, title_rgb, opacity)
		ccp().CpcdosCP_SHELL(texte("/F:gui.create_picturebox(", Windowhandle, ",", class_name, ",", pos_x, ",", pos_y, ",", siz_x, ",", siz_y, ",", parameters, ",255;255;255,050;050;050,", image, ")"), sci()._CLE_, 3, 0, "");
	}
	else if (obj_type == sci().GUI_TYPE.TextBlock)
	{
	}
	else if (obj_type == sci().GUI_TYPE.TextBox)
	{
	}
	else if (obj_type == sci().GUI_TYPE.ProgressBar)
	{
	}
	else if (obj_type == sci().GUI_TYPE.Checkbox)
	{
	}
	else if (obj_type == sci().GUI_TYPE.Explorer)
	{
	}
	else if (obj_type == sci().GUI_TYPE.Listbox)
	{
		// Create Textblock
		// Create Textbox
		// Create ProgressBar
		// Create Checkbox
		// Create Explorer
		// Create ListBox
	}
	return 0;
}

extern "C" int32_t cpc_mouse_state(int32_t param)
{
	return cpc_mouse_state_lck(param, 0);
}

extern "C" int32_t cpc_mouse_state_lck(int32_t param, int32_t id_context)
{
	// Obtenir les informations de la souris
	// 0:clic 1:posx 2:posy, scrool, clip

	int32_t Pos_X = 0;
	int32_t Pos_Y = 0;
	int32_t Scroll_Weel = 0;
	int32_t TypeClic = 0;
	int32_t Clip = 0;

	int32_t Presente = systeme().cpc_GetMouse(Pos_X, Pos_Y, Scroll_Weel, TypeClic, Clip);

	if (Presente != 0)
	{
		Chaine Message_erreur = ERRAVT("ERR_060", 0);
		journal(texte("[SCI] ", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);
		return -1;
	}
	else
	{

		if (id_context > 0 && id_context < 12316)
		{
			// S'il y a un context ID, alors on s'assure qu'on est dans la bonne fenetre
			if (sci().GUI_Mode)
			{

				// Reduit ?
				if (!sci().INST_INIT_GUI.GUI__FENETRE[systeme().Memoire_MAP.Actu_Bitmap_PID[id_context]].PROP_TYPE.Reduit)
				{

					bool YesItCan = true;

					// Si multi-thread no focus est disable
					if (!sci().MULTI_PICTUREBOX)
					{

						// ET qu'on est PAS focus, ON QUITTE !
						if (sci().Fenetre_FOCUS(0) != systeme().Memoire_MAP.Actu_Bitmap_PID[id_context])
							YesItCan = false;
					}

					if (YesItCan)
					{
						if (sci().INST_INIT_GUI.DEPLACEMENT <= 0)
						{
							if (systeme().Memoire_MAP.Actu_Bitmap_Index[id_context] > 0)
							{

								// L'index de l'objet + index TID parent trouve, ON CONTINUE ! :)
								if (sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[id_context]].Identification_Objet.Handle_PARENT != 0)
								{
									// TYPE DE CLIC
									if (param == 0)
										return TypeClic;
									else if (param == 1)
									{
										// POSITION X
										int32_t Calc_Win_and_Picturebox_Position = sci().INST_INIT_GUI.GUI__FENETRE[systeme().Memoire_MAP.Actu_Bitmap_PID[id_context]].POS_X - sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[id_context]].POS_X;
										journal(texte("cpc_mouse_state_lck(", id_context, ") X : ", Pos_X - Calc_Win_and_Picturebox_Position), dbg().Couleur_Normal, DATE);
										return Pos_X - Calc_Win_and_Picturebox_Position;
									}
									else if (param == 2)
									{
										// POSITION Y
										int32_t Calc_Win_and_Picturebox_Position = sci().INST_INIT_GUI.GUI__FENETRE[systeme().Memoire_MAP.Actu_Bitmap_PID[id_context]].POS_Y - sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[id_context]].POS_Y;
										journal(texte("cpc_mouse_state_lck(", id_context, ") Y : ", Pos_Y - Calc_Win_and_Picturebox_Position), dbg().Couleur_Normal, DATE);
										return Pos_Y - Calc_Win_and_Picturebox_Position;
									}
									else if (param == 3)
									{
										// SCROOL
										return Scroll_Weel;
									}
									else if (param == 4)
									{
										// CLIP
										return Clip;
									}

									return -1;	// param number false
								}
							}
						}
					}
				}
			}
		}
		else
		{
			// Pas de context ID pas conseille ! car les events vont transiter peut importe quel windows focused

			// TYPE DE CLIC
			if (param == 0)
				return TypeClic;
			else if (param == 1)
			{
				// POSITION X
				return Pos_X;
			}
			else if (param == 2)
			{
				// POSITION Y
				return Pos_Y;
			}
			else if (param == 3)
			{
				// SCROOL
				return Scroll_Weel;
			}
			else if (param == 4)
			{
				// CLIP
				return Clip;
			}

			return -1;	// param number false
		}
	}
	return 0;
}

extern "C" bool cpc_set_mouse(int32_t PX, int32_t PY, bool Visible)
{
	return cpc_set_mouse_lck(PX, PY, Visible, 0);
}

extern "C" bool cpc_set_mouse_lck(int32_t PX, int32_t PY, bool /*Visible*/, int32_t id_context)
{
	// Definir les informations X et Y et visibilite de la souris

	int32_t retour = 0;

	if (id_context > 0 && id_context < 12316)
	{
		// S'il y a un context ID, alors on s'assure qu'on est dans la bonne fenetre
		if (sci().GUI_Mode)
		{

			// Reduit ?
			if (!sci().INST_INIT_GUI.GUI__FENETRE[systeme().Memoire_MAP.Actu_Bitmap_PID[id_context]].PROP_TYPE.Reduit)
			{

				bool YesItCan = true;

				// Si multi-thread no focus est disable
				if (!sci().MULTI_PICTUREBOX)
				{

					// ET qu'on est PAS focus, ON QUITTE !
					if (sci().Fenetre_FOCUS(0) != systeme().Memoire_MAP.Actu_Bitmap_PID[id_context])
						YesItCan = false;
				}

				if (YesItCan)
				{
					if (sci().INST_INIT_GUI.DEPLACEMENT <= 0)
					{
						if (systeme().Memoire_MAP.Actu_Bitmap_Index[id_context] > 0)
						{

							// L'index de l'objet + index TID parent trouve, ON CONTINUE ! :)
							if (sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[id_context]].Identification_Objet.Handle_PARENT != 0)
							{
								retour = souris_placer(PX, PY, 0);
								if (retour == 0)
									return true;
								else
									return false;
							}
						}
					}
				}
			}
		}
	}
	else
	{
		// Pas de context ID pas conseille ! car les events vont transiter peut importe quel windows focused

		retour = souris_placer(PX, PY, 0);

		if (retour == 0)
			return true;
		else
			return false;
	}
	return false;
}

extern "C" int32_t cpc_get_key()	// numero ascii
{
	return cpc_get_key_lck(0);
}

extern "C" int32_t cpc_get_key_lck(int32_t id_context)	// numero ascii
{
	// recuperer la touche

	if (id_context > 0 && id_context < 12316)
	{
		// S'il y a un context ID, alors on s'assure qu'on est dans la bonne fenetre
		if (sci().GUI_Mode)
		{

			// Reduit ?
			if (!sci().INST_INIT_GUI.GUI__FENETRE[systeme().Memoire_MAP.Actu_Bitmap_PID[id_context]].PROP_TYPE.Reduit)
			{

				bool YesItCan = true;

				// Si multi-thread no focus est disable
				if (!sci().MULTI_PICTUREBOX)
				{

					// ET qu'on est PAS focus, ON QUITTE !
					if (sci().Fenetre_FOCUS(0) != systeme().Memoire_MAP.Actu_Bitmap_PID[id_context])
						YesItCan = false;
				}

				if (YesItCan)
				{
					if (sci().INST_INIT_GUI.DEPLACEMENT <= 0)
					{
						if (systeme().Memoire_MAP.Actu_Bitmap_Index[id_context] > 0)
						{

							// L'index de l'objet + index TID parent trouve, ON CONTINUE ! :)
							if (sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[id_context]].Identification_Objet.Handle_PARENT != 0)
							{
								Chaine retour = lire_clavier();

								EvenementEcran e;
								if (ecran_evenement(&e) && e.type == EV_RELACHE)
								{
									systeme().ClearKeyboardBuffer();
									switch (e.a)
									{
										case 0x48: return -38;	// SC_UP
										case 0x50: return -40;	// SC_DOWN
										case 0x4B: return -37;	// SC_LEFT
										case 0x4D: return -39;	// SC_RIGHT
										case 0x53: return -46;	// SC_DELETE
									}
								}

								if (touche_enfoncee(0x48))	// SC_UP		(72)
								{
									systeme().ClearKeyboardBuffer();
									return 38;
								}
								if (touche_enfoncee(0x50))	// SC_DOWN		(80)
								{
									systeme().ClearKeyboardBuffer();
									return 40;
								}
								if (touche_enfoncee(0x4B))	// SC_LEFT		(75)
								{
									systeme().ClearKeyboardBuffer();
									return 37;
								}
								if (touche_enfoncee(0x4D))	// SC_RIGHT		(77)
								{
									systeme().ClearKeyboardBuffer();
									return 39;
								}
								if (touche_enfoncee(0x53))	// SC_DELETE	(83)
								{
									systeme().ClearKeyboardBuffer();
									return 46;
								}

								if (touche_enfoncee(0x1D))	// SC_CONTROL
								{
									systeme().ClearKeyboardBuffer();
									return 17;
								}
								if (touche_enfoncee(0x38))	// SC_ALT
								{
									systeme().ClearKeyboardBuffer();
									return 18;
								}

								if (retour == "\377H")	// return 38
									return 0;
								if (retour == "\377P")	// return 40
									return 0;
								if (retour == "\377K")	// return 37
									return 0;
								if (retour == "\377M")	// return 39
									return 0;
								if (retour == "\377S")	// return 46
									return 0;

								return retour.code();
							}
						}
					}
				}
			}
		}
	}
	else
	{
		// Pas de context ID pas conseille ! car les events vont transiter peut importe quel windows focused
		return lire_clavier().code();
	}
	return 0;
}

extern "C" int32_t cpc_Blitter(int32_t ID)
{
	entrer_section_critique();

	if (sci().IMGUI_mode)
	{
	}
	else
	{
		// CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = TRUE
		// CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Exec = TRUE
		// Si le bitmap s'est actualise
		if (sci().GUI_Mode)
		{

			// Reduit ?
			if (!sci().INST_INIT_GUI.GUI__FENETRE[systeme().Memoire_MAP.Actu_Bitmap_PID[ID]].PROP_TYPE.Reduit)
			{

				bool YesItCan = true;

				// Si multi-thread no focus est disable
				if (!sci().MULTI_PICTUREBOX)
				{

					// ET qu'on est PAS focus, ON QUITTE !
					if (sci().Fenetre_FOCUS(0) != systeme().Memoire_MAP.Actu_Bitmap_PID[ID])
						YesItCan = false;
				}

				if (YesItCan)
				{
					if (sci().INST_INIT_GUI.DEPLACEMENT <= 0)
					{
						if (systeme().Memoire_MAP.Actu_Bitmap_Index[ID] > 0)
						{

							// L'index de l'objet + index TID parent trouve, on execute!
							if (sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[ID]].Identification_Objet.Handle_PARENT != 0)
							{
								// Tant que son TID est en vie, on continue d'actualiser!

								if (systeme().get_FPS(temps_precedent, ACU) > 0)
								{
									// Afficher le nombre de FPS
									sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[ID]].TEXTE = texte("SOFTWARE RENDERING - PTR:0x", reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[ID]].IMG_ID)), " FPS:", ACU, " RAM:", systeme().get_Memoire_libre(arrondi(noyau()._MEGA_OCTETS)), " Mb free " " CPU:", systeme().get_cpu_pourcent(), " %" " GPU: na%");

									ACU = 0;
									temps_precedent = chrono();
								}
								else
									ACU++;

								sci().Creer_PictureBox(systeme().Memoire_MAP.Actu_Bitmap_Index[ID], systeme().Memoire_MAP.Actu_Bitmap_PID[ID]);

								// CPCDOS_INSTANCE.SCI_INSTANCE.IUG_Updater(CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_TYPE(ID), _
								// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_PID(ID), _
								// CPCDOS_INSTANCE.SYSTEME_INSTANCE.MEMOIRE_MAP.Actu_Bitmap_Index(ID))
							}
						}
					}
					else
					{

						if (ccp().CCP_Lire_Variable("CPC_GUI.PICTUREBOX.MULTITHREAD.NOFOCUS", 3, systeme()._MAIN_CLE).valeur() == 1)
							sci().MULTI_PICTUREBOX = true;
						else
							sci().MULTI_PICTUREBOX = false;

						// En deplacement
					}
					// Can ?
				}
				// Reduit ?
			}
			if (debogage())
				journal(texte("[cpc_Blitter] Bitmap ID:", ID, " Picturebox(", systeme().Memoire_MAP.Actu_Bitmap_Index[ID], "):", sci().INST_INIT_GUI.GUI__PICTUREBOX[systeme().Memoire_MAP.Actu_Bitmap_Index[ID]].Identification_Objet.Nom), dbg().Couleur_Normal, DATE);
			// GUI_Mode
		}
	}
	sortir_section_critique();

	sci().Blitter_Video();

	ceder(0);

	return 0;
}

extern "C" int32_t cpc_create_viewport(int32_t context_ID, int32_t TailleX, int32_t TailleY)
{
	entrer_section_critique();

	// if TailleX > 2 AND TailleY > 2 then
	if (sci().IMGUI_mode)
	{
		if (debogage())
			journal(texte("[cpc_create_viewport] ImGUI video BITMAP ", TailleX, "x", TailleY, " ... "), dbg().Couleur_Action, DATE);
		sortir_section_critique();
		return 12316;
	}
	// End if

	if (debogage())
		journal(en_francais()
			? texte("[cpc_create_viewport] Creation d'un contexte video BITMAP ", TailleX, "x", TailleY, " ... ")
			: texte("[cpc_create_viewport] Creating video BITMAP context ", TailleX, "x", TailleY, " ... "), dbg().Couleur_Action, DATE);

	int32_t Resultat = systeme().Memoire_MAP.Creer_BITMAP_depuis_PTR(texte("Render_Context(ID:", context_ID, ",", TailleX, "x", TailleY, ")-", noyau().get_ThreadEnCours() * 1024), image_creer(TailleX, TailleY, rvb(50, 150, 250), 32), static_cast<int32_t>(noyau().get_ThreadEnCours() * 1024), context_ID, TailleX, TailleY);

	if (Resultat > 0)
	{
		if (debogage())
			journal(texte("[cpc_create_viewport] [OK] ID:", Resultat, " [0x", Chaine::hexa(reinterpret_cast<uint32_t>(systeme().Memoire_MAP.Recuperer_BITMAP_PTR(Resultat)), 8), "]"), dbg().Couleur_OK);
	}
	else
	{
		Resultat = 0;
		if (debogage())
			journal(selon_langue("[cpc_create_viewport] [ERREUR] Impossible de creer le bitmap", "[cpc_create_viewport] [ERROR] Unable to create bitmap"), dbg().Couleur_ERREUR, DATE);
	}

	sortir_section_critique();
	return Resultat;
}

extern "C" int32_t cpc_Creer_Contexte(int32_t TailleX, int32_t TailleY)
{
	return cpc_create_viewport(0, TailleX, TailleY);
}

extern "C" int32_t cpc_get_id_from_handle(int32_t win_handle)
{
	// Obtenir l'ID du contexte depuis le numero de handle de la fenetre

	// Ajouter le context ID a la fenetre
	if (win_handle > 0)
	{
		for (int32_t index = 0; index <= noyau()._MAX_GUI_FENETRE; index++)
		{
			if (sci().INST_INIT_GUI.GUI__FENETRE[index].Identification_Objet.Handle == static_cast<uint32_t>(win_handle))
				return sci().INST_INIT_GUI.GUI__FENETRE[index].Identification_Objet.context_id;
		}
	}

	journal(texte("[cpc_get_id_from_handle] [ERROR] context id from ", win_handle, " handle window not found"), dbg().Couleur_ERREUR, DATE);

	return 0;
}

extern "C" void* cpc_get_viewport_ptr(int32_t ID_bitmap)
{
	entrer_section_critique();

	if (sci().IMGUI_mode)
	{

		void* buffer_screen = ecran_pixels();

		if (debogage())
			journal(texte("[cpc_get_viewport_ptr] ImGUI buffering ", Chaine::hexa(reinterpret_cast<uint32_t>(buffer_screen), 8), " ... "), dbg().Couleur_Action, SUITE | DATE);

		sortir_section_critique();
		return buffer_screen;
	}
	else if (ID_bitmap > 0 && ID_bitmap < 12316)
	{

		void* Resultat = nullptr;

		if (debogage())
			journal(en_francais()
				? texte("[cpc_get_viewport_ptr] Recuperation du contexte bitmap ID ", ID_bitmap, " ... ")
				: texte("[cpc_get_viewport_ptr] Getting bitmap context ID:", ID_bitmap, " ... "), dbg().Couleur_Action, SUITE | DATE);

		Resultat = systeme().Memoire_MAP.Recuperer_BITMAP_PTR(ID_bitmap);

		if (Resultat != nullptr)
		{
			if (debogage())
				journal(texte("Bitmap PTR [0x", Chaine::hexa(reinterpret_cast<uint32_t>(Resultat), 8), "] "), dbg().Couleur_ERREUR);
			void* BUFFER_CONTEXT = image_infos(Resultat).pixels;

			if (BUFFER_CONTEXT != nullptr)
			{
				// Le context bitmap est OK

				if (debogage())
					journal(texte(" [OK] Context PTR [0x", Chaine::hexa(reinterpret_cast<uint32_t>(BUFFER_CONTEXT), 8), "] "), dbg().Couleur_ERREUR);
				sortir_section_critique();
				return BUFFER_CONTEXT;
			}
			else
			{
				// Ah ... pas bon

				if (debogage())
					journal(selon_langue("[ERREUR] Impossible de recuperer le pointeur du bitmap, Probleme serieux!", "[ERROR] Unable to get bitmap pointer. Serious problem!"), dbg().Couleur_ERREUR, SUITE | DATE);
			}
		}
		else
		{
			// Le bitmap ne doit pas exister?
			if (debogage())
				journal(en_francais()
					? texte("[ERREUR] Impossible de recuperer le pointeur du bitmap ID:", ID_bitmap)
					: texte("[ERROR] Unable to get bitmap pointer ID:", ID_bitmap), dbg().Couleur_ERREUR, SUITE | DATE);
		}
	}

	sortir_section_critique();
	return nullptr;
}

extern "C" void* cpc_Obtenir_Zone_Contexte(int32_t ID_bitmap)
{
	return cpc_get_viewport_ptr(ID_bitmap);
}

extern "C" char* cpc_CCP_Exec_Commande_ret(const char* Commande, int32_t niveau)
{
	afficher("Exec_RET !");
	Chaine CMD_shell(Commande);

	uint32_t Auth_Kernel = noyau().get_id_kernel();
	uint32_t Auth_OS = noyau().get_id_OS();
	uint32_t Auth_Utilisateur = noyau().get_id_Utilisateur();
	double _CLE_ = noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, 0, 0);

	// Generer une variable redirigee vide
	ccp().CpcdosCP_SHELL("set/ exec_ret = \\#NULL", _CLE_, 4, 330, texte(_CLE_, "N4->exec_ret"));

	// Executer la commande cpcdosC+ en stockant le resultat dans "exec_ret"
	ccp().CpcdosCP_SHELL(Chaine(CMD_shell), _CLE_, niveau, 330, texte(_CLE_, "N4->exec_ret"));

	// Recuperer le resultat de la commande
	Chaine Resultat = ccp().CCP_Lire_Variable("exec_ret", 4, _CLE_);

	afficher(texte("****** RETOUUR : ", Resultat));
	char* Variable = static_cast<char*>(malloc(static_cast<uint32_t>(Resultat.longueur() + 1)));
	strcpy(Variable, Resultat.texte());
	return Variable;
}

extern "C" void cpc_CCP_Exec_Commande(const char* Commande, int32_t niveau)
{
	Chaine CMD_shell(Commande);
	ccp().CpcdosCP_SHELL(Chaine(CMD_shell), systeme()._MAIN_CLE, niveau, 0, "");
}

extern "C" void cpc_CCP_Exec_Commande_CLE(const char* Commande, int32_t niveau, double cle)
{
	Chaine CMD_shell(Commande);
	ccp().CpcdosCP_SHELL(Chaine(CMD_shell), cle, niveau, 0, "");
}

extern "C" char* cpc_CCP_Lire_Variable_CLE(const char* NomVariable, int32_t niveau, double cle)
{
	Chaine NomVariable_str(NomVariable);
	Chaine Resultat = ccp().CCP_Lire_Variable(NomVariable_str, niveau, cle);
	char* Variable = static_cast<char*>(malloc(static_cast<uint32_t>(Resultat.longueur() + 1)));
	strcpy(Variable, Resultat.texte());
	return Variable;
}

extern "C" char* cpc_CCP_Lire_Variable(const char* NomVariable, int32_t niveau)
{
	Chaine NomVariable_str(NomVariable);
	Chaine Resultat;
	{
		uint32_t Auth_Kernel = noyau().get_id_kernel();
		uint32_t Auth_OS = noyau().get_id_OS();
		uint32_t Auth_Utilisateur = noyau().get_id_Utilisateur();
		double _CLE_ = noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, 0, 0);

		Resultat = ccp().CCP_Lire_Variable(NomVariable_str, niveau, _CLE_);
	}
	char* Variable = static_cast<char*>(malloc(static_cast<uint32_t>(Resultat.longueur() + 1)));
	strcpy(Variable, Resultat.texte());
	return Variable;
}

extern "C" int32_t cpc_CCP_Exec_Thread_cpc(const char* /*Commande*/, int32_t /*Priorite*/)
{
	// Dim CMD_shell as String = *Commande

	// if Priorite = 0 then ' Non multithread
	// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("EXE/ " & CMD_shell, CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAIN_CLE, 5, 0, "")
	// elseif Priorite = 1 then ' Priorite faible
	// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("CMD/ /THREAD[MIN] EXE/ &+ " & CMD_shell, CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAIN_CLE, 5, 0, "")
	// elseif Priorite = 2 then ' standard
	// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("CMD/ /THREAD[STD] EXE/ &+ " & CMD_shell, CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAIN_CLE, 5, 0, "")
	// elseif Priorite = 3 then ' Haute
	// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL("CMD/ /THREAD[MAX] EXE/ &+ " & CMD_shell, CPCDOS_INSTANCE.SYSTEME_INSTANCE._MAIN_CLE, 5, 0, "")
	// end if
	// cpc_CCP_Exec_Thread_cpc = 1 ' doit retourner un numero ID du thread
	return 0;
}

extern "C" char* cpc_Exec_en_cours(int32_t ARG)
{
	if (ARG == 0)
		return noyau()._REPERTOIRE_EXEC.donnees;
	else if (ARG == 1)
		return noyau()._REPERTOIRE_NOYAU.donnees;
	return nullptr;
}

extern "C" void cpc_cpinti_debug_cpinticore(const char* Texte, int32_t NiveauAlerte)
{
	cpc_cpinti_debug_plus_cpinticore(Texte, 1, 1, NiveauAlerte, 0, 1, 0, 1110, "");
}

extern "C" void cpc_cpinti_debug_plus_cpinticore(const char* Texte, int32_t /*Ecran*/, int32_t DansLeLOG, int32_t NiveauAlerte, int32_t Retour, int32_t CRetLF, int32_t AfficherDate, int32_t Complements, const char* Fichier)
{
	// IF CPCDOS_INSTANCE.SYSTEME_INSTANCE.get_DBG_DEBUG() > 0 Then
	// cpinti.CPINTI_DEBUG_C(Texte, Texte, "", "", 0, NiveauAlerte)
	// else

	int32_t Empl_chr13 = 0;
	int32_t Empl_chr10 = 0;
	int32_t RetourDeLigneDebug = dbg().CRLF;
	Chaine Separation;
	Chaine Texte_Debug_Cpcdos(Texte);
	Chaine Fichier_Debug(Fichier);

	if (NiveauAlerte == dbg().Alerte_Surbrille)	// - - - - - 0
		NiveauAlerte = dbg().Couleur_SURBRILLE;
	else if (NiveauAlerte == dbg().Alerte_Normal)	// - - - - 1
		NiveauAlerte = dbg().Couleur_Normal;
	else if (NiveauAlerte == dbg().Alerte_Validation)	// - - 2
		NiveauAlerte = dbg().Couleur_VALIDATION;
	else if (NiveauAlerte == dbg().Alerte_Avertissement)	// - 3
		NiveauAlerte = dbg().Couleur_AVERTISSEMENT;
	else if (NiveauAlerte == dbg().Alerte_Erreur)	// - - - - 4
		NiveauAlerte = dbg().Couleur_ERREUR;
	else if (NiveauAlerte == dbg().Alerte_OK)	// - - - - - - 4
		NiveauAlerte = dbg().Couleur_OK;
	else if (NiveauAlerte == dbg().Alerte_Action)	// - - - - 5
		NiveauAlerte = dbg().Couleur_Action;
	else
		NiveauAlerte = dbg().Couleur_Action;	// - - - - - - - - +

	for (int32_t Boucleechr1310 = 0; Boucleechr1310 <= 32; Boucleechr1310++)
	{

		Empl_chr13 = Texte_Debug_Cpcdos.cherche("\r");

		Empl_chr10 = Texte_Debug_Cpcdos.cherche("\n");

		if (Empl_chr13 + Empl_chr10 < 1)
			break;

		int32_t _CHR13 = 0;
		int32_t _CHR10 = 0;

		if (Empl_chr13 > 0 && Empl_chr10 > 0)	// CR et LF
		{
			if (Empl_chr13 < Empl_chr10)	// S'il y a 13 & 10
			{
				if (Empl_chr13 + 1 == Empl_chr10)	// Verifier s'il est juste derriere
				{
					Separation = Texte_Debug_Cpcdos.milieu(1, Empl_chr13 - 1);
					Texte_Debug_Cpcdos = Texte_Debug_Cpcdos.milieu(Empl_chr13 + 2);
					RetourDeLigneDebug = dbg().CRLF;	// Nouvelle ligne!
				}
				else
					_CHR13 = 1;	// GOTO _CHR13 ' 13 est encore bien avant 10 !
			}
			else
				_CHR10 = 1;	// Goto _CHR10 ' 10 est avant 13, aucune coherence, on le saute!
		}

		if (Empl_chr13 > 0 || _CHR13 == 1)	// CR
		{

			Separation = Texte_Debug_Cpcdos.milieu(1, Empl_chr13 - 1);
			Texte_Debug_Cpcdos = Texte_Debug_Cpcdos.milieu(Empl_chr13 + 1);
			RetourDeLigneDebug = dbg().CR;	// On retourne a debut en restant sur la meme ligne
		}

		if (Empl_chr10 > 0 || _CHR10 == 1)	// LF
		{

			Separation = Texte_Debug_Cpcdos.milieu(1, Empl_chr10 - 1);
			Texte_Debug_Cpcdos = Texte_Debug_Cpcdos.milieu(Empl_chr10 + 1);
			RetourDeLigneDebug = dbg().CRLF;	// Nouvelle ligne!
		}

		// IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = 0 then
		journal(Separation, Journal{ 1, DansLeLOG, NiveauAlerte, Retour, RetourDeLigneDebug, AfficherDate, Complements, Fichier_Debug.texte() });
	}

	// IF CPCDOS_INSTANCE.SCI_INSTANCE.GUI_Mode = 0 then
	journal(Texte_Debug_Cpcdos, Journal{ 1, DansLeLOG, NiveauAlerte, Retour, CRetLF, AfficherDate, Complements, Fichier_Debug.texte() });
	// End if
}

extern "C" int32_t cpc_cpinti_Fichier_Existe(const char* Chemin)
{
	return noyau().Fichier_Existe(Chemin) ? -1 : 0;
}

extern "C" uint32_t cpc_cpinti_Lire_Fichier_complet(const char* Chemin, const char* /*Mode*/, char* retour_str)
{
	Chaine Retour;
	Retour = noyau().Lire_fichier_complet(Chemin);

	memcpy(retour_str, Retour.texte(), static_cast<size_t>(Retour.longueur()));
	retour_str[Retour.longueur()] = 0;

	return static_cast<uint32_t>(Retour.longueur());
}

extern "C" uint32_t cpc_cpinti_Taille_Fichier(const char* Chemin)
{
	return noyau().Taille_Fichier(Chemin);
}

extern "C" void cpc_cpinti_sleep_us(uint32_t Temps_us)
{
	ceder(arrondi_u(static_cast<double>(Temps_us) / 1000));
}

extern "C" void cpc_cpinti_sleep_ms(uint32_t Temps_ms)
{
	ceder(Temps_ms);
	// CPintiCore_instance.doevents(Temps_ms * 1000)
}

extern "C" void cpc_cpinti_sleep_sec(uint32_t Temps_sec)
{
	ceder(Temps_sec * 1000);
	// CPintiCore_instance.doevents(Temps_sec * 1000000)
}

extern "C" double cpc_cpinti_Obtenir_Temps_ms(double Temps_av)
{
	if (Temps_av > 0)
		return chrono() * 1000 - Temps_av;
	else
		return chrono() * 1000;
}

extern "C" uint32_t cpc_Thread_En_Cours()
{
	return noyau().get_ThreadEnCours();
}

extern "C" bool cpc_supprimer_Thread(uint32_t TID, bool force)
{
	return noyau().Fermer_thread(0, TID, force) != 0;
}

extern "C" void cpc_doevents(uint32_t temps)
{
	ceder(temps);
}

extern "C" void cpc_EntrerSectionCritique()
{
	entrer_section_critique();
}

extern "C" void cpc_SortirSectionCritique()
{
	sortir_section_critique();
}

int32_t Exec_WRAPPER(int32_t FunctionID, double _CLE_, const Chaine& _ARG_1, int32_t _ARG_2, void* _ARG_3, void* _ARG_4, void* _ARG_5)
{
	// Cette fonction permet d'executer une FunctionID cree dans le CONTRIB

	return Wrapper_Cpcdos::cpinti_WRAPPER(FunctionID, _CLE_, _ARG_1.donnees, _ARG_2, _ARG_3, _ARG_4, _ARG_5);
}
