/*  Souris, clavier et evenements (ScreenEvent) en mode graphique.

    La souris passe par le pilote DOS (int 33h), qui appelle souris_rappel a
    chaque mouvement. Le clavier (clavier.cpp) previent clavier_evenement depuis
    son interruption.  */

#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI

#include <dpmi.h>
#include <string.h>

#include "ecran.h"

extern "C" {
	extern volatile int16_t cpc_souris_x, cpc_souris_y, cpc_souris_molette, cpc_souris_boutons;
	extern char cpc_souris_debut[], cpc_souris_fin[];
	void cpc_souris_rappel(void);
}

/*  Appele par le pilote de souris (rappel DPMI du mode reel) : DS:ESI est la
    pile du mode reel, ES:EDI ses registres. Tout est dans le code, verrouille
    d'un bloc.  */
asm(	".text\n\t.balign 16\n"
	"_cpc_souris_debut:\n"
	"_cpc_souris_x: .word 0\n"
	"_cpc_souris_y: .word 0\n"
	"_cpc_souris_molette: .word 0\n"
	"_cpc_souris_boutons: .word 0\n"
	"_cpc_souris_rappel:\n\t"
	"cld\n\t"
	"movl (%esi), %eax\n\t"			// retour lointain a l'appelant
	"movl %eax, %es:0x2A(%edi)\n\t"
	"addw $4, %es:0x2E(%edi)\n\t"
	"pushl %ds\n\t"
	"movw %cs:___djgpp_app_DS, %ds\n\t"
	"movw %es:0x18(%edi), %ax\n\t"		// CX
	"movw %ax, _cpc_souris_x\n\t"
	"movw %es:0x14(%edi), %ax\n\t"		// DX
	"movw %ax, _cpc_souris_y\n\t"
	"movw %es:0x10(%edi), %ax\n\t"		// BL boutons, BH molette
	"movsbw %ah, %dx\n\t"
	"subw %dx, _cpc_souris_molette\n\t"
	"andw $0xFF, %ax\n\t"
	"movw %ax, _cpc_souris_boutons\n\t"
	"popl %ds\n\t"
	"iret\n"
	"_cpc_souris_fin:\n"
	"\t.globl _cpc_souris_debut, _cpc_souris_fin, _cpc_souris_rappel\n"
	"\t.globl _cpc_souris_x, _cpc_souris_y, _cpc_souris_molette, _cpc_souris_boutons\n");

namespace {

enum { APPUI = 1, RELACHEMENT, REPETITION, SOURIS_MOUVEMENT, SOURIS_APPUI, SOURIS_RELACHEMENT, SOURIS_MOLETTE = 8 };

const int INCHANGE = static_cast<int>(0x80000000);

bool presente, a_molette, visible, enfermee;
int connue_x, connue_y, connue_molette, connus_boutons;	// deja annonces par un evenement
__dpmi_raddr rappel;
__dpmi_regs regs_rappel;
bool rappel_ouvert;

// ---------------------------------------------------------------- evenements

const unsigned PLACES = 128;
Evenement file[PLACES];
volatile unsigned premier, suivant;

// Depuis une interruption. Pleine, la file perd le plus ancien
void annoncer(const Evenement& e)
{
	Evenement& place = file[suivant % PLACES];
	place.type = e.type;
	place.souris.x = e.souris.x;
	place.souris.y = e.souris.y;
	place.souris.dx = e.souris.dx;
	place.souris.dy = e.souris.dy;
	suivant = suivant + 1;
	if (suivant - premier > PLACES) premier = suivant - PLACES;
}

// ---------------------------------------------------------------- clavier

// Caracteres des codes de touches : sans rien, avec Maj, avec Ctrl
#define T(a, b, c) { a, b, c }
uint8_t caracteres[84][3] = {
	T(0, 0, 0), T(27, 27, 0), T('1', '!', 0), T('2', '@', 0), T('3', '#', 0), T('4', '$', 0), T('5', '%', 0), T('6', '^', 0),
	T('7', '&', 0), T('8', '*', 0), T('9', '(', 0), T('0', ')', 0), T('-', '_', 0), T('=', '+', 0), T(8, 8, 127), T(9, 9, 0),
	T('q', 'Q', 17), T('w', 'W', 23), T('e', 'E', 5), T('r', 'R', 18), T('t', 'T', 20), T('y', 'Y', 25), T('u', 'U', 21), T('i', 'I', 9),
	T('o', 'O', 15), T('p', 'P', 16), T('[', '{', 27), T(']', '}', 29), T(13, 13, 10), T(0, 0, 0), T('a', 'A', 1), T('s', 'S', 0),
	T('d', 'D', 4), T('f', 'F', 6), T('g', 'G', 7), T('h', 'H', 8), T('j', 'J', 10), T('k', 'K', 11), T('l', 'L', 12), T(';', ':', 0),
	T('\'', '"', 0), T('`', '~', 0), T(0, 0, 0), T('\\', '|', 28), T('z', 'Z', 26), T('x', 'X', 24), T('c', 'C', 0), T('v', 'V', 22),
	T('b', 'B', 2), T('n', 'N', 14), T('m', 'M', 13), T(',', '<', 0), T('.', '>', 0), T('/', '?', 0), T(0, 0, 0), T('*', '*', 0),
	T(0, 0, 0), T(' ', ' ', ' '), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0),
	T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0),
	T(0, 0, 0), T(0, 0, 0), T('-', '-', 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T('+', '+', 0), T(0, 0, 0),
	T(0, 0, 0), T(0, 0, 0), T(0, 0, 0), T(0, 0, 0)
};
#undef T
const int PAVE = 0x47, PAVE_FIN = 0x53;
uint8_t pave[PAVE_FIN - PAVE + 1] = { '7', '8', '9', 0, '4', '5', '6', '+', '1', '2', '3', '0', '.' };

bool ecoute;			// un mode graphique est ouvert

void annoncer_touche(int code, int etat)
{
	int c = 0;
	if ((etat & TOUCHE_ALT) == 0) {
		if ((etat & (TOUCHE_VERR_NUM | TOUCHE_CTRL | TOUCHE_MAJ)) == TOUCHE_VERR_NUM && code >= PAVE && code <= PAVE_FIN)
			c = pave[code - PAVE];
		else if (code >= 0 && code < 84)
			c = caracteres[code][(etat & TOUCHE_CTRL) != 0 ? 2 : (etat & TOUCHE_MAJ) != 0 ? 1 : 0];
		if ((etat & TOUCHE_VERR_MAJ) != 0) {
			if ((etat & TOUCHE_MAJ) != 0) { if (c >= 'A' && c <= 'Z') c += 'a' - 'A'; }
			else if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
		}
	}
	Evenement e;
	e.type = (etat & TOUCHE_ENFONCEE) == 0 ? RELACHEMENT : (etat & TOUCHE_REPETEE) != 0 ? REPETITION : APPUI;
	e.souris.dx = e.souris.dy = 0;
	e.clavier.code = code;
	e.clavier.caractere = c;
	annoncer(e);
}

int pilote_souris(int fonction, int cx, int dx)
{
	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.ax = static_cast<uint16_t>(fonction);
	r.x.cx = static_cast<uint16_t>(cx);
	r.x.dx = static_cast<uint16_t>(dx);
	__dpmi_int(0x33, &r);
	return fonction == 0x11 ? (r.x.ax == 0x574D ? r.x.cx & 1 : 0) : r.x.ax;		// 'WM' : pilote a molette
}

inline int borner(int v, int max)	{ return v < 0 ? 0 : v > max ? max : v; }

} // namespace

// ---------------------------------------------------------------- pilote

void evenements_verrouiller()
{
	verrouiller_donnees(file, sizeof file);
	verrouiller_donnees(const_cast<unsigned*>(&premier), sizeof premier);
	verrouiller_donnees(const_cast<unsigned*>(&suivant), sizeof suivant);
	verrouiller_donnees(caracteres, sizeof caracteres);
	verrouiller_donnees(pave, sizeof pave);
	verrouiller_donnees(&ecoute, sizeof ecoute);
	verrouiller_code(reinterpret_cast<const void*>(annoncer), 4096);
	verrouiller_code(reinterpret_cast<const void*>(annoncer_touche), 4096);
	verrouiller_code(reinterpret_cast<const void*>(clavier_evenement), 1024);
}

// Depuis l'interruption du clavier
void clavier_evenement(int code, int etat)
{
	if (ecoute) annoncer_touche(code, etat);
}

void clavier_ouvrir()
{
	evenements_verrouiller();
	premier = suivant = 0;
	ecoute = true;
	clavier_installer();
}

void clavier_fermer()	{ ecoute = false; }

void souris_ouvrir(int largeur, int hauteur)
{
	presente = visible = enfermee = false;
	unsigned long vecteur = 0;
	__dpmi_raddr v;
	if (__dpmi_get_real_mode_interrupt_vector(0x33, &v) == 0) vecteur = static_cast<unsigned long>(v.segment) << 16 | v.offset16;
	if (vecteur == 0 || pilote_souris(0, 0, 0) == 0) return;

	a_molette = pilote_souris(0x11, 0, 0) != 0;
	pilote_souris(7, 0, largeur - 1);
	pilote_souris(8, 0, hauteur - 1);
	pilote_souris(2, 0, 0);			// cache le curseur du pilote DOS

	verrouiller_code(cpc_souris_debut, static_cast<size_t>(cpc_souris_fin - cpc_souris_debut));
	verrouiller_donnees(&regs_rappel, sizeof regs_rappel);
	verrouiller_donnees(&presente, sizeof presente);
	verrouiller_donnees(&visible, sizeof visible);
	verrouiller_donnees(&connue_x, sizeof connue_x);
	verrouiller_donnees(&connue_y, sizeof connue_y);
	verrouiller_donnees(&connue_molette, sizeof connue_molette);
	verrouiller_donnees(&connus_boutons, sizeof connus_boutons);
	verrouiller_code(reinterpret_cast<const void*>(souris_evenements), 4096);
	verrouiller_code(reinterpret_cast<const void*>(souris_curseur), 4096);
	if (__dpmi_allocate_real_mode_callback(cpc_souris_rappel, &regs_rappel, &rappel) != 0) return;
	rappel_ouvert = true;

	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.ax = 0xC;
	r.x.cx = 0xFF;				// tous les mouvements et boutons
	r.x.es = rappel.segment;
	r.x.dx = rappel.offset16;
	__dpmi_int(0x33, &r);

	cpc_souris_x = static_cast<int16_t>(largeur / 2);
	cpc_souris_y = static_cast<int16_t>(hauteur / 2);
	cpc_souris_molette = cpc_souris_boutons = 0;
	pilote_souris(4, cpc_souris_x, cpc_souris_y);
	connue_x = cpc_souris_x;
	connue_y = cpc_souris_y;
	connue_molette = connus_boutons = 0;
	presente = visible = true;
}

void souris_fermer()
{
	if (rappel_ouvert) {
		pilote_souris(0, 0, 0);		// oublie aussi le rappel
		__dpmi_free_real_mode_callback(&rappel);
		rappel_ouvert = false;
	}
	presente = visible = false;
}

bool souris_curseur(int& x, int& y)
{
	x = cpc_souris_x;
	y = cpc_souris_y;
	return presente && visible;
}

void souris_evenements()
{
	if (!presente) return;
	const int x = cpc_souris_x, y = cpc_souris_y, molette = cpc_souris_molette, boutons = cpc_souris_boutons;
	Evenement e;
	e.souris.x = e.souris.y = e.souris.dx = e.souris.dy = 0;
	if (x != connue_x || y != connue_y) {
		e.type = SOURIS_MOUVEMENT;
		e.souris.x = x;
		e.souris.y = y;
		e.souris.dx = x - connue_x;
		e.souris.dy = y - connue_y;
		annoncer(e);
	}
	if (molette != connue_molette) {
		e.type = SOURIS_MOLETTE;
		e.valeur = molette;
		annoncer(e);
	}
	for (int b = 4; b != 0; b >>= 1)
		if (((boutons ^ connus_boutons) & b) != 0) {
			e.type = (boutons & b) != 0 ? SOURIS_APPUI : SOURIS_RELACHEMENT;
			e.valeur = b;
			annoncer(e);
		}
	connue_x = x;
	connue_y = y;
	connue_molette = molette;
	connus_boutons = boutons;
}

// ---------------------------------------------------------------- pour noyau.cpp

int gfx_souris_lire(int* x, int* y, int* molette, int* boutons, int* bornee)
{
	const bool lisible = ecran != nullptr && presente;
	if (x != nullptr) *x = lisible ? cpc_souris_x : -1;
	if (y != nullptr) *y = lisible ? cpc_souris_y : -1;
	if (molette != nullptr) *molette = !lisible ? -1 : a_molette ? cpc_souris_molette : 0;
	if (boutons != nullptr) *boutons = lisible ? cpc_souris_boutons : -1;
	if (bornee != nullptr) *bornee = lisible ? static_cast<int>(enfermee) : -1;
	return lisible ? FB_OK : FB_ERREUR;
}

int gfx_souris_placer(int x, int y, int curseur, int enfermer)
{
	if (ecran == nullptr) return FB_ERREUR;
	if (presente) {
		if (curseur != INCHANGE) visible = curseur != 0;
		if (x != INCHANGE || y != INCHANGE) {
			x = borner(x == INCHANGE ? cpc_souris_x : x, ecran->largeur - 1);
			y = borner(y == INCHANGE ? cpc_souris_y : y, ecran->hauteur - 1);
			cpc_souris_x = static_cast<int16_t>(x);
			cpc_souris_y = static_cast<int16_t>(y);
			pilote_souris(4, x, y);
		}
		if (enfermer >= 0) enfermee = enfermer > 0;
	}
	return FB_OK;
}

// e NULL : y a-t-il un evenement ?
int gfx_evenement(Evenement* e)
{
	if (ecran == nullptr) return 0;
	interruptions_couper();
	const bool un = premier != suivant;
	if (un && e != nullptr) {
		*e = file[premier % PLACES];
		premier = premier + 1;
	}
	interruptions_retablir();
	return un ? -1 : 0;
}
