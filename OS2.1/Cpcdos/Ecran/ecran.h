/*  Ecran graphique du noyau : modes VESA, images, traces, texte, souris.

    Le noyau passe par les fonctions de noyau.h (image_poser, tracer,
    ecran_resolution, afficher...).

      donnees.cpp	polices et palettes
      images.cpp	images, Put, Get, conversions
      pixels.cpp	modes de recopie de Put (en C)
      pixels_mmx.cpp	les memes en MMX, si le processeur l'a
      traces.cpp	Line, View, Draw String, pages
      console.cpp	Print, Locate, Color, Cls, en mode texte et graphique
      modes.cpp		Screen, ScreenRes, ScreenInfo, ScreenList
      pilote.cpp	VESA et VGA, horloge qui envoie l'image a la carte
      entrees.cpp	souris, evenements
      clavier.cpp	Inkey, MultiKey, Sleep, interruption du clavier
      interruptions.cpp	interruptions materielles, memoire verrouillee

    Rien n'est envoye tout de suite a la carte video : dessiner marque des
    lignes "sales", et l'horloge les envoie 60 fois par seconde.  */

#ifndef ECRAN_H
#define ECRAN_H

#include <stdlib.h>
#include <stdint.h>

#include "interruptions.h"

struct Police {
	int largeur, hauteur;
	const uint8_t* dessin;		// 1 octet par ligne, bit 0 a gauche
};

struct Ecran {
	int mode;			// numero de Screen, -1 pour ScreenRes
	uint8_t** page;
	int nombre_pages, page_visible;
	uint8_t* affichee;		// page envoyee a la carte video
	int largeur, hauteur, profondeur, octets_pixel;
	int pas;			// octets par ligne
	uint32_t masque;		// bits utiles d'une couleur
	int repetition;			// 2 : chaque ligne est affichee deux fois
	uint32_t palette[256];		// 0x00BBVVRR
	uint8_t* lignes_sales;		// 1 = ligne a envoyer a la carte video
	const Police* police;
	int colonnes, rangees;		// taille en caracteres
	int texte_x, texte_y;		// position du texte, a partir de 0
	bool defilement_attendu;	// la derniere ligne est pleine
	int frequence;
	int verrous;
};

extern Ecran* ecran;			// NULL en mode texte
extern bool   ecran_touche;		// dessin dans l'ecran depuis la derniere remise a false

extern const Police   polices[3];	// 8x8, 8x14, 8x16
extern const uint32_t palette_256[256], palette_ega[64];

// ---------------------------------------------------------------- dessin

// Ou dessiner : une image ou, si NULL, la page de travail de l'ecran
struct Cible {
	uint8_t* pixels;
	int pas, octets;
	int x, y, l, h;			// zone permise
	bool affichee;			// la page visible : marquer ses lignes

	uint8_t* ligne(int no) const	{ return pixels + no * pas; }
	void salir(int debut, int fin) const;	// lignes comprises, deja dans l'ecran
};

struct Contexte {
	int page_travail;
	int vue_x, vue_y, vue_l, vue_h;
	bool vue_definie, vue_absolue;	// View ; View Screen
	float dernier_x, dernier_y;	// pour Step
	uint32_t encre, fond;
};
extern Contexte contexte;

Cible    cibler(void* image);		// l'ecran doit exister
uint32_t fixer_couleur(int octets, uint32_t rvba);
void     copier(uint8_t* dest, const uint8_t* source, size_t octets);
void     remplir(uint8_t* debut, uint32_t couleur, size_t pixels, int octets);
void     point(const Cible& c, int x, int y, uint32_t couleur);	// limite a la zone permise
void     coordonnees(const Cible& c, float x, float y, int& px, int& py);
void     relatif(int type, float& x1, float& y1, float* x2, float* y2);

enum {
	FB_OK = 0, FB_ERREUR = 1, FB_MEMOIRE = 4,
	COULEUR_PAR_DEFAUT = static_cast<int>(0x80000000)
};

// ---------------------------------------------------------------- pilote

bool        pilote_ouvrir();		// choisit et allume le mode de `ecran`
void        pilote_fermer();
void        pilote_palette();		// la palette de `ecran` a change
const char* pilote_nom();
int         pilote_resolutions(int bits, uint32_t* liste, int place);	// (l << 16) | h

// ---------------------------------------------------------------- entrees

void souris_ouvrir(int largeur, int hauteur);
void souris_fermer();
void souris_evenements();		// pendant l'interruption d'horloge
bool souris_curseur(int& x, int& y);	// curseur a dessiner par le pilote
void clavier_ouvrir();			// annoncer les touches par des evenements
void clavier_fermer();
void clavier_installer();		// l'interruption du clavier
void clavier_evenement(int code, int etat);	// pendant cette interruption
void evenements_verrouiller();
enum { TOUCHE_ENFONCEE = 1, TOUCHE_REPETEE = 2, TOUCHE_MAJ = 4, TOUCHE_CTRL = 8, TOUCHE_ALT = 0x10, TOUCHE_VERR_MAJ = 0x20, TOUCHE_VERR_NUM = 0x40 };

struct Evenement {
	int32_t type;
	union {
		struct { int32_t code, caractere; } clavier;
		struct { int32_t x, y, dx, dy; } souris;
		int32_t valeur;		// bouton ou molette
	};
};

// ---------------------------------------------------------------- console

void console_bornes(int& haut, int& bas);	// rangees de bornes_texte(), a partir de 0
void console_toute();				// apres un changement de mode
void console_preparer();			// au demarrage
void console_mode_texte();			// 80 x 25

// ---------------------------------------------------------------- Put

enum { INVERSE, ET, OU, OU_EXCLUSIF };	// operations de mmx_logique

typedef uint32_t (*Melangeur)(uint32_t source, uint32_t dest, void* parametre);
typedef void (*Poseur)(const uint8_t* source, uint8_t* dest, int l, int h, int pas_source, int pas_dest,
	int alpha, Melangeur melangeur, void* parametre);

extern int octets_cible;			// par pixel ; fixe par gfx_poser pour le Poseur
bool a_mmx();
void mmx_copier(uint8_t* d, const uint8_t* s, size_t octets);
void mmx_remplir(uint8_t* d, uint32_t motif, size_t octets);
void mmx_logique(int operation, const uint8_t* s, uint8_t* d, int octets, int h, int ps, int pd);
void mmx_transparent_8(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd);
void mmx_transparent_16(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd);
void mmx_melange_16(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha);
void mmx_ajout_16(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha);
void mmx_alpha(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd);
void mmx_melange(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha);
void mmx_ajout(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha);
void mmx_transparent(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd);

void pose_trans(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_pset(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_preset(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_and(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_or(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_xor(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_alpha(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_add(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);
void pose_blend(const uint8_t*, uint8_t*, int, int, int, int, int, Melangeur, void*);

// ---------------------------------------------------------------- pour noyau.cpp

struct ChaineFB;

// 0 (FB_OK), ou un code d'erreur
int   gfx_mode(int mode, int profondeur, int pages, int frequence);
int   gfx_resolution(int largeur, int hauteur, int profondeur, int pages, int frequence);
int   gfx_modes(int profondeur);
void* gfx_pixels();
int   gfx_pages(int travail, int visible);
int   gfx_basculer(int source, int dest);
void  gfx_verrouiller();
void  gfx_deverrouiller(int debut, int fin);
void  gfx_effacer(int mode);
void  gfx_vue(int x1, int y1, int x2, int y2, uint32_t remplissage, uint32_t bordure, int options);
int   gfx_evenement(Evenement* e);
int   gfx_souris_lire(int* x, int* y, int* molette, int* boutons, int* bornee);
int   gfx_souris_placer(int x, int y, int curseur, int enfermer);

void* gfx_image_creer(int largeur, int hauteur, uint32_t couleur, int bits, int options);
void  gfx_image_detruire(void* image);
int   gfx_image_infos(void* image, int* largeur, int* hauteur, int* octets, int* pas, void** pixels, int* taille);
void  gfx_image_convertir(const uint8_t* source, int bits_source, uint8_t* dest, int bits_dest, int largeur, int rvb);
int   gfx_poser(void* image, float x, float y, void* source, int x1, int y1, int x2, int y2,
	int type, int operation, Poseur poseur, int alpha, Melangeur melangeur, void* parametre);
int   gfx_capturer(void* image, float x1, float y1, float x2, float y2, void* dest, int type, const void* tableau);
void  gfx_tracer(void* image, float x1, float y1, float x2, float y2, uint32_t couleur, int forme, uint32_t style, int options);
void  gfx_ecrire(void* image, float x, float y, const ChaineFB& t, uint32_t couleur);

#endif
