/*  Affichage par zones modifiees.

    Avant, chaque image recopiait toute la page de travail dans la page
    visible, puis gfxlib renvoyait tout l'ecran a la carte video, meme quand
    rien n'avait change. Ici :
      - rien de dessine et souris immobile : aucune copie ;
      - souris deplacee : seules les lignes sous l'ancien curseur sont remises ;
      - dessin dans la page de travail : comparaison ligne par ligne, seules
        les lignes differentes sont copiees et envoyees a la carte video.

    Tout dessin de gfxlib passe par fb_hPrepareTarget (cible NULL = ecran),
    branche par -wrap,fb_hPrepareTarget (build/FB/ARGS.CFG).
    SET CPCDOS_ZONES=OFF avant CPCLDR.EXE : tout est recopie a chaque image.  */

// CPinti est compile en -O0, trop lent pour comparer 5 Mo par image
#pragma GCC optimize("O2")

#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

// Debut de la structure FBGFX de FreeBASIC 1.07.1 (gfxlib2, fb_gfx.h)
struct FBGFX {
	int id, mode;
	unsigned char** page;
	int nombre_pages, page_visible;
	unsigned char* ecran;		// page affichee par le pilote
	int largeur, hauteur, profondeur, octets_pixel;
	int pas;			// octets par ligne
	void *palette, *palette_carte, *couleurs;
	unsigned char* lignes_sales;	// 1 = ligne a envoyer a la carte video
};

extern "C" {
	extern FBGFX* __fb_gfx;
	void fb_GfxLock(void);
	void fb_GfxUnlock(int debut, int fin);
	void __real_fb_hPrepareTarget(void* contexte, void* cible);
	void __wrap_fb_hPrepareTarget(void* contexte, void* cible);

	int  cpc_ecran_debut(int travail, int visible, int forcer, const void* curseur, int x, int y, const void* curseur_2, int x_2, int y_2);
	void cpc_ecran_fin(void);
	void cpc_ecran_invalider(void);

	// Compteurs pour les mesures, lisibles depuis l'emulateur
	struct { unsigned images, sans_dessin, comparees, lignes, microsecondes; } cpc_ecran_mesures;
}

namespace {

struct Curseur {
	const void* image[2];
	int x[2], y[2];
};

bool dessin = true;		// ecran touche depuis la derniere image
bool invalide = true;		// page visible inconnue : tout recopier
Curseur affiche;

const unsigned char* page_connue;
int hauteur_connue, pas_connu;

// Une case par ligne d'ecran
unsigned char* lignes_curseur;	// recouvertes par le curseur affiche
unsigned char* lignes_copiees;	// de l'image en cours

struct timeval depart;

bool toujours_tout()
{
	static int mode = -1;
	if (mode < 0) {
		const char* v = getenv("CPCDOS_ZONES");
		mode = v != NULL && strcasecmp(v, "OFF") == 0;
	}
	return mode != 0;
}

// Apres un changement de resolution
bool preparer(const FBGFX* g, const unsigned char* page)
{
	if (page == page_connue && g->hauteur == hauteur_connue && g->pas == pas_connu)
		return true;

	free(lignes_curseur);
	free(lignes_copiees);
	lignes_curseur = static_cast<unsigned char*>(calloc(static_cast<size_t>(g->hauteur), 1));
	lignes_copiees = static_cast<unsigned char*>(calloc(static_cast<size_t>(g->hauteur), 1));
	page_connue = NULL;
	if (lignes_curseur == NULL || lignes_copiees == NULL) return false;

	page_connue = page;
	hauteur_connue = g->hauteur;
	pas_connu = g->pas;
	invalide = true;
	return true;
}

bool lignes_egales(const unsigned char* a, const unsigned char* b, size_t octets)
{
	const unsigned* p = reinterpret_cast<const unsigned*>(a);
	const unsigned* q = reinterpret_cast<const unsigned*>(b);
	for (; octets >= 32; octets -= 32, p += 8, q += 8)
		if (((p[0] ^ q[0]) | (p[1] ^ q[1]) | (p[2] ^ q[2]) | (p[3] ^ q[3]) |
		     (p[4] ^ q[4]) | (p[5] ^ q[5]) | (p[6] ^ q[6]) | (p[7] ^ q[7])) != 0)
			return false;
	return memcmp(p, q, octets) == 0;
}

} // namespace

void __wrap_fb_hPrepareTarget(void* contexte, void* cible)
{
	if (cible == NULL) dessin = true;
	__real_fb_hPrepareTarget(contexte, cible);
}

void cpc_ecran_invalider(void)
{
	invalide = true;
}

/*  Met la page visible a jour, sans curseur. Renvoie 0 s'il n'y a rien a
    faire ; sinon l'appelant dessine les curseurs annonces puis appelle
    cpc_ecran_fin(). "forcer" : la page de travail a pu etre ecrite
    directement en memoire, sans passer par gfxlib.  */
int cpc_ecran_debut(int travail, int visible, int forcer, const void* curseur, int x, int y, const void* curseur_2, int x_2, int y_2)
{
	FBGFX* g = __fb_gfx;
	if (g == NULL || travail >= g->nombre_pages || visible >= g->nombre_pages) return 0;

	const unsigned char* source = g->page[travail];
	unsigned char* cible = g->page[visible];
	if (!preparer(g, cible)) return 0;

	Curseur voulu;
	memset(&voulu, 0, sizeof voulu);
	if (curseur != NULL)   { voulu.image[0] = curseur;   voulu.x[0] = x;   voulu.y[0] = y; }
	if (curseur_2 != NULL) { voulu.image[1] = curseur_2; voulu.x[1] = x_2; voulu.y[1] = y_2; }

	const bool tout = invalide || toujours_tout();
	const bool comparer = dessin || forcer != 0;

	cpc_ecran_mesures.images++;
	if (!tout && !comparer && memcmp(&voulu, &affiche, sizeof voulu) == 0) {
		cpc_ecran_mesures.sans_dessin++;
		return 0;
	}
	if (!tout && comparer) cpc_ecran_mesures.comparees++;

	const size_t pas = static_cast<size_t>(g->pas), hauteur = static_cast<size_t>(g->hauteur);

	gettimeofday(&depart, NULL);
	fb_GfxLock();

	for (size_t l = 0; l < hauteur; l++, source += pas, cible += pas) {
		if (!tout) {
			if (comparer) { if (lignes_egales(source, cible, pas)) continue; }
			else if (!lignes_curseur[l]) continue;
		}
		memcpy(cible, source, pas);
		g->lignes_sales[l] = 1;
		cpc_ecran_mesures.lignes++;
	}

	// Le curseur va marquer ses lignes : repartir de zero pour les reconnaitre
	memcpy(lignes_copiees, g->lignes_sales, hauteur);
	memset(g->lignes_sales, 0, hauteur);

	affiche = voulu;
	invalide = false;
	return 1;
}

void cpc_ecran_fin(void)
{
	FBGFX* g = __fb_gfx;
	const size_t hauteur = static_cast<size_t>(g->hauteur);

	memcpy(lignes_curseur, g->lignes_sales, hauteur);
	for (size_t l = 0; l < hauteur; l++) g->lignes_sales[l] |= lignes_copiees[l];
	dessin = false;		// les curseurs ne comptent pas
	fb_GfxUnlock(0, -1);

	struct timeval fin;
	gettimeofday(&fin, NULL);
	const long duree = (static_cast<long>(fin.tv_sec) - static_cast<long>(depart.tv_sec)) * 1000000L
		+ static_cast<long>(fin.tv_usec) - static_cast<long>(depart.tv_usec);
	if (duree > 0) cpc_ecran_mesures.microsecondes += static_cast<unsigned>(duree);
}
