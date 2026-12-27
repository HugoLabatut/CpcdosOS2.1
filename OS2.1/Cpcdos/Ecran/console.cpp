/*  Texte : Print, Locate, Color, Cls, View Print, dans les deux modes.

    En mode graphique, les caracteres sont dessines dans la page de travail ;
    en mode texte, ils vont dans la memoire video. Les regles de retour a la
    ligne et de defilement sont les memes : imprimer().  */

#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI

#include <conio.h>
#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <stdio.h>
#include <string.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include <unistd.h>

#include "../Include/noyau.h"
#include "ecran.h"

namespace {

// Zone de texte fixee par bornes_texte(), a partir de 0 ; -1 : jusqu'en bas
int vue_haut = 0, vue_bas = -1;
bool attendu_texte;			// mode texte : la derniere ligne est pleine

int colonnes()		{ return ecran != nullptr ? ecran->colonnes : ScreenCols(); }
int rangees()		{ return ecran != nullptr ? ecran->rangees : ScreenRows(); }

// ---------------------------------------------------------------- mode texte

enum { BIOS_CURSEUR = 0x450, BIOS_FORME = 0x460, BIOS_MATERIEL = 0x410 };

unsigned adresse_carte(int x, int y)
{
	const bool monochrome = (_farpeekw(_dos_ds, BIOS_MATERIEL) & 0x30) == 0x30;
	return (monochrome ? 0xB0000u : 0xB8000u) + static_cast<unsigned>(y * ScreenCols() + x) * 2;
}

uint16_t cellule(char c)
{
	return static_cast<uint16_t>(static_cast<uint8_t>(c) | ScreenAttrib << 8);
}

void bios_video(int ax, int cx, int dx)
{
	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.ax = static_cast<uint16_t>(ax);
	r.x.cx = static_cast<uint16_t>(cx);
	r.x.dx = static_cast<uint16_t>(dx);
	__dpmi_int(0x10, &r);
}

void curseur_bios(int x, int y)		{ bios_video(0x0200, 0, y << 8 | x); }

void carte_ecrire(int x, int y, const char* t, int n)
{
	uint16_t ligne[256];
	for (int i = 0; i < n; ) {
		int k = 0;
		for (; k < 256 && i + k < n; k++) ligne[k] = cellule(t[i + k]);
		dosmemput(ligne, static_cast<size_t>(k) * 2, adresse_carte(x + i, y));
		i += k;
	}
}

void carte_vider(int haut, int bas)
{
	const uint16_t vide = cellule(' ');
	const int n = ScreenCols() * (bas - haut + 1);
	const unsigned debut = adresse_carte(0, haut);
	for (int i = 0; i < n; i++) _farpokew(_dos_ds, debut + static_cast<unsigned>(i) * 2, vide);
}

void carte_defiler(int haut, int bas, int n)
{
	const int hauteur = bas - haut + 1;
	if (n > hauteur) n = hauteur;
	const size_t octets = static_cast<size_t>((hauteur - n) * ScreenCols()) * 2;
	if (octets != 0) movedata(_dos_ds, adresse_carte(0, haut + n), _dos_ds, adresse_carte(0, haut), octets);
	carte_vider(bas - n + 1, bas);
}

// ---------------------------------------------------------------- mode graphique

template <typename T>
void dessiner_texte(uint8_t* ecran_ici, int pas, const uint8_t* texte, size_t longueur, const Police& p, uint32_t encre, uint32_t fond)
{
	const T couleurs_bit[2] = { static_cast<T>(fond), static_cast<T>(encre) };
	for (int l = 0; l < p.hauteur; l++, ecran_ici += pas) {
		T* d = reinterpret_cast<T*>(ecran_ici);
		for (size_t n = 0; n < longueur; n++) {
			unsigned bits = p.dessin[texte[n] * p.hauteur + l];
			for (int i = 0; i < p.largeur; i++, bits >>= 1) *d++ = couleurs_bit[bits & 1];
		}
	}
}

Cible cible_texte;
int sale_debut, sale_fin;	// lignes d'ecran modifiees, fin non comprise

void noter(int debut, int fin)
{
	if (debut < sale_debut) sale_debut = debut;
	if (fin > sale_fin) sale_fin = fin;
}

void viser_ecran()
{
	cible_texte = cibler(nullptr);
	cible_texte.x = cible_texte.y = 0;		// View ne limite pas le texte
	cible_texte.l = ecran->largeur;
	cible_texte.h = ecran->hauteur;
	sale_debut = ecran->hauteur;
	sale_fin = 0;
}

void dessiner(int colonne, int rangee, const char* texte, int n)
{
	const Police& p = *ecran->police;
	const uint8_t* t = reinterpret_cast<const uint8_t*>(texte);
	const int x = colonne * p.largeur, y = rangee * p.hauteur;
	if (x < 0 || y < 0 || y + p.hauteur > cible_texte.h || x >= cible_texte.l) return;

	size_t longueur = static_cast<size_t>(n);
	const size_t place = static_cast<size_t>((cible_texte.l - x) / p.largeur);
	if (longueur > place) longueur = place;
	uint8_t* d = cible_texte.ligne(y) + x * cible_texte.octets;
	if (cible_texte.octets == 4)      dessiner_texte<uint32_t>(d, cible_texte.pas, t, longueur, p, contexte.encre, contexte.fond);
	else if (cible_texte.octets == 2) dessiner_texte<uint16_t>(d, cible_texte.pas, t, longueur, p, contexte.encre, contexte.fond);
	else                              dessiner_texte<uint8_t>(d, cible_texte.pas, t, longueur, p, contexte.encre, contexte.fond);
	noter(y, y + p.hauteur);
}

void image_defiler(int y1, int y2, int n)
{
	const Police& p = *ecran->police;
	const int o = cible_texte.octets, haut = y1 * p.hauteur, bas = (y2 + 1) * p.hauteur, largeur = ecran->colonnes * p.largeur;
	int saut = n * p.hauteur;
	if (saut > bas - haut) saut = bas - haut;
	for (int y = haut; y < bas - saut; y++)
		copier(cible_texte.ligne(y), cible_texte.ligne(y + saut), static_cast<size_t>(largeur * o));
	for (int y = bas - saut; y < bas; y++)
		remplir(cible_texte.ligne(y), contexte.fond, static_cast<size_t>(largeur), o);
	noter(haut, bas);
}

int couleurs_image(int encre, int fond, bool changer)
{
	uint32_t avant = contexte.encre;
	if (ecran->profondeur <= 8) avant |= contexte.fond << 16;
	else if (ecran->profondeur == 16)
		avant = 0xFF000000 | ((avant << 3) & 0x700F8) | ((avant >> 2) & 7) | ((avant << 5) & 0xFC00) | ((avant >> 1) & 0x300) | ((avant << 8) & 0xF80000);
	if (!changer) return static_cast<int>(avant);

	if (ecran->mode >= 7 && ecran->mode <= 9) {	// le fond est la couleur 0 de la palette
		contexte.encre = static_cast<uint32_t>(encre) & 15;
		ecran->palette[0] = ecran->mode == 9 ? palette_ega[fond & 63] : palette_256[fond & 15];
		pilote_palette();
	} else {
		contexte.encre = fixer_couleur(ecran->octets_pixel, static_cast<uint32_t>(encre));
		contexte.fond = fixer_couleur(ecran->octets_pixel, static_cast<uint32_t>(fond));
	}
	return static_cast<int>(avant);
}

// ---------------------------------------------------------------- les deux

// Une ligne finie tout en bas ne fait defiler qu'au texte suivant
bool& defilement_attendu()	{ return ecran != nullptr ? ecran->defilement_attendu : attendu_texte; }

void lire_position(int& x, int& y)
{
	if (ecran != nullptr) {
		x = ecran->texte_x;
		y = ecran->texte_y;
	} else {
		x = _farpeekb(_dos_ds, BIOS_CURSEUR);
		y = _farpeekb(_dos_ds, BIOS_CURSEUR + 1);
	}
}

void ecrire_position(int x, int y)
{
	if (ecran != nullptr) {
		ecran->texte_x = x;
		ecran->texte_y = y;
	} else {
		curseur_bios(x, y);
	}
}

void imprimer(const char* t, int n)
{
	if (n <= 0) return;
	if (ecran == nullptr && !isatty(fileno(stdout))) {
		fwrite(t, 1, static_cast<size_t>(n), stdout);
		fflush(stdout);
		return;
	}
	if (ecran != nullptr) viser_ecran();

	const int largeur = colonnes(), haut = vue_haut, bas = vue_bas < 0 ? rangees() - 1 : vue_bas;
	int x, y;
	lire_position(x, y);
	const auto defiler = [&] {
		if (y <= bas) return;
		if (ecran != nullptr) image_defiler(haut, bas, y - bas);
		else carte_defiler(haut, bas, y - bas);
		y = bas;
	};
	const auto ecrire = [&](const char* morceau, int longueur) {
		while (longueur > 0) {
			defiler();
			const int k = longueur < largeur - x ? longueur : largeur - x;
			if (ecran != nullptr) dessiner(x, y, morceau, k);
			else carte_ecrire(x, y, morceau, k);
			morceau += k;
			longueur -= k;
			x += k;
			if (x >= largeur) { x = 0; y++; }
		}
	};

	if (defilement_attendu()) {
		defilement_attendu() = false;
		x = 0;
		y++;
		defiler();
	}
	if (x >= largeur) x = largeur - 1;

	bool controle = false;
	for (int i = 0; i < n; ) {
		const char c = t[i];
		controle = c == '\a' || c == '\b' || c == '\n' || c == '\r';
		if (c == '\t') {
			ecrire("        ", 8 - (x & 7));
			i++;
		} else if (!controle) {
			int k = i + 1;
			while (k < n && !(t[k] >= '\a' && t[k] <= '\n') && t[k] != '\r') k++;
			ecrire(t + i, k - i);
			i = k;
		} else {
			if (c == '\a') bios_video(0x0E07, 0, 0);
			else if (c == '\b') { if (x > 0) x--; }
			else x = 0;
			if (c == '\n') y++;
			i++;
		}
	}

	if (!controle && x == 0 && y == bas + 1) {
		defilement_attendu() = true;
		x = largeur - 1;
		y = bas;
	} else {
		defiler();
	}
	ecrire_position(x, y);
	if (ecran != nullptr) cible_texte.salir(sale_debut, sale_fin - 1);
}

} // namespace

// ---------------------------------------------------------------- ecran.h

void console_bornes(int& haut, int& bas)
{
	haut = vue_haut;
	bas = vue_bas < 0 ? rangees() - 1 : vue_bas;
}

void console_toute()
{
	vue_haut = 0;
	vue_bas = -1;
	attendu_texte = false;
	if (ecran != nullptr) placer_curseur(1, 1);
}

// 16 couleurs de fond au lieu du clignotement
void console_preparer()		{ intensevideo(); }

void console_mode_texte()
{
	textmode(C80);
	_set_screen_lines(25);
	console_preparer();
}

// ---------------------------------------------------------------- noyau.h

void afficher(const ChaineFB& ligne, bool suite)
{
	imprimer(ligne.texte(), ligne.longueur());
	if (!suite) imprimer("\r\n", 2);
}

Chaine nombre_affiche(int32_t n)	{ return n < 0 ? Chaine::nombre(n) : texte(" ", n); }

void placer_curseur(int ligne, int colonne)
{
	int haut, bas, x, y;
	console_bornes(haut, bas);
	if (ligne != 0 && (ligne <= haut || ligne > bas + 1)) return;
	if (colonne < 0 || colonne > colonnes()) return;
	defilement_attendu() = false;
	lire_position(x, y);
	ecrire_position(colonne > 0 ? colonne - 1 : x, ligne > 0 ? ligne - 1 : y);
}

void curseur_visible(bool visible)
{
	const int CACHE = 0x2000;
	defilement_attendu() = false;
	if (ecran != nullptr) return;		// pas de curseur en mode graphique
	const int forme = _farpeekw(_dos_ds, BIOS_FORME) & 0x1F1F;
	bios_video(0x0100, visible ? forme : forme | CACHE, 0);
}

void couleurs_texte(int encre, int fond)
{
	if (ecran != nullptr) couleurs_image(encre, fond, true);
	else ScreenAttrib = static_cast<unsigned char>((fond & 15) << 4 | (encre & 15));
}

int couleurs_texte()
{
	return ecran != nullptr ? couleurs_image(0, 0, false) : (ScreenAttrib & 15) | (ScreenAttrib >> 4) << 16;
}

void effacer_ecran(bool tout)
{
	const int SELON_VUE = -65536;
	if (ecran != nullptr) {
		gfx_effacer(tout ? 0 : SELON_VUE);
		return;
	}
	int haut = 0, bas = rangees() - 1;
	if (!tout) console_bornes(haut, bas);
	carte_vider(haut, bas);
	attendu_texte = false;
	curseur_bios(0, haut);
}

void bornes_texte(int haut, int bas)
{
	if (haut == 0 && bas == 0) {
		haut = 1;
		bas = rangees();
	}
	if (haut < 1 || bas < haut || bas > rangees()) return;
	vue_haut = haut - 1;
	vue_bas = bas - 1;
	placer_curseur(haut, 1);
}

int curseur_ligne()
{
	int x, y;
	lire_position(x, y);
	return y + 1;
}

int curseur_colonne()
{
	int x, y;
	lire_position(x, y);
	return x + 1;
}

int taille_console()	{ return colonnes() | rangees() << 16; }
