// Chaines du noyau : voir chaine.h. Verifiees par make socle-test

#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "chaine.h"

static int longueur_c(const char* t)	{ return t ? static_cast<int>(strlen(t)) : 0; }

// ---------------------------------------------------------------- memoire

bool ChaineFB::reserver(int n, bool garder)
{
	if (donnees && n <= capacite)
		return true;

	// Arrondir ; quand la chaine grandit, prevoir la suite
	int voulu = n;
	if (garder && donnees && voulu < INT_MAX - voulu / 8 - 64)
		voulu += voulu / 8;
	voulu = (voulu <= INT_MAX - 32) ? (voulu + 31) & ~31 : voulu;

	char* d = static_cast<char*>(malloc(static_cast<size_t>(voulu) + 1));
	if (!d && voulu != n)
	{
		voulu = n;
		d = static_cast<char*>(malloc(static_cast<size_t>(voulu) + 1));
	}
	if (!d)
		return false;	// plus de memoire : la chaine ne change pas

	const int l = garder ? longueur() : 0;
	if (l)
		memcpy(d, donnees, static_cast<size_t>(l));
	d[l] = 0;
	free(donnees);
	donnees = d;
	taille = static_cast<uint32_t>(l);
	capacite = voulu;
	return true;
}

void ChaineFB::vider()
{
	free(donnees);
	donnees = nullptr;
	taille = 0;
	capacite = 0;
}

ChaineFB& ChaineFB::affecter(const char* t, int n)
{
	if (n <= 0)
	{
		vider();
		return *this;
	}
	// Un morceau de cette meme chaine tient toujours dans sa place
	if (!donnees || n > capacite)
		if (!reserver(n, false))
			return *this;
	memmove(donnees, t, static_cast<size_t>(n));
	donnees[n] = 0;
	taille = static_cast<uint32_t>(n);
	return *this;
}

ChaineFB& ChaineFB::ajouter(const char* t, int n)
{
	const int l = longueur();
	if (n <= 0 || n > INT_MAX - l - 1)
		return *this;

	// a += a : la source bouge avec la chaine
	const uintptr_t debut = reinterpret_cast<uintptr_t>(donnees), source = reinterpret_cast<uintptr_t>(t);
	const bool interne = donnees && source >= debut && source <= debut + static_cast<uintptr_t>(l);

	if (!reserver(l + n, true))
		return *this;
	if (interne)
		t = donnees + (source - debut);
	memmove(donnees + l, t, static_cast<size_t>(n));
	donnees[l + n] = 0;
	taille = static_cast<uint32_t>(l + n);
	return *this;
}

ChaineFB& ChaineFB::operator=(const char* t)	{ return affecter(t, longueur_c(t)); }
ChaineFB& ChaineFB::operator+=(const char* t)	{ return ajouter(t, longueur_c(t)); }

Chaine& Chaine::operator=(Chaine&& c)
{
	if (this != &c)
	{
		vider();
		donnees = c.donnees;
		taille = c.taille;
		capacite = c.capacite;
		c.zero();
	}
	return *this;
}

// ---------------------------------------------------------------- comparaison

int ChaineFB::compare(const char* t, int n) const
{
	const int l = longueur(), commun = l < n ? l : n;
	const int r = commun ? memcmp(donnees, t, static_cast<size_t>(commun)) : 0;
	return r ? r : (l > n) - (l < n);
}

bool operator==(const ChaineFB& a, const ChaineFB& b)
{
	return a.longueur() == b.longueur() && a.compare(b.donnees, b.longueur()) == 0;
}

bool operator==(const ChaineFB& a, const char* b)	{ return a.compare(b, longueur_c(b)) == 0; }

Chaine operator+(const ChaineFB& a, const ChaineFB& b)	{ Chaine r(a); r += b; return r; }
Chaine operator+(const ChaineFB& a, const char* b)	{ Chaine r(a); r += b; return r; }
Chaine operator+(const char* a, const ChaineFB& b)	{ Chaine r(a); r += b; return r; }

// ---------------------------------------------------------------- recherche

static int cherche_dans(const char* d, int l, const char* m, int n, int depart)
{
	if (depart < 1 || n <= 0 || depart > l || n > l - depart + 1)
		return 0;
	const char* p = d + depart - 1;
	const char* dernier = d + l - n;
	while (p <= dernier)
	{
		p = static_cast<const char*>(memchr(p, m[0], static_cast<size_t>(dernier - p) + 1));
		if (!p)
			return 0;
		if (memcmp(p, m, static_cast<size_t>(n)) == 0)
			return static_cast<int>(p - d) + 1;
		p++;
	}
	return 0;
}

int ChaineFB::cherche(const ChaineFB& motif, int depart) const
{
	return cherche_dans(donnees, longueur(), motif.donnees, motif.longueur(), depart);
}

int ChaineFB::cherche(const char* motif, int depart) const
{
	return cherche_dans(donnees, longueur(), motif, longueur_c(motif), depart);
}

int ChaineFB::cherche_fin(const ChaineFB& motif, int depart) const
{
	const int l = longueur(), n = motif.longueur();
	if (depart == 0 || n == 0 || n > l || depart > l)
		return 0;
	int p = l - n;
	if (depart > 0 && depart - 1 < p)
		p = depart - 1;
	for (; p >= 0; p--)
		if (memcmp(donnees + p, motif.donnees, static_cast<size_t>(n)) == 0)
			return p + 1;
	return 0;
}

// ---------------------------------------------------------------- morceaux

Chaine ChaineFB::milieu(int depart, int n) const
{
	const int l = longueur();
	if (depart < 1 || depart > l || n == 0)
		return Chaine();
	const int reste = l - depart + 1;
	return Chaine(donnees + depart - 1, (n < 0 || n > reste) ? reste : n);
}

Chaine ChaineFB::gauche(int n) const	{ return n <= 0 ? Chaine() : milieu(1, n); }

Chaine ChaineFB::droite(int n) const
{
	const int l = longueur();
	return n <= 0 ? Chaine() : milieu(n >= l ? 1 : l - n + 1);
}

static Chaine rogner(const ChaineFB& c, bool gauche, bool droite)
{
	int debut = 0, fin = c.longueur();
	if (droite)	// RTrim retire aussi les octets nuls
		while (fin > debut && (c.donnees[fin - 1] == ' ' || c.donnees[fin - 1] == 0))
			fin--;
	if (gauche)
		while (debut < fin && c.donnees[debut] == ' ')
			debut++;
	return Chaine(c.donnees + debut, fin - debut);
}

Chaine ChaineFB::sans_espaces() const		{ return rogner(*this, true, true); }
Chaine ChaineFB::sans_espaces_gauche() const	{ return rogner(*this, true, false); }
Chaine ChaineFB::sans_espaces_droite() const	{ return rogner(*this, false, true); }

Chaine ChaineFB::sans_espaces_gauche(char c) const
{
	int debut = 0;
	while (debut < longueur() && donnees[debut] == c)
		debut++;
	return Chaine(donnees + debut, longueur() - debut);
}

Chaine ChaineFB::sans_espaces_droite(char c) const
{
	int fin = longueur();
	while (fin > 0 && (donnees[fin - 1] == c || donnees[fin - 1] == 0))	// RTrim retire aussi les octets nuls
		fin--;
	return Chaine(donnees, fin);
}

Chaine ChaineFB::sans_fin_de_ligne() const
{
	int fin = longueur();
	while (fin > 0 && (donnees[fin - 1] == '\r' || donnees[fin - 1] == '\n'))
		fin--;
	return Chaine(donnees, fin);
}

// ASCII seulement. UCase et LCase de FreeBASIC abiment les octets 128 a 255 (ils lisent
// avant le debut de la table de ctype) : ici ils restent intacts, UTF-8 compris
Chaine ChaineFB::majuscules() const
{
	Chaine r(*this);
	for (int i = 0, l = r.longueur(); i < l; i++)
		if (r.donnees[i] >= 'a' && r.donnees[i] <= 'z')
			r.donnees[i] = static_cast<char>(r.donnees[i] - 32);
	return r;
}

Chaine ChaineFB::minuscules() const
{
	Chaine r(*this);
	for (int i = 0, l = r.longueur(); i < l; i++)
		if (r.donnees[i] >= 'A' && r.donnees[i] <= 'Z')
			r.donnees[i] = static_cast<char>(r.donnees[i] + 32);
	return r;
}

// ---------------------------------------------------------------- nombres

Chaine Chaine::nombre(uint32_t n)
{
	char t[16];
	return Chaine(t, sprintf(t, "%lu", static_cast<unsigned long>(n)));
}

Chaine Chaine::nombre(int32_t n)
{
	char t[16];
	return Chaine(t, sprintf(t, "%ld", static_cast<long>(n)));
}

Chaine Chaine::nombre(double n)
{
	char t[32];
	return Chaine(t, sprintf(t, "%.16g", n));
}

Chaine Chaine::nombre(float n)
{
	char t[32];
	return Chaine(t, sprintf(t, "%.7g", static_cast<double>(n)));
}

// `mot` : trois lettres minuscules
static bool commence_par(const char* t, const char* mot)
{
	return (t[0] | 32) == mot[0] && (t[1] | 32) == mot[1] && (t[2] | 32) == mot[2];
}

/*  Val : espaces de tete ignores, "&h", "&o" et "&b" acceptes, 0 si ce n'est pas un
    nombre. strtod accepte en plus "0x10" : a refuser. */
double ChaineFB::valeur() const
{
	const char* p = texte();
	const char* fin = p + longueur();
	while (*p == ' ')
		p++;
	if (*p == '&' && fin - p > 1)
	{
		const char g = static_cast<char>(p[1] | 32);
		const int bits = g == 'h' ? 4 : g == 'b' ? 1 : 3;
		p += g == 'h' || g == 'b' || g == 'o' ? 2 : 1;
		uint64_t n = 0;		// 64 bits : les cles d'authentification en font 36
		for (; p < fin; p++)
		{
			const char c = static_cast<char>(*p | 32);
			const int v = *p >= '0' && *p <= '9' ? *p - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : 99;
			if (v >= 1 << bits)
				break;
			n = n << bits | static_cast<uint64_t>(v);
		}
		return static_cast<double>(static_cast<int64_t>(n));
	}
	const char* q = (*p == '-' || *p == '+') ? p + 1 : p;
	if (commence_par(q, "inf"))	// resultats d'une division par zero : /C(1/0)
		return *p == '-' ? -HUGE_VAL : HUGE_VAL;
	if (commence_par(q, "nan"))
		return HUGE_VAL - HUGE_VAL;
	if ((*q < '0' || *q > '9') && *q != '.')
		return 0;
	if (*q == '0' && (q[1] | 32) == 'x')
		return 0;

	// L'exposant peut s'ecrire avec un D : 1d5
	char t[64];
	int n = 0;
	for (; n < 63 && p[n]; n++)
		t[n] = (p[n] | 32) == 'd' ? 'e' : p[n];
	t[n] = 0;
	return strtod(t, nullptr);
}

int ChaineFB::code(int position) const
{
	return position >= 1 && position <= longueur() ? static_cast<uint8_t>(donnees[position - 1]) : 0;
}

Chaine Chaine::oui_non(bool b)	{ return b ? "true" : "false"; }

// Les derniers chiffres de n en base 2^bits ; tous ceux qui comptent si chiffres = 0
static Chaine en_base(uint64_t n, int bits, int chiffres)
{
	char t[64];
	int i = 64;
	do
	{
		t[--i] = "0123456789ABCDEF"[n & ((1u << bits) - 1)];
		n >>= bits;
	}
	while (i > 0 && (chiffres > 0 ? i > 64 - chiffres : n != 0));

	Chaine r = repeter(chiffres - 64, '0');
	r.ajouter(t + i, 64 - i);
	return r;
}

// Un reel passe par 64 bits : les cles d'authentification en font 36
static uint64_t entier64(double x)
{
	int64_t n;
	asm("fistpll %0" : "=m"(n) : "t"(x) : "st");
	return static_cast<uint64_t>(n);
}

Chaine Chaine::hexa(uint32_t n, int chiffres)		{ return en_base(n, 4, chiffres); }
Chaine Chaine::hexa(double n, int chiffres)		{ return en_base(entier64(n), 4, chiffres); }
Chaine Chaine::binaire(uint32_t n, int chiffres)	{ return en_base(n, 1, chiffres); }
Chaine Chaine::binaire(double n, int chiffres)		{ return en_base(entier64(n), 1, chiffres); }

Chaine adresse(const void* p)	{ return Chaine::hexa(reinterpret_cast<uint32_t>(p)); }

Chaine caractere(int code)
{
	const char c = static_cast<char>(code);
	return Chaine(&c, 1);
}

Chaine repeter(int n, char c)
{
	Chaine r;
	char bloc[64];
	memset(bloc, c, sizeof bloc);
	for (; n > 0; n -= static_cast<int>(sizeof bloc))
		r.ajouter(bloc, n < static_cast<int>(sizeof bloc) ? n : static_cast<int>(sizeof bloc));
	return r;
}

int ChaineFB::cherche_fin(const char* motif, int depart) const	{ return cherche_fin(Chaine(motif), depart); }
