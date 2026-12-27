/*  Verifie les chaines du noyau, Core/chaine.cpp (make socle-test).
    1. des cas choisis ;
    2. 20 000 chaines et nombres au hasard : les sommes des resultats ont ete relevees
       quand chaine.cpp donnait encore les memes resultats que les String de FreeBASIC,
       dont dependent les scripts CpcdosC+ ;
    3. la memoire, qui doit etre rendue.  */

#include <math.h>
#include <unistd.h>

#include "chaine.h"
#include "essais.h"

namespace {

const uint32_t DEBUT = 2166136261u;
Somme S_MORCEAUX = { "morceaux", 0x03F3FA4D, DEBUT }, S_RECHERCHES = { "recherches", 0x372141B6, DEBUT }, S_FORMES = { "formes", 0xD90149B0, DEBUT },
	S_NOMBRES = { "nombres", 0x775A4435, DEBUT }, S_BASES = { "bases", 0xBC36B84D, DEBUT }, S_VALEURS = { "valeurs", 0x009350FA, DEBUT };

void noter(Somme& s, const Chaine& c)	{ const int n = c.longueur(); s.ajouter(&n, 4); s.ajouter(c.texte(), n); }
void noter(Somme& s, int n)		{ s.ajouter(&n, 4); }

void egal(const Chaine& obtenu, const char* attendu)
{
	essais++;
	if (strcmp(obtenu.texte(), attendu) == 0 && obtenu.longueur() == static_cast<int>(strlen(attendu))) return;
	erreurs++;
	fprintf(rapport, "ERREUR [%s] au lieu de [%s]\n", obtenu.texte(), attendu);
}

void cas_choisis()
{
	const Chaine a("  Bonjour le monde ");
	egal(a.sans_espaces(), "Bonjour le monde");
	egal(a.sans_espaces_gauche(), "Bonjour le monde ");
	egal(a.sans_espaces_droite(), "  Bonjour le monde");
	egal(a.majuscules(), "  BONJOUR LE MONDE ");
	egal(a.milieu(3, 7), "Bonjour");
	egal(a.milieu(0, 3), "");		// hors de la chaine
	egal(a.milieu(16), "nde ");
	egal(a.gauche(-1), "");
	egal(a.droite(3), "de ");
	verifier(a.cherche("o") == 4 && a.cherche("o", 5) == 7 && a.cherche("z") == 0, "cherche");
	verifier(a.cherche_fin("o") == 15, "cherche_fin");
	verifier(a.code(3) == 'B' && a.code(99) == 0, "code");

	egal(texte("x=", 5, ";", -1, ";", 2.5), "x=5;-1;2.5");
	egal(Chaine::nombre(INT32_MIN), "-2147483648");
	egal(Chaine::nombre(1.0 / 3), "0.3333333333333333");
	egal(Chaine::nombre(1e16), "1e+16");
	egal(Chaine::hexa(uint32_t(255)), "FF");
	egal(Chaine::hexa(uint32_t(255), 4), "00FF");
	egal(Chaine::hexa(0x123456789.0p0, 0), "123456789");	// cle de 36 bits
	egal(Chaine::binaire(uint32_t(5), 8), "00000101");
	egal(Chaine::oui_non(true), "true");

	verifier(Chaine(" 12abc").valeur() == 12 && Chaine("-1.5e2").valeur() == -150 && Chaine("abc").valeur() == 0, "valeur");
	verifier(Chaine("&HFF").valeur() == 255 && Chaine("&B101").valeur() == 5 && Chaine("&O17").valeur() == 15, "valeur en base");
	verifier(isinf(Chaine("-inf").valeur()) && isnan(Chaine("nan").valeur()), "valeur infinie");
}

// Peu de lettres differentes, pour que les recherches trouvent ; parfois tous les octets
Chaine au_hasard(int maxi)
{
	char t[64];
	const int genre = entier(0, 3), n = entier(0, maxi);
	for (int i = 0; i < n; i++)
		t[i] = static_cast<char>(genre == 0 ? entier(0, 255) : genre == 1 ? entier(65, 68) : " aAzZ "[entier(0, 5)]);
	Chaine r;
	r.affecter(t, n);
	return r;
}

// De quoi ecrire des nombres justes et faux
Chaine nombre_au_hasard()
{
	static const char* const DEBUTS[] = { "", "", "", "  ", " &", "&H", "&B", "&O", "&h", "&b" };
	Chaine r(DEBUTS[entier(0, 9)]);
	const int n = entier(0, 34);
	for (int i = 0; i < n; i++) {
		const char c = (entier(0, 3) ? "012345678901234" : "01-+.eEdD aFxX&")[entier(0, 14)];
		Chaine l;
		l.affecter(&c, 1);
		r += l;
		if (entier(0, 30) == 0) break;
	}
	return r;
}

void essai_au_hasard()
{
	const Chaine a = au_hasard(40), b = au_hasard(3);
	int d = entier(-2, 45), n = entier(-3, 45);

	Chaine soi(a);
	soi += soi;
	soi = *&soi;
	verifier(soi == a + a, "sur elle-meme");
	if (soi.longueur() > 1) soi.affecter(soi.donnees + 1, soi.longueur() - 1);
	verifier(soi == (a + a).milieu(a.longueur() ? 2 : 1), "morceau d'elle-meme");
	Chaine deplacee(static_cast<Chaine&&>(soi));
	soi = b;
	verifier(soi == b, "affecter");

	noter(S_MORCEAUX, a + b); noter(S_MORCEAUX, a.milieu(d, n)); noter(S_MORCEAUX, a.gauche(n)); noter(S_MORCEAUX, a.droite(n));
	noter(S_MORCEAUX, a.code(entier(1, 45))); noter(S_MORCEAUX, repeter(entier(0, 300), 'B'));

	noter(S_RECHERCHES, a == b ? 0 : a < b ? -1 : 1);
	noter(S_RECHERCHES, a.gauche(d) < a);
	noter(S_RECHERCHES, a.cherche(b, d)); noter(S_RECHERCHES, a.cherche_fin(b, d)); noter(S_RECHERCHES, a.cherche_fin(b));

	noter(S_FORMES, a.sans_espaces()); noter(S_FORMES, a.sans_espaces_gauche()); noter(S_FORMES, a.sans_espaces_droite());
	noter(S_FORMES, a.sans_espaces_gauche('A')); noter(S_FORMES, a.sans_espaces_droite('A'));
	noter(S_FORMES, a.majuscules()); noter(S_FORMES, a.minuscules());

	const uint32_t u = hasard() >> entier(0, 31);
	const int32_t s = static_cast<int32_t>(entier(0, 1) ? u : 0 - u);
	volatile double v = static_cast<double>(static_cast<int32_t>(hasard()));
	v = ldexp(v, entier(-80, 50));
	noter(S_NOMBRES, Chaine::nombre(s)); noter(S_NOMBRES, Chaine::nombre(u)); noter(S_NOMBRES, Chaine::nombre(v));
	noter(S_NOMBRES, texte(a, s, ";", u, static_cast<double>(v), b));

	d = entier(-1, 40);
	v = ldexp(static_cast<double>(hasard()), entier(-32, 13));	// les cles font 36 bits
	noter(S_BASES, Chaine::hexa(u, 0)); noter(S_BASES, Chaine::hexa(u, d)); noter(S_BASES, Chaine::hexa(v, 0)); noter(S_BASES, Chaine::hexa(v, d));
	noter(S_BASES, Chaine::binaire(u, 0)); noter(S_BASES, Chaine::binaire(u, d)); noter(S_BASES, Chaine::binaire(v, 0)); noter(S_BASES, Chaine::binaire(v, d));

	noter(S_VALEURS, Chaine::nombre(texte("&B", Chaine::binaire(v, 0)).valeur()));
	noter(S_VALEURS, Chaine::nombre(Chaine::nombre(v).valeur()));
	noter(S_VALEURS, Chaine::nombre(nombre_au_hasard().valeur()));
}

void essai_memoire()
{
	const void* sommet = nullptr;
	for (int t = 0; t < 40; t++) {
		if (t == 10) sommet = sbrk(0);
		for (int i = 0; i < 200; i++) {
			Chaine a = repeter(entier(1, 4000), 'A'), r = a + a;
			r = a + r;
			a = r;
			r = static_cast<Chaine&&>(a);
		}
	}
	verifier(sbrk(0) == sommet, "fuite de memoire");
}

} // namespace

int main()
{
	rapport = fopen("RESULTAT.TXT", "w");
	cas_choisis();
	for (int i = 0; i < 20000; i++) essai_au_hasard();
	S_MORCEAUX.verifier_somme(); S_RECHERCHES.verifier_somme(); S_FORMES.verifier_somme();
	S_NOMBRES.verifier_somme(); S_BASES.verifier_somme(); S_VALEURS.verifier_somme();
	essai_memoire();
	return terminer();
}
