/*  Clavier : touches tapees (Inkey), touches enfoncees (MultiKey), pauses
    qu'une touche interrompt (Sleep).

    L'interruption du clavier note l'etat de chaque touche, puis laisse le BIOS
    faire le caractere.  */

#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI

#include <conio.h>
#include <go32.h>
#include <pc.h>
#include <sys/farptr.h>
#include <unistd.h>

#include "../Include/noyau.h"
#include "ecran.h"

namespace {

// Zone de donnees du BIOS
enum { ETAT_MAJ = 0x417, TETE = 0x41A, QUEUE = 0x41C, TAMPON_DEBUT = 0x480, TAMPON_FIN = 0x482 };
enum { COMMANDE = 0x64, DONNEE = 0x60, COUPER = 0xAD, REMETTRE = 0xAE, OCCUPE = 2 };
enum { CTRL = 0x1D, MAJ_GAUCHE = 0x2A, MAJ_DROITE = 0x36, ALT = 0x38 };

bool installe;
volatile uint8_t enfoncee[128];
volatile bool frappe;			// une touche vient d'etre enfoncee
bool etendue;				// le code precedent etait E0h
uint16_t queue_connue;

inline __attribute__((always_inline)) void commande_clavier(int c)
{
	for (int i = 0; i < 0xFFFF && (port_entree(COMMANDE) & OCCUPE) != 0; i++) { }
	port_sortie(COMMANDE, c);
}

int interruption(unsigned)
{
	commande_clavier(COUPER);
	const uint8_t lu = port_entree(DONNEE);
	const int code = lu & 0x7F;

	if (lu == 0xE0) {
		etendue = true;
	} else if (code != 0 && !(etendue && code == MAJ_GAUCHE)) {
		// Tampon du BIOS plein : il perd la plus ancienne touche au lieu de biper
		const uint16_t debut = _farpeekw(_dos_ds, TAMPON_DEBUT), fin = _farpeekw(_dos_ds, TAMPON_FIN);
		const uint16_t queue = _farpeekw(_dos_ds, QUEUE);
		uint16_t tete = _farpeekw(_dos_ds, TETE);
		const uint16_t avant = static_cast<uint16_t>(tete == debut ? fin - 2 : tete - 2);
		if (avant == queue) {
			tete = static_cast<uint16_t>(tete + 2 == fin ? debut : tete + 2);
			_farpokew(_dos_ds, TETE, tete);
		}

		const bool deja = enfoncee[code] != 0, appui = (lu & 0x80) == 0;
		enfoncee[code] = appui;
		frappe = appui;
		int etat = !appui ? 0 : deja ? TOUCHE_ENFONCEE | TOUCHE_REPETEE : TOUCHE_ENFONCEE;
		if (enfoncee[CTRL] != 0) etat |= TOUCHE_CTRL;
		if (enfoncee[MAJ_GAUCHE] != 0 || enfoncee[MAJ_DROITE] != 0) etat |= TOUCHE_MAJ;
		if (enfoncee[ALT] != 0) etat |= TOUCHE_ALT;
		const uint8_t verrous = _farpeekb(_dos_ds, ETAT_MAJ);
		if ((verrous & 0x40) != 0) etat |= TOUCHE_VERR_MAJ;
		if ((verrous & 0x20) != 0) etat |= TOUCHE_VERR_NUM;
		etendue = false;
		clavier_evenement(code, etat);
	}
	commande_clavier(REMETTRE);
	return 0;			// le BIOS fait la suite
}

bool frappe_depuis()
{
	clavier_installer();
	const uint16_t queue = _farpeekw(_dos_ds, QUEUE);
	const bool r = frappe || queue != queue_connue;
	frappe = false;
	queue_connue = queue;
	return r;
}

} // namespace

void clavier_installer()
{
	if (installe) return;
	installe = true;
	verrouiller_donnees(const_cast<uint8_t*>(enfoncee), sizeof enfoncee);
	verrouiller_donnees(const_cast<bool*>(&frappe), sizeof frappe);
	verrouiller_donnees(&etendue, sizeof etendue);
	verrouiller_donnees(&_go32_info_block, sizeof _go32_info_block);
	verrouiller_code(reinterpret_cast<const void*>(interruption), 4096);
	evenements_verrouiller();
	queue_connue = _farpeekw(_dos_ds, QUEUE);
	irq_installer(1, interruption);
}

// ---------------------------------------------------------------- noyau.h

// Vide si aucune touche ; FFh puis le code pour une touche sans caractere
Chaine lire_clavier()
{
	clavier_installer();
	char t[2] = { static_cast<char>(0xFF), 0 };
	int n = 0;
	if (kbhit()) {
		const int c = getch();
		if (c == 0 || c == 0xE0) {
			t[1] = static_cast<char>(getch());
			n = 2;
		} else {
			t[0] = static_cast<char>(c);
			n = 1;
		}
		frappe_depuis();
	}
	return Chaine(t, n);
}

bool touche_enfoncee(int code)
{
	clavier_installer();
	return code >= 0 && code < 128 && enfoncee[code] != 0;
}

void dormir(int ms)
{
	const int TRANCHE = 50;
	if (ms == -1)			// jusqu'a une touche
		while (!frappe_depuis()) usleep(TRANCHE * 1000);
	if (ms >= 100)
		for (; ms > TRANCHE; ms -= TRANCHE) {
			if (frappe_depuis()) return;
			usleep(TRANCHE * 1000);
		}
	if (ms > 0) usleep(static_cast<unsigned>(ms) * 1000);
}
