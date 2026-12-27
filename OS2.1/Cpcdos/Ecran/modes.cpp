//  Modes graphiques : Screen, ScreenRes, ScreenInfo, ScreenList

#include <stdlib.h>
#include <string.h>

#include "../Include/noyau.h"
#include "ecran.h"

Ecran* ecran;

namespace {

struct Mode {
	int largeur, hauteur, profondeur, repetition, pages;
	int police;			// indice dans `polices`
	int colonnes, rangees;
};

const int PREMIER_MODE = 1, MODE_A_PROFONDEUR = 14;	// a partir de 14 la profondeur est au choix
const Mode modes[] = {
	{  320,  200, 2, 1, 8, 0,  40, 25 }, {  640,  200, 1, 2, 1, 0,  80, 25 },	// 1, 2
	{ 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 },
	{  320,  200, 4, 1, 8, 0,  40, 25 }, {  640,  200, 4, 2, 4, 0,  80, 25 },	// 7, 8
	{  640,  350, 4, 1, 2, 1,  80, 25 }, {  640,  350, 1, 1, 2, 1,  80, 25 },
	{  640,  480, 1, 1, 1, 2,  80, 30 }, {  640,  480, 4, 1, 1, 2,  80, 30 },	// 11, 12
	{  320,  200, 8, 1, 1, 0,  40, 25 }, {  320,  240, 8, 1, 1, 0,  40, 30 },
	{  400,  300, 8, 1, 1, 0,  50, 37 }, {  512,  384, 8, 1, 1, 2,  64, 24 },	// 15, 16
	{  640,  400, 8, 1, 1, 2,  80, 25 }, {  640,  480, 8, 1, 1, 2,  80, 30 },
	{  800,  600, 8, 1, 1, 2, 100, 37 }, { 1024,  768, 8, 1, 1, 2, 128, 48 },	// 19, 20
	{ 1280, 1024, 8, 1, 1, 2, 160, 64 },
};
const int DERNIER_MODE = PREMIER_MODE + static_cast<int>(sizeof modes / sizeof modes[0]) - 1;

int profondeur_utile(int bits)
{
	return bits == 15 ? 16 : bits == 24 ? 32 : bits;
}

void liberer(Ecran* e)
{
	if (e == nullptr) return;
	if (e->page != nullptr)
		for (int i = 0; i < e->nombre_pages; i++)
			if (e->page[i] != nullptr) free(reinterpret_cast<void**>(e->page[i])[-1]);
	free(e->page);
	free(e->lignes_sales);
	free(e);
}

void fermer()
{
	if (ecran == nullptr) return;
	pilote_fermer();
	Ecran* e = ecran;
	ecran = nullptr;
	liberer(e);
}

// A la fin du programme : sinon l'horloge appellerait du code disparu
void quitter()
{
	if (ecran == nullptr) return;
	fermer();
}

void copier_palette(int mode, int profondeur)
{
	uint32_t* p = ecran->palette;
	if (mode == 1) {
		p[0] = palette_256[0];
		p[1] = palette_256[11];
		p[2] = palette_256[13];
		p[3] = palette_256[15];
	} else if (mode > 0 && profondeur == 1) {
		p[1] = 0xFFFFFF;
	} else {
		memcpy(p, palette_256, sizeof palette_256[0] << (profondeur < 8 ? profondeur : 8));
	}
}

int allumer(int mode, const Mode& m, int profondeur, int pages, int frequence)
{
	static bool sortie_prevue;

	fermer();
	Ecran* e = static_cast<Ecran*>(calloc(1, sizeof(Ecran)));
	if (e == nullptr) return FB_MEMOIRE;
	e->mode = mode;
	e->largeur = m.largeur;
	e->hauteur = m.hauteur;
	e->profondeur = profondeur;
	e->octets_pixel = profondeur <= 8 ? 1 : profondeur / 8;
	e->pas = e->largeur * e->octets_pixel;
	e->masque = profondeur == 32 ? 0xFFFFFFFF : (1u << profondeur) - 1;
	e->repetition = m.repetition;
	e->police = &polices[m.police];
	e->colonnes = m.colonnes;
	e->rangees = m.rangees;
	e->frequence = frequence > 0 && frequence <= 500 ? frequence : 60;

	contexte = Contexte();
	contexte.vue_l = m.largeur;
	contexte.vue_h = m.hauteur;
	contexte.encre = profondeur >= 5 && profondeur <= 8 ? 15 : e->masque;
	contexte.fond = e->masque & 0xFF000000;

	const size_t pixels = static_cast<size_t>(m.largeur) * static_cast<size_t>(m.hauteur);
	const size_t taille = pixels * static_cast<size_t>(e->octets_pixel);
	e->nombre_pages = pages;
	e->page = static_cast<uint8_t**>(calloc(static_cast<size_t>(pages), sizeof(uint8_t*)));
	e->lignes_sales = static_cast<uint8_t*>(malloc(static_cast<size_t>(m.hauteur)));
	bool complet = e->page != nullptr && e->lignes_sales != nullptr;
	for (int i = 0; complet && i < pages; i++) {
		void* brut = malloc(taille + 20);
		if (brut == nullptr) { complet = false; break; }
		e->page[i] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(brut) + 19) & ~static_cast<uintptr_t>(15));
		reinterpret_cast<void**>(e->page[i])[-1] = brut;
		remplir(e->page[i], contexte.fond, pixels, e->octets_pixel);
	}
	if (!complet) { liberer(e); return FB_MEMOIRE; }
	e->affichee = e->page[0];
	memset(e->lignes_sales, 1, static_cast<size_t>(m.hauteur));

	ecran = e;
	ecran_touche = true;
	copier_palette(mode, profondeur);
	if (!pilote_ouvrir()) {
		quitter();
		return FB_ERREUR;
	}
	if (!sortie_prevue) {
		sortie_prevue = true;
		atexit(quitter);
	}
	return FB_OK;
}

// Zone de texte entiere, apres un changement de mode
int terminer(int erreur)
{
	console_toute();
	return erreur;
}

} // namespace

int gfx_mode(int mode, int profondeur, int pages, int frequence)
{
	if (mode == 0) {
		fermer();
		console_mode_texte();
		console_toute();
		effacer_ecran(true);
		return FB_OK;
	}
	if (mode < PREMIER_MODE || mode > DERNIER_MODE || modes[mode - PREMIER_MODE].largeur == 0) return FB_ERREUR;
	const Mode& m = modes[mode - PREMIER_MODE];
	const bool choix = mode >= MODE_A_PROFONDEUR && (profondeur == 8 || profondeur == 15 || profondeur == 16 || profondeur == 24 || profondeur == 32);
	return terminer(allumer(mode, m, choix ? profondeur_utile(profondeur) : m.profondeur, pages > 0 ? pages : m.pages, frequence));
}

int gfx_resolution(int largeur, int hauteur, int profondeur, int pages, int frequence)
{
	if (profondeur == 0) profondeur = 8;
	profondeur = profondeur_utile(profondeur);
	if (largeur <= 0 || hauteur <= 0 || (profondeur != 1 && profondeur != 2 && profondeur != 4 && profondeur != 8 && profondeur != 16 && profondeur != 32))
		return FB_ERREUR;
	const Mode m = { largeur, hauteur, profondeur, 1, 1, 0, largeur / 8, hauteur / 8 };
	return terminer(allumer(-1, m, profondeur, pages > 0 ? pages : 1, frequence));
}

InfosEcran ecran_infos()
{
	InfosEcran i{};
	if (ecran == nullptr) return i;
	i.largeur = ecran->largeur;
	i.hauteur = ecran->hauteur;
	i.bits = ecran->profondeur;
	i.octets_pixel = ecran->octets_pixel;
	i.pas = ecran->pas;
	i.frequence = ecran->frequence;
	i.pilote = pilote_nom();
	return i;
}

/*  Resolutions disponibles, de la plus petite a la plus grande : la premiere
    si `profondeur` > 0, puis une par appel, enfin 0.  */
int gfx_modes(int profondeur)
{
	static uint32_t liste[128];
	static int nombre, rang;
	if (profondeur > 0) {
		rang = 0;
		nombre = pilote_resolutions(profondeur, liste, 128);
	}
	return rang < nombre ? static_cast<int>(liste[rang++]) : 0;
}
