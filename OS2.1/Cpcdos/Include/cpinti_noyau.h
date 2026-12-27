/*  Fonctions de CPinti Core appelees par le noyau. Memes declarations que dans
    OS2.1/CPinti/include, sans leurs macros (_MAX_THREADS, doevents...). */

#ifndef CPINTI_NOYAU_H
#define CPINTI_NOYAU_H

#include <stdint.h>

namespace cpinti_dbg {
	void debug_mode(int32_t a);
}

namespace Wrapper_Cpcdos {
	int32_t cpinti_WRAPPER(int32_t FunctionID, double _CLE_, const char* ARG_1, int32_t ARG_2, void* ARG_3, void* ARG_4, void* ARG_5);
}

namespace cpinti { namespace net {
	int32_t cpinti_ping_icmp(const char* AdresseIP, const char* Message, int32_t Timeout);
	int32_t cpinti_serveur(uint32_t port, int32_t NombreClients, uint32_t ID, int32_t TypeServeur);
	int32_t cpinti_client(const char* AdresseDistant, uint32_t port, uint32_t PID, int32_t TypeClient);
}}

namespace cpinti {
	int32_t cpinti_GEST_BUFF_c(uint32_t _ID, int32_t _Source, char* _DONNEES);
	void CPINTI_DEBUG_C(const char* TexteFrancais, const char* TexteAnglais, const char* Declancheur, const char* NomFonction, int32_t DebutLigne, int32_t NiveauAlerte);
	void cpinti_doevents(uint32_t Temps);
	void cpinti_Sleep(uint32_t Temps_MS);
	void cpinti_USleep(uint32_t Temps_US);
}

namespace cpinti { namespace gestionnaire_fichier {
	bool cpinti_Fichier_Existe(const char* Source);
	uint32_t cpinti_Taille_Fichier(const char* Source);
	bool cpinti_Lire_Fichier_complet(const char* Source, const char* Mode, char* Retour_ptr, uint32_t TailleFichier);
	bool cpinti_Ecrire_Fichier_complet(const char* Source, const char* Donnees, int32_t FLAG);
	bool cpinti_Supprimer_Fichier(const char* Source, bool Securise, int32_t NombrePasses);
	bool cpinti_Copier_Fichier(const char* Source, const char* Destination, int32_t Priorite, const char* VAR_Progression, const char* VAR_Octets, const char* VAR_OctetsParSecondes, const char* VAR_Annuler, double CLE_Contexte);
}}

namespace cpinti { namespace interception {
	bool initialise_interception_exception();
	void Erreur_Fatale(int32_t numsignal, int32_t ligne, char* fichier, char* fonction);
}}

namespace cpinti { namespace gestionnaire_tache {
	bool _exit();
	bool state_SectionCritique();
	void begin_SectionCritique();
	void end_SectionCritique();
	bool initialiser_Multitache();
	uint32_t cpinti_creer_processus(uint32_t ID_KERNEL, uint32_t ID_OS, uint32_t ID_USER, uint32_t PID_PARENT, const char* NomProcessus);
	bool cpinti_arreter_processus(uint32_t ID_KERNEL, uint32_t PID);
	void cpinti_set_etat_processus(uint32_t ID_KERNEL, uint32_t PID, uint32_t ACTION);
	uint32_t cpinti_get_etat_processus(uint32_t ID_KERNEL, uint32_t PID);
	const char* cpinti_get_nom_processus(uint32_t PID);
	uint32_t cpinti_get_nombre_processus();
	uint32_t cpinti_get_nombre_thread_in_processus(uint32_t PID);
	uint32_t cpinti_creer_thread(uint32_t ID_KERNEL, uint32_t ID_OS, uint32_t ID_USER, uint32_t PID, const char* NomThread, int32_t Priorite, void* (*Fonction)(void*), void* ARG_CP, uint32_t ARG_TH);
	int32_t cpinti_arreter_thread(uint32_t ID_KERNEL, uint32_t ID_OS, uint32_t PID, bool force);
	void* cpinti_get_Arguments();
	uint32_t cpinti_etat_thread(uint32_t ID_KERNEL, uint32_t PID, uint32_t TID);
	int32_t cpinti_fin_thread(uint32_t ID_KERNEL, uint32_t PID, uint32_t TID);
	uint32_t cpinti_get_nombre_threads();
	const char* cpinti_get_nom_thread(uint32_t TID);
	uint32_t get_ThreadEnCours();
	bool free_Thread_zombie(uint32_t tid);
	uint32_t check_Thread_zombie(bool liberer, bool debug);
	void IamInLive();
	uint32_t get_cycle_cpu();
	uint32_t eval_cycle_cpu();
	uint32_t get_cycle_MAX_cpu();
	void Interruption_Timer(int32_t signal);
	void switch_context();
	void loop_MAIN();
	uint32_t get_NombreTimer();
	bool demarrer_SCHEDULER(uint32_t Timer_ID, int32_t Temps_us);
	bool stop_SCHEDULER(int32_t Frequence);
	bool initialiser_PIT(int32_t Frequence, int32_t Intervalle_INTERNE);
	uint32_t ajouter_Timer(uint32_t Fonction);
}}

#endif
