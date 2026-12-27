/*  Verifie les boucles de pixels du noyau (make pixels-test).
    Sur des images au hasard, la reference en C et l'assembleur doivent donner
    les memes octets, et les memes sommes que le noyau FreeBASIC d'origine : elles
    ont ete relevees quand les trois versions donnaient encore le meme resultat.
    Affiche aussi leur vitesse.  */

#include <sys/time.h>

#include "essais.h"
#include "pixels.h"

namespace {

const int GARDE = 64;

Somme S_LIGNES = { "lignes", 0x76A9DFB3, 2166136261u }, S_TAILLE = { "taille", 0xD6EDAFA0, 2166136261u },
	S_FLOU = { "flou", 0xCB3DCA05, 2166136261u };

struct Image
{
	int largeur, hauteur, pas;
	u8* p;

	Image(int l, int h, int octets = 4) : largeur(l), hauteur(h), pas((l * octets + 15) & ~15), p(static_cast<u8*>(malloc(static_cast<size_t>(pas * h)))) {}
	~Image()	{ free(p); }
	Image(const Image&) = delete;
	Image& operator=(const Image&) = delete;
	int taille() const	{ return pas * hauteur; }
	u32* pixels() const	{ return reinterpret_cast<u32*>(p); }
};

// ---------------------------------------------------------------- Lignes
void essai_lignes(int n)
{
	const int octets = 4 * n + GARDE;
	Image s(octets, 1, 1), s2(octets, 1, 1), s3(octets, 1, 1), c(octets, 1, 1), a(octets, 1, 1);
	int* const colonnes = static_cast<int*>(malloc(static_cast<size_t>(n + 1) * sizeof(int)));
	remplir(s.p, octets); remplir(s2.p, octets); remplir(s3.p, octets);
	for (int i = 0; i <= n; i++) colonnes[i] = entier(0, n);
	for (int i = 0; i < n; i++)		// des alphas nuls et pleins
		if (entier(0, 9) < 3) s2.p[4 * i + 3] = entier(0, 1) ? 255 : 0;

	auto depart = [&]		{ memset(c.p, 0x5A, static_cast<size_t>(octets)); memset(a.p, 0x5A, static_cast<size_t>(octets)); };
	auto fin = [&](const char* nom)	{ verifier(memcmp(c.p, a.p, static_cast<size_t>(octets)) == 0, nom, n); S_LIGNES.ajouter(a.p, octets); };

	depart(); px_rvba_c(c.pixels(), s.p, n); px_rvba(a.pixels(), s.p, n); fin("rvba");
	for (int pas = 3; pas <= 4; pas++) {
		depart(); px_rvb_c(c.pixels(), s.p, n, pas); px_rvb(a.pixels(), s.p, n, pas); fin("rvb");
		depart(); px_ycc_c(c.p, s.p, s2.p, s3.p, n, pas); px_ycc(a.p, s.p, s2.p, s3.p, n, pas); fin("ycc");
	}
	const u32 couleur = hasard() | 0x7F000000;
	depart(); px_lettre_c(c.pixels(), s2.pixels(), n, couleur); px_lettre(a.pixels(), s2.pixels(), n, couleur); fin("lettre");
	depart(); px_colonnes_c(c.pixels(), s.pixels(), colonnes, n); px_colonnes(a.pixels(), s.pixels(), colonnes, n); fin("colonnes");
	free(colonnes);
}

// Toutes les chrominances, pour 6 luminances ; formule de jpeg.cpp en reels
void essai_ycc_complet()
{
	u8 y[256], cb[256], cr[256], a[1100];
	for (int l = 0; l < 256; l += 51)
		for (int r = 0; r < 256; r++) {
			for (int i = 0; i < 256; i++) { y[i] = static_cast<u8>(l); cb[i] = static_cast<u8>(i); cr[i] = static_cast<u8>(r); }
			px_ycc(a, y, cb, cr, 256, 4);
			bool juste = true;
			for (int i = 0; i < 256; i++) {
				const int f = (l << 16) + 32768, R = r - 128, B = i - 128;
				const int v[3] = { (f + R * 91881) >> 16, (f - R * 46802 - B * 22554) >> 16, (f + B * 116130) >> 16 };
				for (int k = 0; k < 3; k++) juste = juste && a[4 * i + k] == (v[k] < 0 ? 0 : v[k] > 255 ? 255 : v[k]);
				juste = juste && a[4 * i + 3] == 255;
			}
			verifier(juste, "ycc complet", l, r);
		}
}

// ---------------------------------------------------------------- Images
void essai_taille(int octets, int x, int y, int nx, int ny)
{
	Image s(x, y, octets), d(nx, ny, octets);
	remplir(s.p, s.taille()); remplir(d.p, d.taille());
	px_image(d.p, d.pas, nx, ny, s.p, s.pas, x, y, nx, ny, octets);
	S_TAILLE.ajouter(d.p, d.taille());
}

void essai_flou(int x, int y, int rayon, bool plein)
{
	Image s(x, y), c(y, x), a(y, x);
	if (plein) memset(s.p, 255, static_cast<size_t>(s.taille())); else remplir(s.p, s.taille());
	memset(c.p, 0, static_cast<size_t>(c.taille())); memset(a.p, 0, static_cast<size_t>(a.taille()));
	px_flou_c(c.pixels(), c.pas, s.pixels(), s.pas, x, y, rayon);
	px_flou(a.pixels(), a.pas, s.pixels(), s.pas, x, y, rayon);
	verifier(memcmp(c.p, a.p, static_cast<size_t>(c.taille())) == 0, "flou", x, rayon);
	S_FLOU.ajouter(a.p, a.taille());
}

// Le motif est retire au fur et a mesure : "aabb" contient deux fois "ab"
void essai_compter()
{
	static const char* const MOTIFS[] = { "\r\n", "\r", "\n", "aa", "aba", "ab" };
	for (int i = 0; i < 3000; i++) {
		char t[64], simple[64];
		const char* const m = MOTIFS[i % 6];
		const int n = entier(1, 40);
		for (int j = 0; j < n; j++) t[j] = "\r\nab"[entier(0, 3)];
		t[n] = 0;
		strcpy(simple, t);
		int compte = 0;
		while (char* q = strstr(simple, m)) { memmove(q, q + strlen(m), strlen(q + strlen(m)) + 1); compte++; }
		verifier(cpc_compter(t, n, m, static_cast<int>(strlen(m))) == compte, "compter", i);
	}
}

// ---------------------------------------------------------------- Vitesse
double secondes()
{
	timeval t;
	gettimeofday(&t, NULL);
	return static_cast<double>(t.tv_sec) + static_cast<double>(t.tv_usec) / 1e6;
}

template <class F> void chrono(const char* nom, double duree, F f)
{
	double t0 = secondes(), t1;
	do t1 = secondes(); while (t1 == t0);
	int tours = 0, lot = 1;
	do {
		for (int i = 0; i < lot; i++) f();
		tours += lot;
		if (lot < 64) lot *= 2;
	} while (secondes() - t1 < duree);
	fprintf(rapport, "  %-16s %9.3f ms\n", nom, (secondes() - t1) * 1000 / tours);
}

void vitesse(double duree)
{
	const int L = 640, H = 480;
	Image a(L, H), b(L, H), t(H, L), g(300, 200);
	remplir(a.p, a.taille()); remplir(g.p, g.taille());
	u8* const pa = a.p;
	auto dest = [&](int i)	{ return reinterpret_cast<u32*>(b.p + i * b.pas); };
	auto src = [&](int i)	{ return reinterpret_cast<u32*>(a.p + i * a.pas); };
	#define LIGNES(appel)	[&] { for (int i = 0; i < H; i++) appel; }

	fprintf(rapport, "Vitesse, image 640x480 :\n");
	chrono("PNG rvba   C", duree, LIGNES(px_rvba_c(dest(i), pa + i * a.pas, L)));
	chrono("PNG rvba   ASM", duree, LIGNES(px_rvba(dest(i), pa + i * a.pas, L)));
	chrono("JPG pixels C", duree, LIGNES(px_rvb_c(dest(i), pa + i * 3 * L, L, 3)));
	chrono("JPG pixels ASM", duree, LIGNES(px_rvb(dest(i), pa + i * 3 * L, L, 3)));
	chrono("JPG couleur C", duree, LIGNES(px_ycc_c(b.p + i * b.pas, pa, pa + L, pa + 2 * L, L, 3)));
	chrono("JPG couleur ASM", duree, LIGNES(px_ycc(b.p + i * b.pas, pa, pa + L, pa + 2 * L, L, 3)));
	chrono("Lettres    C", duree, LIGNES(px_lettre_c(dest(i), src(i), L, 0x123456)));
	chrono("Lettres    ASM", duree, LIGNES(px_lettre(dest(i), src(i), L, 0x123456)));
	#undef LIGNES
	chrono("Taille     ASM", duree, [&] { px_image(b.p, b.pas, L, H, g.p, g.pas, 300, 200, L, H, 4); });
	chrono("Flou r=4   C", duree, [&] { px_flou_c(t.pixels(), t.pas, a.pixels(), a.pas, L, H, 4); });
	chrono("Flou r=4   ASM", duree, [&] { px_flou(t.pixels(), t.pas, a.pixels(), a.pas, L, H, 4); });
}

} // namespace

int main(int argc, char** argv)
{
	const bool rapide = argc > 1 && strcmp(argv[1], "RAPIDE") == 0;	// sommes non verifiees
	rapport = fopen("RESULTAT.TXT", "w");

	for (int n = 0; n <= 40; n++) essai_lignes(n);
	for (int i = 0; i < (rapide ? 5 : 40); i++) essai_lignes(entier(41, 1440));
	essai_ycc_complet();
	for (int octets = 2; octets <= 4; octets += 2) {
		for (int i = 0; i < (rapide ? 60 : 400); i++) {
			const int x = entier(1, 70), y = entier(1, 70), nx = entier(1, 90), ny = entier(1, 90);
			essai_taille(octets, x, y, nx, ny);
			if (i % 8 == 0) { essai_taille(octets, x, y, x, ny); essai_taille(octets, x, y, nx, y); essai_taille(octets, x, y, x, y); }
		}
		if (!rapide) { essai_taille(octets, 1920, 1080, 1280, 1024); essai_taille(octets, 300, 200, 1280, 1024); essai_taille(octets, 1024, 768, 799, 1000); }
	}
	for (int i = 0; i < (rapide ? 20 : 150); i++) { const int x = entier(1, 60), y = entier(1, 60); essai_flou(x, y, entier(1, 20), i % 5 == 0); }
	essai_flou(40, 30, 126, true); essai_flou(400, 5, 127, true); essai_flou(400, 5, 128, true); essai_flou(300, 5, 255, true);
	essai_compter();

	if (!rapide) { S_LIGNES.verifier_somme(); S_TAILLE.verifier_somme(); S_FLOU.verifier_somme(); }
	vitesse(rapide ? 0.2 : 0.5);
	return terminer();
}
