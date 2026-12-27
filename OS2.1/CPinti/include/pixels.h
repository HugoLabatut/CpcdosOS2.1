/*  Boucles de pixels du noyau.

    Chaque routine existe deux fois : px_xxx, celle du noyau (assembleur 486,
    pixels_asm.S), et px_xxx_c, la reference en C (pixels.cpp). Les deux doivent
    donner exactement les memes octets : "make pixels-test" le verifie.
    Pixels de 32 bits en memoire : bleu, vert, rouge, alpha.  */

#ifndef PIXELS_H
#define PIXELS_H

typedef unsigned char u8;
typedef unsigned int  u32;

extern "C" {

// Rouge, vert, bleu, alpha (PNG) -> bleu, vert, rouge, alpha
void px_rvba  (u32* dest, const u8* source, int nombre);
void px_rvba_c(u32* dest, const u8* source, int nombre);

// Rouge, vert, bleu tous les "pas" octets (3 ou plus) -> pixels opaques
void px_rvb  (u32* dest, const u8* source, int nombre, int pas);
void px_rvb_c(u32* dest, const u8* source, int nombre, int pas);

// Ligne JPEG -> rouge, vert, bleu, 255 ; avance de "pas" octets par pixel
void px_ycc  (u8* dest, const u8* y, const u8* cb, const u8* cr, int nombre, int pas);
void px_ycc_c(u8* dest, const u8* y, const u8* cb, const u8* cr, int nombre, int pas);

// Lettres : garde l'alpha de la source, prend la couleur 0xRRVVBB
void px_lettre  (u32* dest, const u32* source, int nombre, u32 couleur);
void px_lettre_c(u32* dest, const u32* source, int nombre, u32 couleur);

// Changement de taille : dest[x] = source[colonnes[x]]
void px_colonnes  (u32* dest, const u32* source, const int* colonnes, int nombre);
void px_colonnes_c(u32* dest, const u32* source, const int* colonnes, int nombre);

/*  Image entiere : dest(x, y) = source(colonnes[x], lignes[y]). Une colonne ou
    une ligne a -1 n'est pas ecrite ; les colonnes a -1 sont toutes a la fin.  */
void px_retailler(u8* dest, int pas_dest, const u8* source, int pas_source,
	const int* colonnes, int largeur, const int* lignes, int hauteur, int octets_pixel);

/*  Image entiere changee de taille, sans lissage. nouveau_x, nouveau_y : la
    taille voulue ; largeur_dest, hauteur_dest : celle de l'image dest.  */
void px_image(u8* dest, int pas_dest, int largeur_dest, int hauteur_dest, const u8* source, int pas_source,
	int largeur, int hauteur, int nouveau_x, int nouveau_y, int octets_pixel);

/*  Une passe de flou : moyenne de 2 * rayon + 1 pixels, bords repetes. L'image
    est transposee : la ligne y devient la colonne y. "pas" en octets.  */
void px_flou  (u32* dest, int pas_dest, const u32* source, int pas_source, int largeur, int hauteur, int rayon);
void px_flou_c(u32* dest, int pas_dest, const u32* source, int pas_source, int largeur, int hauteur, int rayon);

// Compte les "motif" retires un a un de "texte", qui est modifie
int cpc_compter(char* texte, int taille, const char* motif, int taille_motif);

}

#endif
