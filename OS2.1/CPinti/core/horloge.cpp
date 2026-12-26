/*  Horloge rapide de Cpcdos : remplace gettimeofday() de DJGPP.

    L'original fait deux appels DOS (int 21h) et un mktime() a chaque lecture,
    pour une heure qui n'avance que toutes les 55 ms. L'ordonnanceur (pth),
    TIMER et usleep la lisent en boucle.

    Pentium et plus : l'heure vient du compteur de cycles (RDTSC), etalonne au
    demarrage sur le tic du BIOS. Une fois par seconde elle est comparee a DOS :
    petit ecart rattrape en douceur, heure changee par l'utilisateur reprise.

    486 (pas de RDTSC) ou CPCDOS_CLOCK=DOS : l'heure de DOS, relue seulement
    quand le tic du BIOS a change.

    Branchee par -wrap,__gettimeofday,-wrap,gettimeofday (build/FB/ARGS.CFG).
    Pas de calcul flottant ici : appele au milieu des changements de thread.  */

#include <stdlib.h>
#include <sys/time.h>
#include <sys/farptr.h>
#include <go32.h>

#include "attente.h"

extern "C" {
	int __real___gettimeofday(struct timeval* tv, struct timezone* tz);
	int __wrap___gettimeofday(struct timeval* tv, struct timezone* tz);
	int __wrap_gettimeofday(struct timeval* tv, struct timezone* tz);
}

namespace {

typedef unsigned long long u64;
typedef long long s64;

const s64 SECONDE   = 1000000;		// en microsecondes
const s64 TIC_US    = 54925;		// periode du tic BIOS (18,2 Hz)
const int TICS_ETAL = 4;		// duree de l'etalonnage

enum Mode { MODE_INCONNU, MODE_TSC, MODE_TIC };

Mode mode = MODE_INCONNU;
struct timezone zone;

// Mode RDTSC : heure = base_us + (cycles - base_cycles) * pas / 2^32
u64 base_cycles;
s64 base_us;
unsigned long pas;		// microsecondes par cycle, en 1/2^32
unsigned long pas_corrige;	// pas, plus ou moins 1/64 pour rattraper DOS
u64 fenetre;			// cycles entre deux comparaisons avec DOS (~1 s)
s64 dernier_dos;
int hors_rythme;		// comparaisons consecutives a un autre rythme

// Mode TIC
unsigned long dernier_tic;
struct timeval derniere_heure;

inline u64 lire_cycles()
{
	u64 v;
	__asm__ __volatile__("rdtsc" : "=A"(v));
	return v;
}

inline unsigned long lire_tic()
{
	return _farpeekl(_dos_ds, 0x46C);
}

// CPUID existe si le bit 21 (ID) d'EFLAGS est modifiable ; RDTSC = bit 4 d'EDX
bool rdtsc_present()
{
	unsigned long avant, apres, a, b, c, d;
	__asm__ __volatile__(
		"pushfl\n\t"
		"pushfl\n\t"
		"popl %0\n\t"
		"movl %0, %1\n\t"
		"xorl $0x200000, %1\n\t"
		"pushl %1\n\t"
		"popfl\n\t"
		"pushfl\n\t"
		"popl %1\n\t"
		"popfl"
		: "=&r"(avant), "=&r"(apres) : : "cc", "memory");
	if (((avant ^ apres) & 0x200000UL) == 0) return false;

	__asm__ __volatile__("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "0"(0));
	if (a < 1) return false;
	__asm__ __volatile__("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "0"(1));
	return (d & 0x10UL) != 0;
}

s64 lire_dos()
{
	struct timeval t;
	__real___gettimeofday(&t, &zone);
	return static_cast<s64>(t.tv_sec) * SECONDE + t.tv_usec;
}

// Attend que le tic avance de n ; false s'il est arrete
bool attendre_tics(unsigned long n)
{
	const unsigned long debut = lire_tic();
	const u64 c = lire_cycles();
	while (lire_tic() - debut < n)
		if (lire_cycles() - c > (1ULL << 34)) return false;
	return true;
}

bool etalonner()
{
	if (!attendre_tics(1)) return false;	// se caler sur un debut de tic
	const u64 debut = lire_cycles();
	if (!attendre_tics(TICS_ETAL)) return false;
	const u64 cycles = lire_cycles() - debut;
	const u64 p = (static_cast<u64>(TICS_ETAL * TIC_US) << 32) / cycles;
	if (p == 0 || p > 0xF0000000ULL) return false;

	pas = pas_corrige = static_cast<unsigned long>(p);
	fenetre = (static_cast<u64>(SECONDE) << 32) / p;
	lire_dos();			// la premiere lecture charge le fuseau (lent)
	base_us = dernier_dos = lire_dos();
	base_cycles = lire_cycles();
	return true;
}

// Compare a DOS. "cycles" et "ecoule" (us) : depuis la derniere comparaison
void comparer(u64 cycles, s64 ecoule)
{
	const s64 dos = lire_dos();
	const s64 ecoule_dos = dos - dernier_dos;
	const s64 saut = ecoule_dos - ecoule;
	dernier_dos = dos;
	base_cycles += cycles;
	base_us += ecoule;

	if (saut > 2 * SECONDE || saut < -2 * SECONDE) {
		base_us = dos;			// date ou heure changee
		pas_corrige = pas;
		hors_rythme = 0;
		return;
	}

	// Frequence du processeur changee (economie d'energie) : confirmer sur
	// trois comparaisons, une section critique longue peut perdre des tics
	if (ecoule_dos > 0 && (ecoule_dos * 10 > ecoule * 14 || ecoule_dos * 14 < ecoule * 10)) {
		if (++hors_rythme >= 3) {
			const u64 p = static_cast<u64>(pas) * static_cast<u64>(ecoule_dos) / static_cast<u64>(ecoule);
			if (p != 0 && p <= 0xF0000000ULL) {
				pas = static_cast<unsigned long>(p);
				fenetre = (static_cast<u64>(SECONDE) << 32) / p;
			}
			hors_rythme = 0;
		}
	}
	else hors_rythme = 0;

	// Rattrapage sans jamais reculer
	const s64 ecart = dos - base_us;
	pas_corrige = pas;
	if (ecart > 2 * TIC_US) pas_corrige += pas / 64;
	else if (ecart < -2 * TIC_US) pas_corrige -= pas / 64;
}

// Avant main() : l'etalonnage a besoin des interruptions
__attribute__((constructor)) void horloge_initialiser()
{
	const char* choix = getenv("CPCDOS_CLOCK");
	const bool dos = choix != NULL && (choix[0] == 'D' || choix[0] == 'd');

	if (!dos && rdtsc_present() && etalonner()) mode = MODE_TSC;
	else {
		__real___gettimeofday(&derniere_heure, &zone);
		dernier_tic = lire_tic();
		mode = MODE_TIC;
	}
}

} // namespace

bool cpinti::horloge_precise()
{
	return mode == MODE_TSC;
}

int __wrap___gettimeofday(struct timeval* tv, struct timezone* tz)
{
	if (mode == MODE_INCONNU) return __real___gettimeofday(tv, tz);

	if (mode == MODE_TIC) {
		const unsigned long tic = lire_tic();
		if (tic != dernier_tic) {
			__real___gettimeofday(&derniere_heure, &zone);
			dernier_tic = tic;
		}
		if (tv) *tv = derniere_heure;
	}
	else {
		u64 cycles = lire_cycles() - base_cycles;
		if (cycles >= (fenetre << 8)) {		// plus de 4 minutes sans lecture
			base_us = dernier_dos = lire_dos();
			base_cycles = lire_cycles();
			cycles = 0;
		}
		s64 us = static_cast<s64>((cycles * pas_corrige) >> 32);
		if (cycles >= fenetre) {
			comparer(cycles, us);
			us = 0;
		}
		us += base_us;
		if (tv) {
			tv->tv_sec = static_cast<time_t>(us / SECONDE);
			tv->tv_usec = static_cast<long>(us % SECONDE);
		}
	}
	if (tz) *tz = zone;
	return 0;
}

int __wrap_gettimeofday(struct timeval* tv, struct timezone* tz)
{
	return __wrap___gettimeofday(tv, tz);
}
