#include "noyau.h"
#include <stdio.h>
#include <time.h>
#include "pixels.h"

// libzip : declarations minimales, la bibliotheque est livree sans ses en-tetes
struct zip_file;
struct InfosZip		// struct zip_stat
{
	uint64_t valid;
	const char* name;
	uint64_t index, size, comp_size;
	time_t mtime;
	uint32_t crc;
	uint16_t comp_method, encryption_method;
	uint32_t flags;
};
enum { ZIP_CHECKCONS = 4, ZIP_STAT_SIZE = 4 };
extern "C" {
	zip*        zip_open(const char* nom, int options, int* erreur);
	int         zip_close(zip* z);
	int64_t     zip_get_num_entries(zip* z, uint32_t options);
	const char* zip_get_name(zip* z, uint64_t index, uint32_t options);
	int         zip_stat_index(zip* z, uint64_t index, uint32_t options, InfosZip* infos);
	zip_file*   zip_fopen_index(zip* z, uint64_t index, uint32_t options);
	int64_t     zip_fread(zip_file* f, void* donnees, uint64_t taille);
	int         zip_fclose(zip_file* f);
}


// Contient des fonctions et variables concernant
// Cpcdos en general

// Par Sebastien FAVIER
// Reecriture le 13/10/2016
// Mise a jour le 16/10/2018

// 16-10-2018	: Adaptation 2.1 beta 1.1
// 31-10-2017	: AJOUT des LTRIM et RTRIM sur les tabulations, espaces et CR & LF des noms de fichiers/path

// Developpe par : SPinti Software - Sebastien FAVIER
// Copyright(C)Spinti Software. SPinti Software(TM)
// Source protege par les droits d'auteur (Dossier No:J8781B5)

// Wrapper de compatibilite
extern "C" double nearbyint(double x)	{ return rint(x); }

void __Noyau_Cpcdos_OSx__::Generer_id_kernel()
{
	// Cette fonction permet de generer un ID_KERNEL unique entre 1000 et 9999
	// qui servira pour autentification de base du systeme via l'instance en cours
	// Ce qui permet aussi l'instance propre de plusieurs simultanes ;)

	ID_KERNEL = arrondi_u(floor(Generer_RND(1, 15)));
}

double __Noyau_Cpcdos_OSx__::Generer_cle_NIV_1(uint32_t id_Kernel, uint32_t id_OS, uint32_t id_Util)
{
	// Generer une cle finale de niveau 1 (Kernel, OS, Utilisateur)
	Chaine kernel = Chaine::binaire(id_Kernel, 4);	// 4 bits
	Chaine os = Chaine::binaire(id_OS, 4);	// 4 bits
	Chaine User = Chaine::binaire(id_Util, 8);	// 8 bits

	return texte("&B", kernel, os, User).valeur();	// assembler les bits + convertir en decimal double
}

double __Noyau_Cpcdos_OSx__::Generer_cle_NIV_2(uint32_t id_PID, uint32_t id_TID)
{
	// Generer une cle finale de niveau 1 (Kernel, OS, Utilisateur)
	Chaine pid = Chaine::binaire(id_PID, 8);	// 8 bits
	Chaine tid = Chaine::binaire(id_TID, 12);	// 12 bits

	return texte("&B", pid, tid).valeur();	// assembler les bits + convertir en decimal double
}

double __Noyau_Cpcdos_OSx__::Generer_cle_ASM(double CLE_NIV_1, double CLE_NIV_2)
{
	// Generer une cle finale de niveau 1 (Kernel, OS, Utilisateur)
	Chaine cle_1 = Chaine::binaire(CLE_NIV_1);	// 16 bits
	Chaine cle_2 = Chaine::binaire(CLE_NIV_2);	// 20 bits

	return texte("&B", cle_1, cle_2).valeur();	// assembler les bits + convertir en decimal double
}

double __Noyau_Cpcdos_OSx__::Generer_cle(uint32_t id_Kernel, uint32_t id_OS, uint32_t id_Util, uint32_t id_PID, uint32_t id_TID)
{
	// Generer une cle finale de niveau 1 (Kernel, OS, Utilisateur)
	Chaine kernel = Chaine::binaire(id_Kernel, 4);	// 4 bits
	Chaine os = Chaine::binaire(id_OS, 4);	// 4 bits
	Chaine User = Chaine::binaire(id_Util, 8);	// 8 bits

	Chaine pid = Chaine::binaire(id_PID, 8);	// 8 bits
	Chaine tid = Chaine::binaire(id_TID, 12);	// 12 bits

	return texte("&B", kernel, os, User, pid, tid).valeur();	// Assembler les bits + convertir en decimal double
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_kernel()
{
	// Cette fonction importante, permet de retourner le numero d'identification du kernel
	// genere precedement

	return ID_KERNEL;
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_kernel(double CLE)
{
	// Extraire le numero ID du kernel

	return arrondi_u(texte("&B", Chaine::binaire(CLE, 36).milieu(1, 4)).valeur());
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_OS()
{
	// Extraire le numero ID de l'OS
	return ID_OS;
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_OS(double CLE)
{
	// Extraire le numero ID de l'OS
	return arrondi_u(texte("&B", Chaine::binaire(CLE, 36).milieu(5, 4)).valeur());
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_Utilisateur()
{
	// Extraire le numero ID de l'USER
	return ID_UTIL;
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_Utilisateur(double CLE)
{
	// Extraire le numero ID de l'USER
	return arrondi_u(texte("&B", Chaine::binaire(CLE, 36).milieu(9, 8)).valeur());
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_PID(double CLE)
{
	// Extraire le numero ID du processus
	return arrondi_u(texte("&B", Chaine::binaire(CLE, 36).milieu(17, 8)).valeur());
}

uint32_t __Noyau_Cpcdos_OSx__::get_id_TID(double CLE)
{
	// Extraire le numero ID du Thread
	return arrondi_u(texte("&B", Chaine::binaire(CLE, 36).milieu(25, 12)).valeur());
}

double __Noyau_Cpcdos_OSx__::Generer_RND(double Debut, double Fin)
{
	// Cette fonction permet de generer un nombre aleratoire sur une intervalle personnalisee

	return hasard() * (Fin - Debut) + Debut;
}

int32_t __Noyau_Cpcdos_OSx__::Generer_Handle()
{
	// Cette fonction permet de donner un numero au hasard a un objet graphique, sans
	// jamais redonner le meme tant qu'il en reste (de 100 a 999)

	static int8_t Handle_Donne[1000];
	static int32_t Nombre_Donnes;
	int32_t Handle = arrondi(floor(Generer_RND(100, 1000)));

	if (Nombre_Donnes >= 900)
	{
		// Tous donnes, on recommence
		for (int32_t Boucle = 100; Boucle <= 999; Boucle++)
			Handle_Donne[Boucle] = 0;
		Nombre_Donnes = 0;
	}

	while (Handle_Donne[Handle] == 1)
	{
		Handle++;
		if (Handle > 999)
			Handle = 100;
	}

	Handle_Donne[Handle] = 1;
	Nombre_Donnes++;

	return Handle;
}

bool __Noyau_Cpcdos_OSx__::get_En_Charge()
{
	if (systeme().CURSEUR_LOAD_AFFICHER_STACK > 0)
		return true;
	else
		return false;
}

void __Noyau_Cpcdos_OSx__::En_Charge(bool oui)
{
	// Ce qui permet d'indiquer qu'un module est en charge
	// pour ameliorer la repartition des taches et aussi afficher le sablier

	if (oui)
		systeme().CURSEUR_LOAD_AFFICHER_STACK++;
	else
		systeme().CURSEUR_LOAD_AFFICHER_STACK--;

	if (sci().GUI_Exec && sci().GUI_Mode)
	{
		// Forcer le blittage uniquement s'il y a 1 ou 0 en load
		if (systeme().CURSEUR_LOAD_AFFICHER_STACK == 0 || systeme().CURSEUR_LOAD_AFFICHER_STACK == 1)
			sci().Blitter_Video();
	}

	if (systeme().CURSEUR_LOAD_AFFICHER_STACK < 0)
		systeme().CURSEUR_LOAD_AFFICHER_STACK = 0;
}

uint32_t __Noyau_Cpcdos_OSx__::Creer_processus(_STRUCT_PROCESSUS_Cpcdos_OSx__& _STRUCT_PROCESSUS)
{
	uint32_t resultat = 0;
	// Cette focntion permet de creer un processus vierge, sans threads
	// NomProcessus	: Nom du processus
	// Retourne le numero de PID du processus (Genere par CPinti Core)

	entrer_section_critique();

	_STRUCT_PROCESSUS.Nom = texte(systeme().check_NomAutorise(_STRUCT_PROCESSUS.Nom.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false).milieu(1, 16), Chaine("\0", 1));

	// Dim NomProcessus_CHAR as CONST ZString PTR =

	_STRUCT_PROCESSUS.PROC_ID = cpinti::gestionnaire_tache::cpinti_creer_processus(get_id_kernel(), _STRUCT_PROCESSUS.OS_ID, _STRUCT_PROCESSUS.USER_ID, _STRUCT_PROCESSUS.PROC_ID_PARENT, _STRUCT_PROCESSUS.Nom.donnees);
	resultat = _STRUCT_PROCESSUS.PROC_ID;

	sortir_section_critique();
	return resultat;
}

bool __Noyau_Cpcdos_OSx__::Fermer_processus(uint32_t PID)
{
	// Cette fonction permet de fermer un processus et ses threads associes
	// PID		: Numero de PID du processus

	// Guard : eviter l'appel repetitif sur un processus deja arrete (supprime la boucle infinie de logs)
	if (cpinti::gestionnaire_tache::cpinti_get_etat_processus(get_id_kernel(), PID) == __ARRETE)
		return false;
	// Fermer completement le processus et ses threads associes + nettoyage memoire
	return cpinti::gestionnaire_tache::cpinti_arreter_processus(get_id_kernel(), PID);
}

int32_t __Noyau_Cpcdos_OSx__::Gerer_processus(uint32_t, int32_t)
{
	// Cette fonction permet de changer l'etat du processus
	// PID		: Numero de PID du processus
	// Action	:
	// __EN_EXECUTION 	= 83 	' 0x53
	// __EN_PAUSE 		= 101 	' 0x65
	// __EN_ATTENTE 	= 98 	' 0x62
	// __EN_ARRET 		= 70	' 0x46

	// Envoyer la requete a CPinti Core et retourner le resultat
	// Gerer_processus = CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_gerer_processus(get_id_kernel(), PID, Action)
	return 0;
}

void* EXEC_THREAD(void* arg)
{
	// Fonction "template" principal pour executer les threads

	// Bloquer toutes les interruptions
	entrer_section_critique();

	// Resultats d'execution
	int32_t Resultats = 0;

	// Convertir les arguments en tableau structure de thread
	Local<_STRUCT_THREAD_Cpcdos_OSx__> thread_struct(*static_cast<_STRUCT_THREAD_Cpcdos_OSx__*>(arg));

	// Afficher les informations
	journal("", dbg().Couleur_Normal);
	journal("", dbg().Couleur_Normal);
	journal(texte("[THREAD #", thread_struct.THREAD_ID, "]"), dbg().Couleur_VALIDATION);
	journal(" ", dbg().Couleur_Normal, SUITE);
	journal("Execution", dbg().Couleur_Action, DATE);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(")._eip        : '0x", Chaine::hexa(reinterpret_cast<uint32_t>(thread_struct.Fonction), 8), "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(")._esp        : '0x", Chaine::hexa(static_cast<uint32_t>(thread_struct.esp), 8), "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(")._stack      : '0x", Chaine::hexa(reinterpret_cast<uint32_t>(thread_struct.stack), 8), "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(").Nom         : '", thread_struct.Nom, "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(").PROC_ID     : '", thread_struct.PROC_ID, "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(").OS_ID       : '", thread_struct.OS_ID, "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(").USER_ID     : '", thread_struct.USER_ID, "'"), dbg().Couleur_Normal);

	journal(" * (", dbg().Couleur_Normal, SUITE);
	journal(texte("0x", adresse(&thread_struct)), dbg().Couleur_OK, SUITE);
	journal(texte(").THREAD_ID   : '", thread_struct.THREAD_ID, "'"), dbg().Couleur_Normal);
	journal("", dbg().Couleur_Normal);

	// NE rien executer si la structure est vide!
	if (thread_struct.PROC_ID == 0 && thread_struct.USER_ID == 0 && thread_struct.OS_ID == 0)
		journal("[ERROR] Structure thread vide!", dbg().Couleur_ERREUR, DATE);
	else
	{
		// Definir le point d'entre
		typedef int32_t (*FonctionThread)(_STRUCT_THREAD_Cpcdos_OSx__&);
		const FonctionThread Thread_execution = reinterpret_cast<FonctionThread>(thread_struct.Fonction);

		// Autoriser les interruptions
		sortir_section_critique();

		// ===== Executer le thread jusqu'a son arret =====

		Resultats = Thread_execution(thread_struct);

		// Bloquer toutes les interruptions
		entrer_section_critique();
	}

	// Afficher les informations a l'ecran
	journal("", dbg().Couleur_Normal);
	journal(texte("[THREAD #", thread_struct.THREAD_ID, "]"), dbg().Couleur_VALIDATION, SUITE);
	journal(texte(" a retourne le code '", Resultats, "'"), dbg().Couleur_SURBRILLE);
	journal(" ", dbg().Couleur_Normal, SUITE);
	journal(" Fin d'execution du thread, nettoyage memoire", dbg().Couleur_Action, DATE);
	journal(" ", dbg().Couleur_Normal, SUITE);

	// Autoriser les interruptions
	sortir_section_critique();

	// Fermer le thread
	noyau().Fin_thread(thread_struct.PROC_ID, thread_struct.THREAD_ID);

	return nullptr;
}

uint32_t __Noyau_Cpcdos_OSx__::Creer_thread(_STRUCT_THREAD_Cpcdos_OSx__& _STRUCT_THREAD)
{
	// Cette fonction permet de creer un nouveau thread DANS un processus specifie
	// NomThread	: Nom du thread
	// PID			: PID du processus parent (hebergeur)
	// Fonction	: Adresse memoire DEBUT de la fonction
	// _ARG_1,2,3,4	: Arguments pour le thread

	// Renvoie le numero TID du thread corrrespondant au processus
	_STRUCT_THREAD.Nom = texte(systeme().check_NomAutorise(_STRUCT_THREAD.Nom.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false).milieu(1, 16), Chaine("\0", 1));

	_STRUCT_THREAD.THREAD_ID = cpinti::gestionnaire_tache::cpinti_creer_thread(get_id_kernel(), _STRUCT_THREAD.OS_ID, _STRUCT_THREAD.USER_ID, _STRUCT_THREAD.PROC_ID, _STRUCT_THREAD.Nom.donnees, _STRUCT_THREAD.Priorite, EXEC_THREAD, _STRUCT_THREAD.ARG_CP, reinterpret_cast<uint32_t>(&_STRUCT_THREAD));

	return _STRUCT_THREAD.THREAD_ID;
}

void ptr_Update_TID(uint32_t adresse, uint32_t TID)
{
	// Cette fonction permet de mettre a jour le TID dans l'adresse memoire avant que le thread soit execute
	reinterpret_cast<_STRUCT_THREAD_Cpcdos_OSx__*>(adresse)->THREAD_ID = TID;
}

int32_t __Noyau_Cpcdos_OSx__::Fermer_thread(uint32_t PID, uint32_t TID, bool force)
{
	// Cette fonction permet de fermer un thread associe a un processus (envoie un signal)
	// PID		: Numero PID du processus
	// TID		: Numero TID du thread

	return cpinti::gestionnaire_tache::cpinti_arreter_thread(1, PID, TID, force) ? -1 : 0;
}

int32_t __Noyau_Cpcdos_OSx__::Fin_thread(uint32_t PID, uint32_t TID)
{
	// Cette fonction permet de finaliser l'execution d'un thread
	// PID		: Numero PID du processus
	// TID		: Numero TID du thread

	return cpinti::gestionnaire_tache::cpinti_fin_thread(1, PID, TID) ? -1 : 0;
}

uint32_t __Noyau_Cpcdos_OSx__::get_NombreThreads()
{
	// Cette fonction permet de fermer un thread associe a un processus (envoie un signal)
	// PID		: Numero PID du processus
	// TID		: Numero TID du thread

	return cpinti::gestionnaire_tache::cpinti_get_nombre_threads();
}

int32_t __Noyau_Cpcdos_OSx__::Gerer_thread(uint32_t, uint32_t, int32_t)
{
	// Cette fonction permet de gerer les threads
	// PID		: Numero PID du processus
	// TID		: Numero TID du thread
	// Action	:
	// __EN_EXECUTION 	= 83 	' 0x53
	// __EN_PAUSE 		= 101 	' 0x65
	// __EN_ATTENTE 	= 98 	' 0x62
	// __EN_ARRET 		= 70	' 0x46

	// Envoyer la requete a CPinti Core et recuperer le resultat
	// Gerer_thread = CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_gerer_thread(get_id_kernel(), PID, TID, Action)

	return 0;
}

Chaine __Noyau_Cpcdos_OSx__::get_Nom_Thread(uint32_t TID)
{
	// Cette fonction permet d'obtenir le nom d'un thread
	// TID		: Numero TID du thread
	// Retourne le nom du thread

	// Retourner en String
	return Chaine(cpinti::gestionnaire_tache::cpinti_get_nom_thread(TID));
}

uint32_t __Noyau_Cpcdos_OSx__::get_ThreadEnCours()
{
	// Cette fonction permet d'obtenir le nom d'un thread
	// PID		: Numero PID du processus
	// TID		: Numero TID du thread
	// Retourne le nom du thread

	return cpinti::gestionnaire_tache::get_ThreadEnCours();
}

Chaine __Noyau_Cpcdos_OSx__::get_Nom_Processus(uint32_t PID)
{
	// Cette fonction permet d'obtenir le nom d'un thread
	// PID		: Numero PID du processus
	// Retourne le nom du processus

	return Chaine(cpinti::gestionnaire_tache::cpinti_get_nom_processus(PID));
}

Chaine __Noyau_Cpcdos_OSx__::get_List_Processus(int32_t display)
{
	// Cette fonction permet d'obtenir la liste de processus

	// display :
	// 0 : Nom%CRLF%Nom%CRLF%Nom%CRLF%
	// 1 : Nom [threads]%CRLF%Nom [threads]%CRLF%Nom [threads]%CRLF%
	// 2 :
	// 3 :
	// 4 : Nom;nom;nom;
	// 5 : Nom [threads];Nom [threads];Nom [threads];
	// 6 :
	// 7 :

	Chaine Liste_Processus;
	for (int32_t boucle = 0; boucle <= systeme()._MAX_PROCESSUS; boucle++)
	{
		// Checker si le PID existe
		Chaine processus_name(cpinti::gestionnaire_tache::cpinti_get_nom_processus(static_cast<uint32_t>(boucle)));

		// S'il existe
		if (processus_name.longueur() > 1)
		{

			// Recuperer le nombre de threads du processus
			int32_t nb_thread = static_cast<int32_t>(cpinti::gestionnaire_tache::cpinti_get_nombre_thread_in_processus(static_cast<uint32_t>(boucle)));

			if (display == 0)
				Liste_Processus += texte(processus_name, CRLF);
			else if (display == 1)
				Liste_Processus += texte("[", nb_thread, " threads] ", processus_name, CRLF);
			else if (display == 2)
				Liste_Processus += texte("[PID ", boucle, "] [", nb_thread, " threads] '", processus_name, "'", CRLF);
			else if (display == 3)
			{
			}
			else if (display == 4)
				Liste_Processus += texte(processus_name, ";");
			else if (display == 5)
				Liste_Processus += texte("[", nb_thread, " threads] ", processus_name, ";");
			else if (display == 6)
				Liste_Processus += texte("[PID ", boucle, "] [", nb_thread, " threads] '", processus_name, "';");
			else if (display == 7)
			{
			}
		}
	}

	return Chaine(Liste_Processus);
}

Chaine __Noyau_Cpcdos_OSx__::get_List_PID(int32_t display)
{
	// Cette fonction permet d'obtenir la liste de PID

	// display :
	// 0 : Nom%CRLF%Nom%CRLF%Nom%CRLF%
	// 1 : Nom [threads]%CRLF%Nom [threads]%CRLF%Nom [threads]%CRLF%
	// 2 :
	// 3 :
	// 4 : Nom;nom;nom;
	// 5 : Nom [threads];Nom [threads];Nom [threads];
	// 6 :
	// 7 :

	Chaine Liste_Processus;
	for (int32_t boucle = 0; boucle <= systeme()._MAX_PROCESSUS; boucle++)
	{
		// Checker si le PID existe
		Chaine processus_name(cpinti::gestionnaire_tache::cpinti_get_nom_processus(static_cast<uint32_t>(boucle)));

		// S'il existe
		if (processus_name.longueur() > 1)
		{

			if (display == 0)
				Liste_Processus += texte(boucle, CRLF);
			else if (display == 1)
			{
			}
			else if (display == 2)
			{
			}
			else if (display == 3)
			{
			}
			else if (display == 4)
				Liste_Processus += texte(boucle, ";");
			else if (display == 5)
			{
			}
			else if (display == 6)
			{
			}
			else if (display == 7)
			{
			}
		}
	}

	return Chaine(Liste_Processus);
}

int32_t __Noyau_Cpcdos_OSx__::get_pid_by_name_process(const Chaine& process_name)
{
	// Cette fonction permet d'obtenir le nom d'un thread
	// PID		: Numero PID du processus
	// Retourne le nom du processus
	// display :
	// 0 : Nom%CRLF%Nom%CRLF%Nom%CRLF%
	// 1 : Nom [threads]%CRLF%Nom [threads]%CRLF%Nom [threads]%CRLF%
	// 2 :
	// 3 :
	// 4 : Nom;nom;nom;
	// 5 : Nom [threads];Nom [threads];Nom [threads];
	// 6 :
	// 7 :

	if (process_name.longueur() > 1)
	{
		Chaine Liste_Processus;
		for (int32_t boucle = 0; boucle <= systeme()._MAX_PROCESSUS; boucle++)
		{
			// Checker si le PID existe
			Chaine processus_name_check(cpinti::gestionnaire_tache::cpinti_get_nom_processus(static_cast<uint32_t>(boucle)));

			// S'il existe
			if (processus_name_check.longueur() > 1)
			{
				if (processus_name_check.majuscules() == process_name.majuscules())
					return boucle;
			}
		}
	}

	return 0;
}

Chaine __Noyau_Cpcdos_OSx__::get_List_Processus_icon(int32_t display)
{
	// Cette fonction permet d'obtenir la liste des icones des processus

	// display :
	// 0 : Nom%CRLF%Nom%CRLF%Nom%CRLF%
	// 1 : Nom [threads]%CRLF%Nom [threads]%CRLF%Nom [threads]%CRLF%
	// 2 :
	// 3 :
	// 4 : Nom;nom;nom;
	// 5 : Nom [threads];Nom [threads];Nom [threads];
	// 6 :
	// 7 :

	Chaine Liste_Processus;
	for (int32_t boucle = 0; boucle <= systeme()._MAX_PROCESSUS; boucle++)
	{
		// Checker si le PID existe
		Chaine processus_name(cpinti::gestionnaire_tache::cpinti_get_nom_processus(static_cast<uint32_t>(boucle)));

		// S'il existe
		if (processus_name.longueur() > 1)
		{
			int32_t Icone_Window = 0;

			// Chercher une icone dans les fenetres
			for (int32_t _INDEX_FENETRE_ = 0; _INDEX_FENETRE_ <= noyau()._MAX_GUI_FENETRE; _INDEX_FENETRE_++)
			{

				// Chercher une fenetre qui correspond au PID
				if (sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].Identification_Objet.PID_PARENT == static_cast<uint32_t>(boucle))
					Icone_Window = sci().INST_INIT_GUI.GUI__FENETRE[_INDEX_FENETRE_].ICONE_IMG_ID;
			}

			// S'il y a pas le nom de l'image minimum 5 lettres ex:".PNG"
			if (Icone_Window <= 1)
				Icone_Window = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(ccp().CCP_Lire_Variable("CPC_GUI.WINDOW.ICO", 3, sci()._CLE_), sci().icon_ID);

			if (display == 0)
				Liste_Processus += texte(Icone_Window, CRLF);
			else if (display == 1)
			{
			}
			else if (display == 2)
			{
			}
			else if (display == 3)
			{
			}
			else if (display == 4)
				Liste_Processus += texte(Icone_Window, ";");
			else if (display == 5)
			{
			}
			else if (display == 6)
			{
			}
			else if (display == 7)
			{
			}
		}
	}

	return Chaine(Liste_Processus);
}

int32_t __Noyau_Cpcdos_OSx__::Fichier_decompress(Chaine&& Source, Chaine&& Destination)
{
	// Cette fonction permet de decompresser un fichier ZIP
	// Source	: Source d'acces au fichier
	// Source	: Destination ecriture

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);
	Destination = systeme().check_NomAutorise(Destination.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	zip* zip_instance = zip_open(Source.texte(), ZIP_CHECKCONS, nullptr);
	if (zip_instance == nullptr)
	{
		journal(selon_langue("[ERREUR] Impossible d'ouvrir le ZIP", "[ERREUR] Unable to open ZIP file"), dbg().Couleur_ERREUR, OBLIGATOIRE);
		return 0;
	}

	// Recuperer chaque fichier dans le ZIP (API libZip)
	const int32_t nombre = static_cast<int32_t>(zip_get_num_entries(zip_instance, 0));
	for (int32_t i = 0; i < nombre; i++)
	{
		journal(texte("[ZIP] ", Source, " --> "), dbg().Couleur_OK, SUITE | OBLIGATOIRE);
		decompress_fichier(zip_instance, i, Destination);
	}

	journal(en_francais()
		? texte("Archive extraite dans '", Destination, "'")
		: texte("Archive extracted in '", Destination, "'"), dbg().Couleur_VALIDATION, OBLIGATOIRE);

	// Fermer l'instance de l'archive
	zip_close(zip_instance);

	return 1;
}

bool __Noyau_Cpcdos_OSx__::decompress_fichier(zip* zip_instance, int32_t i, const Chaine& Destination)
{
	// Cette fonction permet d'extraire 1 fichier de l'archive ou de creer le repertoires

	static uint8_t tampon[512 * 1024];

	// Recuperer le nom de l'archive
	Chaine NomFichier(zip_get_name(zip_instance, static_cast<uint64_t>(i), 0));
	journal(texte("'", NomFichier, "'"), dbg().Couleur_SURBRILLE, SUITE | OBLIGATOIRE);

	InfosZip infos;
	if (zip_stat_index(zip_instance, static_cast<uint64_t>(i), 0, &infos) != 0)
	{
		journal(selon_langue("[ERREUR] zip_stat_index() Erreur interne. L'arhive est peut etre corrompue.", "[ERREUR] zip_stat_index() Internal error, archive is maybe corrupted"), dbg().Couleur_ERREUR, OBLIGATOIRE);
		return false;
	}
	if ((infos.valid & ZIP_STAT_SIZE) == 0)
	{
		journal(selon_langue("[ERREUR] Impossible d'avoir la taille de l'achive.", "[ERREUR] Unable to get archive size."), dbg().Couleur_ERREUR, OBLIGATOIRE);
		return false;
	}

	// Afficher la taille du fichier extrait
	const double taille = static_cast<double>(infos.size);
	Chaine Taille_str;
	if (taille > _GIGA_OCTETS)
		Taille_str = texte(" (", arrondi(taille / _GIGA_OCTETS), selon_langue(" go) ", " gb) "));
	else if (taille > _MEGA_OCTETS)
		Taille_str = texte(" (", arrondi(taille / _MEGA_OCTETS), selon_langue(" mo) ", " mb) "));
	else if (taille > _KILO_OCTETS)
		Taille_str = texte(" (", arrondi(taille / _KILO_OCTETS), selon_langue(" ko) ", " kb) "));
	else
		Taille_str = texte(" (", arrondi(taille), selon_langue(" o) ", " b) "));
	journal(Taille_str, dbg().Couleur_Normal, SUITE | OBLIGATOIRE);

	// Creer les repertoires si besoin
	Chaine Chemin = texte(Destination, "\\", NomFichier);
	dossier_creer(Destination.texte());
	Creer_repertoires_Parents(Chemin.donnees);

	// Ecrire le fichier courant
	FILE* sortie = fopen(Chemin.texte(), "wb");
	if (!sortie)
	{
		if (NomFichier.cherche("/") <= 0)
			journal(selon_langue("[ERREUR] Impossible d'ouvrir l'archive. Le fichier est peut etre corrompu.", "[ERREUR] Unable to open archive. File is maybe corrupted."), dbg().Couleur_ERREUR, OBLIGATOIRE);
		else
		{
			journal(selon_langue("[DOSSIER]", "[FOLDER]"), dbg().Couleur_AVERTISSEMENT, SUITE | OBLIGATOIRE);
			journal(" ... [OK]", dbg().Couleur_VALIDATION, OBLIGATOIRE);
		}
		return false;
	}

	zip_file* entree = zip_fopen_index(zip_instance, static_cast<uint64_t>(i), 0);
	while (true)
	{
		// Decoder le fichier dans le zip
		const int32_t octets = static_cast<int32_t>(zip_fread(entree, tampon, sizeof tampon));
		if (octets < 0)
			journal(selon_langue("[ERREUR] zip_fread() erreur lors de la lecture du fichier dans l'archive.", "[ERREUR] zip_fread() error during reading file in archive."), dbg().Couleur_ERREUR, OBLIGATOIRE);
		if (octets <= 0)
			break;
		if (fwrite(tampon, 1, static_cast<size_t>(octets), sortie) != static_cast<size_t>(octets))
		{
			journal(selon_langue("[ERREUR] Impossible d'ecrire dans le fichier ", "[ERREUR] Unable to write to file."), dbg().Couleur_ERREUR, OBLIGATOIRE);
			break;
		}
	}
	journal(" ... [OK]", dbg().Couleur_VALIDATION, OBLIGATOIRE);

	fclose(sortie);
	zip_fclose(entree);
	return true;
}

bool __Noyau_Cpcdos_OSx__::Creer_repertoires_Parents(char* file)
{
	// Creer chaque dossier du chemin ; true si l'un d'eux n'existait pas
	bool resultat = false;
	for (char* p = file; *p; p++)
		if (*p == '/')
		{
			*p = 0;
			if (dossier_creer(file))
				resultat = true;
			*p = '/';
		}
	return resultat;
}

int32_t __Noyau_Cpcdos_OSx__::Fichier_compress(Chaine&& Source, Chaine&& Destination)
{
	// Cette fonction permet de decompresser un fichier ZIP
	// Source	: Source d'acces au fichier
	// Source	: Destination ecriture

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);
	Destination = systeme().check_NomAutorise(Destination.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	int32_t Resultats = -1;

	return Resultats;
}

Chaine __Noyau_Cpcdos_OSx__::Lire_fichier_complet(Chaine&& Source)
{
	// Cette fonction permet de lire un fichier complet
	// Source	: Source d'acces au fichier
	// Retourne le contenu du fichier

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	uint32_t TailleFichier = Taille_Fichier(Chaine(Source));

	// Si le fichier est vide..... on sort!
	if (TailleFichier < 1)
		return Chaine("");

	Chaine Mode("rb");

	// Creation d'un nouveau pointeur
	Chaine Buffer_CCP_CHAR = repeter(static_cast<int32_t>(TailleFichier), ' ');

	// Lire le fichier depuis CPinti Core
	bool Resultat = cpinti::gestionnaire_fichier::cpinti_Lire_Fichier_complet(Source.donnees, Mode.donnees, Buffer_CCP_CHAR.donnees, TailleFichier);

	// Checker le resultat
	if (!Resultat)
	{
		// Sachant que le fichier est dabord teste, et qu'il y a une erreur...
		// Il y a donc une erreur interne
		Chaine Message_erreur = ERRAVT("ERR_015", 0);
		journal(texte("[CpcdosC+]  : Erreur d'acces interne. ", Message_erreur), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);

		return Chaine("");
	}
	else
		return Chaine(Buffer_CCP_CHAR);
}

bool __Noyau_Cpcdos_OSx__::Fichier_Existe(Chaine&& Source)
{
	// Cette fonction permet de verifier l'existence d'un fichier
	// Source	: Source d'acces au fichier
	// Retourne 	TRUE presents
	// FALSE pas present

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	if ((fichier_existe(Source.texte()) ? -1 : 0) != 0)
		return true;
	else
		return false;
}

uint32_t __Noyau_Cpcdos_OSx__::Taille_Fichier(Chaine&& Source)
{
	// Cette fonction permet de recuperer la taille d'un fichier
	// Source	: Source d'acces au fichier
	// Retourne la taille du fichier en unsigned int

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	return static_cast<uint32_t>(taille_fichier(Source.texte()));

	// ' Transformer en CHAR*
	// Dim Source_CHAR as ZString PTR = systeme().AllouerString(Source)

	// ' Recuperer la  taille du fichier
	// Dim Taille_Du_Fichier as uinteger = CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_Taille_Fichier(Source_CHAR)

	// IF Taille_Du_Fichier < 0 then
	// ' ' Sachant que le fichier est dabord teste, il s'agirait donc
	// ' ' d'une erreur interne de CPinti mais il concerne ce fichier
	// Dim Message_erreur as String = ERRAVT("ERR_015", 0)
	// DEBUG("[CpcdosC+] (CPinti core) : Erreur d'acces interne. " & Message_erreur, dbg().Ecran, dbg().NonLog, dbg().Couleur_ERREUR, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_AFF, "")
	// End if

	// ' Liberer la memoire
	// systeme().DesAllouerString(Source_CHAR)

	// ' Renvoyer le resultat
	// Function = Taille_Du_Fichier
}

double __Noyau_Cpcdos_OSx__::Ecrire_fichier_complet(Chaine&& Source, Chaine&& Donnees, int32_t FLAG)
{
	// Cette fonction permet de lire un fichier complet
	// Source	: Source d'acces au fichier
	// Retourne le contenu du fichier

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	// Eviter d'ecrire sur un nom de dossier
	uint32_t trouves;
	if (!dossier_premier(Source, ATTR_DOSSIER, trouves).vide() && (trouves & ATTR_DOSSIER))
		return -1;

	// DEBUG("FLAG:" & FLAG, dbg().Ecran, dbg().NonLog, dbg().Couleur_OK, 0, dbg().CRLF, dbg().AvecDate, dbg().SIGN_CPCDOS, "")

	// 2 et 3 : ajouter a la fin
	FILE* f = fopen(Source.texte(), FLAG == 2 || FLAG == 3 ? "ab" : "wb");
	if (!f)
		return -2;

	const size_t ecrits = fwrite(Donnees.texte(), 1, static_cast<size_t>(Donnees.longueur()), f);
	if (fclose(f) != 0 || ecrits != static_cast<size_t>(Donnees.longueur()))
		return -3;	// disque plein

	return Donnees.longueur();
}

bool __Noyau_Cpcdos_OSx__::Supprimer_Fichier(Chaine&& Source, bool /*securise*/, int32_t /*NombrePasses*/)
{
	// Cette fonction permet de supprier un fichier du disque
	// Source	: Source d'acces au fichier
	// securise: Effacement securise
	// NmPasses: Nombre de passes d'effacement

	// Retourne 	TRUE OK
	// FALSE pas OK

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	journal(en_francais()
		? texte("[KERNEL] Suppression du fichier '", Source, "' ...")
		: texte("[KERNEL] Deleting file '", Source, "' ..."), dbg().Couleur_Action, DATE);

	const bool resultat = remove(Source.texte()) == 0;
	if (resultat)
		journal("[OK]", dbg().Couleur_VALIDATION);
	else
		journal("[ERROR]", dbg().Couleur_ERREUR);
	return resultat;

	// Transformer en CHAR*
	// Dim Source_CHAR as ZString PTR = systeme().AllouerString(Source)

	// Supprimer le fichier depuis CPinti Core
	// Supprimer_Fichier = CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_Supprimer_Fichier(Source_CHAR, securise, NombrePasses)

	// Liberer la memoire
	// systeme().DesAllouerString(Source_CHAR)
	// function = false
	return false;
}

bool __Noyau_Cpcdos_OSx__::Copier_Fichier(Chaine&& Source, Chaine&& Destination, int32_t Priorite, Chaine&& Var_Progression, Chaine&& Var_Octets, Chaine&& Var_OctetsParSec, Chaine&& Var_Annuler, double CLE_Contexte)
{
	bool resultat = false;
	// Cette fonction permet de copier un fichier source a une destination

	// Source	: Source d'acces au fichier source
	// securise: Source d'acces au fichier destination
	// Priorite	= 0	: Copie par defaut a priorite automatisee (selon la charge du CPU)
	// = 1	: Copie normale (50%)
	// = 2	: Copie prioritaire, priorise plus le thread actuel (70%)
	// = 3 : Copie a section critique (Bloque tous les autre threads et priorise a 100%)

	// VAR_Progression	: Variable destination pour la progression en %
	// VAR_Octets		: Variable destination pour la progression en octets
	// VAR_OctetsParSec	: Variable destination pour le nombre d'octets par secondes

	// Retourne 	TRUE OK
	// FALSE pas OK

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);
	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Destination.cherche(":") <= 0)
		Destination = texte(systeme().get_ExeEnCours(2), "\\", Destination);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);
	Destination = systeme().check_NomAutorise(Destination.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	char* Source_CHAR = Source.donnees;
	char* Destination_CHAR = Destination.donnees;
	// Dim VAR_Progression_CHAR 	as ZString PTR = strptr(VAR_Progression)
	// Dim VAR_Octets_CHAR 		as ZString PTR = strptr(VAR_Octets)
	// Dim VAR_OctetsParSec_CHAR 	as ZString PTR = strptr(VAR_OctetsParSec)

	// Transformer en CHAR*
	// Dim Source_CHAR 			as ZString PTR = systeme().AllouerString(Source)
	// Dim Destination_CHAR 		as ZString PTR = systeme().AllouerString(Destination)
	char* VAR_Progression_CHAR = systeme().AllouerString(Var_Progression);
	char* VAR_Octets_CHAR = systeme().AllouerString(Var_Octets);
	char* VAR_OctetsParSec_CHAR = systeme().AllouerString(Var_OctetsParSec);
	char* VAR_Annuler_CHAR = systeme().AllouerString(Var_Annuler);

	// Copier le fichier depuis CPinti Core
	resultat = cpinti::gestionnaire_fichier::cpinti_Copier_Fichier(Source_CHAR, Destination_CHAR, Priorite, VAR_Progression_CHAR, VAR_Octets_CHAR, VAR_OctetsParSec_CHAR, VAR_Annuler_CHAR, CLE_Contexte);

	// Liberer la memoire
	systeme().DesAllouerString(VAR_OctetsParSec_CHAR);
	systeme().DesAllouerString(VAR_Octets_CHAR);
	systeme().DesAllouerString(VAR_Progression_CHAR);
	systeme().DesAllouerString(VAR_Annuler_CHAR);

	// systeme().DesAllouerString(Destination_CHAR)
	// systeme().DesAllouerString(Source_CHAR)
	return resultat;
}

bool __Noyau_Cpcdos_OSx__::Renommer_Fichier(Chaine&& Source, Chaine&& Destination)
{
	// Cette fonction permet de renommer un fichier source a une destination

	// Source	: Source d'acces au fichier source
	// securise: Source d'acces au fichier destination
	// Priorite	= 0	: Copie par defaut a priorite automatisee (selon la charge du CPU)
	// = 1	: Copie normale (50%)
	// = 2	: Copie prioritaire, priorise plus le thread actuel (70%)
	// = 3 : Copie a section critique (Bloque tous les autre threads et priorise a 100%)

	// VAR_Progression	: Variable destination pour la progression en %
	// VAR_Octets		: Variable destination pour la progression en octets
	// VAR_OctetsParSec	: Variable destination pour le nombre d'octets par secondes

	// Retourne 	TRUE OK
	// FALSE pas OK

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);
	// Un nom seul : le fichier reste dans son dossier
	const bool Nom_seul = Destination.cherche(":") <= 0 && Destination.cherche("\\") <= 0 && Destination.cherche("/") <= 0;
	if (!Nom_seul && Destination.cherche(":") <= 0)
		Destination = texte(systeme().get_ExeEnCours(2), "\\", Destination);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);
	Destination = systeme().check_NomAutorise(Destination.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	if (Nom_seul)
		Destination = texte(Source.milieu(1, Source.cherche_fin("\\")), Destination);

	// Ne pas ecraser un autre fichier ; changer la casse du nom reste permis
	if (Source.majuscules() != Destination.majuscules() && fichier_existe(Destination.texte()))
		return false;

	return rename(Source.texte(), Destination.texte()) == 0;
}

bool __Noyau_Cpcdos_OSx__::Deplacer_Fichier(Chaine&& Source, Chaine&& Destination)
{
	// Cette fonction permet de deplacer un fichier source a une destination

	// Source	: Source d'acces au fichier source
	// securise: Source d'acces au fichier destination
	// Priorite	= 0	: Copie par defaut a priorite automatisee (selon la charge du CPU)
	// = 1	: Copie normale (50%)
	// = 2	: Copie prioritaire, priorise plus le thread actuel (70%)
	// = 3 : Copie a section critique (Bloque tous les autre threads et priorise a 100%)

	// VAR_Progression	: Variable destination pour la progression en %
	// VAR_Octets		: Variable destination pour la progression en octets
	// VAR_OctetsParSec	: Variable destination pour le nombre d'octets par secondes

	// Retourne 	TRUE OK
	// FALSE pas OK

	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Source.cherche(":") <= 0)
		Source = texte(systeme().get_ExeEnCours(2), "\\", Source);
	// Obtenir le path courant si le path n'est pas abolue mais relative
	if (Destination.cherche(":") <= 0)
		Destination = texte(systeme().get_ExeEnCours(2), "\\", Destination);

	// Filtrer les TAB, espaces et Retour chariot CR & LF
	Source = systeme().check_NomAutorise(Source.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);
	Destination = systeme().check_NomAutorise(Destination.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	Destination = texte(Source.milieu(1, Source.cherche_fin("\\")), Destination);

	// UTILISATION TEMPORAIRE DU CRT0 DE FREEBASIC !! Independance en cours ;)
	// Dim Resultat as integer = NAME(Source, Destination)

	int32_t Resultat = -1;

	// Compatibilite avec DOS
	if (Resultat == 0)
		Resultat = 1;

	return Resultat != 0;
}

Chaine __Noyau_Cpcdos_OSx__::get_Heure(Chaine&& format_)
{
	Chaine resultat;
	// Obtenir l'heure actuel dans un formatage personnalisee!
	// Format exemple avec 14 heure 50 minutes et 42 secondes
	// HH:MM:SS ( 14:50:42 )
	// HHhMM    ( 14h50    )
	// HH-MM:SS ( 14-50:42 )
	// SS.HH.MM ( 42.14.50 )
	// etc...

	entrer_section_critique();

	int32_t Calc_ = 0;
	// Trier l'heure du systeme synchronise
	int32_t gTime[3] = {};

	// index 0:Heure 1:Minutes 2:Secondes
	int32_t _PRESENT[3] = {};

	// Tout en majuscule
	format_ = format_.majuscules();

	Chaine Resultat;

	// Declarer les tableaux
	Chaine Empl_TEMPS[4];
	Chaine final_TEMPS[4];
	Chaine Empl_SEP[2];

	// Recuperer le RANG 1
	Empl_TEMPS[0] = format_.milieu(1, 2);	// Recuperer le 1er rang
	Empl_SEP[0] = format_.milieu(3, 1);	// Recuperer le 1er separateur

	// Recuperer le RANG 2
	Empl_TEMPS[1] = format_.milieu(4, 2);	// Recuperer le 2eme rang
	Empl_SEP[1] = format_.milieu(6, 1);	// Recuperer le 1er separateur

	// Recuperer le RANG 3
	Empl_TEMPS[2] = format_.milieu(7, 2);	// Recuperer le 3er rang

	// Chercher la presence de HH
	for (int32_t b = 0; b <= 2; b++)
	{
		if (Empl_TEMPS[b] == TYPES_INSTANCE._RTC_Heure)
		{
			gTime[b] = SYSTEME_INSTANCE.get_Heures();
			_PRESENT[0] = 1;
			break;	// Optimisation
		}
	}

	// Chercher la presence de MM
	for (int32_t b = 0; b <= 2; b++)
	{
		if (Empl_TEMPS[b] == TYPES_INSTANCE._RTC_Minutes)
		{
			gTime[b] = SYSTEME_INSTANCE.get_Minutes();
			_PRESENT[1] = 1;
			break;	// Optimisation
		}
	}

	// Chercher la presence de SS
	for (int32_t b = 0; b <= 2; b++)
	{
		if (Empl_TEMPS[b] == TYPES_INSTANCE._RTC_Secondes)
		{
			gTime[b] = SYSTEME_INSTANCE.get_Secondes();
			_PRESENT[2] = 1;
			break;	// Optimisation
		}
	}

	// Calculer le nombre de rangs presents
	Calc_ = _PRESENT[0] + _PRESENT[1] + _PRESENT[2];

	if (Calc_ == 3)	// Les 3 rangs sont presents
		Resultat = texte(gTime[0], Empl_SEP[0], gTime[1], Empl_SEP[1], gTime[2]);
	else if (Calc_ == 2)	// 2 Rangs seulement
		Resultat = texte(gTime[0], Empl_SEP[0], gTime[1]);
	else if (Calc_ == 1)	// 1 Rang seulement
		Resultat = texte(gTime[0]);
	else
		Resultat = "<FORMAT ERR>";	// Erreur de format

	// Retourner le resultat
	resultat = Resultat;

	sortir_section_critique();
	return static_cast<Chaine&&>(resultat);
}

Chaine __Noyau_Cpcdos_OSx__::get_Date(Chaine&& format_)
{
	Chaine resultat;
	// Obtenir la date actuel dans un formatage personnalisee!
	// Format exemple avec 14 heure 50 minutes et 42 secondes
	// HH:MM:SS ( 14:50:42 )
	// HHhMM    ( 14h50    )
	// HH-MM:SS ( 14-50:42 )
	// SS.HH.MM ( 42.14.50 )
	// etc...

	entrer_section_critique();

	int32_t Addit = 0;
	int32_t Calc_ = 0;

	// Trier l'heure du systeme synchronise
	int32_t gDate[3] = {};

	// index 0:Heure 1:Minutes 2:Secondes
	int32_t _PRESENT[3] = {};

	Chaine Resultat;

	// Declarer les tableaux
	Chaine Empl_DATE[4];
	Chaine final_DATE[4];
	Chaine Empl_SEP[2];

	// Tout en majuscule
	format_ = format_.majuscules();

	// Recuperer le RANG 1
	if (format_.milieu(1, 4) == TYPES_INSTANCE._RTC_ANNEE[1] || format_.milieu(1, 4) == TYPES_INSTANCE._RTC_ANNEE[3])	// YYYY/AAAA ?
	{
		Empl_DATE[0] = format_.milieu(1, 4);
		Addit = 2;
	}
	else	// Autre chose!
		Empl_DATE[0] = format_.milieu(1, 2);

	Empl_SEP[0] = format_.milieu(3 + Addit, 1);	// Recuperer le 1er separateur

	// Recuperer le RANG 2
	Empl_DATE[1] = format_.milieu(4 + Addit, 2);	// Recuperer le 2eme rang
	Empl_SEP[1] = format_.milieu(6 + Addit, 1);	// Recuperer le 1er separateur

	// Recuperer le RANG 3
	if (format_.milieu(7 + Addit, 4) == TYPES_INSTANCE._RTC_ANNEE[1] || format_.milieu(7 + Addit, 4) == TYPES_INSTANCE._RTC_ANNEE[3])	// YYYY ?
		Empl_DATE[2] = format_.milieu(7 + Addit, 4);
	else	// Autre chose!
		Empl_DATE[2] = format_.milieu(7 + Addit, 2);

	// Chercher la presence de DD ou JJ
	for (int32_t b = 0; b <= 2; b++)
	{
		if (Empl_DATE[b] == TYPES_INSTANCE._RTC_Jour[0] || Empl_DATE[b] == TYPES_INSTANCE._RTC_Jour[1])	// DD ou JJ
		{
			gDate[b] = SYSTEME_INSTANCE.get_Jour();
			_PRESENT[0] = 1;
			break;	// Optimisation
		}
	}

	// Chercher la presence de MM
	for (int32_t b = 0; b <= 2; b++)
	{
		if (Empl_DATE[b] == TYPES_INSTANCE._RTC_MOIS)
		{
			gDate[b] = SYSTEME_INSTANCE.get_Mois();
			_PRESENT[1] = 1;
			break;	// Optimisation
		}
	}

	// Chercher la presence de YY / YYYY ou AA / AAAA
	for (int32_t b = 0; b <= 2; b++)
	{
		if (((Empl_DATE[b] == TYPES_INSTANCE._RTC_ANNEE[0] || Empl_DATE[b] == TYPES_INSTANCE._RTC_ANNEE[1]) || Empl_DATE[b] == TYPES_INSTANCE._RTC_ANNEE[2]) || Empl_DATE[b] == TYPES_INSTANCE._RTC_ANNEE[3])
		{
			if (Empl_DATE[b].longueur() == 2)
			{
				// YY
				gDate[b] = SYSTEME_INSTANCE.get_Annee();
			}
			else
			{
				// YYYY
				gDate[b] = arrondi(texte(SYSTEME_INSTANCE.get_Siecle(), SYSTEME_INSTANCE.get_Annee()).valeur());
			}
			_PRESENT[2] = 1;
			break;	// Optimisation
		}
	}

	// Calculer le nombre de rangs presents
	Calc_ = _PRESENT[0] + _PRESENT[1] + _PRESENT[2];
	if (Calc_ == 3)	// Les 3 rangs sont presents
		Resultat = texte(gDate[0], Empl_SEP[0], gDate[1], Empl_SEP[1], gDate[2]);
	else if (Calc_ == 2)	// 2 Rangs seulement
		Resultat = texte(gDate[0], Empl_SEP[0], gDate[1]);
	else if (Calc_ == 1)	// 1 Rang seulement
		Resultat = texte(gDate[0]);
	else
		Resultat = "<FORMAT ERR>";	// Erreur de format

	// Retourner le resultat
	resultat = Resultat;

	sortir_section_critique();
	return static_cast<Chaine&&>(resultat);
}

Chaine __Noyau_Cpcdos_OSx__::get_Date_format()
{
	// Cette fonction permet de retourner le format de date

	return get_Date_format(Generer_cle(get_id_kernel(), get_id_OS(), get_id_Utilisateur(), 0, 0));
}

Chaine __Noyau_Cpcdos_OSx__::get_Date_format(double _CLE_)
{
	// Cette fonction permet de retourner le format de date

	return ccp().CCP_Lire_Variable("CPC_DATE.FORMAT", 4, _CLE_).majuscules();
}

Chaine __Noyau_Cpcdos_OSx__::get_Time_format()
{
	// Cette fonction permet de retourner le format de l'heure

	return get_Time_format(Generer_cle(get_id_kernel(), get_id_OS(), get_id_Utilisateur(), 0, 0));
}

Chaine __Noyau_Cpcdos_OSx__::get_Time_format(double _CLE_)
{
	// Cette fonction permet de retourner le format de l'heure

	return ccp().CCP_Lire_Variable("CPC_TIME.FORMAT", 4, _CLE_).majuscules();
}

Chaine __Noyau_Cpcdos_OSx__::remplacer_Variable_DYN(Chaine&& Source, double _CLE_, Chaine&& RetourVAR)
{
	// Cette fonction permet de remplacer une variable DYNAMIQUE ${} par %% puis par son contenu

	int32_t NIVEAU_CCP = 4;	// Niveau OS par defaut

	// Verification suplementaire de la syntaxe
	if (Source.cherche("${") > 0)
	{
		if (Source.cherche("${") < Source.cherche(":"))
		{
			if (Source.cherche("}:") > 0)
			{
				if (Source.cherche("}:1") > 0)
				{
					Source = remplacer_Caractere(Chaine(Source), "}:1", "}");
					NIVEAU_CCP = 1;
				}
				if (Source.cherche("}:2") > 0)
				{
					Source = remplacer_Caractere(Chaine(Source), "}:2", "}");
					NIVEAU_CCP = 2;
				}
				if (Source.cherche("}:3") > 0)
				{
					Source = remplacer_Caractere(Chaine(Source), "}:3", "}");
					NIVEAU_CCP = 3;
				}
				if (Source.cherche("}:4") > 0)
				{
					Source = remplacer_Caractere(Chaine(Source), "}:4", "}");
					NIVEAU_CCP = 4;
				}
				if (Source.cherche("}:5") > 0)
				{
					Source = remplacer_Caractere(Chaine(Source), "}:5", "}");
					NIVEAU_CCP = 5;
				}
			}
		}

		if (Source.cherche("${") < Source.cherche("}"))
		{
			Source = remplacer_Caractere(Chaine(Source), "${", "%");
			Source = remplacer_Caractere(Chaine(Source), "}", "%");
		}
	}

	// Remplacer les variables par leur contenu
	Chaine Resultat = ccp().CCP_Rempl_VAR(Chaine(Source), NIVEAU_CCP, noyau().get_id_kernel(_CLE_), noyau().get_id_OS(_CLE_), noyau().get_id_Utilisateur(_CLE_), noyau().get_id_PID(_CLE_), noyau().get_id_TID(_CLE_), Chaine(RetourVAR));

	return Chaine(Resultat);
}

Chaine __Noyau_Cpcdos_OSx__::remplacer_Caractere(Chaine&& Source, Chaine&& Caracteres, Chaine&& Remplacement)
{
	// Cette fonction permet de remplacer 1 ou une sequence de caracteres par celui definit

	// Pour eviter la boucle fatale ahah
	if ((Source.vide() || Caracteres == Remplacement) || Caracteres.vide())
		return Chaine("-1");

	if (Source.cherche(Caracteres) > 0)
	{

		int32_t Taille_Source = Source.longueur();
		int32_t Taille_Caracteres = Caracteres.longueur();
		int32_t POS_Caract = 0;

		Chaine DEBUT;
		Chaine FIN;

		for (int32_t Boucle = 1; Boucle <= Taille_Source; Boucle++)
		{
			POS_Caract = Source.cherche(Caracteres);

			if (POS_Caract > 0)
			{
				DEBUT = Source.milieu(1, POS_Caract - 1);
				FIN = Source.milieu(POS_Caract + Taille_Caracteres);
			}
			else
			{
				Source = texte(DEBUT, Remplacement, FIN);
				break;
			}
			// Assemblage
			Source = texte(DEBUT, Remplacement, FIN);
		}
	}

	return Chaine(Source);
}

int32_t __Noyau_Cpcdos_OSx__::compter_Caractere(Chaine&& Source, Chaine&& Caracteres)
{
	// Cette fonction permet de compter le nombre de caractere souhaite

	// Pour eviter la boucle fatale ahah
	if (Source.vide() || Caracteres.vide())
		return -1;

	// Source est une copie : elle peut etre modifiee
	return cpc_compter(Source.donnees, Source.longueur(), Caracteres.donnees, Caracteres.longueur());
}

void __Noyau_Cpcdos_OSx__::update_OS_LISTE()
{
	// Cette fonction permet de mettre a jour la liste des OS
	// present dans OS.LST

	Chaine OS_LISTE("OS/OS.LST");

	if (debogage())
		journal(selon_langue("[Cpcdos] Mise a jours des informations des OS installes ...", "[Cpcdos] Updating informations about installed OS  ..."), dbg().Couleur_Action, DATE);

	int32_t Position_Debut = 1;
	int32_t Position_FIN = 1;

	// Lire le contenu depuis CPinti core
	Chaine Buffer_Fichier = noyau().Lire_fichier_complet(Chaine(OS_LISTE));

	Chaine Chaine_Ligne;

	for (int32_t Boucle = 0; Boucle <= noyau()._MAX_NOMBRE_OS; Boucle++)
	{

		Position_FIN = Buffer_Fichier.cherche(CRLF, Position_Debut);

		if (Position_FIN < 1)
			Position_FIN = Buffer_Fichier.longueur();

		// Recuperer la ligne dans le fichier en supprimant le CRLF a la fin
		Chaine_Ligne = Buffer_Fichier.milieu(Position_Debut, Position_FIN - Position_Debut);

		if (Chaine_Ligne.vide())
			break;

		Position_Debut = Position_FIN + 2;

		// Boot screen
		if (Chaine_Ligne.cherche("BOOTSCR=") > 0)
		{
			noyau()._LISTE__OS_BOOTSCREEN = Chaine_Ligne.milieu(Chaine_Ligne.cherche("BOOTSCR=") + 8).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

			// Ne fait pas partie de la liste des OS
			Boucle--;
		}
		else
		{

			// Recuperer le nom de l'OS
			noyau()._LISTE__OS_NOM[Boucle] = Chaine_Ligne.milieu(1, Chaine_Ligne.cherche(":") - 1).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

			// Recuperer le Source d'acces de l'OS
			noyau()._LISTE__OS_PATH[Boucle] = Chaine_Ligne.milieu(Chaine_Ligne.cherche(":") + 1).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

			// Mettre a jour le nombre d'OS
			noyau()._LISTE__OS_NB = Boucle + 1;
		}

		if (Position_FIN == Buffer_Fichier.longueur())
			break;
	}

	if (debogage())
		journal(selon_langue("[Cpcdos] Mise a jour terminee.", "[Cpcdos] Updating terminated."), dbg().Couleur_OK, DATE);
}

int32_t __Noyau_Cpcdos_OSx__::get_NombreOSPresent()
{
	// Cette fonction permet d'obtenir le nombre d'OS present dans le fichier
	// OS.LST

	return noyau()._LISTE__OS_NB;
}

Chaine __Noyau_Cpcdos_OSx__::get_OSPresent()
{
	// Cette fonction permet d'obtenir le nombre d'OS present dans le fichier
	// OS.LST
	Chaine Liste_Present;

	for (int32_t Boucle = 0; Boucle <= noyau()._MAX_NOMBRE_OS - 1; Boucle++)
	{
		if (!noyau()._LISTE__OS_NOM[Boucle].vide())
			Liste_Present += texte(Boucle, ":", noyau()._LISTE__OS_NOM[Boucle], " PATH:OS/", noyau()._LISTE__OS_PATH[Boucle], CRLF);
	}

	return Chaine(Liste_Present);
}

Chaine __Noyau_Cpcdos_OSx__::get_OSPresent(int32_t _INDEX_)
{
	// Cette fonction permet de retourner le nom + path de l'OS via son index
	// Renvoit rien si ya rien aha

	Chaine OS_Present;

	if (_INDEX_ == noyau()._MAX_NOMBRE_OS)
		OS_Present = "Without OS - Cpcdos blank kernel interface";

	if (!noyau()._LISTE__OS_NOM[_INDEX_].vide())
		OS_Present = texte(noyau()._LISTE__OS_NOM[_INDEX_], " PATH:OS/", noyau()._LISTE__OS_PATH[_INDEX_]);

	return Chaine(OS_Present);
}

int32_t __Noyau_Cpcdos_OSx__::test_OSPresent(Chaine&& Nom)
{
	// Cette fonction permet de retourner l'index d'un nom d'OS existant

	// Dernier de la liste
	if (Nom == "#WITHOUT-SANSOS#")
		return noyau()._MAX_NOMBRE_OS;

	// Enlever les espaces
	Nom = noyau().remplacer_Caractere(Chaine(Nom), " ", "").majuscules();

	for (int32_t Boucle = 0; Boucle <= noyau()._MAX_NOMBRE_OS - 1; Boucle++)
	{
		if (!noyau()._LISTE__OS_NOM[Boucle].vide())
		{
			if (noyau()._LISTE__OS_NOM[Boucle].majuscules() == Nom)
			{
				// Renvoyer le numero d'INDEX
				return Boucle;
			}
		}
	}

	return -1;	// OS non trouve
}

void* __Noyau_Cpcdos_OSx__::Charger_Image(Chaine&& ImageSource)
{
	// Cette fonction permet de charger une image PNG, JPG, JTIF ou MJPEG
	// Renvoie le pointeur
	int32_t Hauteur = 0;
	int32_t Largeur = 0;

	return Charger_Image(Chaine(ImageSource), Hauteur, Largeur);
}

void* __Noyau_Cpcdos_OSx__::Charger_Image(Chaine&& ImageSource, int32_t& Hauteur, int32_t& Largeur)
{
	// Cette fonction permet de charger une image PNG, JPG, JPEG, JFIF ou MJPG
	// Renvoie le pointeur et les dimensions X et Y

	if (!noyau().NOGUI)
	{
		ImageSource = ImageSource.majuscules();

		if (ImageSource.milieu(ImageSource.longueur() - 3) == ".PNG")
		{
			// Charger une image PNG

			if (debogage())
				journal(en_francais()
					? texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> Format PNG supporte!")
					: texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> Supported PNG format !"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

			return systeme().charger_PNG(Chaine(ImageSource), systeme().get_BitsparPixels(), 50, Hauteur, Largeur);
		}
		else if (((ImageSource.milieu(ImageSource.longueur() - 3) == ".JPG" || ImageSource.milieu(ImageSource.longueur() - 4) == ".JPEG") || ImageSource.milieu(ImageSource.longueur() - 4) == ".JFIF") || ImageSource.milieu(ImageSource.longueur() - 4) == ".MJPG")
		{
			// Charger une image JPG, JPEG, JFIF ou MJPG

			if (debogage())
				journal(en_francais()
					? texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> Format JPG supporte!")
					: texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> Supported JPG format !"), dbg().Couleur_VALIDATION, SIMPLE, systeme().RetourVAR_PNG.texte());

			return systeme().charger_JPG(Chaine(ImageSource), systeme().get_BitsparPixels(), 50, Hauteur, Largeur);
		}

		if (debogage())
			journal(en_francais()
				? texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> Format non supporte!")
				: texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> No supported format !"), dbg().Couleur_AVERTISSEMENT, SIMPLE, systeme().RetourVAR_PNG.texte());
	}
	else
	{
		if (debogage())
			journal(en_francais()
				? texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> Mode non GUI, image non chargee")
				: texte("[CPCDOS] Charge_Image() '", ImageSource, "' --> NO GUI mode, image not loaded"), dbg().Couleur_AVERTISSEMENT, SIMPLE, systeme().RetourVAR_PNG.texte());
	}
	return nullptr;
}

// Contenu du fichier INI en cours de lecture complete, pour ne pas le relire a chaque cle
static Chaine INI_cache_fichier;
static Chaine INI_cache_contenu;

Chaine __Noyau_Cpcdos_OSx__::Read_INI_value(const Chaine& Fichier_source, const Chaine& Section, const Chaine& Cle)
{
	// Cette fonction permet de lire dans un fichier INI

	Chaine Chaine_Ligne;
	Chaine NouvelleSection;
	int32_t Step_str = 0;
	Chaine Gauche_str;
	Chaine Droite_Str;

	if (debogage())
		journal(texte("[CPCDOS] Read_INI_value() '", Fichier_source, "' --> [", Section, "] '", Cle, "' ... "), dbg().Couleur_Action, SUITE, systeme().RetourVAR_PNG.texte());

	bool En_cache = !INI_cache_fichier.vide() && INI_cache_fichier == Fichier_source;

	if (En_cache || Fichier_Existe(Chaine(Fichier_source)))
	{
		Chaine Buffer_Fichier;
		if (En_cache)
			Buffer_Fichier = INI_cache_contenu;
		else
			Buffer_Fichier = Lire_fichier_complet(Chaine(Fichier_source));
		int32_t Position_FIN = 0;
		int32_t Position_Debut = 1;

		const int32_t fin1 = compter_Caractere(Chaine(Buffer_Fichier), CRLF);
		for (int32_t Boucle = 0; Boucle <= fin1; Boucle++)
		{

			Position_FIN = Buffer_Fichier.cherche(CRLF, Position_Debut);

			if (Position_FIN < 1)
				Position_FIN = Buffer_Fichier.longueur();

			// Recuperer la ligne dans le fichier en supprimant le CRLF a la fin
			Chaine_Ligne = Buffer_Fichier.milieu(Position_Debut, Position_FIN - Position_Debut);

			Position_Debut = Position_FIN + 2;

			if (Chaine_Ligne.gauche(1) == "[" && Chaine_Ligne.droite(1) == "]")
				NouvelleSection = Chaine_Ligne.milieu(2, Chaine_Ligne.longueur() - 2);
			else if (Chaine_Ligne.cherche("=") > 0)
			{
				Step_str = Chaine_Ligne.cherche("=");
				Gauche_str = Chaine_Ligne.gauche(Step_str - 1).sans_espaces();
				Droite_Str = Chaine_Ligne.droite(Chaine_Ligne.longueur() - Step_str).sans_espaces();
				if (NouvelleSection.majuscules() == Section.majuscules() && Gauche_str.majuscules() == Cle.majuscules())
				{

					if (debogage())
						journal(texte("[OK] Value '", Droite_Str, "'"), dbg().Couleur_OK, SIMPLE, systeme().RetourVAR_PNG.texte());

					return Chaine(Droite_Str);
				}
			}
			if (Position_FIN == Buffer_Fichier.longueur())
				break;
		}
	}
	return Chaine();
}

bool __Noyau_Cpcdos_OSx__::Load_list_format(const Chaine& source)
{
	// Cette fonction permet de charger la liste des formats de fichiers

	journal(en_francais()
		? texte("[CPCDOS] Load_list_format() Mise a jour de la liste des formats de fichiers depuis '", source, "' ... ")
		: texte("[CPCDOS] Load_list_format() Updating file format list from '", source, "' ..."), dbg().Couleur_Action, SUITE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

	// Lire le fichier une seule fois pour toutes les cles
	INI_cache_fichier.vider();
	if (Fichier_Existe(Chaine(source)))
	{
		INI_cache_contenu = Lire_fichier_complet(Chaine(source));
		INI_cache_fichier = source;
	}

	// Recperer les proprietes du DOSSIER
	FORMAT_Extention[0] = "NULL";
	FORMAT_Programme[0] = "NULL";
	FORMAT_Description[0] = Read_INI_value(source, "DIR", "DESCRIPTION");
	FORMAT_Icones_min[0] = Read_INI_value(source, "DIR", "ICON_MIN");
	FORMAT_Icones_max[0] = Read_INI_value(source, "DIR", "ICON_MAX");

	// recuperer 1 par 1 les elements pour format de fichier
	for (int32_t boucle = 1; boucle <= FORMAT_MAX; boucle++)
	{
		FORMAT_Extention[boucle] = Read_INI_value(source, texte("EXT_", boucle), "FORMAT").majuscules();
		FORMAT_Description[boucle] = Read_INI_value(source, texte("EXT_", boucle), "DESCRIPTION");
		FORMAT_Icones_min[boucle] = Read_INI_value(source, texte("EXT_", boucle), "ICON_MIN");
		FORMAT_Icones_max[boucle] = Read_INI_value(source, texte("EXT_", boucle), "ICON_MAX");
		FORMAT_Programme[boucle] = Read_INI_value(source, texte("EXT_", boucle), "PROGRAM");

		FORMAT_nombre++;
	}

	FORMAT_Extention[23] = Read_INI_value(source, "DRIVE", "FORMAT");
	FORMAT_Programme[23] = Read_INI_value(source, "DRIVE", "PROGRAM");
	FORMAT_Description[23] = Read_INI_value(source, "DRIVE", "DESCRIPTION");
	FORMAT_Icones_min[23] = Read_INI_value(source, "DRIVE", "ICON_MIN");
	FORMAT_Icones_max[23] = Read_INI_value(source, "DRIVE", "ICON_MAX");

	FORMAT_Extention[24] = Read_INI_value(source, "EXT_DEF", "FORMAT");
	FORMAT_Programme[24] = Read_INI_value(source, "EXT_DEF", "PROGRAM");
	FORMAT_Description[24] = Read_INI_value(source, "EXT_DEF", "DESCRIPTION");
	FORMAT_Icones_min[24] = Read_INI_value(source, "EXT_DEF", "ICON_MIN");
	FORMAT_Icones_max[24] = Read_INI_value(source, "EXT_DEF", "ICON_MAX");

	INI_cache_fichier.vider();
	INI_cache_contenu.vider();

	journal("[OK]", dbg().Couleur_OK, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

	return true;
}

bool __Noyau_Cpcdos_OSx__::Executer_Fichier(const Chaine& source, double _cle_)
{
	// Cette fonction permet d'executer un fichier avec un format attribué (Image, programme etc...)

	Chaine Extension = source.milieu(source.cherche_fin(".") + 1).majuscules();

	journal(en_francais()
		? texte("[CPCDOS] Executer_Fichier() Recherche du format pour '", source, "' (", Extension, ") ... ")
		: texte("[CPCDOS] Executer_Fichier() Checking format for '", source, "' (", Extension, ") ..."), dbg().Couleur_Action, SUITE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

	// Rechercher l'index de l'extension enregistre

	int32_t Index_extension = FORMAT_MAX;
	for (int32_t boucle = 1; boucle <= FORMAT_MAX; boucle++)
	{

		// Si extension correspond
		if (Extension == noyau().FORMAT_Extention[boucle].majuscules())
		{
			Index_extension = boucle;
			break;
		}
	}

	if (Index_extension == FORMAT_MAX)
	{
		// Extension inconnue
		journal("[ERROR]", dbg().Couleur_ERREUR, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

		return false;
	}
	else
	{
		journal(texte("[OK] (", Index_extension, ") --> '", FORMAT_Programme[Index_extension], "'"), dbg().Couleur_OK, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

		// Extenxion connue, on lance le programme associe
		if (FORMAT_Programme[Index_extension].longueur() > 1)
		{
			if (FORMAT_Programme[Index_extension] == "NULL")
			{
				// Pas de programmes associes
				journal(selon_langue("[CPCDOS] Executer_Fichier() Extension connue, mais pas de programmes associe", "[CPCDOS] Executer_Fichier() Known extension, but no associated programs"), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, systeme().RetourVAR_PNG.texte());
			}
			else
			{
				ccp().CpcdosCP_SHELL(texte("SET/ _ARG_1 = ", source), _cle_, 3, 0, "");
				ccp().CpcdosCP_SHELL(texte("EXE/ ", FORMAT_Programme[Index_extension], "\\#SAMEID"), _cle_, 3, 0, "");
			}
		}
	}
	return false;
}

bool __Noyau_Cpcdos_OSx__::Screenshot(double _cle_)
{
	// Cette fonction permet d'effectuer une capture d'ecran

	int32_t Size_X = systeme().get_Resolution_X();
	int32_t Size_Y = systeme().get_Resolution_Y();

	journal(selon_langue("[Instagrammeur] Screenshot !", "[Instagrammer] Screenshot !"), dbg().Couleur_Action, DATE | OBLIGATOIRE, systeme().RetourVAR_PNG.texte());

	// Creer un buffer
	int32_t screenshot_ID = systeme().Memoire_MAP.Creer_BITMAP("screenshot", Size_X, Size_Y, 0, 0, 0, 0, 123);

	// Capturer l'ecran
	systeme().Memoire_MAP.Capture_ecran(screenshot_ID, 1, 1, Size_X, Size_Y);

	// Recuperer le nom de l'OS
	Chaine NomOS = noyau().get_OSPresent(static_cast<int32_t>(noyau().get_id_OS(_cle_)));

	// Recuperer le nom de l'OS
	NomOS = NomOS.milieu(1, NomOS.cherche("PATH:") - 2);

	// Recuperer le path
	Chaine Path_screen = ccp().CCP_Lire_Variable("SCR_SAVE", 3, _cle_);
	Chaine File_name = texte(NomOS, "_", noyau().get_Date(noyau().get_Date_format()), "_", noyau().get_Heure(noyau().get_Time_format()), "_", systeme().get_Secondes(), "_" ".png");
	File_name = noyau().remplacer_Caractere(Chaine(File_name), "/", "-");
	File_name = noyau().remplacer_Caractere(Chaine(File_name), "\\", "-");
	File_name = noyau().remplacer_Caractere(Chaine(File_name), ":", "-");

	Chaine path_final = systeme().check_NomAutorise(texte(Path_screen, "\\", File_name), true, true, false);

	bool Resultat = systeme().creer_Repertoire(Chaine(Path_screen), "") != 0;

	if (Resultat)
	{
		journal(selon_langue("[Screenshot] Repertoire introuvable, creation ... ", "[Screenshot] No exist folder, creating ... "), dbg().Couleur_Action, SUITE | DATE);
		journal("[OK]", dbg().Couleur_OK, OBLIGATOIRE);
	}

	// Enregistrer la capture
	systeme().Save_png(screenshot_ID, path_final);

	// Supprimer le buffer
	systeme().Memoire_MAP.Supprimer_BITMAP(screenshot_ID);

	if (debogage())
		journal(en_francais()
			? texte("[Instagrameur] Screenshot enregistre sous '", path_final, "'")
			: texte("[Instagramer] Saved screenshot under '", path_final, "'"), dbg().Couleur_OK, DATE, systeme().RetourVAR_PNG.texte());

	return true;
}

Chaine __Noyau_Cpcdos_OSx__::encrypt_message(const Chaine& message)
{
	// This function allow to to encrypt text with simple function

	Chaine enc_message = repeter(message.longueur(), ' ');
	Chaine final_message;
	const int32_t fin1 = message.longueur() - 1;
	for (int32_t index = 0; index <= fin1; index++)
	{
		enc_message.donnees[index] = static_cast<char>(static_cast<uint8_t>(message.donnees[index]) ^ (index + message.longueur()) * 64);
		final_message = texte(static_cast<uint8_t>(enc_message.donnees[index]), final_message);
	}

	return Chaine(final_message);
}

void __Noyau_Cpcdos_OSx__::tester_erreur_memoire()
{
	{
		bool testerreur = false;
		for (int32_t Boucle = 1; Boucle <= ccp()._MAX_CMD_CCP; Boucle++)
		{
			if (Boucle > ccp()._MAX_CMD_CCP)
				break;

			// DEV temporaire: Si commande vide alors on saute
			// directement aux commandes graphiques
			if (ccp().Liste_CMD_FR[Boucle].vide() && Boucle < 128)
				Boucle = 128;

			// Chercher la syntaxe Francophone
			if (ccp().Liste_CMD_FR[Boucle].cherche("/") > 0 || ccp().Liste_CMD_FR[Boucle].cherche(".") == 1)
			{
			}
			else
			{
				testerreur = true;
				afficher(texte("FR ERREUR(", Boucle, "):", ccp().Liste_CMD_FR[Boucle], "."));
			}

			// Chercher la syntaxe Anglophone
			if (ccp().Liste_CMD_EN[Boucle].cherche("/") > 0 || ccp().Liste_CMD_EN[Boucle].cherche(".") == 1)
			{
			}
			else
			{
				testerreur = true;
				afficher(texte("EN ERREUR(", Boucle, "):", ccp().Liste_CMD_EN[Boucle], "."));
			}
		}

		if (testerreur)
		{
			afficher("Des erreurs detectes");
			afficher("Appuyer sur une touche");
			dormir(-1);
		}
	}
}
