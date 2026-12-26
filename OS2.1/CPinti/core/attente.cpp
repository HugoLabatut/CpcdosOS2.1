/*  Vrai repos du processeur quand tous les threads dorment.

    L'ordonnanceur (pth) attend alors dans select(), qui tournait en boucle
    autour de __dpmi_yield() : le processeur restait a 100 %. Ici il s'arrete
    (HLT) jusqu'a la prochaine interruption : timer, clavier, souris...

    HLT est interdit au programme en mode protege : il est execute par une
    petite routine en memoire DOS, appelee en mode reel par DPMI.

    Branche par -wrap,select,-wrap,__dpmi_yield (build/FB/ARGS.CFG).
    SET CPCDOS_IDLE=OFF avant CPCLDR.EXE : pas de HLT.  */

#include <dos.h>
#include <stdlib.h>
#include <string.h>
#include <dpmi.h>
#include <go32.h>
#include <sys/movedata.h>
#include <sys/time.h>
#include <sys/types.h>

#include "attente.h"

// core.h copie ses tables dans chaque fichier qui l'inclut
namespace cpinti { namespace gestionnaire_tache { bool state_SectionCritique(); } }

extern "C" {
	int  __real_select(int n, fd_set* lect, fd_set* ecr, fd_set* exc, struct timeval* delai);
	int  __wrap_select(int n, fd_set* lect, fd_set* ecr, fd_set* exc, struct timeval* delai);
	void __real___dpmi_yield(void);
	void __wrap___dpmi_yield(void);
	int  cpc_pauses_demarrage(void);
}

namespace {

typedef long long s64;

const s64 SECONDE     = 1000000;	// en microsecondes
const s64 SANS_LIMITE = -1;
const unsigned long TAILLE_PILE = 2048;	// pile des interruptions pendant HLT

const unsigned char ROUTINE[] = { 0xFB, 0xF4, 0xCB };	// sti ; hlt ; retf

bool actif = false;
unsigned short segment;

s64 delai_demande = SANS_LIMITE;	// du select() en cours

// Duree d'un HLT : 1 ms en mode graphique (timer a 1000 Hz), 55 ms sinon
s64 periode = SECONDE;
s64 periode_max;			// la plus longue de la seconde en cours
s64 periode_debut;

// Jauge CPU
s64 repos;				// temps passe en HLT depuis jauge_debut
s64 jauge_debut;
unsigned long jauge_repos;		// pour mille, derniere seconde complete

s64 maintenant()
{
	struct timeval t;
	gettimeofday(&t, NULL);
	return static_cast<s64>(t.tv_sec) * SECONDE + t.tv_usec;
}

// Windows gere lui-meme le temps rendu par __dpmi_yield
bool sous_windows()
{
	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.ax = 0x1600;
	if (__dpmi_int(0x2F, &r) != 0) return false;
	return r.h.al != 0x00 && r.h.al != 0x80;
}

__attribute__((constructor)) void attente_initialiser()
{
	const char* choix = getenv("CPCDOS_IDLE");
	if (choix != NULL && (strcasecmp(choix, "OFF") == 0 || strcmp(choix, "0") == 0)) return;
	if (sous_windows()) return;

	int selecteur;
	const int seg = __dpmi_allocate_dos_memory(static_cast<int>((TAILLE_PILE + 16) / 16), &selecteur);
	if (seg < 0) return;
	dosmemput(ROUTINE, sizeof ROUTINE, static_cast<unsigned long>(seg) * 16);
	segment = static_cast<unsigned short>(seg);
	actif = true;
}

void arreter_processeur()
{
	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.cs = segment;
	r.x.ss = segment;
	r.x.sp = static_cast<unsigned short>(TAILLE_PILE + 16);
	__dpmi_simulate_real_mode_procedure_retf(&r);
}

} // namespace

void __wrap___dpmi_yield(void)
{
	if (!actif) {
		__real___dpmi_yield();
		return;
	}

	// Section critique : les interruptions doivent rester coupees
	if (cpinti::gestionnaire_tache::state_SectionCritique()) return;

	// L'ordonnanceur est cree pendant une section critique : sans ceci il
	// tourne interruptions coupees, clavier et souris attendent
	enable();

	const s64 debut = maintenant();
	s64 age = debut - periode_debut;
	if (age < 0 || age >= SECONDE) {
		// Remesurer : le timer change de frequence avec le mode graphique
		if (periode_max > 0) periode = periode_max;
		periode_max = 0;
		periode_debut = debut;
	}
	// Attente plus courte que le prochain reveil : ne pas la depasser
	else if (periode_max > 0 && cpinti::horloge_precise() && delai_demande != SANS_LIMITE && delai_demande < periode) return;

	arreter_processeur();

	const s64 duree = maintenant() - debut;
	if (duree < 0 || duree > SECONDE) return;	// heure changee
	repos += duree;
	if (duree > periode_max) periode_max = duree;
}

int __wrap_select(int n, fd_set* lect, fd_set* ecr, fd_set* exc, struct timeval* delai)
{
	const s64 precedent = delai_demande;
	delai_demande = (delai == NULL) ? SANS_LIMITE
		: static_cast<s64>(delai->tv_sec) * SECONDE + delai->tv_usec;
	const int retour = __real_select(n, lect, ecr, exc, delai);
	delai_demande = precedent;
	return retour;
}

// Pauses du demarrage qui laissent lire les messages : SET CPCDOS_PAUSES=ON
int cpc_pauses_demarrage(void)
{
	const char* choix = getenv("CPCDOS_PAUSES");
	return choix != NULL && (strcasecmp(choix, "ON") == 0 || strcmp(choix, "1") == 0);
}

namespace cpinti
{
	unsigned long attente_repos_pour_mille()
	{
		const s64 t = maintenant();
		const s64 ecoule = t - jauge_debut;
		if (ecoule < 0 || ecoule >= SECONDE) {
			s64 p = (ecoule > 0) ? repos * 1000 / ecoule : 0;
			if (p > 1000) p = 1000;
			jauge_repos = static_cast<unsigned long>(p);
			repos = 0;
			jauge_debut = t;
		}
		return jauge_repos;
	}
}
