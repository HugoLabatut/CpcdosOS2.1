/*  Chaines du noyau. Elles gardent les regles des String de FreeBASIC, dont le
    noyau a ete traduit.

      ChaineFB  une chaine sans constructeur ni destructeur : champ d'un type
                du noyau (types.h) ou argument recu
      Chaine    une chaine C++ : se libere toute seule

    Les positions commencent a 1 et 0 veut dire "absent", comme Instr et Mid. */

#ifndef CHAINE_H
#define CHAINE_H

#include <stdint.h>

class Chaine;

struct ChaineFB
{
	char*    donnees;
	uint32_t taille;	// bit 31 : jamais utilise
	int32_t  capacite;

	ChaineFB() = default;
	ChaineFB(const ChaineFB&) = delete;
	ChaineFB& operator=(const ChaineFB& c)	{ return affecter(c.donnees, c.longueur()); }
	ChaineFB& operator=(const char* t);
	ChaineFB& operator+=(const ChaineFB& c)	{ return ajouter(c.donnees, c.longueur()); }
	ChaineFB& operator+=(const char* t);

	int         longueur() const	{ return static_cast<int>(taille & 0x7fffffffu); }
	bool        vide() const	{ return longueur() == 0; }
	const char* texte() const	{ return donnees ? donnees : ""; }

	ChaineFB& affecter(const char* t, int n);	// t peut etre dans la chaine elle-meme
	ChaineFB& ajouter(const char* t, int n);
	void      vider();

	operator const Chaine&() const;			// un String se donne ou une Chaine est attendue, sans copie

	int compare(const char* t, int n) const;	// < 0, 0 ou > 0

	int    cherche(const ChaineFB& motif, int depart = 1) const;		// Instr
	int    cherche(const char* motif, int depart = 1) const;
	int    cherche_fin(const ChaineFB& motif, int depart = -1) const;	// InstrRev
	int    cherche_fin(const char* motif, int depart = -1) const;
	Chaine milieu(int depart, int n = -1) const;				// Mid
	Chaine gauche(int n) const;						// Left
	Chaine droite(int n) const;						// Right
	Chaine sans_espaces() const;						// Trim
	Chaine sans_espaces_gauche() const;					// LTrim
	Chaine sans_espaces_droite() const;					// RTrim
	Chaine sans_espaces_gauche(char c) const;				// LTrim(texte, c)
	Chaine sans_espaces_droite(char c) const;				// RTrim(texte, c)
	Chaine sans_fin_de_ligne() const;					// RTrim(texte, Any CR LF)
	Chaine majuscules() const;						// UCase
	Chaine minuscules() const;						// LCase
	double valeur() const;							// Val
	int    code(int position = 1) const;					// Asc : 0 hors de la chaine

private:
	bool reserver(int n, bool garder);
};
static_assert(sizeof(ChaineFB) == 12, "taille d'une chaine");

class Chaine : public ChaineFB
{
	void zero()	{ donnees = nullptr; taille = 0; capacite = 0; }
public:
	Chaine()			{ zero(); }
	Chaine(const char* t)		{ zero(); ChaineFB::operator=(t); }
	Chaine(const char* t, int n)	{ zero(); affecter(t, n); }
	Chaine(const ChaineFB& c)	{ zero(); ChaineFB::operator=(c); }
	Chaine(const Chaine& c) : ChaineFB()	{ zero(); ChaineFB::operator=(c); }
	Chaine(Chaine&& c) : ChaineFB()	{ donnees = c.donnees; taille = c.taille; capacite = c.capacite; c.zero(); }
	~Chaine()			{ vider(); }

	Chaine& operator=(const Chaine& c)	{ ChaineFB::operator=(c); return *this; }
	Chaine& operator=(const ChaineFB& c)	{ ChaineFB::operator=(c); return *this; }
	Chaine& operator=(const char* t)	{ ChaineFB::operator=(t); return *this; }
	Chaine& operator=(Chaine&& c);

	static Chaine nombre(int32_t n);		// Str
	static Chaine nombre(uint32_t n);
	static Chaine nombre(int n)		{ return nombre(static_cast<int32_t>(n)); }
	static Chaine nombre(double n);
	static Chaine nombre(float n);
	static Chaine oui_non(bool b);			// Str(boolean) : "true" ou "false"
	static Chaine hexa(uint32_t n, int chiffres = 0);	// Hex
	static Chaine hexa(double n, int chiffres = 0);
	static Chaine hexa(int n, int chiffres = 0)	{ return hexa(static_cast<uint32_t>(n), chiffres); }
	static Chaine binaire(uint32_t n, int chiffres = 0);	// Bin
	static Chaine binaire(double n, int chiffres = 0);
};

inline ChaineFB::operator const Chaine&() const	{ return *static_cast<const Chaine*>(this); }

Chaine operator+(const ChaineFB& a, const ChaineFB& b);
Chaine operator+(const ChaineFB& a, const char* b);
Chaine operator+(const char* a, const ChaineFB& b);

bool operator==(const ChaineFB& a, const ChaineFB& b);
bool operator==(const ChaineFB& a, const char* b);
inline bool operator!=(const ChaineFB& a, const ChaineFB& b)	{ return !(a == b); }
inline bool operator!=(const ChaineFB& a, const char* b)	{ return !(a == b); }
inline bool operator<(const ChaineFB& a, const ChaineFB& b)	{ return a.compare(b.donnees, b.longueur()) < 0; }

Chaine caractere(int code);			// Chr
Chaine repeter(int n, char c);			// String, Space
inline Chaine repeter(int n, const ChaineFB& c)	{ return c.vide() ? Chaine() : repeter(n, *c.donnees); }	// le premier caractere
Chaine adresse(const void* p);			// Hex d'un pointeur
template <class R, class... A> Chaine adresse(R (*f)(A...))	{ return adresse(reinterpret_cast<const void*>(f)); }

/*  texte("id:", id, " (", nom, ")") : assemble chaines et nombres, comme "&".
    Un bool donne "true" ou "false". */
inline void   ajouter_a(ChaineFB& r, const char* t)	{ r += t; }
inline void   ajouter_a(ChaineFB& r, const ChaineFB& c)	{ r += c; }
inline void   ajouter_a(ChaineFB& r, bool b)		{ r += b ? "true" : "false"; }
inline void   ajouter_a(ChaineFB& r, uint8_t n)		{ r += Chaine::nombre(static_cast<uint32_t>(n)); }
inline void   ajouter_a(ChaineFB& r, uint16_t n)	{ r += Chaine::nombre(static_cast<uint32_t>(n)); }
inline void   ajouter_a(ChaineFB& r, int8_t n)		{ r += Chaine::nombre(static_cast<int32_t>(n)); }
inline void   ajouter_a(ChaineFB& r, int16_t n)		{ r += Chaine::nombre(static_cast<int32_t>(n)); }
inline void   ajouter_a(ChaineFB& r, int32_t n)		{ r += Chaine::nombre(n); }
inline void   ajouter_a(ChaineFB& r, uint32_t n)	{ r += Chaine::nombre(n); }
inline void   ajouter_a(ChaineFB& r, int n)		{ r += Chaine::nombre(n); }
inline void   ajouter_a(ChaineFB& r, double n)		{ r += Chaine::nombre(n); }
inline void   ajouter_a(ChaineFB& r, float n)		{ r += Chaine::nombre(n); }

template <class... T> Chaine texte(const T&... morceaux)
{
	Chaine r;
	(ajouter_a(r, morceaux), ...);
	return r;
}

#endif
