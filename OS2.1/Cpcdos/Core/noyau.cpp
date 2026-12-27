//  Socle des modules du noyau : voir noyau.h

#undef __STRICT_ANSI__		// DJGPP cache sinon ses propres fonctions

#include <dir.h>
#include <dos.h>
#include <dpmi.h>
#include <pc.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "noyau.h"
#include "valeurs.h"
#include "pixels.h"
#include "../Ecran/ecran.h"

extern "C" int cpc_pauses_demarrage(void);

void journal(const ChaineFB& texte, const Journal& j)
{
	Chaine t(texte), sortie(j.sortie);	// DEBUG retire "A: ", "E: "... de son argument
	DEBUG(t, j.ecran, j.fichier_log, j.couleur, j.retour, j.fin, j.date, j.signature, sortie);
}

void journal(const ChaineFB& texte, int couleur, bool suite)
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(texte, Journal{ d.Ecran, d.NonLog, couleur, 0, suite ? d.NoCRLF : d.CRLF, d.SansDate, d.SIGN_CPCDOS, "" });
}

void journal(const ChaineFB& texte, int couleur, ModeJournal mode, const char* sortie)
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(texte, Journal{ d.Ecran, d.NonLog, couleur, 0, mode & SUITE ? d.NoCRLF : d.CRLF, mode & DATE ? d.AvecDate : d.SansDate,
		mode & OBLIGATOIRE ? d.SIGN_AFF : d.SIGN_CPCDOS, sortie });
}

void journal(const char* texte, int couleur, ModeJournal mode, const char* sortie)	{ journal(Chaine(texte), couleur, mode, sortie); }

void journal(const char* texte, int couleur, bool suite)	{ journal(Chaine(texte), couleur, suite); }

void* argument(const ChaineFB& c)
{
	void* p = calloc(1, sizeof(ChaineFB));
	if (p)
		*static_cast<ChaineFB*>(p) = c;
	return p;
}

Chaine prendre_argument(void* p)
{
	Chaine r;
	if (p)
	{
		ChaineFB* c = static_cast<ChaineFB*>(p);
		r = *c;
		c->vider();
		free(p);
	}
	return r;
}

bool debogage()	{ return systeme().get_DBG_DEBUG() > 0; }

Chaine lire_variable(const char* nom, int niveau, double cle)
{
	return ccp().CCP_Lire_Variable(nom, niveau, cle);
}

void entrer_section_critique()	{ cpinti::gestionnaire_tache::begin_SectionCritique(); }
void sortir_section_critique()	{ cpinti::gestionnaire_tache::end_SectionCritique(); }

void pause_demarrage(uint32_t ms)
{
	if (cpc_pauses_demarrage())
		cpinti::cpinti_doevents(ms * 1000);
}

void pause_multitache(uint32_t us)
{
	cpinti::cpinti_doevents(cpc_pauses_demarrage() ? us : 10000);
}

void ceder(uint32_t us)	{ cpinti::cpinti_doevents(us); }

// ---------------------------------------------------------------- images et ecran (Ecran/)

void* image_creer(int largeur, int hauteur, uint32_t couleur, int bits)
{
	return gfx_image_creer(largeur, hauteur, couleur, bits, 0);
}

void image_detruire(void* image)	{ gfx_image_detruire(image); }

InfosImage image_infos(void* image)
{
	int l = 0, h = 0, octets = 0, pas = 0, taille = 0;
	void* pixels = nullptr;
	if (gfx_image_infos(image, &l, &h, &octets, &pas, &pixels, &taille) != 0)
		return InfosImage{};
	return InfosImage{ l, h, octets, pas, static_cast<uint8_t*>(pixels) };
}

void image_convertir_ligne(const void* source, int bits_source, void* dest, int bits_dest, int largeur)
{
	gfx_image_convertir(static_cast<const uint8_t*>(source), bits_source, static_cast<uint8_t*>(dest), bits_dest, largeur, 1);
}

static void poser(void* dest, int x, int y, void* source, const Zone& z, Pose pose, int valeur)
{
	static const Poseur POSEURS[] = { pose_trans, pose_pset, pose_preset, pose_and, pose_or, pose_xor, pose_alpha, pose_add };
	const int BLEND = 9;
	int operation = pose;
	Poseur p = POSEURS[pose];
	if (pose == POSE_ALPHA && valeur != SANS_VALEUR)
	{
		operation = BLEND;
		p = pose_blend;
	}
	else if (pose == POSE_ALPHA)
	{
		// Sans canal alpha
		if (image_infos(source).octets_pixel != 4)
		{
			operation = POSE_TRANS;
			p = pose_trans;
		}
	}
	gfx_poser(dest, static_cast<float>(x), static_cast<float>(y), source, z.x1, z.y1, z.x2, z.y2, 0, operation,
		p, valeur == SANS_VALEUR ? 255 : valeur, nullptr, nullptr);
}

void image_poser(void* dest, int x, int y, void* source, Pose pose, int valeur)
{
	const int TOUTE = static_cast<int>(0xFFFF0000);
	poser(dest, x, y, source, Zone{ TOUTE, TOUTE, TOUTE, TOUTE }, pose, valeur);
}

void image_poser(void* dest, int x, int y, void* source, const Zone& morceau, Pose pose, int valeur)
{
	poser(dest, x, y, source, morceau, pose, valeur);
}

void image_capturer(void* source, const Zone& z, void* dest)
{
	gfx_capturer(source, static_cast<float>(z.x1), static_cast<float>(z.y1), static_cast<float>(z.x2), static_cast<float>(z.y2), dest, 0, nullptr);
}

void ecrire_pixels(void* dest, int x, int y, const ChaineFB& ligne, uint32_t couleur)
{
	gfx_ecrire(dest, static_cast<float>(x), static_cast<float>(y), ligne, couleur);
}

ListeFichiers::ListeFichiers()
{
	memset(static_cast<void*>(this), 0, sizeof *this);
	valeurs_initiales(*this);
}

ListeFichiers::~ListeFichiers()
{
	path.vider();
	for (ChaineFB& e : liste_Elements) e.vider();
}

void tracer(void* dest, const Zone& z, uint32_t couleur, Trace forme)
{
	gfx_tracer(dest, static_cast<float>(z.x1), static_cast<float>(z.y1), static_cast<float>(z.x2), static_cast<float>(z.y2),
		couleur, forme, 0xFFFF, 0);
}

void image_retailler(void* source, void* dest, int largeur, int hauteur)
{
	const InfosImage s = image_infos(source), d = image_infos(dest);
	if (s.pixels == nullptr || d.pixels == nullptr || s.octets_pixel != d.octets_pixel) return;
	px_image(d.pixels, d.pas, d.largeur, d.hauteur, s.pixels, s.pas, s.largeur, s.hauteur, largeur, hauteur, s.octets_pixel);
}

void ecran_texte()				{ gfx_mode(0, 8, 0, 0); }
void ecran_mode(int mode)			{ gfx_mode(mode, 8, 0, 0); }
void ecran_resolution(int largeur, int hauteur, int bits, int pages)	{ gfx_resolution(largeur, hauteur, bits, pages, 0); }

int32_t ecran_modes(int bits)			{ return gfx_modes(bits); }
void*   ecran_pixels()				{ return gfx_pixels(); }
void    ecran_pages(int travail, int visible)	{ gfx_pages(travail, visible); }
void    ecran_basculer(int source, int dest)	{ gfx_basculer(source, dest); }
void    ecran_verrouiller()			{ gfx_verrouiller(); }
void    ecran_deverrouiller(int debut, int fin)	{ gfx_deverrouiller(debut, fin); }
void    ecran_vue(const Zone& z)		{ gfx_vue(z.x1, z.y1, z.x2, z.y2, 0, 0, static_cast<int32_t>(0xC0000001)); }	// ni fond ni bordure, coordonnees de l'ecran

void ecran_vue()
{
	const int AUCUNE = static_cast<int>(0xFFFF8000);
	gfx_vue(AUCUNE, AUCUNE, AUCUNE, AUCUNE, 0, 0, 0);
}

int32_t souris_placer(int x, int y, int curseur)	{ return gfx_souris_placer(x, y, curseur, -1); }
bool souris_lire(Souris& s)			
{
	int x, y, molette, boutons, bornee;
	const bool lue = gfx_souris_lire(&x, &y, &molette, &boutons, &bornee) == FB_OK;
	s.x = x;
	s.y = y;
	s.molette = molette;
	s.boutons = boutons;
	s.bornee = bornee;
	return lue;
}

bool ecran_evenement(EvenementEcran* e)		
{
	static_assert(sizeof(EvenementEcran) == sizeof(Evenement), "memes evenements");
	return gfx_evenement(reinterpret_cast<Evenement*>(e)) != 0;
}

// ---------------------------------------------------------------- machine et fichiers

double chrono()
{
	struct timeval t;
	gettimeofday(&t, nullptr);
	return (static_cast<double>(t.tv_sec) * 1e6 + static_cast<double>(t.tv_usec)) * 1e-6;
}

// Mersenne Twister, la suite recommence a chaque demarrage
double hasard()
{
	const int N = 624, M = 397;
	static uint32_t etat[N];
	static int rang = -1;
	if (rang < 0)
	{
		for (int i = 1; i < N; i++)
			etat[i] = etat[i - 1] * 1664525u + 1013904223u;
		rang = N;
	}
	if (rang == N)
	{
		for (int i = 0; i < N; i++)
		{
			const uint32_t v = (etat[i] & 0x80000000u) | (etat[(i + 1) % N] & 0x7FFFFFFFu);
			etat[i] = etat[(i + M) % N] ^ v >> 1 ^ ((v & 1) ? 0x9908B0DFu : 0);
		}
		rang = 0;
	}
	uint32_t v = etat[rang++];
	v ^= v >> 11;
	v ^= v << 7 & 0x9D2C5680u;
	v ^= v << 15 & 0xEFC60000u;
	v ^= v >> 18;
	return v / 4294967296.0;
}

uint32_t memoire_libre()
{
	__dpmi_free_mem_info m;
	if (__dpmi_get_free_memory_information(&m) != 0)
		return 0;
	return static_cast<uint32_t>(m.total_number_of_free_pages) << 12;
}

uint8_t  port_lire(int port)		{ return inportb(static_cast<unsigned short>(port)); }
void     port_ecrire(int port, int octet)	{ outportb(static_cast<unsigned short>(port), static_cast<unsigned char>(octet)); }

int arrondi(double x)
{
	int32_t n;
	asm("fistpl %0" : "=m"(n) : "t"(x) : "st");	// arrondi du processeur
	return static_cast<int>(n);
}

uint32_t arrondi_u(double x)
{
	int64_t n;
	asm("fistpll %0" : "=m"(n) : "t"(x) : "st");
	return static_cast<uint32_t>(n);
}

// ---- chemins : separes par '\\', lettre du lecteur en majuscule

static void chemin_dos(char* c)
{
	for (char* p = c; *p; p++)
		if (*p == '/')
			*p = '\\';
	if (c[0] >= 'a' && c[0] <= 'z' && c[1] == ':')
		c[0] = static_cast<char>(c[0] - 32);
}

Chaine repertoire_courant()
{
	char c[FILENAME_MAX];
	if (!getcwd(c, sizeof c))
		return Chaine();
	chemin_dos(c);
	return c;
}

static int nombre_arguments;
static char** arguments;
static Chaine depart;		// dossier courant au demarrage

void noyau_demarrer(int nombre, char** liste)
{
	nombre_arguments = nombre;
	arguments = liste;
	depart = repertoire_courant();
}

Chaine ligne_commande(int numero)
{
	return numero >= 0 && numero < nombre_arguments ? Chaine(arguments[numero]) : Chaine();
}

Chaine repertoire_programme()
{
	char c[FILENAME_MAX];
	strncpy(c, ligne_commande(0).texte(), sizeof c - 1);
	c[sizeof c - 1] = 0;
	chemin_dos(c);
	char* fin = strrchr(c, '\\');
	if (!fin)
		return depart;
	*(fin == c || fin[-1] == ':' ? fin + 1 : fin) = 0;	// "C:\\" a la racine
	return c[0] == '\\' || c[1] == ':' ? Chaine(c) : texte(depart, "\\", c);
}

bool fichier_existe(const char* nom)
{
	FILE* f = fopen(nom, "rb");
	if (f)
		fclose(f);
	return f != nullptr;
}

uint32_t taille_fichier(const char* nom)
{
	FILE* f = fopen(nom, "rb");
	if (!f)
		return 0;
	fseek(f, 0, SEEK_END);
	const long n = ftell(f);
	fclose(f);
	return static_cast<uint32_t>(n);
}

static struct ffblk recherche;
static int recherche_attributs;

// Le premier resultat dont tous les attributs sont demandes
static Chaine dossier_filtrer(int fin, uint32_t& trouves)
{
	for (; !fin; fin = findnext(&recherche))
		if (!(~recherche_attributs & recherche.ff_attrib))
		{
			trouves = static_cast<uint8_t>(recherche.ff_attrib);
			return recherche.ff_name;
		}
	trouves = 0;
	return Chaine();
}

Chaine dossier_premier(const ChaineFB& filtre, int attributs, uint32_t& trouves)
{
	recherche_attributs = attributs | ~0xFF;
	if (!(attributs & ATTR_DOSSIER))
		recherche_attributs |= ATTR_ARCHIVE;
	return dossier_filtrer(findfirst(filtre.texte(), &recherche, FA_RDONLY | FA_HIDDEN | FA_SYSTEM | FA_DIREC | FA_ARCH), trouves);
}

Chaine dossier_suivant(uint32_t& trouves)	{ return dossier_filtrer(findnext(&recherche), trouves); }

bool dossier_creer(const char* nom)		{ return mkdir(nom, 0777) == 0; }
bool dossier_supprimer(const char* nom)	{ return rmdir(nom) == 0; }
bool fichier_supprimer(const char* nom)	{ return remove(nom) == 0; }

void fichier_ajouter(const char* nom, const ChaineFB& ligne)
{
	FILE* f = fopen(nom, "ab");
	if (!f)
		return;
	fwrite(ligne.texte(), 1, static_cast<size_t>(ligne.longueur()), f);
	fwrite("\r\n", 1, 2, f);
	fclose(f);
}

void commande_dos(const ChaineFB& ligne)
{
	::system(ligne.texte());
}

void quitter()	{ exit(0); }

Chaine date_dos()
{
	const time_t t = time(nullptr);
	const struct tm* d = localtime(&t);
	char r[32];
	snprintf(r, sizeof r, "%02d-%02d-%04d", d->tm_mon + 1, d->tm_mday, d->tm_year + 1900);
	return r;
}
