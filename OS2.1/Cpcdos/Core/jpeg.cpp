/*  Decodeur JPEG "baseline".

    Version C++ du decodeur de bitm_dec.bas, lui-meme traduit de stb_image par
    D.J. Peters. Memes pixels que l'original, au bit pres. Un fichier abime qui
    arretait le noyau (indice hors d'un tableau) donne maintenant une erreur. */

#include <stdlib.h>
#include <string.h>

#include "jpeg.h"
#include "noyau.h"
#include "pixels.h"

namespace {

const int BITS_RAPIDES = 9;
const uint8_t AUCUN_MARQUEUR = 0xFF;

struct Huffman
{
	uint8_t  rapide[1 << BITS_RAPIDES];	// code court -> symbole, 255 : code plus long
	uint16_t code[256];
	uint8_t  valeurs[256];
	uint8_t  taille[257];
	uint32_t code_max[18];
	int      ecart[17];
};

struct Composante
{
	int id, h, v;		// h, v : echantillonnage, 1 a 4
	int quantif, dc, ac;	// numeros de ses tables
	int dc_precedent;
	int x, y;		// taille utile
	int l2, h2;		// taille decodee, multiple de 8
	uint8_t* pixels;
	uint8_t* ligne;		// une ligne a la largeur de l'image
};

struct Jpeg
{
	const uint8_t *lecture, *fin;
	int largeur, hauteur, nb_composantes;

	uint8_t  quantif[4][64];
	Huffman  dc[4], ac[4];
	Composante composantes[4];

	uint8_t  marqueur;
	uint32_t bits;		// bits lus d'avance, le prochain est le plus haut
	int      nb_bits;
	bool     fini;		// marqueur rencontre : plus de bits a lire

	int h_max, v_max, blocs_x, blocs_y;
	int balayage_n, ordre[4];
	int intervalle, reste;	// marqueurs de reprise
};

const uint8_t ZIGZAG[79] = {
	 0,  1,  8, 16,  9,  2,  3, 10, 17, 24, 32, 25, 18, 11,  4,  5,
	12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,  6,  7, 14, 21, 28,
	35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
	58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
	// un fichier abime peut depasser 63
	63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63
};

// Message d'erreur ; renvoie toujours false. `toujours` : meme sans le mode debug
bool erreur(const Chaine& texte, bool toujours = false)
{
	if (toujours || debogage())
	{
		const _DEBUG_Cpcdos_OSx__& d = dbg();
		Chaine sortie(noyau().SYSTEME_INSTANCE.RetourVAR_PNG);
		journal("[SYSTEME] " + texte, Journal{ d.Ecran, d.NonLog, d.Couleur_ERREUR, 0, d.CRLF, d.AvecDate, d.SIGN_CPCDOS, sortie.texte() });
	}
	return false;
}

bool erreur(const char* fr, const char* en, bool toujours = false)	{ return erreur(Chaine(selon_langue(fr, en)), toujours); }

bool memoire_insuffisante()	{ return erreur("Memoire insuffisante", "Out of memory"); }

// ---------------------------------------------------------------- lecture

int lire8(Jpeg& j)	{ return j.lecture < j.fin ? *j.lecture++ : 0; }

int lire16(Jpeg& j)
{
	int haut = lire8(j);
	return (haut << 8) + lire8(j);
}

void sauter(Jpeg& j, int n)
{
	int reste = static_cast<int>(j.fin - j.lecture);
	j.lecture += n < reste ? n : reste;
}

uint8_t lire_marqueur(Jpeg& j)
{
	int m = j.marqueur;
	if (m != AUCUN_MARQUEUR)
	{
		j.marqueur = AUCUN_MARQUEUR;
		return static_cast<uint8_t>(m);
	}
	m = lire8(j);
	if (m != 0xFF)
		return AUCUN_MARQUEUR;
	while (m == 0xFF)
		m = lire8(j);
	return static_cast<uint8_t>(m);
}

// ---------------------------------------------------------------- Huffman

bool construire(Huffman& t, const int* nombres)
{
	int n = 0;
	for (int i = 0; i < 16; i++)
		for (int k = 0; k < nombres[i]; k++)
		{
			if (n == 256)
				return erreur("Mauvaise taille du code", "Bad code length");
			t.taille[n++] = static_cast<uint8_t>(i + 1);
		}
	t.taille[n] = 0;

	uint32_t code = 0;
	int k = 0;
	for (int bits = 1; bits <= 16; bits++)
	{
		t.ecart[bits] = k - static_cast<int>(code);
		if (t.taille[k] == bits)
		{
			while (t.taille[k] == bits)
				t.code[k++] = static_cast<uint16_t>(code++);
			if (code - 1 >= (1u << bits))
				return erreur("Mauvaise taille du code", "Bad code length");
		}
		t.code_max[bits] = code << (16 - bits);
		code <<= 1;
	}
	t.code_max[17] = 0xFFFFFFFFu;

	memset(t.rapide, 255, sizeof t.rapide);
	for (int i = 0; i < n; i++)
		if (t.taille[i] <= BITS_RAPIDES)
		{
			int libres = BITS_RAPIDES - t.taille[i];
			memset(t.rapide + (t.code[i] << libres), i, static_cast<size_t>(1) << libres);
		}
	return true;
}

void remplir(Jpeg& j)
{
	do
	{
		int b = j.fini ? 0 : lire8(j);
		if (b == 0xFF)
		{
			int c = lire8(j);
			if (c != 0)
			{
				j.marqueur = static_cast<uint8_t>(c);
				j.fini = true;
				return;
			}
		}
		j.bits = (j.bits << 8) | static_cast<uint32_t>(b);
		j.nb_bits += 8;
	}
	while (j.nb_bits <= 24);
}

inline uint32_t masque(int n)	{ return (1u << n) - 1; }

// Decalage comme le processeur : sur un fichier abime, n peut etre negatif
inline uint32_t droite(uint32_t v, int n)	{ return v >> (n & 31); }

// Prochain symbole, ou -1
inline int symbole(Jpeg& j, const Huffman& t)
{
	if (j.nb_bits < 16)
		remplir(j);

	int k = t.rapide[droite(j.bits, j.nb_bits - BITS_RAPIDES) & masque(BITS_RAPIDES)];
	if (k < 255)
	{
		if (t.taille[k] > j.nb_bits)
		{
			erreur("Erreur de decodage, code bits -> Taille hauteur mauvais", "Decodage error, bit code -> Bad height size");
			return -1;
		}
		j.nb_bits -= t.taille[k];
		return t.valeurs[k];
	}

	uint32_t c = (j.nb_bits < 16 ? j.bits << ((16 - j.nb_bits) & 31) : j.bits >> (j.nb_bits - 16)) & 0xFFFF;
	k = BITS_RAPIDES + 1;
	while (c >= t.code_max[k])
		k++;
	if (k == 17)
	{
		j.nb_bits -= 16;
		erreur("Erreur de decodage, code non trouve", "Decodage error, code not found");
		return -1;
	}
	if (k > j.nb_bits)
	{
		erreur("Erreur de decodage, code bits mauvais", "Decodage error, bad bit code");
		return -1;
	}
	j.nb_bits -= k;
	int i = static_cast<int>(droite(j.bits, j.nb_bits) & masque(k)) + t.ecart[k];
	if (i < 0 || i > 255)
	{
		erreur("Erreur de decodage, code non trouve", "Decodage error, code not found");
		return -1;
	}
	return t.valeurs[i];
}

// n bits (1 a 16), avec le signe
inline int recevoir(Jpeg& j, int n)
{
	if (j.nb_bits < n)
		remplir(j);
	j.nb_bits -= n;
	int k = static_cast<int>(droite(j.bits, j.nb_bits) & masque(n));
	return k < (1 << (n - 1)) ? k + 1 - (1 << n) : k;
}

bool lire_bloc(Jpeg& j, int16_t* bloc, Composante& c)
{
	int t = symbole(j, j.dc[c.dc]);
	if (t < 0 || t > 16)
		return erreur("Bloc de decodage huffman mauvais, JPG corrompu", "Bad huffman table, JPG corrompu");

	memset(bloc, 0, 64 * sizeof *bloc);
	c.dc_precedent += t ? recevoir(j, t) : 0;
	bloc[0] = static_cast<int16_t>(c.dc_precedent);

	const Huffman& ac = j.ac[c.ac];
	int k = 1;
	do
	{
		int rs = symbole(j, ac);
		if (rs < 0)
			return erreur("Bloc de decodage huffman mauvais, JPG corrompu", "Bad huffman table, JPG corrompu");
		int n = rs & 15, zeros = rs >> 4;
		if (n == 0)
		{
			if (rs != 0xF0)
				break;
			k += 16;
		}
		else
		{
			k += zeros;
			bloc[ZIGZAG[k]] = static_cast<int16_t>(recevoir(j, n));
			k++;
		}
	}
	while (k < 64);
	return true;
}

// ---------------------------------------------------------------- transformee inverse

inline uint8_t borner(int x)
{
	x += 128;
	return static_cast<uint8_t>(x < 0 ? 0 : x > 255 ? 255 : x);
}

// Virgule fixe, 12 bits ; arrondi vers le bas comme Int() de FreeBASIC
constexpr int fixe(double x)
{
	double v = x * 4096 + 0.5;
	int i = static_cast<int>(v);
	return v < i ? i - 1 : i;
}

struct Idct { int x0, x1, x2, x3, t0, t1, t2, t3; };

inline Idct idct_1d(int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7)
{
	int p1 = (s2 + s6) * fixe(0.541196100);
	int t2 = p1 + s6 * fixe(-1.847759065);
	int t3 = p1 + s2 * fixe(0.765366865);
	int t0 = (s0 + s4) * 4096;
	int t1 = (s0 - s4) * 4096;

	Idct r;
	r.x0 = t0 + t3;
	r.x3 = t0 - t3;
	r.x1 = t1 + t2;
	r.x2 = t1 - t2;

	int p3 = s7 + s3, p4 = s5 + s1, p2 = s5 + s3;
	p1 = s7 + s1;
	int p5 = (p3 + p4) * fixe(1.175875602);
	p1 = p5 + p1 * fixe(-0.899976223);
	p2 = p5 + p2 * fixe(-2.562915447);
	p3 *= fixe(-1.961570560);
	p4 *= fixe(-0.390180644);
	r.t3 = s1 * fixe(1.501321110) + p1 + p4;
	r.t2 = s3 * fixe(3.072711026) + p2 + p3;
	r.t1 = s5 * fixe(2.053119869) + p2 + p4;
	r.t0 = s7 * fixe(0.298631336) + p1 + p3;
	return r;
}

void transformer(uint8_t* sortie, int pas, const int16_t* d, const uint8_t* q)
{
	int valeurs[64];
	int* v = valeurs;
	for (int i = 0; i < 8; i++, d++, q++, v++)
	{
		if (!(d[8] | d[16] | d[24] | d[32] | d[40] | d[48] | d[56]))
		{
			v[0] = v[8] = v[16] = v[24] = v[32] = v[40] = v[48] = v[56] = d[0] * q[0] * 4;
			continue;
		}
		Idct r = idct_1d(d[0] * q[0], d[8] * q[8], d[16] * q[16], d[24] * q[24],
			d[32] * q[32], d[40] * q[40], d[48] * q[48], d[56] * q[56]);
		r.x0 += 512;
		r.x1 += 512;
		r.x2 += 512;
		r.x3 += 512;
		v[0]  = (r.x0 + r.t3) >> 10;
		v[56] = (r.x0 - r.t3) >> 10;
		v[8]  = (r.x1 + r.t2) >> 10;
		v[48] = (r.x1 - r.t2) >> 10;
		v[16] = (r.x2 + r.t1) >> 10;
		v[40] = (r.x2 - r.t1) >> 10;
		v[24] = (r.x3 + r.t0) >> 10;
		v[32] = (r.x3 - r.t0) >> 10;
	}

	v = valeurs;
	for (int i = 0; i < 8; i++, v += 8, sortie += pas)
	{
		Idct r = idct_1d(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]);
		r.x0 += 65536;
		r.x1 += 65536;
		r.x2 += 65536;
		r.x3 += 65536;
		sortie[0] = borner((r.x0 + r.t3) >> 17);
		sortie[7] = borner((r.x0 - r.t3) >> 17);
		sortie[1] = borner((r.x1 + r.t2) >> 17);
		sortie[6] = borner((r.x1 - r.t2) >> 17);
		sortie[2] = borner((r.x2 + r.t1) >> 17);
		sortie[5] = borner((r.x2 - r.t1) >> 17);
		sortie[3] = borner((r.x3 + r.t0) >> 17);
		sortie[4] = borner((r.x3 - r.t0) >> 17);
	}
}

// ---------------------------------------------------------------- donnees de l'image

void reprendre(Jpeg& j)
{
	j.nb_bits = 0;
	j.bits = 0;
	j.fini = false;
	for (Composante& c : j.composantes)
		c.dc_precedent = 0;
	j.marqueur = AUCUN_MARQUEUR;
	j.reste = j.intervalle ? j.intervalle : 0x7FFFFFFF;
}

bool decoder_bloc(Jpeg& j, Composante& c, int bloc_x, int bloc_y)
{
	int16_t bloc[64];
	if (!lire_bloc(j, bloc, c))
		return false;
	transformer(c.pixels + c.l2 * bloc_y * 8 + bloc_x * 8, c.l2, bloc, j.quantif[c.quantif]);
	return true;
}

// Apres chaque bloc : faux s'il fallait un marqueur de reprise et qu'il manque
bool continuer(Jpeg& j)
{
	if (--j.reste > 0)
		return true;
	if (j.nb_bits < 24)
		remplir(j);
	if (j.marqueur < 0xD0 || j.marqueur > 0xD7)
		return false;
	reprendre(j);
	return true;
}

bool lire_image(Jpeg& j)
{
	reprendre(j);
	if (j.balayage_n == 1)
	{
		Composante& c = j.composantes[j.ordre[0]];
		int blocs_x = (c.x + 7) >> 3, blocs_y = (c.y + 7) >> 3;
		for (int y = 0; y < blocs_y; y++)
			for (int x = 0; x < blocs_x; x++)
			{
				if (!decoder_bloc(j, c, x, y))
					return false;
				if (!continuer(j))
					return true;
			}
		return true;
	}

	for (int y = 0; y < j.blocs_y; y++)
		for (int x = 0; x < j.blocs_x; x++)
		{
			for (int k = 0; k < j.balayage_n; k++)
			{
				Composante& c = j.composantes[j.ordre[k]];
				for (int v = 0; v < c.v; v++)
					for (int h = 0; h < c.h; h++)
						if (!decoder_bloc(j, c, x * c.h + h, y * c.v + v))
							return false;
			}
			if (!continuer(j))
				return true;
		}
	return true;
}

// ---------------------------------------------------------------- entetes

bool lire_quantification(Jpeg& j)
{
	int l = lire16(j) - 2;
	while (l > 0)
	{
		int q = lire8(j);
		if (q >> 4)
			return erreur("Mauvais type DQT ", "Bad DQT type");
		if ((q & 15) > 3)
			return erreur("Table DQT corrompu", "Corrupt DQT table");
		for (int i = 0; i < 64; i++)
			j.quantif[q & 15][ZIGZAG[i]] = static_cast<uint8_t>(lire8(j));
		l -= 65;
	}
	return l == 0;
}

bool lire_huffman(Jpeg& j)
{
	int l = lire16(j) - 2;
	while (l > 0)
	{
		int q = lire8(j), classe = q >> 4, numero = q & 15;
		if (classe > 1 || numero > 3)
			return erreur("Entete DHT corrompu", "Corrupt DHT header");
		int nombres[16], somme = 0;
		for (int& n : nombres)
			somme += n = lire8(j);
		l -= 17;

		Huffman& t = classe ? j.ac[numero] : j.dc[numero];
		if (!construire(t, nombres))
			return false;
		for (int i = 0; i < somme; i++)
			t.valeurs[i] = static_cast<uint8_t>(lire8(j));
		l -= somme;
	}
	return l == 0;
}

bool lire_segment(Jpeg& j, int marqueur)
{
	switch (marqueur)
	{
		case AUCUN_MARQUEUR:
			return erreur("Marker attentu", "Expected marker");
		case 0xC2:
			return erreur("Format JPG (progressive) non supporte", "format not supported (progressive)");
		case 0xDD:
			if (lire16(j) != 4)
				return erreur("Mauvaise taille du DRI ", "Bad DRI length");
			j.intervalle = lire16(j);
			return true;
		case 0xDB:
			return lire_quantification(j);
		case 0xC4:
			return lire_huffman(j);
		default:
			if ((marqueur >= 0xE0 && marqueur <= 0xEF) || marqueur == 0xFE)
			{
				int l = lire16(j) - 2;
				sauter(j, l);
				return true;
			}
			return false;
	}
}

bool lire_balayage(Jpeg& j)
{
	int l = lire16(j);
	j.balayage_n = lire8(j);
	if (j.balayage_n < 1 || j.balayage_n > 4 || j.balayage_n > j.nb_composantes)
		return erreur("Mauvais nombre de composantes, JPG corrumpu", "Bas SOS component count, corrupt JPG");
	if (l != 6 + 2 * j.balayage_n)
		return erreur("Mauvaise taille SOS, JPG corrompu", "Bad SOS length, corrupt SOS", true);

	for (int i = 0; i < j.balayage_n; i++)
	{
		int id = lire8(j), q = lire8(j), n = 0;
		while (n < j.nb_composantes && j.composantes[n].id != id)
			n++;
		if (n == j.nb_composantes)
			return false;
		j.composantes[n].dc = q >> 4;
		if (q >> 4 > 3)
			return erreur("Mauvais SOS, JPG corrompu", "Bad SOS, corrupt SOS", true);
		j.composantes[n].ac = q & 15;
		if ((q & 15) > 3)
			return erreur("Mauvais AC, JPG corrompu", "Bad AC, corrupt SOS", true);
		j.ordre[i] = n;
	}
	if (lire8(j) != 0)
		return erreur("Mauvais SOS, JPG corrompu", "Bad SOS, corrupt SOS", true);
	lire8(j);	// 63, parfois 0
	if (lire8(j) != 0)
		return erreur("Mauvais SOS, JPG corrompu", "Bad SOS, corrupt SOS");
	return true;
}

bool lire_dimensions(Jpeg& j)
{
	int l = lire16(j);
	if (l < 11)
		return erreur("Mauvaise taille SOF, JPG corrrompu", "bad SOF length, corrupt JPG");
	if (lire8(j) != 8)
		return erreur("Format 8 bits non supporte", "8 bits format non supported");
	j.hauteur = lire16(j);
	if (!j.hauteur)
		return erreur("Format non supporte", "No supported format");
	j.largeur = lire16(j);
	if (!j.largeur)
		return erreur("Entete corrompu", "Header width corrupted");
	int n = lire8(j);
	if (n != 3 && n != 1)
		return erreur("Mauvais nombre de composants, JPG corrompu", "Bad component count, corrupt JPG");
	j.nb_composantes = n;
	if (l != 8 + 3 * n)
		return erreur("Mauvaise taille SOF ", "Bad SOF length");

	j.h_max = j.v_max = 1;
	for (int i = 0; i < n; i++)
	{
		Composante& c = j.composantes[i];
		c.id = lire8(j);
		if (c.id != i + 1 && c.id != i)		// de 1 a 3 ; de 0 a 2 pour certains logiciels
			return erreur("Composant ID, JPG corrompu", "bad component ID, corrupt JPG");
		int q = lire8(j);
		c.h = q >> 4;
		if (c.h == 0 || c.h > 4)
			return erreur("Height corrompu", "Height corrupted");
		c.v = q & 15;
		if (c.v == 0 || c.v > 4)
			return erreur("Bad V", "Bad V");
		c.quantif = lire8(j);
		if (c.quantif > 3)
			return erreur("Bad QT", "Bat QT");
		if (c.h > j.h_max) j.h_max = c.h;
		if (c.v > j.v_max) j.v_max = c.v;
	}
	if ((1 << 30) / j.largeur / n < j.hauteur)
		return erreur("Image trop grand pour etre decodee", "Image to large to decode");

	j.blocs_x = (j.largeur + j.h_max * 8 - 1) / (j.h_max * 8);
	j.blocs_y = (j.hauteur + j.v_max * 8 - 1) / (j.v_max * 8);
	for (int i = 0; i < n; i++)
	{
		Composante& c = j.composantes[i];
		c.x = (j.largeur * c.h + j.h_max - 1) / j.h_max;
		c.y = (j.hauteur * c.v + j.v_max - 1) / j.v_max;
		c.l2 = j.blocs_x * c.h * 8;
		c.h2 = j.blocs_y * c.v * 8;
		// A zero pour les fichiers abimes, ou des blocs manquent.
		// + largeur : avec un rapport comme 4:3, convertir() lit apres la derniere ligne
		c.pixels = static_cast<uint8_t*>(calloc(static_cast<size_t>(c.l2) * static_cast<size_t>(c.h2) + static_cast<size_t>(j.largeur), 1));
		if (!c.pixels)
			return memoire_insuffisante();
	}
	return true;
}

// Les deux premiers octets de tout fichier JPEG
bool lire_debut(Jpeg& j)
{
	int m = lire_marqueur(j);
	if (m == 0xD8)
		return true;
	erreur(selon_langue("SOI corrompu marker:", "Corrupt SOI marker:") + Chaine::hexa(static_cast<uint32_t>(m), 2));
	return erreur("Type d'image inconnu ou corrompu.", "Unknow image type or corrupted ");
}

bool decoder(Jpeg& j)
{
	int m = lire_marqueur(j);
	while (m != 0xC0 && m != 0xC1)
	{
		if (!lire_segment(j, m))
			return false;
		m = lire_marqueur(j);
		while (m == AUCUN_MARQUEUR)
		{
			if (j.lecture >= j.fin)
				return erreur("Marker SOF manquant", "Missing SOF marker");
			m = lire_marqueur(j);
		}
	}
	if (!lire_dimensions(j))
		return false;

	while ((m = lire_marqueur(j)) != 0xD9)
		if (m == 0xDA ? !lire_balayage(j) || !lire_image(j) : !lire_segment(j, m))
			return false;
	return true;
}

// ---------------------------------------------------------------- agrandissement des couleurs

typedef const uint8_t* (*Agrandir)(uint8_t* s, const uint8_t* pres, const uint8_t* loin, int l, int facteur);

const uint8_t* agrandir_1(uint8_t*, const uint8_t* pres, const uint8_t*, int, int)	{ return pres; }

const uint8_t* agrandir_v2(uint8_t* s, const uint8_t* pres, const uint8_t* loin, int l, int)
{
	for (int i = 0; i < l; i++)
		s[i] = static_cast<uint8_t>((3 * pres[i] + loin[i] + 2) >> 2);
	return s;
}

const uint8_t* agrandir_h2(uint8_t* s, const uint8_t* e, const uint8_t*, int l, int)
{
	if (l == 1)
	{
		s[0] = s[1] = e[0];
		return s;
	}
	s[0] = e[0];
	s[1] = static_cast<uint8_t>((e[0] * 3 + e[1] + 2) >> 2);
	int i = 1;
	for (; i < l - 1; i++)
	{
		int n = 3 * e[i] + 2;
		s[i * 2] = static_cast<uint8_t>((n + e[i - 1]) >> 2);
		s[i * 2 + 1] = static_cast<uint8_t>((n + e[i + 1]) >> 2);
	}
	s[i * 2] = static_cast<uint8_t>((e[l - 2] * 3 + e[l - 1] + 2) >> 2);
	s[i * 2 + 1] = e[l - 1];
	return s;
}

const uint8_t* agrandir_hv2(uint8_t* s, const uint8_t* pres, const uint8_t* loin, int l, int)
{
	int t1 = 3 * pres[0] + loin[0];
	s[0] = static_cast<uint8_t>((t1 + 2) >> 2);
	for (int i = 1; i < l; i++)
	{
		int t0 = t1;
		t1 = 3 * pres[i] + loin[i];
		s[i * 2 - 1] = static_cast<uint8_t>((3 * t0 + t1 + 8) >> 4);
		s[i * 2] = static_cast<uint8_t>((3 * t1 + t0 + 8) >> 4);
	}
	s[l * 2 - 1] = static_cast<uint8_t>((t1 + 2) >> 2);
	return s;
}

const uint8_t* agrandir_n(uint8_t* s, const uint8_t* pres, const uint8_t*, int l, int facteur)
{
	for (int i = 0; i < l; i++)
		for (int k = 0; k < facteur; k++)
			s[i * facteur + k] = pres[i];
	return s;
}

// a / b en FreeBASIC, range dans un entier : au plus proche, au pair en cas d'egalite.
// stb_image arrondit vers le bas ; garde pour avoir les memes pixels au bord droit
int diviser(int a, int b)
{
	int q = a / b, r = 2 * (a % b);
	return r > b || (r == b && (q & 1)) ? q + 1 : q;
}

struct Agrandissement
{
	Agrandir fonction;
	const uint8_t *ligne0, *ligne1;
	int h, v, largeur, pas_y, y;
};

uint8_t* convertir(Jpeg& j)
{
	Agrandissement a[3];
	for (int k = 0; k < j.nb_composantes; k++)
	{
		Composante& c = j.composantes[k];
		Agrandissement& r = a[k];
		// le decodeur ecrit jusqu'a facteur - 1 octets apres la fin
		c.ligne = static_cast<uint8_t*>(calloc(static_cast<size_t>(j.largeur) + 8, 1));
		if (!c.ligne)
		{
			memoire_insuffisante();
			return nullptr;
		}
		r.h = diviser(j.h_max, c.h);
		r.v = diviser(j.v_max, c.v);
		r.pas_y = r.v >> 1;
		r.largeur = diviser(j.largeur + r.h - 1, r.h);
		r.y = 0;
		r.ligne0 = r.ligne1 = c.pixels;
		r.fonction = r.h == 1 && r.v == 1 ? agrandir_1 : r.h == 1 && r.v == 2 ? agrandir_v2
			: r.h == 2 && r.v == 1 ? agrandir_h2 : r.h == 2 && r.v == 2 ? agrandir_hv2 : agrandir_n;
	}

	uint8_t* image = static_cast<uint8_t*>(malloc(static_cast<size_t>(3 * j.largeur) * static_cast<size_t>(j.hauteur) + 1));
	if (!image)
	{
		memoire_insuffisante();
		return nullptr;
	}

	uint8_t* sortie = image;
	for (int y = 0; y < j.hauteur; y++, sortie += 3 * j.largeur)
	{
		const uint8_t* lignes[3];
		for (int k = 0; k < j.nb_composantes; k++)
		{
			Composante& c = j.composantes[k];
			Agrandissement& r = a[k];
			bool bas = r.pas_y >= r.v >> 1;
			lignes[k] = r.fonction(c.ligne, bas ? r.ligne1 : r.ligne0, bas ? r.ligne0 : r.ligne1, r.largeur, r.h);
			if (++r.pas_y >= r.v)
			{
				r.pas_y = 0;
				r.ligne0 = r.ligne1;
				if (++r.y < c.y)
					r.ligne1 += c.l2;
			}
		}
		if (j.nb_composantes == 3)
			px_ycc(sortie, lignes[0], lignes[1], lignes[2], j.largeur, 3);
		else
			for (int x = 0; x < j.largeur; x++)
				sortie[x * 3] = sortie[x * 3 + 1] = sortie[x * 3 + 2] = lignes[0][x];
	}
	return image;
}

} // namespace

uint8_t* jpeg_decoder(const uint8_t* donnees, int taille, int& largeur, int& hauteur)
{
	Jpeg* j = static_cast<Jpeg*>(calloc(1, sizeof(Jpeg)));
	if (!j)
	{
		memoire_insuffisante();
		return nullptr;
	}
	j->lecture = donnees;
	j->fin = donnees + taille;
	j->marqueur = AUCUN_MARQUEUR;

	uint8_t* image = nullptr;
	if (lire_debut(*j))
	{
		if (decoder(*j))
			image = convertir(*j);
		erreur("Nettoyage", "Cleaning");
	}
	if (image)
	{
		largeur = j->largeur;
		hauteur = j->hauteur;
	}
	for (Composante& c : j->composantes)
	{
		free(c.pixels);
		free(c.ligne);
	}
	free(j);
	return image;
}
