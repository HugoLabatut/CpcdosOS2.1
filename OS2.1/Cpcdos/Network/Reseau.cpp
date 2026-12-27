/*  Reseau : ping, requetes HTTP, clients et serveurs TCP.

    Version C++ de Reseau.bas (Sebastien FAVIER). Les echanges sont faits par
    CPinti Core (CPinti/network), chacun dans son thread (RES_Thrd.cpp).

    Un client est designe par le TID de son thread, un serveur par son port.
    La case 0 des tableaux CPCDOS_PORT sert de signal : elle vaut le port
    pendant le demarrage, puis 0, ou un code d'erreur negatif. */

#include <stdlib.h>
#include <string>

#include "noyau.h"
#include "reseau.h"

typedef _RESEAU_Cpcdos_OSx__ Reseau;

namespace {

// ---------------------------------------------------------------- codes et constantes

const int32_t SANS_RESEAU = -24, DOSBOX = -23;
const int32_t PORT_INCONNU = -10, PORT_UTILISE = -11, PLUS_DE_PLACE = -12, TID_INCONNU = -13;
const int     MAX_SRV = 24;		// _MAX_SRV ; vaut aussi pour les clients
const size_t  TAILLE_TAMPON = 16000;	// _TAILLE_MAX_BUFFER_UNIVERSEL
enum Pile { POUR_SERVEUR = 2, POUR_CPCDOS = 3 };	// _STACK_STOCKER_POUR_SERVEUR, _STACK_EXTRACT_POUR_CPCDOS

// Code a renvoyer si le reseau est coupe, sinon 0
int32_t reseau_coupe()
{
	return noyau().SANS_Reseau ? SANS_RESEAU : noyau().AVEC_DosBox ? DOSBOX : 0;
}

// ---------------------------------------------------------------- messages

void message(const Chaine& texte, int couleur, const ChaineFB& sortie, bool date = true)
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(texte, Journal{ d.Ecran, d.NonLog, couleur, 0, d.CRLF, date ? d.AvecDate : d.SansDate, d.SIGN_CPCDOS, sortie.texte() });
}

// "[RESEAU] fr" ou "[NETWORK] en"
Chaine bilingue(const Chaine& fr, const Chaine& en)
{
	return en_francais() ? "[RESEAU] " + fr : "[NETWORK] " + en;
}

void bavarder(const Chaine& fr, const Chaine& en, int couleur, const ChaineFB& sortie)
{
	if (debogage())
		message(bilingue(fr, en), couleur, sortie);
}

// Texte destine a l'utilisateur ou au script : ni date, ni signature
void repondre(const Chaine& texte, int couleur, const ChaineFB& sortie)
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(texte, Journal{ d.Ecran, d.NonLog, couleur, 0, d.CRLF, d.SansDate, d.SIGN_AFF, sortie.texte() });
}

template <class N> Chaine num(N n)	{ return Chaine::nombre(n); }

// ---------------------------------------------------------------- threads

/*  Demande de thread. Le nouveau thread lit `t` a son premier tour : l'objet doit
    vivre jusqu'a la fin de l'attente, pas seulement pendant creer().  */
struct Demande
{
	ThreadFB t;

	Demande() : t()	{}
	~Demande()	{ t.Nom.vider(); }
	Demande(const Demande&) = delete;
	Demande& operator=(const Demande&) = delete;

	uint32_t creer(const Chaine& nom, FonctionThread fonction, uint32_t pid,
		uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
	{
		t.Nom = nom;
		t.Fonction = reinterpret_cast<void*>(fonction);
		t.PROC_ID = pid;
		t.OS_ID = noyau().get_id_OS();
		t.USER_ID = noyau().get_id_Utilisateur();
		t.ARG_1 = reinterpret_cast<void*>(a1);
		t.ARG_2 = reinterpret_cast<void*>(a2);
		t.ARG_3 = reinterpret_cast<void*>(a3);
		t.ARG_4 = reinterpret_cast<void*>(a4);
		t.ARG_5 = reinterpret_cast<void*>(a5);
		return noyau().Creer_thread(t);
	}
};

// Attend que le thread ait remis le signal a 0 ou a un code d'erreur
void attendre_demarrage(const int32_t& signal, const ChaineFB& sortie)
{
	bavarder("Attente de la fin de l'operation CPinti Core...", "Waiting ending CPinti Core operation...", dbg().Couleur_Normal, sortie);
	while (const_cast<const volatile int32_t&>(signal) > 2)
		ceder(500000);
}

// ---------------------------------------------------------------- tampons d'echange

struct Tampon
{
	char* octets;

	explicit Tampon(size_t n) : octets(static_cast<char*>(calloc(n, 1)))	{}
	~Tampon()	{ free(octets); }
	Tampon(const Tampon&) = delete;
	Tampon& operator=(const Tampon&) = delete;
};

// Attend et affiche les donnees recues. `delai` en ms, 0 : sans limite
void recevoir(uint32_t pile, uint32_t port, const ChaineFB& sortie, bool attendre, double delai)
{
	if (attendre)
	{
		Chaine duree = delai > 0 ? "(" + num(delai) + " ms) " : Chaine();
		bavarder("Attente de reception " + duree + "...", "Waiting reception " + duree + "...", dbg().Couleur_Action, sortie);
	}

	Tampon tampon(TAILLE_TAMPON);
	if (!tampon.octets)
		return;
	for (double attente = 0;;)
	{
		cpinti::cpinti_GEST_BUFF_c(pile, POUR_CPCDOS, tampon.octets);
		Chaine donnees(tampon.octets);

		if (!donnees.vide())
			repondre(donnees, dbg().Couleur_SURBRILLE, sortie);
		else if (!attendre)
			bavarder("Buffer du serveur TCP " + num(port) + " vide", "Empty buffer TCP server " + num(port), dbg().Couleur_AVERTISSEMENT, sortie);

		if (!attendre)
			return;
		if (delai <= 0)
			ceder(100000);
		else
		{
			attente += 116;		// duree reelle d'un tour, en ms
			ceder(900);
		}
		if (!donnees.vide() || (delai > 0 && attente >= delai))
			return;
	}
}

bool envoyer(uint32_t pile, const ChaineFB& donnees)
{
	Chaine d(donnees);
	char vide[1] = "";
	return cpinti::cpinti_GEST_BUFF_c(pile, POUR_SERVEUR, d.donnees ? d.donnees : vide) != 0;
}

// Case du client, 0 s'il n'existe pas
int chercher_client(const Reseau& r, uint32_t tid)
{
	for (int i = 1; i <= MAX_SRV; i++)
		if (r.Client_TCP_CPCDOS_TID[i] == tid)
			return i;
	return 0;
}

int chercher_serveur(const Reseau& r, uint32_t port, int premier = 1)
{
	for (int i = premier; i <= MAX_SRV; i++)
		if (static_cast<uint32_t>(r.Serveur_TCP_CPCDOS_PORT[i]) == port)
			return i;
	return -1;
}

// ---------------------------------------------------------------- HTTP

Chaine requete(const char* methode, const ChaineFB& url, const ChaineFB& adresse)
{
	return methode + url + " " + noyau()._HTTP_VERSION + "\r\nHost: " + adresse + "\r\nUser-Agent: " + noyau()._USER_AGENT
		+ "\r\nConnection: close\r\n\r\n";
}

struct Suivi { const ChaineFB *fichier, *progression, *vitesse, *taille, *socket; };	// noms a transmettre au client

Chaine requete_http(Reseau& r, const Chaine& adresse, uint32_t port, const ChaineFB& texte, const Suivi& s, double cle, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return num(code);

	if (debogage())
	{
		Chaine serveur = adresse + ":" + num(port);
		message(bilingue("Serveur : \"" + serveur + "\"\r\nRequete HTTP : \"" + texte + "\".\r\nCache local : \"" + *s.fichier + "\".",
			"Server : \"" + serveur + "\"\r\nHTTP request : \"" + texte + "\".\r\nLocal cache : \"" + *s.fichier + "\"."),
			dbg().Couleur_VALIDATION, sortie, false);
	}

	int32_t tid = r.Client_TCP(adresse, port, noyau().get_id_PID(cle), sortie);
	if (tid <= 1)
	{
		repondre(selon_langue("Requete_http() Erreur, impossible de se connecter au serveur.",
			"Requete_http() Error, unable to connect to the server."), dbg().Couleur_ERREUR, sortie);
		return Chaine();
	}

	message("[RESEAU] Arguments File '" + *s.fichier + "' Progression '" + *s.progression + "' Speed '" + *s.vitesse
		+ "' Size '" + *s.taille + "' Socket '" + *s.socket + "'", dbg().Couleur_VALIDATION, sortie, false);

	const struct { const char* commande; const ChaineFB* valeur; } REGLAGES[] = {
		{ "#CFG_TMPFILE ",	s.fichier },
		{ "#CFG_VAR_POURCENT ",	s.progression },
		{ "#CFG_VAR_SPEED ",	s.vitesse },
		{ "#CFG_VAR_SIZE ",	s.taille },
		{ "#CFG_VAR_SOCKET ",	s.socket },
	};
	for (const auto& reglage : REGLAGES)
		if (reglage.valeur->longueur() > 1)
		{
			Chaine c = reglage.commande + *reglage.valeur;
			r.ENVOYER_Client(c, port, static_cast<uint32_t>(tid), sortie);
		}
	Chaine c(texte);
	return num(r.ENVOYER_Client(c, port, static_cast<uint32_t>(tid), sortie));
}

} // namespace

// Codes de retour : CPinti/network/ping.cpp
int32_t _RESEAU_Cpcdos_OSx__::Ping(const Chaine& adresse, double cle)
{
	noyau()._PING_MESSAGE = lire_variable("CPC_SYS.NET.ICMP", 3, cle).majuscules();
	if (int32_t code = reseau_coupe())
		return code;
	return cpinti::net::cpinti_ping_icmp(adresse.donnees, noyau()._PING_MESSAGE.donnees, 0);
}

Chaine _RESEAU_Cpcdos_OSx__::get_http(const Chaine& adresse, uint32_t port, const Chaine& url, const Chaine& fichier, bool,
	double cle, const Chaine& sortie, const Chaine& progression, const Chaine& vitesse, const Chaine& taille, const Chaine& socket)
{
	noyau()._HTTP_VERSION = lire_variable("CPC_SYS.NET.HTTP", 5, cle);
	noyau()._USER_AGENT = lire_variable("CPC_SYS.NET.USERAGENT", 5, cle);
	return requete_http(*this, adresse, port, requete("GET /", url, adresse),
		Suivi{ &fichier, &progression, &vitesse, &taille, &socket }, cle, sortie);
}

Chaine _RESEAU_Cpcdos_OSx__::head_http(const Chaine& adresse, uint32_t port, const Chaine& url, const Chaine& fichier,
	double cle, const Chaine& sortie)
{
	noyau()._USER_AGENT = lire_variable("CPC_SYS.NET.USERAGENT", 4, cle);
	noyau()._HTTP_VERSION = lire_variable("CPC_SYS.NET.HTTP", 4, cle);
	const Chaine rien;
	return requete_http(*this, adresse, port, requete("HEAD ", url, adresse),
		Suivi{ &fichier, &rien, &rien, &rien, &rien }, cle, sortie);
}

Chaine _RESEAU_Cpcdos_OSx__::Requete_http(const Chaine& adresse, uint32_t port, const Chaine& texte, bool, const Chaine& fichier,
	double cle, const Chaine& sortie, const Chaine& progression, const Chaine& vitesse, const Chaine& taille, const Chaine& socket)
{
	return requete_http(*this, adresse, port, texte, Suivi{ &fichier, &progression, &vitesse, &taille, &socket }, cle, sortie);
}

// ---------------------------------------------------------------- clients

// Rend le TID du client, ou un code d'erreur negatif
int32_t _RESEAU_Cpcdos_OSx__::Client_TCP(const Chaine& adresse, uint32_t port, uint32_t pid, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	bavarder("Demande de demarrage d'un client TCP dans un nouveau thread...", "Asking for starting TCP client in a new thread...",
		dbg().Couleur_Normal, sortie);

	int i = chercher_client(*this, 0);
	if (!i)
		return PLUS_DE_PLACE;
	int32_t& signal = Client_TCP_CPCDOS_PORT[0];
	signal = Client_TCP_CPCDOS_PORT[i] = static_cast<int32_t>(port);
	Client_TCP_CPCDOS_IP[i] = adresse;

	Demande demande;
	uint32_t tid = demande.creer("_CPCDOS_CLIENT_TCP_P" + num(port) + "_", Client_THREAD, pid,
		port, reinterpret_cast<uint32_t>(&Client_TCP_CPCDOS_IP[i]), CLIENT_TCP, static_cast<uint32_t>(i), 0);
	Client_TCP_CPCDOS_TID[i] = tid;
	attendre_demarrage(signal, sortie);

	// Relu ici : un client deja termine a libere sa case, et son TID vaut 0
	tid = Client_TCP_CPCDOS_TID[i];
	Chaine qui = "'" + adresse + ":" + num(port) + "'";
	if (signal == 0)
	{
		bavarder("Thread #" + num(tid) + " Client TCP " + qui + " en cours d'execution!",
			"Thread #" + num(tid) + " TCP Client " + qui + " in execution!", dbg().Couleur_VALIDATION, sortie);
		return static_cast<int32_t>(Client_TCP_CPCDOS_TID[i]);
	}
	int32_t code = signal;
	bavarder("Thread #" + num(tid) + " Client TCP " + qui + " est en arret! '" + num(code) + "'",
		"Thread #" + num(tid) + " TCP Client " + qui + " is in stopping! '" + num(code) + "'", dbg().Couleur_AVERTISSEMENT, sortie);
	code = signal;
	signal = 0;
	return code;
}

// Jamais ecrit
uint32_t _RESEAU_Cpcdos_OSx__::Client_UDP(const Chaine& adresse, uint32_t port, uint32_t tid, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return static_cast<uint32_t>(code);
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal("[RESEAU] Obtention (si possible) des donnees du client TCP TID:" + num(tid) + " ...",
		Journal{ d.Ecran, d.NonLog, d.Couleur_ERREUR, 0, d.CRLF, d.AvecDate, d.SIGN_AFF, sortie.texte() });
	afficher("Client_UDP(): " + adresse + ":" + num(port) + " ---> PROBLEMS FOR THIS VERSION ");
	return 0;
}

int32_t _RESEAU_Cpcdos_OSx__::RECEVOIR_Client(uint32_t, uint32_t tid, const Chaine& sortie, bool attendre, double delai)
{
	if (int32_t code = reseau_coupe())
		return code;
	bavarder("Obtention (si possible) des donnees du client TCP TID:" + num(tid) + " ...",
		"Getting (if possible) data TCP client TID:" + num(tid) + " ...", dbg().Couleur_Normal, sortie);
	int i = chercher_client(*this, tid);
	if (!i)
		return TID_INCONNU;
	recevoir(tid, static_cast<uint32_t>(Client_TCP_CPCDOS_PORT[i]), sortie, attendre, delai);
	return 0;
}

int32_t _RESEAU_Cpcdos_OSx__::ENVOYER_Client(const Chaine& texte, uint32_t, uint32_t tid, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	int i = chercher_client(*this, tid);
	if (!i)
		return TID_INCONNU;
	Chaine port = num(static_cast<uint32_t>(Client_TCP_CPCDOS_PORT[i])), taille = num(texte.longueur());
	Chaine donnees(texte);
	bavarder("Envoie des donnees au serveur TCP PORT:" + port + " (" + taille + " octets) ...",
		"Sending data to TCP server PORT:" + port + " (" + taille + " bytes) ...", dbg().Couleur_Normal, sortie);

	// #STOP et #CFG_TMPFILE sont pour le client lui-meme, le reste part au serveur
	if (donnees != "#STOP" && !donnees.cherche("#CFG_TMPFILE "))
		donnees = "#SRV " + donnees;
	if (!envoyer(tid, donnees))
		repondre("#DECO", dbg().Couleur_ERREUR, sortie);
	return 0;
}

int32_t _RESEAU_Cpcdos_OSx__::STOP_Client(const Chaine& adresse, uint32_t port, uint32_t tid, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	message(bilingue("Demande deconnexion d'une instance de client TCP (TID:" + num(tid) + ") ...",
		"Asking for deconnecting a TCP (TID:" + num(tid) + ") client instance connected " + adresse + ":" + num(port) + " ..."),
		dbg().Couleur_Normal, sortie);
	Chaine stop("#STOP");
	ENVOYER_Client(stop, port, tid, sortie);
	return 0;
}

// ---------------------------------------------------------------- serveurs

namespace {

void annoncer_serveur(const ChaineFB& sortie)
{
	bavarder("Demande de demarrage d'un serveur TCP dans un nouveau thread...", "Asking for starting TCP server in a new thread...",
		dbg().Couleur_Normal, sortie);
}

// Case reservee pour ce port, ou code d'erreur. La case 0 passe au port demande
int32_t reserver_port(Reseau& r, uint32_t port, int32_t mode)
{
	if (chercher_serveur(r, port, 0) >= 0)
		return PORT_UTILISE;
	int i = chercher_serveur(r, 0);
	if (i < 0)
		return PLUS_DE_PLACE;
	r.Serveur_TCP_CPCDOS_PORT[i] = r.Serveur_TCP_CPCDOS_PORT[0] = static_cast<int32_t>(port);
	r.Serveur_TCP_CPCDOS_MODE[i] = r.Serveur_TCP_CPCDOS_MODE[0] = mode;
	return i;
}

void serveur_lance(uint32_t tid, uint32_t port, const ChaineFB& sortie)
{
	bavarder("Thread #" + num(tid) + " Serveur TCP 'localhost:" + num(port) + "' en cours d'execution!",
		"Thread #" + num(tid) + " TCP server 'localhost:" + num(port) + "' in execution!", dbg().Couleur_VALIDATION, sortie);
}

} // namespace

// Rend 0, ou un code d'erreur (CPinti/network/serveur.cpp)
int32_t _RESEAU_Cpcdos_OSx__::Serveur_TCP(uint32_t port, int32_t clients, uint32_t pid, int32_t mode, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	if (port < 1)
		return 0;
	annoncer_serveur(sortie);
	int32_t i = reserver_port(*this, port, mode);
	if (i < 0)
		return i;

	const Chaine p = num(port);
	Demande console, serveur;
	Chaine nom;
	int32_t type = SRV_TCP;
	uint32_t tid_console = 0;

	if (mode == SRV_TCP_CCP || mode == SRV_TCP_TELNET)
	{
		// Une console dans son propre thread, reliee au serveur par le port
		type = SRV_TCP_TELNET;
		nom = "_CPCDOS_SERVER_TELNET" + p + "_";
		if (mode == SRV_TCP_CCP)
			bavarder("Creation d'un thread d'administration a distance...", "Creating remote console thread...", dbg().Couleur_Normal, sortie);
		else
			bavarder("Creation d'un thread d'administration TELNET a distance...", "Creating TELNET remote console thread...",
				dbg().Couleur_Normal, sortie);
		tid_console = console.creer((mode == SRV_TCP_CCP ? "_CPCDOS_SERVEUR_CCP-ADMIN_TCP_P" : "_CPCDOS_CONSOLE_TELNET-ADMIN_TCP_P") + p + "_",
			THREAD__MAIN_Console, pid, 0, port, 0, SRV_TCP_TELNET, 0);
		if (mode == SRV_TCP_CCP)
			ceder(0);
	}
	else if (mode == SRV_TCP_ECHO)
	{
		type = SRV_TCP_ECHO;
		nom = "_CPCDOS_SERVEUR_ECHO_TCP_P" + p + "_";
		bavarder("Creation d'un serveur d'Echo..", "Creating Echo server...", dbg().Couleur_Normal, sortie);
	}
	else
		nom = "_CPCDOS_SERVEUR_TCP_P" + p + "_";

	uint32_t tid = serveur.creer(nom, Serveur_THREAD, pid,
		static_cast<uint32_t>(clients), port, static_cast<uint32_t>(i), static_cast<uint32_t>(type), tid_console);

	int32_t& signal = Serveur_TCP_CPCDOS_PORT[0];
	attendre_demarrage(signal, sortie);
	ceder(500000);

	if (signal == 0)
	{
		serveur_lance(tid, port, sortie);
		return 0;
	}
	bavarder("Thread #" + num(tid) + " Serveur TCP 'localhost:" + p + "' est en arret! '" + num(signal) + "'",
		"Thread #" + num(tid) + " TCP server 'localhost:" + p + "' is in stopping! '" + num(signal) + "'", dbg().Couleur_AVERTISSEMENT, sortie);
	int32_t code = signal;
	signal = 0;
	return code;
}

// Reserve le port, mais ne lance rien : la creation du thread etait deja retiree de l'original
int32_t _RESEAU_Cpcdos_OSx__::Serveur_UDP(uint32_t port, int32_t, uint32_t, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	if (port < 1)
		return 0;
	annoncer_serveur(sortie);
	int32_t i = reserver_port(*this, port, 3);
	if (i < 0)
		return i;
	bavarder("Attente de la fin de l'operation CPinti Core...", "Waiting ending CPinti Core operation...", dbg().Couleur_Normal, sortie);
	serveur_lance(0, port, sortie);
	return 0;
}

// Rend la case du serveur
int32_t _RESEAU_Cpcdos_OSx__::RECEVOIR_Serveur(uint32_t port, uint32_t, const Chaine& sortie, bool attendre, double delai)
{
	if (int32_t code = reseau_coupe())
		return code;
	bavarder("Obtention (si possible) des donnees du serveur TCP PORT:" + num(port) + " ...",
		"Getting (if possible) data TCP server PORT:" + num(port) + " ...", dbg().Couleur_Normal, sortie);
	int i = chercher_serveur(*this, port);
	if (i < 0)
		return PORT_INCONNU;
	recevoir(port, port, sortie, attendre, delai);
	return i;
}

// Rend la case du serveur. "ip:port TCP#n=texte" va a un client, tout autre texte a tous
int32_t _RESEAU_Cpcdos_OSx__::ENVOYER_Serveur(const Chaine& donnees, uint32_t port, uint32_t, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	if (sortie != "ADMIN_CCP")
		bavarder("Envoie des donnees au serveur TCP PORT:" + num(port) + " ...", "Sending data to TCP server PORT:" + num(port) + " ...",
			dbg().Couleur_Normal, sortie);
	int i = chercher_serveur(*this, port);
	if (i < 0)
		return PORT_INCONNU;

	if (donnees == "#STOP")
		envoyer(port, donnees);
	else
	{
		int client = donnees.cherche("TCP#") + donnees.cherche("UDP#");
		if (client > 0 && donnees.cherche("=") > client)
			envoyer(port, "#CLT " + donnees);
		else
			envoyer(port, "#ETC 127.0.0.1:" + num(port) + " TCP#0=" + donnees);
	}
	return i;
}

int32_t _RESEAU_Cpcdos_OSx__::STOP_Serveur(uint32_t port, uint32_t tid, const Chaine& sortie)
{
	if (int32_t code = reseau_coupe())
		return code;
	message(bilingue("Demande d'arret d'un serveur TCP PORT:" + num(port) + " ...", "Asking for stopping a TCP server PORT:" + num(port) + " ..."),
		dbg().Couleur_Normal, sortie);
	Chaine stop("#STOP");
	return ENVOYER_Serveur(stop, port, tid, sortie);
}
