/*  Threads des clients et des serveurs.

    Version C++ de RES_Thrd.bas (Sebastien FAVIER). Chaque thread appelle CPinti
    Core, qui ne revient qu'a la fin de la connexion, puis libere sa case. */

#include "noyau.h"
#include "reseau.h"

namespace {

// Etats d'un thread
enum Etat : unsigned long { EN_EXECUTION = 83, EN_ARRET = 70, ARRETE = 76 };
const int32_t THREAD_OK = 0;

// Attend l'autorisation de demarrer ; faux si le thread est arrete avant
bool attendre_execution(const ThreadFB& t)
{
	for (;;)
	{
		unsigned long etat = cpinti::gestionnaire_tache::cpinti_etat_thread(1, t.PROC_ID, t.THREAD_ID);
		if (etat == EN_EXECUTION)
			return true;
		if (etat == ARRETE || etat == EN_ARRET)
			return false;
		ceder(0);
	}
}

void message(const char* fr, const char* en, const Chaine& suite, int couleur)
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(selon_langue(fr, en) + suite, Journal{ d.Ecran, d.NonLog, couleur, 0, d.CRLF, d.AvecDate, d.SIGN_CPCDOS, "" });
}

// Les arguments sont des entiers ranges dans des pointeurs
int32_t  entier(const void* p)	{ return reinterpret_cast<int32_t>(p); }
uint32_t naturel(const void* p)	{ return reinterpret_cast<uint32_t>(p); }

} // namespace

int32_t Client_THREAD(ThreadFB& t)
{
	// Copies : la structure appartient a l'appelant, la case peut etre liberee
	const uint32_t tid = t.THREAD_ID;
	const int32_t port = entier(t.ARG_1), type = entier(t.ARG_3), i = entier(t.ARG_4);
	Chaine adresse(*static_cast<const ChaineFB*>(t.ARG_2));

	if (!attendre_execution(t))
		return THREAD_OK;

	_RESEAU_Cpcdos_OSx__& r = noyau().RESEAU_INSTANCE;
	r.Client_TCP_CPCDOS_PORT[0] = 0;	// l'appelant peut continuer

	if (adresse.vide())
		adresse = " ";
	int32_t code = 0;
	if (type == CLIENT_TCP || type == CLIENT_UDP)
		code = cpinti::net::cpinti_client(adresse.texte(), static_cast<uint32_t>(port), tid, type);
	if (code < 0)
		r.Client_TCP_CPCDOS_PORT[0] = code;

	r.Client_TCP_CPCDOS_PORT[i] = 0;
	r.Client_TCP_CPCDOS_TID[i] = 0;
	r.Client_TCP_CPCDOS_IP[i].vider();

	if (debogage())
	{
		Chaine qui = " [" + adresse + ":" + Chaine::nombre(port) + "] ID:" + Chaine::nombre(tid);
		message("[Reseau] Client ", "[Network] ", en_francais()
			? Chaine::nombre(type) + qui + " s'est arrete avec le code '" + Chaine::nombre(code) + "'"
			: Chaine::nombre(type) + " client" + qui + " has been stopped with code '" + Chaine::nombre(code) + "'",
			dbg().Couleur_AVERTISSEMENT);
	}
	ceder(0);
	return THREAD_OK;
}

int32_t Serveur_THREAD(ThreadFB& t)
{
	const uint32_t pid = t.PROC_ID, port = naturel(t.ARG_2);
	const int32_t clients = entier(t.ARG_1), i = entier(t.ARG_3), type = entier(t.ARG_4), console = entier(t.ARG_5);

	if (!attendre_execution(t))
		return THREAD_OK;

	_RESEAU_Cpcdos_OSx__& r = noyau().RESEAU_INSTANCE;
	r.Serveur_TCP_CPCDOS_PORT[0] = 0;	// l'appelant peut continuer
	r.Serveur_TCP_CPCDOS_MODE[0] = 0;
	ceder(50000);

	if (debogage())
		message("[Reseau] Appel CPinti Core ...", "[Network] CPinti core calling ...", Chaine(), dbg().Couleur_Action);

	int32_t code = 0;
	if (type >= SRV_TCP && type <= SRV_UDP_ECHO)
		code = cpinti::net::cpinti_serveur(port, clients, pid, type);
	else
		message("[ERREUR INTERNE] Type de serveur '", "[INTERNAL ERROR] Server type '",
			Chaine::nombre(type) + selon_langue("' n'existe pas.", "' not exist."), dbg().Couleur_AVERTISSEMENT);
	if (code < 0)
	{
		r.Serveur_TCP_CPCDOS_PORT[0] = code;
		r.Serveur_TCP_CPCDOS_MODE[0] = 0;
	}

	r.Serveur_TCP_CPCDOS_PORT[i] = 0;
	r.Serveur_TCP_CPCDOS_MODE[i] = 0;

	if (console > 0)
		noyau().Fermer_thread(pid, static_cast<uint32_t>(console), false);

	if (debogage())
	{
		Chaine qui = " PORT:" + Chaine::nombre(port);
		message("[Reseau] Serveur ", "[Network] ", en_francais()
			? Chaine::nombre(type) + qui + " s'est arrete avec le code '" + Chaine::nombre(code) + "'"
			: Chaine::nombre(type) + " server" + qui + " has been stopped with code '" + Chaine::nombre(code) + "'",
			dbg().Couleur_AVERTISSEMENT);
	}
	ceder(0);
	return THREAD_OK;
}
