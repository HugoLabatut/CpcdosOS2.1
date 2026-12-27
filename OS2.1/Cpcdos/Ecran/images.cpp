/*  Images : ImageCreate, ImageDestroy, ImageInfo, ImageConvertRow, Put, Get.

    Une image est un en-tete de 32 octets suivi des pixels, comme avec gfxlib :
    le noyau (tImage) et les fichiers existants en dependent.  */

#include <stdlib.h>
#include <string.h>

#include "ecran.h"

namespace {

struct Entete {			// format actuel
	int32_t type;		// 7
	int32_t octets, largeur, hauteur, pas;
	int32_t reserve[3];
};
const int TYPE_IMAGE = 7;

struct Image {
	int octets, largeur, hauteur, pas;
	uint8_t* pixels;
};

// Reconnait aussi l'ancien en-tete de 4 octets de QuickBASIC
Image lire_entete(void* image)
{
	const Entete* e = static_cast<const Entete*>(image);
	uint8_t* debut = static_cast<uint8_t*>(image);
	if (e->type == TYPE_IMAGE)
		return Image{ static_cast<int>(e->octets), static_cast<int>(e->largeur), static_cast<int>(e->hauteur),
			static_cast<int>(e->pas), debut + sizeof(Entete) };
	const uint16_t* q = static_cast<const uint16_t*>(image);
	Image i;
	i.octets = q[0] & 7;
	if (i.octets == 0 && ecran != nullptr) i.octets = ecran->octets_pixel;
	i.largeur = q[0] >> 3;
	i.hauteur = q[1];
	i.pas = i.largeur * i.octets;
	i.pixels = debut + 4;
	return i;
}

inline int borner(int v, int max)	{ return v < 0 ? 0 : v > max ? max : v; }
inline void ordonner(int& a, int& b)	{ if (a > b) { const int t = a; a = b; b = t; } }

inline uint32_t en_565(uint32_t r, uint32_t v, uint32_t b)	{ return ((r << 8) & 0xF800) | ((v << 3) & 0x7E0) | (b >> 3); }

// Couleur d'une image 32 bits, transparence d'une image 8 bits
void poser_masque(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd)
{
	for (; h > 0; h--, s += ps, d += pd)
		for (int x = 0; x < l; x++) d[x * 4 + 3] = s[x];
}

} // namespace

// ---------------------------------------------------------------- cible

Cible cibler(void* image)
{
	Cible c;
	if (image == nullptr) {
		ecran_touche = true;
		c.pixels = ecran->page[contexte.page_travail];
		c.pas = ecran->pas;
		c.octets = ecran->octets_pixel;
		c.x = contexte.vue_x;
		c.y = contexte.vue_y;
		c.l = contexte.vue_l;
		c.h = contexte.vue_h;
		c.affichee = c.pixels == ecran->affichee;
	} else {
		const Image i = lire_entete(image);
		c.pixels = i.pixels;
		c.pas = i.pas;
		c.octets = i.octets;
		c.x = c.y = 0;
		c.l = i.largeur;
		c.h = i.hauteur;
		c.affichee = false;
	}
	return c;
}

void Cible::salir(int debut, int fin) const
{
	if (affichee && debut <= fin)
		memset(ecran->lignes_sales + debut, 1, static_cast<size_t>(fin - debut + 1));
}

// ---------------------------------------------------------------- creation

void* gfx_image_creer(int largeur, int hauteur, uint32_t couleur, int bits, int options)
{
	if (ecran == nullptr || largeur <= 0 || hauteur <= 0) return nullptr;

	const int octets = bits <= 0 ? ecran->octets_pixel : (bits + 7) >> 3;
	if (octets != 1 && octets != 2 && octets != 4) return nullptr;

	if ((options & COULEUR_PAR_DEFAUT) != 0)	// la couleur transparente
		couleur = octets == 1 ? 0 : octets == 2 ? 0xF81F : 0xFFFF00FF;
	else if (octets == 2)
		couleur = fixer_couleur(2, couleur);

	const int pas = (largeur * octets + 15) & ~15;
	const size_t taille = static_cast<size_t>(pas) * static_cast<size_t>(hauteur);
	uint8_t* brut = static_cast<uint8_t*>(malloc(taille + sizeof(Entete) + 18));
	if (brut == nullptr) return nullptr;

	// Alignee sur 16 octets ; l'adresse a liberer est juste avant
	uint8_t* image = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(brut) + 18) & ~static_cast<uintptr_t>(15));
	reinterpret_cast<uint8_t**>(image)[-1] = brut;

	Entete* e = reinterpret_cast<Entete*>(image);
	memset(e, 0, sizeof *e);
	e->type = TYPE_IMAGE;
	e->octets = octets;
	e->largeur = largeur;
	e->hauteur = hauteur;
	e->pas = pas;
	remplir(image + sizeof(Entete), couleur, taille / static_cast<size_t>(octets), octets);
	return image;
}

void gfx_image_detruire(void* image)
{
	if (image != nullptr) free(static_cast<void**>(image)[-1]);
}

int gfx_image_infos(void* image, int* largeur, int* hauteur, int* octets, int* pas, void** pixels, int* taille)
{
	if (image == nullptr || *static_cast<const int32_t*>(image) == 0) {
		*largeur = *hauteur = *octets = *pas = *taille = -1;
		*pixels = nullptr;
		return FB_ERREUR;
	}
	const Image i = lire_entete(image);
	*largeur = i.largeur;
	*hauteur = i.hauteur;
	*octets = i.octets;
	*pas = i.pas;
	*pixels = i.pixels;
	*taille = i.pas * i.hauteur + static_cast<int>(i.pixels - static_cast<uint8_t*>(image));
	return FB_OK;
}

// ---------------------------------------------------------------- conversion

/*  rvb : la source range rouge, vert, bleu dans cet ordre en memoire (PNG,
    JPEG) ; sinon bleu, vert, rouge, comme l'ecran.  */
void gfx_image_convertir(const uint8_t* s, int bits_source, uint8_t* d, int bits_dest, int largeur, int rvb)
{
	const int octets = (bits_dest + 7) / 8;
	uint16_t* d16 = reinterpret_cast<uint16_t*>(d);
	uint32_t* d32 = reinterpret_cast<uint32_t*>(d);

	if (bits_source <= 8) {
		if (ecran == nullptr) return;
		for (int x = 0; x < largeur; x++) {
			const uint32_t c = ecran->palette[s[x]];
			if (octets == 1) d[x] = static_cast<uint8_t>(s[x] & ecran->masque);
			else if (octets == 2) d16[x] = static_cast<uint16_t>(en_565(c & 0xFF, c >> 8 & 0xFF, c >> 16 & 0xFF));
			else d32[x] = 0xFF000000 | (c & 0xFF) << 16 | (c & 0xFF00) | (c >> 16 & 0xFF);
		}
		return;
	}
	if ((bits_source != 24 && bits_source != 32) || octets < 2 || octets > 4) return;

	const int pas = bits_source / 8, r = rvb != 0 ? 0 : 2, b = 2 - r;
	for (int x = 0; x < largeur; x++, s += pas) {
		if (octets == 2) d16[x] = static_cast<uint16_t>(en_565(s[r], s[1], s[b]));
		else d32[x] = static_cast<uint32_t>(pas == 4 ? s[3] : 0xFF) << 24 | static_cast<uint32_t>(s[r]) << 16 | static_cast<uint32_t>(s[1]) << 8 | s[b];
	}
}

// ---------------------------------------------------------------- Put, Get

int gfx_poser(void* image, float fx, float fy, void* source, int x1, int y1, int x2, int y2,
	int type, int operation, Poseur poseur, int alpha, Melangeur melangeur, void* parametre)
{
	const int TOUTE = static_cast<int>(0xFFFF0000), MODE_ALPHA = 6;
	if (ecran == nullptr || source == nullptr || type < 0 || type > 3) return FB_ERREUR;

	const Cible c = cibler(image);
	if ((type & 1) != 0) { x2 += x1; y2 += y1; }		// (x1, y1)-Step(x2, y2)
	relatif(type >= 2 ? 5 : 4, fx, fy, nullptr, nullptr);
	int x, y;
	coordonnees(c, fx, fy, x, y);

	const Image s = lire_entete(source);
	const uint8_t* pixels = s.pixels;
	int l = s.largeur, h = s.hauteur;
	if (s.octets != c.octets) {
		if (s.octets != 1 || c.octets != 4 || operation != MODE_ALPHA) return FB_ERREUR;
		poseur = nullptr;
	}

	if (x1 != TOUTE) {
		ordonner(x1, x2);
		ordonner(y1, y2);
		x1 = borner(x1, l - 1); x2 = borner(x2, l - 1);
		y1 = borner(y1, h - 1); y2 = borner(y2, h - 1);
		pixels += y1 * s.pas + x1 * s.octets;
		l = x2 - x1 + 1;
		h = y2 - y1 + 1;
	}

	if (x + l <= c.x || y + h <= c.y || x >= c.x + c.l || y >= c.y + c.h) return FB_OK;
	if (y < c.y) { pixels += (c.y - y) * s.pas;    h -= c.y - y; y = c.y; }
	if (x < c.x) { pixels += (c.x - x) * s.octets; l -= c.x - x; x = c.x; }
	if (y + h > c.y + c.h) h = c.y + c.h - y;
	if (x + l > c.x + c.l) l = c.x + c.l - x;
	if (l <= 0 || h <= 0) return FB_OK;

	uint8_t* dest = c.ligne(y) + x * c.octets;
	octets_cible = c.octets;
	if (poseur != nullptr) poseur(pixels, dest, l, h, s.pas, c.pas, alpha, melangeur, parametre);
	else poser_masque(pixels, dest, l, h, s.pas, c.pas);
	c.salir(y, y + h - 1);
	return FB_OK;
}

// `tableau` : descripteur du tableau qui recoit l'image, ou NULL
int gfx_capturer(void* image, float fx1, float fy1, float fx2, float fy2, void* dest, int type, const void* tableau)
{
	if (ecran == nullptr) return FB_ERREUR;
	const Cible c = cibler(image);
	relatif(type, fx1, fy1, &fx2, &fy2);
	int x1, y1, x2, y2;
	coordonnees(c, fx1, fy1, x1, y1);
	coordonnees(c, fx2, fy2, x2, y2);
	ordonner(x1, x2);
	ordonner(y1, y2);
	if (x1 < c.x || y1 < c.y || x2 >= c.x + c.l || y2 >= c.y + c.h) return FB_ERREUR;

	const int l = x2 - x1 + 1, h = y2 - y1 + 1, pas = (l * c.octets + 15) & ~15;
	uint8_t* d = static_cast<uint8_t*>(dest) + sizeof(Entete);
	Entete* e = static_cast<Entete*>(dest);
	e->type = TYPE_IMAGE;
	e->octets = c.octets;
	e->largeur = l;
	e->hauteur = h;
	e->pas = pas;
	if (tableau != nullptr) {
		const uintptr_t* t = static_cast<const uintptr_t*>(tableau);	// adresse, ..., taille
		if (t[2] != 0 && reinterpret_cast<uintptr_t>(d) + static_cast<uintptr_t>(pas * h) > t[0] + t[2]) return FB_ERREUR;
	}
	for (int y = y1; y <= y2; y++, d += pas)
		copier(d, c.ligne(y) + x1 * c.octets, static_cast<size_t>(l * c.octets));
	return FB_OK;
}
