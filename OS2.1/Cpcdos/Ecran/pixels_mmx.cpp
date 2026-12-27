/*  Copies, remplissages et modes de recopie de Put avec MMX, 8 octets a la fois.

    En 32 bits, quand la largeur est impaire, le premier pixel est calcule a
    part, avec la formule sans MMX : resultats identiques a ceux de gfxlib.  */

#pragma GCC target("mmx")
#pragma GCC diagnostic ignored "-Wpsabi"	// rien ne passe de registre MMX a un autre fichier

#include <mmintrin.h>

#include "ecran.h"

namespace {

inline __m64 lire(const uint8_t* p)		{ return *reinterpret_cast<const __m64*>(p); }
inline void  ecrire(uint8_t* p, __m64 v)	{ *reinterpret_cast<__m64*>(p) = v; }
inline uint32_t lire_1(const uint8_t* p)	{ return *reinterpret_cast<const uint32_t*>(p); }
inline void  ecrire_1(uint8_t* p, uint32_t v)	{ *reinterpret_cast<uint32_t*>(p) = v; }

inline uint32_t meler(uint32_t s, uint32_t d, uint32_t a)
{
	const uint32_t rb = d & 0xFF00FF, va = d & 0xFF00FF00;
	const uint32_t r = ((((s & 0xFF00FF) - rb) * a >> 8) + rb) & 0xFF00FF;
	return r | (((((s & 0xFF00FF00) - va) >> 8) * a + va) & 0xFF00FF00);
}

// 8 octets a la fois ; la fin de chaque ligne passe par un tampon
template <typename F>
inline void par_huit(const uint8_t* s, uint8_t* d, int octets, int h, int ps, int pd, F f)
{
	const int fin = octets & ~7, reste = octets & 7;
	for (; h > 0; h--, s += ps, d += pd) {
		for (int x = 0; x < fin; x += 8) ecrire(d + x, f(lire(s + x), lire(d + x)));
		if (reste != 0) {
			uint8_t a[8] __attribute__((aligned(8))) = {}, b[8] __attribute__((aligned(8))) = {};
			for (int i = 0; i < reste; i++) { a[i] = s[fin + i]; b[i] = d[fin + i]; }
			ecrire(b, f(lire(a), lire(b)));
			for (int i = 0; i < reste; i++) d[fin + i] = b[i];
		}
	}
	_mm_empty();
}

inline __m64 choisir(__m64 masque, __m64 oui, __m64 non)
{
	return _mm_or_si64(_mm_and_si64(masque, oui), _mm_andnot_si64(masque, non));
}

// a * t / 32 + b, limite a max
inline __m64 ajouter(__m64 a, __m64 b, __m64 max, __m64 t)
{
	const __m64 somme = _mm_add_pi16(_mm_srli_pi16(_mm_mullo_pi16(a, t), 5), b);
	return _mm_sub_pi16(somme, _mm_subs_pu16(somme, max));
}

inline __m64 meme(int v)	{ return _mm_set1_pi16(static_cast<short>(v)); }

} // namespace

void mmx_copier(uint8_t* d, const uint8_t* s, size_t octets)
{
	for (; (reinterpret_cast<uintptr_t>(d) & 7) != 0 && octets != 0; octets--) *d++ = *s++;
	for (; octets >= 32; octets -= 32, s += 32, d += 32) {
		const __m64 a = lire(s), b = lire(s + 8), c = lire(s + 16), e = lire(s + 24);
		ecrire(d, a);
		ecrire(d + 8, b);
		ecrire(d + 16, c);
		ecrire(d + 24, e);
	}
	for (; octets >= 8; octets -= 8, s += 8, d += 8) ecrire(d, lire(s));
	_mm_empty();
	for (; octets != 0; octets--) *d++ = *s++;
}

// motif : 4 octets repetes depuis d
void mmx_remplir(uint8_t* d, uint32_t motif, size_t octets)
{
	for (; (reinterpret_cast<uintptr_t>(d) & 7) != 0; octets--) {
		*d++ = static_cast<uint8_t>(motif);
		motif = motif >> 8 | motif << 24;
	}
	const __m64 v = _mm_set1_pi32(static_cast<int>(motif));
	for (; octets >= 32; octets -= 32, d += 32) {
		ecrire(d, v);
		ecrire(d + 8, v);
		ecrire(d + 16, v);
		ecrire(d + 24, v);
	}
	for (; octets >= 8; octets -= 8, d += 8) ecrire(d, v);
	_mm_empty();
	for (; octets != 0; octets--, motif = motif >> 8 | motif << 24) *d++ = static_cast<uint8_t>(motif);
}

void mmx_logique(int operation, const uint8_t* s, uint8_t* d, int octets, int h, int ps, int pd)
{
	const __m64 uns = _mm_set1_pi32(-1);
	switch (operation) {
	case INVERSE: par_huit(s, d, octets, h, ps, pd, [=](__m64 a, __m64)  { return _mm_xor_si64(a, uns); }); break;
	case ET:      par_huit(s, d, octets, h, ps, pd, [](__m64 a, __m64 b) { return _mm_and_si64(a, b); }); break;
	case OU:      par_huit(s, d, octets, h, ps, pd, [](__m64 a, __m64 b) { return _mm_or_si64(a, b); }); break;
	default:      par_huit(s, d, octets, h, ps, pd, [](__m64 a, __m64 b) { return _mm_xor_si64(a, b); }); break;
	}
}

void mmx_transparent_8(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd)
{
	const __m64 zero = _mm_setzero_si64();
	par_huit(s, d, l, h, ps, pd, [=](__m64 a, __m64 b) { return choisir(_mm_cmpeq_pi8(a, zero), b, a); });
}

void mmx_transparent_16(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd)
{
	const __m64 vide = meme(0xF81F);
	par_huit(s, d, l * 2, h, ps, pd, [=](__m64 a, __m64 b) { return choisir(_mm_cmpeq_pi16(a, vide), b, a); });
}

// alpha de 0 a 32
void mmx_melange_16(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha)
{
	const __m64 vide = meme(0xF81F), t = meme(alpha), m5 = meme(31), m6 = meme(63);
	par_huit(s, d, l * 2, h, ps, pd, [=](__m64 a, __m64 b) {
		const __m64 dr = _mm_srli_pi16(b, 11), dv = _mm_and_si64(_mm_srli_pi16(b, 5), m6), db = _mm_and_si64(b, m5);
		__m64 r = _mm_srai_pi16(_mm_mullo_pi16(_mm_sub_pi16(_mm_srli_pi16(a, 11), dr), t), 5);
		__m64 v = _mm_srai_pi16(_mm_mullo_pi16(_mm_sub_pi16(_mm_and_si64(_mm_srli_pi16(a, 5), m6), dv), t), 5);
		__m64 c = _mm_srai_pi16(_mm_mullo_pi16(_mm_sub_pi16(_mm_and_si64(a, m5), db), t), 5);
		r = _mm_slli_pi16(_mm_add_pi16(r, dr), 11);
		v = _mm_slli_pi16(_mm_add_pi16(v, dv), 5);
		c = _mm_add_pi16(c, db);
		return choisir(_mm_cmpeq_pi16(a, vide), b, _mm_or_si64(_mm_or_si64(r, v), c));
	});
}

void mmx_ajout_16(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha)
{
	const __m64 vide = meme(0xF81F), t = meme(alpha), m5 = meme(31), m6 = meme(63);
	par_huit(s, d, l * 2, h, ps, pd, [=](__m64 a, __m64 b) {
		const __m64 r = ajouter(_mm_srli_pi16(a, 11), _mm_srli_pi16(b, 11), m5, t);
		const __m64 v = ajouter(_mm_and_si64(_mm_srli_pi16(a, 5), m6), _mm_and_si64(_mm_srli_pi16(b, 5), m6), m6, t);
		const __m64 c = ajouter(_mm_and_si64(a, m5), _mm_and_si64(b, m5), m5, t);
		return choisir(_mm_cmpeq_pi16(a, vide), b, _mm_or_si64(_mm_or_si64(_mm_slli_pi16(r, 11), _mm_slli_pi16(v, 5)), c));
	});
}

void mmx_alpha(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd)
{
	const __m64 rb = _mm_set1_pi32(0xFF00FF);
	const int octets = l * 4;
	for (; h > 0; h--, s += ps, d += pd) {
		int x = 0;
		if ((l & 1) != 0) {
			const uint32_t c = lire_1(s);
			ecrire_1(d, meler(c, lire_1(d), c >> 24));
			x = 4;
		}
		for (; x < octets; x += 8) {
			const __m64 a = lire(s + x), b = lire(d + x);
			__m64 t = _mm_srli_pi32(a, 24);
			t = _mm_or_si64(t, _mm_slli_pi32(t, 16));
			const __m64 b1 = _mm_and_si64(b, rb), b2 = _mm_srli_pi16(b, 8);
			__m64 r1 = _mm_mullo_pi16(_mm_sub_pi16(_mm_and_si64(a, rb), b1), t);
			__m64 r2 = _mm_mullo_pi16(_mm_sub_pi16(_mm_srli_pi16(a, 8), b2), t);
			r1 = _mm_and_si64(_mm_add_pi16(_mm_srai_pi16(r1, 8), b1), rb);
			r2 = _mm_slli_pi16(_mm_add_pi16(_mm_srai_pi16(r2, 8), b2), 8);
			ecrire(d + x, _mm_or_si64(r1, r2));
		}
	}
	_mm_empty();
}

void mmx_melange(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha)
{
	const __m64 rb = _mm_set1_pi32(0xFF00FF), va = _mm_slli_pi16(rb, 8);
	const __m64 rvb = _mm_set1_pi32(0xFFFFFF), t = _mm_set1_pi16(static_cast<short>(alpha));
	const int octets = l * 4;
	for (; h > 0; h--, s += ps, d += pd) {
		int x = 0;
		if ((l & 1) != 0) {
			const uint32_t c = lire_1(s);
			if ((c & 0xFFFFFF) != 0xFF00FF) ecrire_1(d, meler(c, lire_1(d), static_cast<uint32_t>(alpha)));
			x = 4;
		}
		for (; x < octets; x += 8) {
			const __m64 b = lire(d + x);
			__m64 a = lire(s + x);
			const __m64 vide = _mm_cmpeq_pi32(_mm_and_si64(a, rvb), rb);
			a = _mm_or_si64(_mm_and_si64(vide, b), _mm_andnot_si64(vide, a));
			const __m64 b1 = _mm_and_si64(b, rb), b2 = _mm_srli_pi16(b, 8);
			const __m64 r1 = _mm_srli_pi16(_mm_mullo_pi16(_mm_sub_pi16(_mm_and_si64(a, rb), b1), t), 8);
			const __m64 r2 = _mm_and_si64(_mm_mullo_pi16(_mm_sub_pi16(_mm_srli_pi16(a, 8), b2), t), va);
			ecrire(d + x, _mm_or_si64(_mm_and_si64(_mm_add_pi8(r1, b), rb), _mm_and_si64(_mm_add_pi8(r2, b), va)));
		}
	}
	_mm_empty();
}

void mmx_ajout(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd, int alpha)
{
	const __m64 magenta = _mm_set1_pi32(0xFF00FF), rvb = _mm_set1_pi32(0xFFFFFF);
	const __m64 zero = _mm_setzero_si64(), t = _mm_set1_pi16(static_cast<short>(alpha));
	const int octets = l * 4;
	for (; h > 0; h--, s += ps, d += pd) {
		int x = 0;
		if ((l & 1) != 0) {
			const __m64 a = _mm_cvtsi32_si64(static_cast<int>(lire_1(s)));
			const __m64 vide = _mm_cmpeq_pi32(_mm_and_si64(a, rvb), magenta);
			const __m64 n = _mm_srli_pi16(_mm_mullo_pi16(_mm_unpacklo_pi8(a, zero), t), 8);
			const __m64 b = _mm_cvtsi32_si64(static_cast<int>(lire_1(d)));
			ecrire_1(d, static_cast<uint32_t>(_mm_cvtsi64_si32(_mm_adds_pu8(b, _mm_andnot_si64(vide, _mm_packs_pu16(n, n))))));
			x = 4;
		}
		for (; x < octets; x += 8) {
			const __m64 a = lire(s + x);
			const __m64 vide = _mm_cmpeq_pi32(_mm_and_si64(a, rvb), magenta);
			const __m64 n1 = _mm_srli_pi16(_mm_mullo_pi16(_mm_unpacklo_pi8(a, zero), t), 8);
			const __m64 n2 = _mm_srli_pi16(_mm_mullo_pi16(_mm_unpackhi_pi8(a, zero), t), 8);
			ecrire(d + x, _mm_adds_pu8(lire(d + x), _mm_andnot_si64(vide, _mm_packs_pu16(n1, n2))));
		}
	}
	_mm_empty();
}

void mmx_transparent(const uint8_t* s, uint8_t* d, int l, int h, int ps, int pd)
{
	const __m64 magenta = _mm_set1_pi32(0xFF00FF), rvb = _mm_set1_pi32(0xFFFFFF);
	const int octets = l * 4;
	for (; h > 0; h--, s += ps, d += pd) {
		int x = 0;
		if ((l & 1) != 0) {
			const uint32_t c = lire_1(s) & 0xFFFFFF;
			if (c != 0xFF00FF) ecrire_1(d, c);
			x = 4;
		}
		for (; x < octets; x += 8) {
			const __m64 a = _mm_and_si64(lire(s + x), rvb), vide = _mm_cmpeq_pi32(a, magenta);
			ecrire(d + x, _mm_or_si64(_mm_and_si64(vide, lire(d + x)), _mm_andnot_si64(vide, a)));
		}
	}
	_mm_empty();
}
