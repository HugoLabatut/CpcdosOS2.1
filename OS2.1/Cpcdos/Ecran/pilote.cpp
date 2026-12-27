/*  Carte video : modes VESA (memoire lineaire ou par fenetre de 64 Ko) et, a
    defaut, le mode VGA 320x200.

    L'horloge du PC passe a 1000 Hz. Soixante fois par seconde, l'interruption
    envoie les lignes modifiees de la page affichee, converties au format de
    la carte, avec le curseur de la souris par dessus. L'heure du DOS reste
    juste : son gestionnaire est appele au rythme d'origine.

    Ce que l'interruption utilise doit rester en memoire (verrouiller_*) et ne
    rien appeler de la bibliotheque C.

    SET FBGFX="VESA linear", "VESA banked", "VGA" ou "Null" force un pilote.  */

#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI

#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include <sys/nearptr.h>
#include <sys/segments.h>

#include "ecran.h"

namespace {

#define TOUJOURS_INTEGRER inline __attribute__((always_inline))

enum Pilote { AUCUN, LINEAIRE, FENETRE, VGA, NUL };
const char* const NOMS[] = { "", "VESA linear", "VESA banked", "VGA", "Null" };

// ---------------------------------------------------------------- modes VESA

struct __attribute__((packed)) InfoMode {	// int 10h, AX=4F01h
	uint16_t attributs;
	uint8_t  fenetre_a, fenetre_b;
	uint16_t granularite, taille_fenetre;	// en Ko
	uint16_t segment_a, segment_b;
	uint32_t fonction_fenetre;
	uint16_t pas, largeur, hauteur;
	uint8_t  car_l, car_h, plans, bits, banques, modele, taille_banque, pages, reserve;
	uint8_t  rouge_t, rouge_p, vert_t, vert_p, bleu_t, bleu_p, reste_t, reste_p, direct;
	uint32_t adresse;
	uint8_t  inutile[6];
	uint16_t pas_lineaire;
	uint8_t  banques_f, banques_l;
	uint8_t  lin_rouge_t, lin_rouge_p, lin_vert_t, lin_vert_p, lin_bleu_t, lin_bleu_p, lin_reste_t, lin_reste_p;
	uint8_t  fin[256 - 0x3E];
};

struct ModeVesa {
	uint16_t numero;
	bool     lineaire, fenetre, refuse;
	int      largeur, hauteur, bits, pas, pas_lineaire;
	uint32_t adresse;
	int      granularite, taille_fenetre, segment;
	bool     rouge_en_bas, rouge_en_bas_lineaire;
};

ModeVesa* vesa;
int nombre_vesa = -1;			// -1 : BIOS pas encore interroge
uint32_t memoire_video;

const int OK_VESA = 0x4F;

int bios_vesa(__dpmi_regs& r, int fonction)
{
	r.x.ax = static_cast<uint16_t>(fonction);
	if (__dpmi_int(0x10, &r) != 0) return -1;
	return r.x.ax;
}

void chercher_modes()
{
	if (nombre_vesa >= 0) return;
	nombre_vesa = 0;

	__dpmi_regs r;
	uint8_t info[512];
	memset(&r, 0, sizeof r);
	memset(info, 0, sizeof info);
	memcpy(info, "VBE2", 4);
	dosmemput(info, sizeof info, __tb);
	r.x.es = static_cast<uint16_t>(__tb >> 4);
	r.x.di = static_cast<uint16_t>(__tb & 15);
	if (bios_vesa(r, 0x4F00) != OK_VESA) return;
	dosmemget(__tb, sizeof info, info);
	if (memcmp(info, "VESA", 4) != 0) return;

	uint16_t version, segment, decalage, blocs;
	memcpy(&version, info + 4, 2);
	memcpy(&decalage, info + 14, 2);
	memcpy(&segment, info + 16, 2);
	memcpy(&blocs, info + 18, 2);
	memoire_video = static_cast<uint32_t>(blocs) << 16;

	// La liste peut etre dans le tampon que les appels suivants ecrasent
	const int MAX = 512;
	static uint16_t numeros[MAX];
	int n = 0;
	for (unsigned long a = static_cast<unsigned long>(segment) * 16 + decalage; n < MAX; n++, a += 2) {
		numeros[n] = _farpeekw(_dos_ds, a);
		if (numeros[n] == 0xFFFF) break;
	}
	vesa = static_cast<ModeVesa*>(calloc(static_cast<size_t>(n) + 1, sizeof(ModeVesa)));
	if (vesa == nullptr) return;

	for (int i = 0; i < n; i++) {
		InfoMode m;
		memset(&m, 0, sizeof m);
		dosmemput(&m, sizeof m, __tb);
		memset(&r, 0, sizeof r);
		r.x.cx = numeros[i];
		r.x.es = static_cast<uint16_t>(__tb >> 4);
		r.x.di = static_cast<uint16_t>(__tb & 15);
		if (bios_vesa(r, 0x4F01) != OK_VESA) continue;
		dosmemget(__tb, sizeof m, &m);

		const int COULEUR_GRAPHIQUE = 0x19, SANS_FENETRE = 0x40, MEMOIRE_LINEAIRE = 0x80;
		if ((m.attributs & COULEUR_GRAPHIQUE) != COULEUR_GRAPHIQUE || m.plans != 1 || (m.modele != 4 && m.modele != 6)) continue;
		if (version >= 0x200 && static_cast<uint32_t>(m.pas) * m.hauteur > memoire_video) continue;

		ModeVesa& v = vesa[nombre_vesa];
		v.numero = numeros[i];
		v.largeur = m.largeur;
		v.hauteur = m.hauteur;
		v.bits = m.bits == 16 && m.vert_t == 5 ? 15 : m.bits;
		if (v.bits != 8 && v.bits != 15 && v.bits != 16 && v.bits != 24 && v.bits != 32) continue;
		v.pas = v.pas_lineaire = m.pas;
		v.lineaire = version >= 0x200 && (m.attributs & MEMOIRE_LINEAIRE) != 0 && m.adresse != 0;
		v.fenetre = version < 0x200 || (m.attributs & SANS_FENETRE) == 0;
		v.adresse = m.adresse;
		v.granularite = (m.granularite != 0 ? m.granularite : 64) * 1024;
		v.taille_fenetre = (m.taille_fenetre != 0 ? m.taille_fenetre : 64) * 1024;
		v.segment = m.segment_a != 0 ? m.segment_a : 0xA000;
		v.rouge_en_bas = v.rouge_en_bas_lineaire = v.bits > 8 && m.modele == 6 && m.rouge_p == 0 && m.bleu_p != 0;
		if (version >= 0x300 && m.pas_lineaire != 0) {
			v.pas_lineaire = m.pas_lineaire;
			if (v.bits > 8 && m.lin_rouge_t != 0) v.rouge_en_bas_lineaire = m.lin_rouge_p == 0 && m.lin_bleu_p != 0;
		}
		nombre_vesa++;
	}
}

inline bool memes_bits(int a, int b)
{
	return (a >= 24) == (b >= 24) && (a == 15 || a == 16) == (b == 15 || b == 16) && (a == 8) == (b == 8);
}

/*  Meilleur mode pour une image de l x h. D'abord le meme nombre de bits,
    puis l'equivalent (24 pour 32, 15 pour 16), puis plus de bits.
    exact = false : un mode plus grand convient, l'image sera au centre.  */
ModeVesa* choisir(bool lineaire, int l, int h, int bits, bool exact)
{
	ModeVesa* choix = nullptr;
	int note_choix = 0;
	for (int i = 0; i < nombre_vesa; i++) {
		ModeVesa& v = vesa[i];
		if (v.refuse || !(lineaire ? v.lineaire : v.fenetre)) continue;
		if (exact ? v.largeur != l || v.hauteur != h : v.largeur < l || v.hauteur < h) continue;
		int note;
		if (v.bits == bits) note = 0;
		else if (memes_bits(v.bits, bits)) note = 1;
		else if (v.bits > bits) note = v.bits;
		else continue;
		if (!exact) note += v.largeur * v.hauteur / 1024 * 64;		// le plus petit d'abord
		if (choix == nullptr || note < note_choix) { choix = &v; note_choix = note; }
	}
	return choix;
}

// ---------------------------------------------------------------- carte ouverte

struct Carte {
	Pilote   pilote;
	int      selecteur;		// memoire video ou fenetre
	uint32_t debut;			// dans ce selecteur
	uint32_t marge;			// du premier pixel de l'image dans la memoire video
	int      pas, bits, octets;
	bool     rouge_en_bas;
	bool     mmx;
	bool     directe;		// meme format que la page : simple copie
	uint32_t taille_fenetre, granularite;	// taille 0 : pas de fenetre a deplacer
	int      fenetre;		// position actuelle, -1 inconnue
	__dpmi_meminfo lineaire;
	bool     lineaire_ouverte;
	uint32_t couleurs[256];		// palette au format de la carte
	uint32_t blanc, noir;
};
Carte carte;
__dpmi_regs regs_fenetre;

const int LARGEUR_MAX = 4096;
uint32_t tampon[LARGEUR_MAX];		// une ligne au format de la carte

const int HORLOGE = 0x4A9;		// 1193182 / 1193 = 1000 Hz
uint32_t horloge_dos;			// 65536 : un battement de l'horloge du DOS
int battements, battements_par_image;
bool en_cours;

const int CURSEUR_L = 13, CURSEUR_H = 22;
uint32_t dessin_curseur[CURSEUR_H] = {	// 2 bits par pixel : 1 blanc, 2 noir, 3 ombre
	0x00000002, 0x0000000A, 0x00000026, 0x00000096, 0x00000256, 0x00000956, 0x00002556, 0x00009556,
	0x00025556, 0x00095556, 0x00255556, 0x00AA9556, 0x03FF9656, 0x00039696, 0x00025BE6, 0x000E583A,
	0x0009600E, 0x00396000, 0x00258000, 0x00E58000, 0x00FA0000, 0x003C0000
};
int curseur_x, curseur_y;
bool curseur_affiche;

// ---------------------------------------------------------------- interruption

TOUJOURS_INTEGRER uint32_t permuter(uint32_t c)
{
	return (c & 0xFF00FF00) | (c >> 16 & 0xFF) | (c & 0xFF) << 16;
}

TOUJOURS_INTEGRER uint32_t depuis_888(uint32_t c, int bits, bool rouge_en_bas)
{
	if (rouge_en_bas) c = permuter(c);
	if (bits == 16) return (c >> 8 & 0xF800) | (c >> 5 & 0x7E0) | (c >> 3 & 0x1F);
	if (bits == 15) return (c >> 9 & 0x7C00) | (c >> 6 & 0x3E0) | (c >> 3 & 0x1F);
	return c;
}

// Copie vers la memoire video ; octets quelconques
TOUJOURS_INTEGRER void envoyer(int selecteur, uint32_t adresse, const void* source, uint32_t octets)
{
	if (carte.mmx && octets >= 64) {	// l'interruption a sauve les registres du FPU
		uint32_t blocs = octets >> 5;
		octets &= 31;
		asm volatile(
			"pushw %%es\n\t"
			"movw %w3, %%es\n"
			"1:\n\t"
			"movq (%0), %%mm0\n\t"
			"movq 8(%0), %%mm1\n\t"
			"movq 16(%0), %%mm2\n\t"
			"movq 24(%0), %%mm3\n\t"
			"movq %%mm0, %%es:(%1)\n\t"
			"movq %%mm1, %%es:8(%1)\n\t"
			"movq %%mm2, %%es:16(%1)\n\t"
			"movq %%mm3, %%es:24(%1)\n\t"
			"addl $32, %0\n\t"
			"addl $32, %1\n\t"
			"decl %2\n\t"
			"jnz 1b\n\t"
			"emms\n\t"
			"popw %%es"
			: "+S"(source), "+D"(adresse), "+c"(blocs)
			: "r"(selecteur)
			: "memory", "cc");
	}
	uint32_t compte = octets >> 2;
	asm volatile(
		"pushw %%es\n\t"
		"movw %w3, %%es\n\t"
		"cld\n\t"
		"rep; movsl\n\t"
		"movl %4, %%ecx\n\t"
		"andl $3, %%ecx\n\t"
		"rep; movsb\n\t"
		"popw %%es"
		: "+S"(source), "+D"(adresse), "+c"(compte)
		: "r"(selecteur), "r"(octets)
		: "memory", "cc");
}

TOUJOURS_INTEGRER void convertir(const uint8_t* s, int l, int octets_source)
{
	const int bits = carte.bits;
	uint8_t*  d8  = reinterpret_cast<uint8_t*>(tampon);
	uint16_t* d16 = reinterpret_cast<uint16_t*>(tampon);
	for (int x = 0; x < l; x++) {
		uint32_t c;
		if (octets_source == 1) {
			c = carte.couleurs[s[x]];
		} else if (octets_source == 2) {
			const uint32_t v = reinterpret_cast<const uint16_t*>(s)[x];
			if (bits == 16 && !carte.rouge_en_bas) c = v;
			else c = depuis_888((v << 8 & 0xF80000) | (v << 3 & 0x70000) | (v << 5 & 0xFC00) | (v >> 1 & 0x300) | (v << 3 & 0xF8) | (v >> 2 & 7),
				bits, carte.rouge_en_bas);
		} else {
			c = reinterpret_cast<const uint32_t*>(s)[x];
			if (carte.rouge_en_bas) c = permuter(c);
		}
		switch (carte.octets) {
		case 1:  d8[x] = static_cast<uint8_t>(c); break;
		case 2:  d16[x] = static_cast<uint16_t>(c); break;
		case 3:
			d8[0] = static_cast<uint8_t>(c);
			d8[1] = static_cast<uint8_t>(c >> 8);
			d8[2] = static_cast<uint8_t>(c >> 16);
			d8 += 3;
			break;
		default: tampon[x] = c;
		}
	}
}

TOUJOURS_INTEGRER void poser_curseur(int ligne, int largeur)
{
	uint32_t pixels = dessin_curseur[ligne];
	uint8_t* d = reinterpret_cast<uint8_t*>(tampon) + curseur_x * carte.octets;
	for (int x = curseur_x; x < curseur_x + CURSEUR_L && x < largeur; x++, pixels >>= 2, d += carte.octets) {
		const int quoi = static_cast<int>(pixels & 3);
		if (quoi == 0) continue;
		if (quoi == 3) {	// ombre : les trois quarts de la couleur
			if (ecran->octets_pixel == 4)
				for (int i = 0; i < 3; i++) d[i] = static_cast<uint8_t>(d[i] - (d[i] + 3) / 4);
			continue;
		}
		const uint32_t c = quoi == 1 ? carte.blanc : carte.noir;
		for (int i = 0; i < carte.octets; i++) d[i] = static_cast<uint8_t>(c >> (8 * i));
	}
}

// Ecrit dans la memoire video, en deplacant la fenetre si besoin
void ecrire_carte(uint32_t position, const uint8_t* source, uint32_t octets)
{
	if (carte.taille_fenetre == 0) {
		envoyer(carte.selecteur, carte.debut + position, source, octets);
		return;
	}
	while (octets != 0) {
		const uint32_t numero = position / carte.taille_fenetre, dedans = position % carte.taille_fenetre;
		uint32_t n = carte.taille_fenetre - dedans;
		if (n > octets) n = octets;
		if (static_cast<int>(numero) != carte.fenetre) {
			carte.fenetre = static_cast<int>(numero);
			regs_fenetre.x.ax = 0x4F05;
			regs_fenetre.x.bx = 0;
			regs_fenetre.x.dx = static_cast<uint16_t>(numero * (carte.taille_fenetre / carte.granularite));
			regs_fenetre.x.ss = regs_fenetre.x.sp = regs_fenetre.x.flags = 0;
			__dpmi_simulate_real_mode_interrupt(0x10, &regs_fenetre);
		}
		envoyer(carte.selecteur, carte.debut + dedans, source, n);
		position += n;
		source += n;
		octets -= n;
	}
}

void salir_curseur(int y)
{
	for (int i = y; i < y + CURSEUR_H && i < ecran->hauteur; i++) ecran->lignes_sales[i] = 1;
}

void envoyer_image()
{
	int x = 0, y = 0;
	const bool visible = souris_curseur(x, y);
	if (visible != curseur_affiche || (visible && (x != curseur_x || y != curseur_y))) {
		if (curseur_affiche) salir_curseur(curseur_y);
		curseur_affiche = visible;
		curseur_x = x;
		curseur_y = y;
		if (visible) salir_curseur(y);
	}

	Ecran& e = *ecran;
	const uint8_t* source = e.affichee;
	const uint32_t octets = static_cast<uint32_t>(e.largeur * carte.octets);
	uint32_t position = carte.marge;
	for (int l = 0; l < e.hauteur; l++, source += e.pas, position += static_cast<uint32_t>(carte.pas * e.repetition)) {
		if (e.lignes_sales[l] == 0) continue;
		e.lignes_sales[l] = 0;
		const bool curseur = visible && l >= y && l < y + CURSEUR_H;
		const uint8_t* pret = source;
		if (!carte.directe || curseur) {
			if (e.octets_pixel == 4) convertir(source, e.largeur, 4);
			else if (e.octets_pixel == 2) convertir(source, e.largeur, 2);
			else convertir(source, e.largeur, 1);
			if (curseur) poser_curseur(l - y, e.largeur);
			pret = reinterpret_cast<const uint8_t*>(tampon);
		}
		for (int i = 0; i < e.repetition; i++)
			ecrire_carte(position + static_cast<uint32_t>(i * carte.pas), pret, octets);
	}
}

// Renvoie 0 pour appeler ensuite le gestionnaire du DOS
int horloge(unsigned)
{
	horloge_dos += HORLOGE;
	const bool dos = horloge_dos > 0xFFFF;
	if (dos) horloge_dos -= 0x10000;

	if (++battements >= battements_par_image && !en_cours) {
		en_cours = true;
		battements = 0;
		if (carte.pilote != NUL) envoyer_image();
		souris_evenements();
		en_cours = false;
	}
	return dos ? 0 : 1;
}

void regler_horloge(int diviseur)
{
	for (int i = 0; i < 4; i++) {
		outportb(0x43, 0x34);
		outportb(0x40, static_cast<unsigned char>(diviseur & 0xFF));
		outportb(0x40, static_cast<unsigned char>(diviseur >> 8));
	}
}

// ---------------------------------------------------------------- memoire

template <typename F> void verrouiller_fonction(F f)
{
	verrouiller_code(reinterpret_cast<const void*>(f), 4096);
}

void verrouiller_tout(bool oui)
{
	void (*donnees)(const void*, size_t) = oui ? verrouiller_donnees : deverrouiller;
	const size_t page = static_cast<size_t>(ecran->pas) * static_cast<size_t>(ecran->hauteur);
	for (int i = 0; i < ecran->nombre_pages; i++) donnees(ecran->page[i], page);
	donnees(ecran->lignes_sales, static_cast<size_t>(ecran->hauteur));
	donnees(ecran, sizeof *ecran);
	if (!oui) return;		// le reste sert encore au prochain mode

	verrouiller_donnees(&ecran, sizeof ecran);
	verrouiller_donnees(&carte, sizeof carte);
	verrouiller_donnees(&regs_fenetre, sizeof regs_fenetre);
	verrouiller_donnees(tampon, sizeof tampon);
	verrouiller_donnees(dessin_curseur, sizeof dessin_curseur);
	verrouiller_donnees(&horloge_dos, sizeof horloge_dos);
	verrouiller_donnees(&battements, sizeof battements);
	verrouiller_donnees(&battements_par_image, sizeof battements_par_image);
	verrouiller_donnees(&en_cours, sizeof en_cours);
	verrouiller_donnees(&curseur_x, sizeof curseur_x);
	verrouiller_donnees(&curseur_y, sizeof curseur_y);
	verrouiller_donnees(&curseur_affiche, sizeof curseur_affiche);
	verrouiller_fonction(horloge);
	verrouiller_fonction(envoyer_image);
	verrouiller_fonction(ecrire_carte);
	verrouiller_fonction(salir_curseur);
	verrouiller_fonction(__dpmi_simulate_real_mode_interrupt);
}

// ---------------------------------------------------------------- ouverture

void centrer(int largeur, int hauteur, int pas, int bits, bool rouge_en_bas)
{
	carte.pas = pas;
	carte.bits = bits;
	carte.octets = (bits + 7) / 8;
	carte.rouge_en_bas = rouge_en_bas;
	carte.marge = static_cast<uint32_t>((hauteur - ecran->hauteur * ecran->repetition) / 2 * pas + (largeur - ecran->largeur) / 2 * carte.octets);
	carte.directe = !rouge_en_bas && carte.octets == ecran->octets_pixel && bits != 15;
}

void liberer_lineaire()
{
	if (!carte.lineaire_ouverte) return;
	__dpmi_free_physical_address_mapping(&carte.lineaire);
	__djgpp_nearptr_disable();
	carte.lineaire_ouverte = false;
}

bool ouvrir_vesa(ModeVesa& v, bool lineaire)
{
	if (lineaire) {
		// Agrandit le segment de donnees jusqu'a la memoire video
		if (__djgpp_nearptr_enable() == 0) return false;
		carte.lineaire.handle = 0;
		carte.lineaire.address = v.adresse;
		carte.lineaire.size = memoire_video;
		if (__dpmi_physical_address_mapping(&carte.lineaire) != 0) { __djgpp_nearptr_disable(); return false; }
		carte.lineaire_ouverte = true;
	}
	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.bx = static_cast<uint16_t>(v.numero | (lineaire ? 0x4000 : 0));
	if (bios_vesa(r, 0x4F02) != OK_VESA) { liberer_lineaire(); return false; }

	carte.fenetre = -1;
	if (lineaire) {
		carte.pilote = LINEAIRE;
		carte.selecteur = _my_ds();
		carte.debut = carte.lineaire.address - static_cast<uint32_t>(__djgpp_base_address);
		carte.taille_fenetre = 0;
	} else {
		carte.pilote = FENETRE;
		carte.selecteur = _dos_ds;
		carte.debut = static_cast<uint32_t>(v.segment) << 4;
		carte.taille_fenetre = static_cast<uint32_t>(v.taille_fenetre);
		carte.granularite = static_cast<uint32_t>(v.granularite);
	}
	centrer(v.largeur, v.hauteur, lineaire ? v.pas_lineaire : v.pas, v.bits, lineaire ? v.rouge_en_bas_lineaire : v.rouge_en_bas);
	return true;
}

bool essayer_vesa(bool lineaire, bool exact)
{
	chercher_modes();
	const int h = ecran->hauteur * ecran->repetition, bits = ecran->profondeur <= 8 ? 8 : ecran->profondeur;
	bool ouvert = false;
	ModeVesa* v;
	while (!ouvert && (v = choisir(lineaire, ecran->largeur, h, bits, exact)) != nullptr) {
		ouvert = ouvrir_vesa(*v, lineaire);
		v->refuse = !ouvert;
	}
	for (int i = 0; i < nombre_vesa; i++) vesa[i].refuse = false;
	return ouvert;
}

bool essayer_vga()
{
	if (ecran->largeur != 320 || ecran->hauteur * ecran->repetition != 200 || ecran->octets_pixel != 1) return false;
	__dpmi_regs r;
	memset(&r, 0, sizeof r);
	r.x.ax = 0x13;
	__dpmi_int(0x10, &r);
	carte.pilote = VGA;
	carte.selecteur = _dos_ds;
	carte.debut = 0xA0000;
	carte.taille_fenetre = 0;
	centrer(320, 200, 320, 8, false);
	return true;
}

bool essayer(Pilote p, bool exact)
{
	switch (p) {
	case LINEAIRE: return essayer_vesa(true, exact);
	case FENETRE:  return essayer_vesa(false, exact);
	case VGA:      return exact && essayer_vga();
	case NUL:
		carte.pilote = NUL;
		centrer(ecran->largeur, ecran->hauteur * ecran->repetition, ecran->pas, ecran->octets_pixel * 8, false);
		return true;
	default:       return false;
	}
}

bool choisir_pilote()
{
	const char* voulu = getenv("FBGFX");
	if (voulu != nullptr)
		for (int p = LINEAIRE; p <= NUL; p++)
			if (strcasecmp(voulu, NOMS[p]) == 0 && (essayer(static_cast<Pilote>(p), true) || essayer(static_cast<Pilote>(p), false)))
				return true;
	for (int exact = 1; exact >= 0; exact--)
		for (int p = LINEAIRE; p <= VGA; p++)
			if (essayer(static_cast<Pilote>(p), exact != 0)) return true;
	return false;
}

uint32_t couleur_proche(uint32_t rvb)
{
	int mieux = 0, ecart = 0x7FFFFFFF;
	for (int i = 0; i <= static_cast<int>(ecran->masque); i++) {
		const uint32_t p = ecran->palette[i];
		const int a = static_cast<int>(p & 0xFF) - static_cast<int>(rvb & 0xFF), b = static_cast<int>(p >> 8 & 0xFF) - static_cast<int>(rvb >> 8 & 0xFF);
		const int c = static_cast<int>(p >> 16 & 0xFF) - static_cast<int>(rvb >> 16 & 0xFF), e = a * a + b * b + c * c;
		if (e < ecart) { ecart = e; mieux = i; }
	}
	return static_cast<uint32_t>(mieux);
}

void palette_carte()
{
	uint8_t entrees[256 * 4];	// 6 bits par couleur : bleu, vert, rouge, rien
	for (int i = 0; i < 256; i++) {
		const uint32_t c = ecran->palette[i];
		entrees[i * 4]     = static_cast<uint8_t>(c >> 18 & 0x3F);
		entrees[i * 4 + 1] = static_cast<uint8_t>(c >> 10 & 0x3F);
		entrees[i * 4 + 2] = static_cast<uint8_t>(c >> 2 & 0x3F);
		entrees[i * 4 + 3] = 0;
	}
	if (carte.pilote != VGA) {
		__dpmi_regs r;
		memset(&r, 0, sizeof r);
		dosmemput(entrees, sizeof entrees, __tb);
		r.x.cx = 256;
		r.x.es = static_cast<uint16_t>(__tb >> 4);
		r.x.di = static_cast<uint16_t>(__tb & 15);
		if (bios_vesa(r, 0x4F09) == OK_VESA) return;
	}
	outportb(0x3C8, 0);
	for (int i = 0; i < 256; i++)
		for (int j = 2; j >= 0; j--) outportb(0x3C9, entrees[i * 4 + j]);
}

} // namespace

// La palette de l'ecran a change
void pilote_palette()
{
	interruptions_couper();
	for (int i = 0; i < 256; i++)
		carte.couleurs[i] = carte.bits == 8 ? static_cast<uint32_t>(i)
			: depuis_888(permuter(ecran->palette[i]), carte.bits, carte.rouge_en_bas);
	if (carte.bits == 8) {
		carte.blanc = couleur_proche(0xFFFFFF);
		carte.noir = couleur_proche(0);
		if (carte.pilote != NUL) palette_carte();
	} else {
		carte.blanc = depuis_888(0xFFFFFF, carte.bits, false);
		carte.noir = 0;
	}
	memset(ecran->lignes_sales, 1, static_cast<size_t>(ecran->hauteur));
	interruptions_retablir();
}

const char* pilote_nom()
{
	return NOMS[carte.pilote];
}

bool pilote_ouvrir()
{
	if (ecran->largeur > LARGEUR_MAX || !choisir_pilote()) return false;
	curseur_affiche = false;
	carte.mmx = a_mmx();
	pilote_palette();
	verrouiller_tout(true);
	clavier_ouvrir();
	souris_ouvrir(ecran->largeur, ecran->hauteur);

	horloge_dos = 0;
	battements = 0;
	battements_par_image = 1000 / ecran->frequence;
	regler_horloge(HORLOGE);
	if (!irq_installer(0, horloge)) {
		pilote_fermer();
		return false;
	}
	return true;
}

void pilote_fermer()
{
	interruptions_couper();
	irq_retirer(0);
	regler_horloge(0);
	interruptions_retablir();
	souris_fermer();
	clavier_fermer();
	verrouiller_tout(false);
	liberer_lineaire();
	if (carte.pilote != NUL) console_mode_texte();
	carte.pilote = AUCUN;
}

int pilote_resolutions(int bits, uint32_t* liste, int place)
{
	chercher_modes();
	int n = 0;
	for (int i = -1; i < nombre_vesa; i++) {
		if (i < 0 ? bits > 8 : bits <= 8 ? vesa[i].bits != 8 : !memes_bits(vesa[i].bits, bits)) continue;
		const uint32_t r = i < 0 ? 320u << 16 | 200u : static_cast<uint32_t>(vesa[i].largeur) << 16 | static_cast<uint32_t>(vesa[i].hauteur);
		int k = n;
		while (k > 0 && liste[k - 1] > r) k--;
		if ((k > 0 && liste[k - 1] == r) || n >= place) continue;
		memmove(liste + k + 1, liste + k, static_cast<size_t>(n - k) * sizeof *liste);
		liste[k] = r;
		n++;
	}
	return n;
}
