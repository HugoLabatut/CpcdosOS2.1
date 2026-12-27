/*  Modes de recopie de gfx_poser. Les calculs de l'alpha par paires de canaux (rouge-bleu, vert-alpha) sont
    ceux d'origine, au bit pres.  */

#include "ecran.h"

#define POSEUR(nom) \
	void nom(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha, Melangeur melangeur, void* parametre)

int octets_cible = 4;

namespace {

const uint32_t TRANSPARENT_32 = 0xFF00FF, TRANSPARENT_16 = 0xF81F;

bool detecter_mmx()
{
	uint32_t avant, apres;	// cpuid existe si le bit 21 d'EFLAGS se change
	asm("pushfl; pushfl; popl %0; movl %0, %1; xorl $0x200000, %1; pushl %1; popfl; pushfl; popl %1; popfl"
		: "=&r"(avant), "=&r"(apres));
	if (((avant ^ apres) & 0x200000) == 0) return false;
	uint32_t a = 0, b, c, d;
	asm("cpuid" : "+a"(a), "=b"(b), "=c"(c), "=d"(d));
	if (a < 1) return false;
	a = 1;
	asm("cpuid" : "+a"(a), "=b"(b), "=c"(c), "=d"(d));
	return (d & 0x800000) != 0;
}

// Une ligne apres l'autre, un pixel de type T a la fois ; f renvoie la nouvelle valeur
template <typename T, typename F>
inline void chaque(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, F f)
{
	for (; h > 0; h--, s += ps, d += pd) {
		const T* a = reinterpret_cast<const T*>(s);
		T* b = reinterpret_cast<T*>(d);
		for (int x = 0; x < l; x++) b[x] = static_cast<T>(f(a[x], b[x]));
	}
}

// Operations sur des octets, quel que soit le format
inline uint32_t operer(int operation, uint32_t a, uint32_t b)
{
	return operation == INVERSE ? ~a : operation == ET ? a & b : operation == OU ? a | b : a ^ b;
}

inline void logique(int operation, const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd)
{
	const int octets = l * octets_cible, mots = octets / 4;
	if (a_mmx()) { mmx_logique(operation, s, d, octets, h, ps, pd); return; }
	for (; h > 0; h--, s += ps, d += pd) {
		const uint32_t* a = reinterpret_cast<const uint32_t*>(s);
		uint32_t* b = reinterpret_cast<uint32_t*>(d);
		for (int x = 0; x < mots; x++) b[x] = operer(operation, a[x], b[x]);
		for (int x = mots * 4; x < octets; x++) d[x] = static_cast<uint8_t>(operer(operation, s[x], d[x]));
	}
}

inline uint32_t meler_32(uint32_t s, uint32_t d, uint32_t a)
{
	const uint32_t rb = d & 0xFF00FF, va = d & 0xFF00FF00;
	const uint32_t r = ((((s & 0xFF00FF) - rb) * a >> 8) + rb) & 0xFF00FF;
	return r | (((((s & 0xFF00FF00) - va) >> 8) * a + va) & 0xFF00FF00);
}

inline uint32_t canal_16(uint32_t s, uint32_t d, uint32_t masque, int decalage, int a)
{
	const int cs = static_cast<int>((s & masque) >> decalage), cd = static_cast<int>((d & masque) >> decalage);
	return (static_cast<uint32_t>(cd + ((cs - cd) * a >> 5)) << decalage) & masque;
}

inline uint32_t canal_16_ajout(uint32_t s, uint32_t d, uint32_t masque, int decalage, uint32_t a)
{
	const uint32_t total = ((s & masque) >> decalage) * a / 32 + ((d & masque) >> decalage), max = masque >> decalage;
	return (total > max ? max : total) << decalage;
}

inline uint32_t vers_888(uint32_t c)
{
	return ((c << 3) & 0xFF) | ((c >> 2) & 7) | ((c << 5) & 0xFC00) | ((c >> 1) & 0x300) | ((c << 8) & 0xF80000) | ((c << 3) & 0x70000);
}

inline uint32_t vers_565(uint32_t c)
{
	return ((c >> 3) & 0x1F) | ((c >> 5) & 0x7E0) | ((c >> 8) & 0xF800);
}

} // namespace

bool a_mmx()
{
	static int etat = -1;
	if (etat < 0) etat = detecter_mmx();
	return etat != 0;
}

// Sans MMX, sur 486, rep movs et rep stos sont les plus rapides
void copier(uint8_t* d, const uint8_t* s, size_t octets)
{
	if (octets >= 64 && a_mmx()) { mmx_copier(d, s, octets); return; }
	size_t mots = octets / 4;
	asm volatile("cld; rep; movsl" : "+S"(s), "+D"(d), "+c"(mots) : : "memory", "cc");
	for (octets &= 3; octets != 0; octets--) *d++ = *s++;
}

void remplir(uint8_t* d, uint32_t couleur, size_t pixels, int octets)
{
	size_t reste = pixels * static_cast<size_t>(octets);
	if (octets == 1) couleur = (couleur & 0xFF) * 0x01010101;
	else if (octets == 2) couleur = (couleur & 0xFFFF) * 0x00010001;
	if (reste >= 64 && a_mmx()) { mmx_remplir(d, couleur, reste); return; }
	size_t mots = reste / 4;
	asm volatile("cld; rep; stosl" : "+D"(d), "+c"(mots) : "a"(couleur) : "memory", "cc");
	for (reste &= 3; reste != 0; reste--, couleur >>= 8) *d++ = static_cast<uint8_t>(couleur);
}

POSEUR(pose_pset)
{
	(void)alpha; (void)melangeur; (void)parametre;
	for (; h > 0; h--, s += ps, d += pd) copier(d, s, static_cast<size_t>(l * octets_cible));
}

POSEUR(pose_preset)
{
	(void)alpha; (void)melangeur; (void)parametre;
	logique(INVERSE, s, d, l, h, ps, pd);
}

POSEUR(pose_and)
{
	(void)alpha; (void)melangeur; (void)parametre;
	logique(ET, s, d, l, h, ps, pd);
}

POSEUR(pose_or)
{
	(void)alpha; (void)melangeur; (void)parametre;
	logique(OU, s, d, l, h, ps, pd);
}

POSEUR(pose_xor)
{
	(void)alpha; (void)melangeur; (void)parametre;
	logique(OU_EXCLUSIF, s, d, l, h, ps, pd);
}

POSEUR(pose_trans)
{
	(void)alpha; (void)melangeur; (void)parametre;
	if (octets_cible == 1 && a_mmx())
		mmx_transparent_8(s, d, l, h, ps, pd);
	else if (octets_cible == 2 && a_mmx())
		mmx_transparent_16(s, d, l, h, ps, pd);
	else if (octets_cible == 1)
		chaque<uint8_t>(s, d, l, h, ps, pd, [](uint32_t a, uint32_t b) { return a != 0 ? a : b; });
	else if (octets_cible == 2)
		chaque<uint16_t>(s, d, l, h, ps, pd, [](uint32_t a, uint32_t b) { return a != TRANSPARENT_16 ? a : b; });
	else if (a_mmx())
		mmx_transparent(s, d, l, h, ps, pd);
	else
		chaque<uint32_t>(s, d, l, h, ps, pd, [](uint32_t a, uint32_t b) { a &= 0xFFFFFF; return a != TRANSPARENT_32 ? a : b; });
}

// Transparence propre a chaque pixel ; simple copie en 8 et 16 bits
POSEUR(pose_alpha)
{
	if (octets_cible != 4)
		pose_pset(s, d, l, h, ps, pd, alpha, melangeur, parametre);
	else if (a_mmx())
		mmx_alpha(s, d, l, h, ps, pd);
	else
		chaque<uint32_t>(s, d, l, h, ps, pd, [](uint32_t a, uint32_t b) { return meler_32(a, b, a >> 24); });
}

// La meme transparence pour toute l'image
POSEUR(pose_blend)
{
	alpha &= 0xFF;
	if (alpha == 0) return;
	if (octets_cible == 1) {
		pose_trans(s, d, l, h, ps, pd, alpha, melangeur, parametre);
	} else if (octets_cible == 2) {
		const int a = (alpha + 7) >> 3;
		if (a_mmx()) { mmx_melange_16(s, d, l, h, ps, pd, a); return; }
		chaque<uint16_t>(s, d, l, h, ps, pd, [a](uint32_t c, uint32_t b) {
			return c == TRANSPARENT_16 ? b : canal_16(c, b, 0xF800, 11, a) | canal_16(c, b, 0x7E0, 5, a) | canal_16(c, b, 0x1F, 0, a);
		});
	} else if (a_mmx()) {
		mmx_melange(s, d, l, h, ps, pd, alpha + 1);
	} else {
		const uint32_t a = static_cast<uint32_t>(alpha) + 1;
		chaque<uint32_t>(s, d, l, h, ps, pd, [a](uint32_t c, uint32_t b) { return (c & 0xFFFFFF) == TRANSPARENT_32 ? b : meler_32(c, b, a); });
	}
}

POSEUR(pose_add)
{
	alpha &= 0xFF;
	if (octets_cible == 1) {
		pose_or(s, d, l, h, ps, pd, alpha, melangeur, parametre);
	} else if (octets_cible == 2) {
		const uint32_t a = static_cast<uint32_t>(alpha + 7) >> 3;
		if (a_mmx()) { mmx_ajout_16(s, d, l, h, ps, pd, static_cast<int>(a)); return; }
		chaque<uint16_t>(s, d, l, h, ps, pd, [a](uint32_t c, uint32_t b) {
			return c == TRANSPARENT_16 ? b : canal_16_ajout(c, b, 0xF800, 11, a) | canal_16_ajout(c, b, 0x7E0, 5, a) | canal_16_ajout(c, b, 0x1F, 0, a);
		});
	} else if (a_mmx()) {
		mmx_ajout(s, d, l, h, ps, pd, alpha);
	} else {
		const uint32_t a = static_cast<uint32_t>(alpha);
		chaque<uint32_t>(s, d, l, h, ps, pd, [a](uint32_t c, uint32_t b) {
			if ((c & 0xFFFFFF) == TRANSPARENT_32) return b;
			const uint32_t n = ((c & 0xFF00FF) * a >> 8 & 0xFF00FF) | ((c >> 8 & 0xFF00FF) * a & 0xFF00FF00);
			const uint32_t somme = (n & 0x7F7F7F7F) + (b & 0x7F7F7F7F), haut = (n ^ b) & 0x80808080;
			const uint32_t depasse = ((n & b) | (somme & (n | b))) & 0x80808080;	// retenue de chaque octet
			return (somme ^ haut) | ((depasse >> 7) * 0xFF);
		});
	}
}

// Une fonction du programme decide de chaque pixel
POSEUR(pose_custom)
{
	(void)alpha;
	if (octets_cible == 1)
		chaque<uint8_t>(s, d, l, h, ps, pd, [=](uint32_t a, uint32_t b) { return melangeur(a, b, parametre); });
	else if (octets_cible == 2)
		chaque<uint16_t>(s, d, l, h, ps, pd, [=](uint32_t a, uint32_t b) { return vers_565(melangeur(vers_888(a), vers_888(b), parametre)); });
	else
		chaque<uint32_t>(s, d, l, h, ps, pd, [=](uint32_t a, uint32_t b) { return melangeur(a, b, parametre); });
}
