/*  Valeurs de depart des types du noyau, pour un objet deja rempli de zeros,
    et liberation de leurs chaines. */

#ifndef VALEURS_H
#define VALEURS_H
#include "types.h"

inline void valeurs_initiales(_DEBUG_Cpcdos_OSx__& o)
{
	o.SIGN_CPCDOS = 1111;
	o.SIGN_PRINTF = 1110;
	o.SIGN_CPINTICORE = 1100;
	o.SIGN_CONS = 11;
	o.SIGN_TELNET = 1000;
	o.Ecran = 1;
	o.Log = 1;
	o.Couleur_Normal = 7;
	o.Couleur_SURBRILLE = 15;
	o.Couleur_VALIDATION = 10;
	o.Couleur_AVERTISSEMENT = 14;
	o.Couleur_ERREUR = 12;
	o.Couleur_OK = 3;
	o.Couleur_Action = 6;
	o.Alerte_Normal = 1;
	o.Alerte_Validation = 2;
	o.Alerte_Avertissement = 3;
	o.Alerte_Erreur = 4;
	o.Alerte_OK = 5;
	o.Alerte_Action = 6;
	o.NoCRLF = 1;
	o.CR = 2;
	o.AvecDate = 1;
}

inline void valeurs_initiales(_TYPES_Cpcdos_OSx__& o)
{
	o._RTC_Nom_Jour[0] = "Dimanche";
	o._RTC_Nom_Jour[1] = "Lundi";
	o._RTC_Nom_Jour[2] = "Mardi";
	o._RTC_Nom_Jour[3] = "Mercredi";
	o._RTC_Nom_Jour[4] = "Jeudi";
	o._RTC_Nom_Jour[5] = "Vendredi";
	o._RTC_Nom_Jour[6] = "Samedi";
	o._RTC_Nom_Jour[7] = "Dimanche";
	o._RTC_Nom_Jour_min[0] = "Dim";
	o._RTC_Nom_Jour_min[1] = "Lun";
	o._RTC_Nom_Jour_min[2] = "Mar";
	o._RTC_Nom_Jour_min[3] = "Mer";
	o._RTC_Nom_Jour_min[4] = "Jeu";
	o._RTC_Nom_Jour_min[5] = "Ven";
	o._RTC_Nom_Jour_min[6] = "Sam";
	o._RTC_Nom_Jour_min[7] = "Dim";
	o._RTC_Nom_Jour_EN[0] = "Sunday";
	o._RTC_Nom_Jour_EN[1] = "Monday";
	o._RTC_Nom_Jour_EN[2] = "Thesday";
	o._RTC_Nom_Jour_EN[3] = "Wednesday";
	o._RTC_Nom_Jour_EN[4] = "Thursday";
	o._RTC_Nom_Jour_EN[5] = "Friday";
	o._RTC_Nom_Jour_EN[6] = "Saturday";
	o._RTC_Nom_Jour_EN[7] = "Sunday";
	o._RTC_Nom_Jour_EN_min[0] = "Sun";
	o._RTC_Nom_Jour_EN_min[1] = "Mon";
	o._RTC_Nom_Jour_EN_min[2] = "Tue";
	o._RTC_Nom_Jour_EN_min[3] = "Wed";
	o._RTC_Nom_Jour_EN_min[4] = "Thu";
	o._RTC_Nom_Jour_EN_min[5] = "Fri";
	o._RTC_Nom_Jour_EN_min[6] = "Sat";
	o._RTC_Nom_Jour_EN_min[7] = "Sun";
	o._RTC_Separateur[0] = "/";
	o._RTC_Separateur[1] = "\\";
	o._RTC_Separateur[2] = ".";
	o._RTC_Separateur[3] = "-";
	o._RTC_Separateur[4] = ":";
	o._RTC_Secondes = "SS";
	o._RTC_Minutes = "MM";
	o._RTC_Heure = "HH";
	o._RTC_Jour[0] = "DD";
	o._RTC_Jour[1] = "JJ";
	o._RTC_MOIS = "MM";
	o._RTC_ANNEE[0] = "YY";
	o._RTC_ANNEE[1] = "YYYY";
	o._RTC_ANNEE[2] = "AA";
	o._RTC_ANNEE[3] = "AAAA";
}

inline void valeurs_initiales(_CONSOLE_Cpcdos_OSx__& o)
{
	o.CPinti_MENU = true;
	o.CPinti_DebugMode = -1;
	o.Niveau = 2;
	o.debugmode = 1;
}

inline void valeurs_initiales(_Context_menu_properties& o)
{
	o.enabled = true;
	o.action = "NULL";
}

inline void valeurs_initiales(_Context_menu_& o)
{
	o._Space_items = 12;
	o.red = 210;
	o.green = 210;
	o.blue = 210;
	for (auto& x : o.item_list) valeurs_initiales(x);
}

inline void valeurs_initiales(Proprietes_Objet& o)
{
	o.EV_Click = true;
	o.EV_MouseEnter = true;
	o.EV_MouseMove = true;
	o.EV_MouseLeave = true;
	o.EV_MouseClick = true;
	o.EV_KeyPress = true;
	o.EV_KeyEnter = true;
	o.EV_Resize = true;
	o.Fermable = true;
	o.Sizeable = true;
	o.Sizeable_ANGL = true;
	o.Reductable = true;
	valeurs_initiales(o.OBJ_context_menu);
}

inline void valeurs_initiales(Cpcdos_GUI__FENETRE& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__BOUTON& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__PICTUREBOX& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__TEXTBLOCK& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__TEXTBOX& o)
{
	valeurs_initiales(o.PROP_TYPE);
	o.Sel_Ancre = -1;
	o.Sel_Debut = -1;
	o.Sel_Fin = -1;
}

inline void valeurs_initiales(Cpcdos_GUI__PROGRESSBAR& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__CHECKBOX& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__EXPLORER& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(Cpcdos_GUI__LISTBOX& o)
{
	valeurs_initiales(o.PROP_TYPE);
}

inline void valeurs_initiales(CPCDOS_GUI_INIT__& o)
{
	valeurs_initiales(o.TEMP_GUI__FENETRE);
	valeurs_initiales(o.TEMP_GUI__BOUTON);
	valeurs_initiales(o.TEMP_GUI__PICTUREBOX);
	valeurs_initiales(o.TEMP_GUI__TEXTBLOCK);
	valeurs_initiales(o.TEMP_GUI__TEXTBOX);
	valeurs_initiales(o.TEMP_GUI__PROGRESSBAR);
	valeurs_initiales(o.TEMP_GUI__CHECKBOX);
	valeurs_initiales(o.TEMP_GUI__EXPLORER);
	valeurs_initiales(o.TEMP_GUI__LISTBOX);
	for (auto& x : o.GUI__FENETRE) valeurs_initiales(x);
	for (auto& x : o.GUI__BOUTON) valeurs_initiales(x);
	for (auto& x : o.GUI__PICTUREBOX) valeurs_initiales(x);
	for (auto& x : o.GUI__TEXTBLOCK) valeurs_initiales(x);
	for (auto& x : o.GUI__TEXTBOX) valeurs_initiales(x);
	for (auto& x : o.GUI__PROGRESSBAR) valeurs_initiales(x);
	for (auto& x : o.GUI__CHECKBOX) valeurs_initiales(x);
	for (auto& x : o.GUI__EXPLORER) valeurs_initiales(x);
	for (auto& x : o.GUI__LISTBOX) valeurs_initiales(x);
}

inline void valeurs_initiales(_SCI_Cpcdos_OSx__& o)
{
	valeurs_initiales(o.NULL_PROP_TYPE);
	valeurs_initiales(o.NULL_GUI__FENETRE);
	valeurs_initiales(o.NULL_GUI__BOUTON);
	valeurs_initiales(o.NULL_GUI__PICTUREBOX);
	valeurs_initiales(o.NULL_GUI__TEXTBLOCK);
	valeurs_initiales(o.NULL_GUI__TEXTBOX);
	valeurs_initiales(o.NULL_GUI__PROGRESSBAR);
	valeurs_initiales(o.NULL_GUI__CHECKBOX);
	valeurs_initiales(o.NULL_GUI__EXPLORER);
	valeurs_initiales(o.NULL_GUI__LISTBOX);
	valeurs_initiales(o.ContextMenu_INSTANCE);
	valeurs_initiales(o.INST_INIT_GUI);
}

inline void valeurs_initiales(_SHELL_Cpcdos_OSx__&)
{
}

inline void valeurs_initiales(_cpuid_& o)
{
	o.CPU_Intel = 1;
	o.CPU_AMD = 2;
	o.CPU_CYTRIX = 3;
}

inline void valeurs_initiales(_FONT_& o)
{
	o.fonts_number_MAX = 24;
}

inline void valeurs_initiales(_SYSTEME_Cpcdos_OSx__& o)
{
	o.DBG_DEBUG = 1;
	o.DBG_PRINTF = 1;
	o.DBG_CPINTI = 1;
	o.Resolution_X = -1;
	o.Resolution_Y = -1;
	o.CONS_X = -1;
	o.CONS_Y = -1;
	o.Bits_Par_Pixels = -1;
	o.Octets_Par_Pixels = -1;
	o.ModeResolution = -1;
	o.Taille_memoire = -1;
	o.Frequence = -1;
	o.DriverVideo = "<Non installe/Not installed>";
	valeurs_initiales(o.cpuid);
	valeurs_initiales(o.font_manager);
	o.font_id_handle = 2222;
	o.Ignore_FLOPPY_A = true;
	o.Ignore_FLOPPY_B = true;
	o.CURSEUR_LOAD_POS_X = 14;
	o.CURSEUR_Resize_Siz_X = 19;
	o.CURSEUR_Resize_Siz_Y = 19;
	o.CURSEUR_Resize_zone_X = 50;
	o.CURSEUR_Resize_zone_Y = 50;
	o.Mouse_max_Speed = 0.02;
	o.Mouse_min_Speed = 10.0;
	o.Mouse_inertia_Speed = 300.0;
	o.Mouse_constant_Speed = 8.0;
}

inline void valeurs_initiales(__Noyau_Cpcdos_OSx__& o)
{
	o.ID_KERNEL = 1;
	o.ID_OS = 8;
	o.ID_UTIL = 1;
	o._NOM_OS = "<Sans OS/No OS>";
	valeurs_initiales(o.DEBUG_INSTANCE);
	valeurs_initiales(o.TYPES_INSTANCE);
	valeurs_initiales(o.CONSOLE_INSTANCE);
	valeurs_initiales(o.SCI_INSTANCE);
	valeurs_initiales(o.SHELLCCP_INSTANCE);
	valeurs_initiales(o.SYSTEME_INSTANCE);
}

inline void valeurs_initiales(_FICHER_DOSSIER_& o)
{
	o.path = ".";
}

// Rend la memoire des String
inline void liberer(_CCP_CMD__& o)
{
	o._COMMANDE_.vider();
	o.Param_2.vider();
	o.Retour_CMD.vider();
	o.RetourVAR.vider();
	o.Commande.vider();
	o.Param.vider();
	o.OnCherche.vider();
	o.Message_erreur.vider();
	o.CommandesAide.vider();
	o.Mess_Aide.vider();
	o.Aide_Retour.vider();
	o.EXEC_FONCTION_FICHIER.vider();
	o.Nom_Fichier_DBG.vider();
}

inline void valeurs_initiales(_CCP_CMD__&)
{

}

// Rend la memoire des String
inline void liberer(_CCP_IUG__& o)
{
	o.IUG_CREATION_FENETRE.vider();
	o.IUG_CREATION_BOUTON.vider();
	o.IUG_CREATION_PICTUREBOX.vider();
	o.IUG_CREATION_TEXTEBOX.vider();
	o.IUG_CREATION_TEXTEBLOCK.vider();
	o.IUG_CREATION_PROGRESSBAR.vider();
	o.IUG_CREATION_CHECKBOX.vider();
	o.IUG_CREATION_EXPLORER.vider();
	o.IUG_CREATION_LISTBOX.vider();
	o.GUI__PROC_PARENT.vider();
	o.GUI__THREAD_PARENT.vider();
	o.GUI__Fenetre_PARENT.vider();
	o.GUI__Nom.vider();
	o.GUI__PROP_TYPE.vider();
	o.GUI__PROP_TITRE.vider();
	o.GUI__PROP_TEXTE.vider();
	o.GUI__PROP_TYPE_Ombre_RVB.vider();
	o.GUI__PROP_COULEURALPHA.vider();
	o.GUI__PROP_COULEURTITRE.vider();
	o.GUI__PROP_COULEURTEXTE.vider();
	o.GUI__PROP_COULEURFENETRE.vider();
	o.GUI__PROP_COULEURFOND.vider();
	o.GUI__PROP_COULEUR.vider();
	o.GUI__PROP_EditBar.vider();
	o.GUI__PROP_EditBar_L.vider();
	o.GUI__PROP_ICONE.vider();
	o.GUI__PROP_BT_CLOSE.vider();
	o.GUI__PROP_BT_SIZEUP.vider();
	o.GUI__PROP_BT_SIZEDOWN.vider();
	o.GUI__PROP_BT_REDUCT.vider();
	o.GUI__PROP_IMGTITRE.vider();
	o.GUI__PROP_IMAGE.vider();
	o.GUI__PROP_IMAGE_ANCIEN.vider();
	o.GUI__PROP_EVENEMENT.vider();
	o.GUI__PROP_EVENEMENT_DISPO.vider();
}

inline void valeurs_initiales(_CCP_IUG__&)
{

}

#endif
