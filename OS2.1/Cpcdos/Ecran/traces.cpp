//  Traces : Line, View, Draw String, Cls, pages d'ecran (PageSet, Flip, ScreenLock)

#include <string.h>

#include "../Include/chaine.h"
#include "ecran.h"

Contexte contexte;
bool ecran_touche = true;

// ---------------------------------------------------------------- outils

uint32_t fixer_couleur(int octets, uint32_t c)
{
	if (octets == 2) return ((c >> 3) & 0x1F) | ((c >> 5) & 0x7E0) | ((c >> 8) & 0xF800);
	return octets == 1 ? c & 0xFF : c;
}

void point(const Cible& c, int x, int y, uint32_t couleur)
{
	if (x < c.x || y < c.y || x >= c.x + c.l || y >= c.y + c.h) return;
	uint8_t* d = c.ligne(y) + x * c.octets;
	if (c.octets == 4) *reinterpret_cast<uint32_t*>(d) = couleur;
	else if (c.octets == 2) *reinterpret_cast<uint16_t*>(d) = static_cast<uint16_t>(couleur);
	else *d = static_cast<uint8_t>(couleur);
}

void coordonnees(const Cible& c, float x, float y, int& px, int& py)
{
	px = static_cast<int>(x > 0 ? x : x - 0.5f);
	py = static_cast<int>(y > 0 ? y : y - 0.5f);
	if (!contexte.vue_absolue) { px += c.x; py += c.y; }
}

/*  Coordonnees relatives (Step) : 0 A-A, 1 A-R, 2 R-A, 3 R-R (deux points),
    4 absolu, 5 relatif (un point). Retient le dernier point.  */
void relatif(int type, float& x1, float& y1, float* x2, float* y2)
{
	type &= 7;
	if (type == 2 || type == 3 || type == 5) { x1 += contexte.dernier_x; y1 += contexte.dernier_y; }
	if (x2 != nullptr && (type == 1 || type == 3)) { *x2 += x1; *y2 += y1; }
	contexte.dernier_x = x2 != nullptr ? *x2 : x1;
	contexte.dernier_y = y2 != nullptr ? *y2 : y1;
}

namespace {

inline void ordonner(int& a, int& b)	{ if (a > b) { const int t = a; a = b; b = t; } }
inline int  signe(int v)		{ return v < 0 ? -1 : 1; }
inline int  mini(int a, int b)		{ return a < b ? a : b; }
inline int  maxi(int a, int b)		{ return a > b ? a : b; }

const uint32_t PLEIN = 0xFFFF;
inline bool trace(uint32_t style, unsigned rang)	{ return (style & (0x8000u >> (rang & 15))) != 0; }

void segment(const Cible& c, int x, int y, int l, uint32_t couleur)
{
	remplir(c.ligne(y) + x * c.octets, couleur, static_cast<size_t>(l), c.octets);
}

void ligne(const Cible& c, int x1, int y1, int x2, int y2, uint32_t couleur, uint32_t style)
{
	const int droite = c.x + c.l - 1, bas = c.y + c.h - 1;
	const int haut_l = maxi(mini(y1, y2), c.y), bas_l = mini(maxi(y1, y2), bas);
	if (maxi(x1, x2) < c.x || mini(x1, x2) > droite || haut_l > bas_l) return;

	if (y1 == y2 && style == PLEIN) {
		const int g = maxi(mini(x1, x2), c.x), d = mini(maxi(x1, x2), droite);
		segment(c, g, y1, d - g + 1, couleur);
		c.salir(y1, y1);
		return;
	}

	// a : axe le plus long, b : l'autre. Bresenham, en sautant ce qui depasse
	const int64_t dx = static_cast<int64_t>(x2) - x1, dy = static_cast<int64_t>(y2) - y1;
	const bool plat = (dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy);
	const int64_t da = plat ? (dx < 0 ? -dx : dx) : (dy < 0 ? -dy : dy), db = plat ? (dy < 0 ? -dy : dy) : (dx < 0 ? -dx : dx);
	const int a0 = plat ? x1 : y1, b0 = plat ? y1 : x1;
	const int sa = plat ? signe(x2 - x1) : signe(y2 - y1), sb = plat ? signe(y2 - y1) : signe(x2 - x1);
	const int a_min = plat ? c.x : c.y, a_max = plat ? droite : bas;

	int64_t k = sa > 0 ? static_cast<int64_t>(a_min) - a0 : static_cast<int64_t>(a0) - a_max;
	int64_t fin = sa > 0 ? static_cast<int64_t>(a_max) - a0 : static_cast<int64_t>(a0) - a_min;
	if (k < 0) k = 0;
	if (fin > da) fin = da;
	if (k <= fin) {
		int64_t ecart = 2 * db * k + da;		// b avance d'un pixel tous les 2 da
		int a = a0 + sa * static_cast<int>(k);
		const int64_t avance = da != 0 ? ecart / (2 * da) : 0;
		int b = b0 + sb * static_cast<int>(avance);
		ecart -= avance * 2 * da;
		for (; k <= fin; k++, a += sa) {
			if (trace(style, static_cast<unsigned>(k))) point(c, plat ? a : b, plat ? b : a, couleur);
			ecart += 2 * db;
			if (ecart >= 2 * da) { ecart -= 2 * da; b += sb; }
		}
	}
	c.salir(haut_l, bas_l);
}

// Coins deja dans l'ordre
void cadre(const Cible& c, int x1, int y1, int x2, int y2, uint32_t couleur, bool plein, uint32_t style)
{
	const int g = maxi(x1, c.x), h = maxi(y1, c.y), d = mini(x2, c.x + c.l - 1), b = mini(y2, c.y + c.h - 1);
	if (g > d || h > b) return;

	if (plein) {
		for (int y = h; y <= b; y++) segment(c, g, y, d - g + 1, couleur);
	} else {
		// Le motif continue d'un cote a l'autre : bas, haut, droite, gauche
		const unsigned l = static_cast<unsigned>(x2 - x1 + 1), t = static_cast<unsigned>(y2 - y1 + 1);
		for (int cote = 0; cote < 2; cote++) {
			const int y = cote == 0 ? y2 : y1;
			if (y < h || y > b) continue;
			if (style == PLEIN) { segment(c, g, y, d - g + 1, couleur); continue; }
			for (int x = g; x <= d; x++)
				if (trace(style, l * static_cast<unsigned>(cote) + static_cast<unsigned>(x - x1))) point(c, x, y, couleur);
		}
		for (int cote = 0; cote < 2; cote++) {
			const int x = cote == 0 ? x2 : x1;
			if (x < g || x > d) continue;
			for (int y = h; y <= b; y++)
				if (trace(style, 2 * l + t * static_cast<unsigned>(cote) + static_cast<unsigned>(y - y1))) point(c, x, y, couleur);
		}
	}
	c.salir(h, b);
}

} // namespace

// ---------------------------------------------------------------- Line

void gfx_tracer(void* image, float fx1, float fy1, float fx2, float fy2, uint32_t couleur, int forme, uint32_t style, int options)
{
	if (ecran == nullptr) return;
	const Cible c = cibler(image);
	couleur = (options & COULEUR_PAR_DEFAUT) != 0 ? contexte.encre : fixer_couleur(c.octets, couleur);
	style &= 0xFFFF;
	relatif(options, fx1, fy1, &fx2, &fy2);
	int x1, y1, x2, y2;
	coordonnees(c, fx1, fy1, x1, y1);
	coordonnees(c, fx2, fy2, x2, y2);
	if (forme == 0) {
		ligne(c, x1, y1, x2, y2, couleur, style);
	} else {
		ordonner(x1, x2);
		ordonner(y1, y2);
		cadre(c, x1, y1, x2, y2, couleur, forme == 2, style);
	}
}

// ---------------------------------------------------------------- View, Cls

/*  Efface. 0 : toute la page ; 1 : la zone de View ; 2 : les lignes de texte
    de View Print ; autre : selon ce qui est defini.  */
void gfx_effacer(int mode)
{
	if (ecran == nullptr) return;
	const Cible c = cibler(nullptr);
	int haut, bas;
	console_bornes(haut, bas);
	if (mode != 0 && mode != 1 && mode != 2)
		mode = contexte.vue_definie ? 1 : haut == 0 && bas == ecran->rangees - 1 ? 0 : 2;

	if (mode == 1) {
		for (int y = c.y; y < c.y + c.h; y++) segment(c, c.x, y, c.l, contexte.fond);
		c.salir(c.y, c.y + c.h - 1);
	} else {
		const int debut = mode == 0 ? 0 : haut * ecran->police->hauteur;
		const int fin = mode == 0 ? ecran->hauteur : (bas + 1) * ecran->police->hauteur;
		remplir(c.ligne(debut), contexte.fond, static_cast<size_t>(ecran->largeur) * static_cast<size_t>(fin - debut), c.octets);
		c.salir(debut, fin - 1);
	}
	if (mode != 2) {
		contexte.dernier_x = static_cast<float>(c.x + (c.l >> 1));
		contexte.dernier_y = static_cast<float>(c.y + (c.h >> 1));
	}
	if (mode != 1) {
		ecran->defilement_attendu = false;
		ecran->texte_x = 0;
		ecran->texte_y = haut;
	}
}

void gfx_vue(int x1, int y1, int x2, int y2, uint32_t remplissage, uint32_t bordure, int options)
{
	const int SANS_REMPLISSAGE = COULEUR_PAR_DEFAUT, SANS_BORDURE = 0x40000000, ABSOLUE = 1;
	const int AUCUNE = static_cast<int>(0xFFFF8000);
	if (ecran == nullptr) return;
	ecran_touche = true;
	ordonner(x1, x2);
	ordonner(y1, y2);
	const int l = ecran->largeur, h = ecran->hauteur;

	if ((x1 | y1 | x2 | y2) == AUCUNE) {
		contexte.vue_x = contexte.vue_y = 0;
		contexte.vue_l = l;
		contexte.vue_h = h;
		contexte.vue_definie = false;
		return;
	}
	if (x1 >= l || y1 >= h || x2 < 0 || y2 < 0) return;

	contexte.vue_definie = true;
	contexte.vue_absolue = (options & ABSOLUE) != 0;
	if ((options & SANS_BORDURE) == 0) {
		Cible c = cibler(nullptr);
		c.x = c.y = 0;
		c.l = l;
		c.h = h;
		cadre(c, x1 - 1, y1 - 1, x2 + 1, y2 + 1, fixer_couleur(c.octets, bordure) & ecran->masque, false, PLEIN);
	}
	x1 = maxi(x1, 0);
	y1 = maxi(y1, 0);
	x2 = mini(x2, l - 1);
	y2 = mini(y2, h - 1);
	contexte.vue_x = x1;
	contexte.vue_y = y1;
	contexte.vue_l = x2 - x1 + 1;
	contexte.vue_h = y2 - y1 + 1;
	if ((options & SANS_REMPLISSAGE) == 0) {
		const uint32_t fond = contexte.fond;
		contexte.fond = fixer_couleur(ecran->octets_pixel, remplissage);
		gfx_effacer(1);
		contexte.fond = fond;
	}
}

// ---------------------------------------------------------------- Draw String

// Avec la police de l'ecran
void gfx_ecrire(void* image, float fx, float fy, const ChaineFB& t, uint32_t couleur)
{
	if (ecran == nullptr) return;
	const Cible c = cibler(image);
	couleur = fixer_couleur(c.octets, couleur);
	relatif(0, fx, fy, nullptr, nullptr);
	int x, y;
	coordonnees(c, fx, fy, x, y);

	const Police& p = *ecran->police;
	const int longueur = t.longueur();
	const int haut = maxi(y, c.y), bas = mini(y + p.hauteur, c.y + c.h) - 1;
	if (haut <= bas && x < c.x + c.l && static_cast<int64_t>(x) + static_cast<int64_t>(longueur) * p.largeur > c.x) {
		for (int i = x < c.x ? (c.x - x) / p.largeur : 0; i < longueur; i++) {
			const int gauche = x + i * p.largeur;
			if (gauche >= c.x + c.l) break;
			const uint8_t* dessin = p.dessin + static_cast<uint8_t>(t.donnees[i]) * p.hauteur;
			for (int l = haut; l <= bas; l++)
				for (int bits = dessin[l - y], px = gauche; bits != 0; bits >>= 1, px++)
					if ((bits & 1) != 0) point(c, px, l, couleur);
		}
		c.salir(haut, bas);
	}
}

// ---------------------------------------------------------------- pages

void gfx_verrouiller(void)
{
	if (ecran != nullptr) ecran->verrous++;
}

void gfx_deverrouiller(int debut, int fin)
{
	if (ecran == nullptr || ecran->verrous == 0) return;
	if (debut < 0) debut = 0;
	if (fin < 0) fin = ecran->hauteur - 1;
	if (ecran->page_visible == contexte.page_travail && debut <= fin && fin < ecran->hauteur)
		memset(ecran->lignes_sales + debut, 1, static_cast<size_t>(fin - debut + 1));
	ecran->verrous--;
}

void* gfx_pixels(void)
{
	return ecran != nullptr ? cibler(nullptr).pixels : nullptr;
}

int gfx_pages(int travail, int visible)
{
	if (ecran == nullptr) return -1;
	const int avant = ecran->page_visible << 8 | contexte.page_travail;
	ecran_touche = true;
	if (travail < 0 && visible < 0) travail = visible = 0;
	if (travail >= 0 && travail < ecran->nombre_pages) contexte.page_travail = travail;
	if (visible >= 0 && visible < ecran->nombre_pages && visible != ecran->page_visible) {
		verrouiller_donnees(ecran->page[visible], static_cast<size_t>(ecran->pas * ecran->hauteur));
		uint8_t* ancienne = ecran->affichee;
		ecran->affichee = ecran->page[visible];
		ecran->page_visible = visible;
		memset(ecran->lignes_sales, 1, static_cast<size_t>(ecran->hauteur));
		deverrouiller(ancienne, static_cast<size_t>(ecran->pas * ecran->hauteur));
	}
	return avant;
}

// ScreenCopy, Flip : seulement la zone de View
int gfx_basculer(int source, int dest)
{
	if (ecran == nullptr || source >= ecran->nombre_pages || dest >= ecran->nombre_pages) return FB_ERREUR;
	Cible c = cibler(nullptr);
	const uint8_t* s = source < 0 ? c.pixels : ecran->page[source];
	c.pixels = dest < 0 ? ecran->affichee : ecran->page[dest];
	c.affichee = c.pixels == ecran->affichee;
	if (s == c.pixels) return FB_OK;
	for (int y = c.y; y < c.y + c.h; y++)
		copier(c.ligne(y) + c.x * c.octets, s + y * c.pas + c.x * c.octets, static_cast<size_t>(c.l * c.octets));
	c.salir(c.y, c.y + c.h - 1);
	return FB_OK;
}
