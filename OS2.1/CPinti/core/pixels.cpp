/*  Boucles de pixels : references en C et parties communes (voir pixels.h).  */

// CPinti est compile en -O0
#pragma GCC optimize("O2")

#include <stdlib.h>
#include <string.h>

#include "pixels.h"

extern "C" {
	// pixels_asm.S
	void px_ycc_ligne(u8* dest, const u8* y, const u8* cb, const u8* cr, int nombre, int pas);
	void px_flou_ligne(u32* dest, int pas_dest, const u32* bord, int nombre, int rayon, const u8* moyenne);

	// Tables de px_ycc_ligne
	int px_rouge_cr[256], px_vert_cr[256], px_vert_cb[256], px_bleu_cb[256];
	u8  px_borne[768];	// px_borne[256 + v] = v ramene entre 0 et 255
}

namespace {

// Coefficients JPEG en virgule fixe 16.16
const int ROUGE_CR = 91881;	// 1,40200
const int VERT_CR  = 46802;	// 0,71414
const int VERT_CB  = 22554;	// 0,34414
const int BLEU_CB  = 116130;	// 1,77200
const int MOITIE   = 32768;	// arrondi

const int RAYON_ASM = 127;	// au-dela, les sommes depassent 16 bits

inline u8 borner(int v) { return static_cast<u8>(v < 0 ? 0 : v > 255 ? 255 : v); }

inline u32 composante(u32 pixel, int decalage) { return (pixel >> decalage) & 255; }

template <class T> void retailler(u8* dest, int pas_dest, const u8* source, int pas_source,
	const int* colonnes, int largeur, const int* lignes, int hauteur)
{
	for (int y = 0; y < hauteur; y++, dest += pas_dest) {
		if (lignes[y] < 0) continue;
		const T* s = reinterpret_cast<const T*>(source + lignes[y] * pas_source);
		T* d = reinterpret_cast<T*>(dest);
		for (int x = 0; x < largeur; x++) d[x] = s[colonnes[x]];
	}
}

int arrondi(long double x)
{
	int n;
	asm("fistpl %0" : "=m"(n) : "t"(x) : "st");
	return n;
}

/*  Le pixel suivant est ecrit aussi, sauf au bord de la source : c'est ce que
    donnait "Put (position), source, (origine)-(origine + 1), PSet"  */
void poser(int* p, const int* fin, int origine, int taille)
{
	if (p >= fin) return;
	const int dernier = taille - 1;
	if (origine > dernier) origine = dernier;
	*p++ = origine;
	if (p != fin) *p = origine < dernier ? origine + 1 : -1;
}

// Pour chaque pixel de la destination, celui de la source (-1 : aucun)
void tracer_carte(int* carte, int nombre, int taille, int nouveau, int debut)
{
	for (int i = 0; i < nombre; i++) carte[i] = -1;
	const int* fin = carte + nombre;
	if (nouveau < taille) {
		// volatile : arrondir a 32 bits a chaque pas, sinon d'autres pixels sont choisis
		const volatile float pas = static_cast<float>(static_cast<double>(taille) / nouveau);
		for (volatile float x = static_cast<float>(debut); x <= static_cast<float>(taille); x = x + pas)
			poser(carte++, fin, arrondi(x), taille);
	} else if (nouveau > taille) {
		// long double : a mi-chemin entre deux pixels, le dernier bit decide
		const long double rapport = static_cast<long double>(nouveau) / taille;
		for (int i = 0; i <= nouveau; i++) poser(carte++, fin, arrondi(static_cast<long double>(i) / rapport), taille);
	} else {
		for (int i = 0; i < nombre && i < taille; i++) carte[i] = i;
	}
}

} // namespace

void px_rvba_c(u32* dest, const u8* s, int nombre)
{
	for (int i = 0; i < nombre; i++, s += 4)
		dest[i] = static_cast<u32>(s[3]) << 24 | static_cast<u32>(s[0]) << 16 | static_cast<u32>(s[1]) << 8 | s[2];
}

void px_rvb_c(u32* dest, const u8* s, int nombre, int pas)
{
	for (int i = 0; i < nombre; i++, s += pas)
		dest[i] = 0xFF000000u | static_cast<u32>(s[0]) << 16 | static_cast<u32>(s[1]) << 8 | s[2];
}

void px_ycc_c(u8* dest, const u8* y, const u8* cb, const u8* cr, int nombre, int pas)
{
	for (int i = 0; i < nombre; i++, dest += pas) {
		const int base = y[i] * 65536 + MOITIE, r = cr[i] - 128, b = cb[i] - 128;
		dest[0] = borner((base + r * ROUGE_CR) >> 16);
		dest[1] = borner((base - r * VERT_CR - b * VERT_CB) >> 16);
		dest[2] = borner((base + b * BLEU_CB) >> 16);
		dest[3] = 255;
	}
}

void px_ycc(u8* dest, const u8* y, const u8* cb, const u8* cr, int nombre, int pas)
{
	static bool pret = false;
	if (!pret) {
		for (int i = 0; i < 256; i++) {
			px_rouge_cr[i] = (MOITIE + (i - 128) * ROUGE_CR) >> 16;
			px_bleu_cb[i]  = (MOITIE + (i - 128) * BLEU_CB) >> 16;
			px_vert_cr[i]  = MOITIE - (i - 128) * VERT_CR;
			px_vert_cb[i]  = -(i - 128) * VERT_CB;
		}
		for (int i = 0; i < 768; i++) px_borne[i] = borner(i - 256);
		pret = true;
	}
	px_ycc_ligne(dest, y, cb, cr, nombre, pas);
}

void px_lettre_c(u32* dest, const u32* source, int nombre, u32 couleur)
{
	for (int i = 0; i < nombre; i++) {
		const u32 alpha = source[i] & 0xFF000000u;
		dest[i] = alpha == 0 ? 0 : alpha | (couleur & 0x00FFFFFFu);
	}
}

void px_colonnes_c(u32* dest, const u32* source, const int* colonnes, int nombre)
{
	for (int i = 0; i < nombre; i++) dest[i] = source[colonnes[i]];
}

void px_retailler(u8* dest, int pas_dest, const u8* source, int pas_source,
	const int* colonnes, int largeur, const int* lignes, int hauteur, int octets_pixel)
{
	while (largeur > 0 && colonnes[largeur - 1] < 0) largeur--;

	if (octets_pixel == 4) {
		for (int y = 0; y < hauteur; y++, dest += pas_dest)
			if (lignes[y] >= 0)
				px_colonnes(reinterpret_cast<u32*>(dest), reinterpret_cast<const u32*>(source + lignes[y] * pas_source), colonnes, largeur);
	}
	else if (octets_pixel == 2) retailler<unsigned short>(dest, pas_dest, source, pas_source, colonnes, largeur, lignes, hauteur);
	else if (octets_pixel == 1) retailler<u8>(dest, pas_dest, source, pas_source, colonnes, largeur, lignes, hauteur);
}

void px_image(u8* dest, int pas_dest, int largeur_dest, int hauteur_dest, const u8* source, int pas_source,
	int largeur, int hauteur, int nouveau_x, int nouveau_y, int octets_pixel)
{
	if (nouveau_x == largeur && nouveau_y == hauteur) return;
	int* colonnes = static_cast<int*>(malloc(static_cast<size_t>(largeur_dest + hauteur_dest) * sizeof(int)));
	if (colonnes == NULL) return;
	int* lignes = colonnes + largeur_dest;

	// Une reduction en largeur part de la 2e colonne, sauf si la hauteur augmente
	tracer_carte(colonnes, largeur_dest, largeur, nouveau_x, nouveau_y > hauteur ? 0 : 1);
	tracer_carte(lignes, hauteur_dest, hauteur, nouveau_y, 0);
	px_retailler(dest, pas_dest, source, pas_source, colonnes, largeur_dest, lignes, hauteur_dest, octets_pixel);
	free(colonnes);
}

void px_flou_c(u32* dest, int pas_dest, const u32* source, int pas_source, int largeur, int hauteur, int rayon)
{
	const u32 fenetre = static_cast<u32>(2 * rayon + 1);
	const int dernier = largeur - 1;

	for (int y = 0; y < hauteur; y++) {
		u32 somme[4];
		for (int c = 0; c < 4; c++) {
			somme[c] = static_cast<u32>(rayon + 1) * composante(source[0], 8 * c);
			for (int i = 1; i <= rayon; i++) somme[c] += composante(source[i < dernier ? i : dernier], 8 * c);
		}

		u8* d = reinterpret_cast<u8*>(dest + y);
		for (int x = 0; x < largeur; x++, d += pas_dest) {
			*reinterpret_cast<u32*>(d) = somme[3] / fenetre << 24 | somme[2] / fenetre << 16 | somme[1] / fenetre << 8 | somme[0] / fenetre;

			const u32 entrant = source[x + rayon + 1 < dernier ? x + rayon + 1 : dernier];
			const u32 sortant = source[x - rayon > 0 ? x - rayon : 0];
			for (int c = 0; c < 4; c++) somme[c] += composante(entrant, 8 * c) - composante(sortant, 8 * c);
		}
		source = reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(source) + pas_source);
	}
}

void px_flou(u32* dest, int pas_dest, const u32* source, int pas_source, int largeur, int hauteur, int rayon)
{
	if (largeur <= 0 || hauteur <= 0) return;

	// moyenne[somme] = somme / fenetre, suivi d'une ligne aux bords repetes
	const int fenetre = 2 * rayon + 1, taille_moyenne = 256 * fenetre;
	u8* moyenne = rayon > RAYON_ASM ? NULL :
		static_cast<u8*>(malloc(static_cast<size_t>(taille_moyenne + 4 * (largeur + fenetre))));
	if (moyenne == NULL) {
		px_flou_c(dest, pas_dest, source, pas_source, largeur, hauteur, rayon);
		return;
	}
	for (int i = 0; i < taille_moyenne; i++) moyenne[i] = static_cast<u8>(i / fenetre);
	u32* bord = reinterpret_cast<u32*>(moyenne + taille_moyenne);

	for (int y = 0; y < hauteur; y++) {
		for (int i = 0; i < rayon; i++) bord[i] = source[0];
		memcpy(bord + rayon, source, 4 * static_cast<size_t>(largeur));
		for (int i = rayon + largeur; i < largeur + fenetre; i++) bord[i] = source[largeur - 1];

		px_flou_ligne(dest + y, pas_dest, bord, largeur, rayon, moyenne);
		source = reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(source) + pas_source);
	}
	free(moyenne);
}

/*  Retirer un motif rapproche les caracteres qui l'entouraient : ils peuvent en
    former un nouveau, compte lui aussi. D'ou la pile, tassee dans "texte".  */
int cpc_compter(char* texte, int taille, const char* motif, int taille_motif)
{
	int pile = 0, compte = 0;
	for (int i = 0; i < taille; i++) {
		texte[pile++] = texte[i];
		if (pile >= taille_motif && memcmp(texte + pile - taille_motif, motif, static_cast<size_t>(taille_motif)) == 0) {
			pile -= taille_motif;
			compte++;
		}
	}
	return compte;
}
