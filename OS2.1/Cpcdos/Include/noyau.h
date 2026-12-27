/*  Socle des modules du noyau ecrits en C++ (methode : OS2.1/Cpcdos/PORTAGE.md).

    - noyau() : l'instance du noyau. Ses types sont dans types.h ;
    - journal() : les messages, comme DEBUG() ;
    - erreur_avt() : le texte d'une erreur ou d'un avertissement ;
    - pauses de lecture du demarrage (SET CPCDOS_PAUSES=ON) ;
    - images, ecran, clavier et texte (dossier Ecran) ;
    - fichiers et machine (Core/noyau.cpp), ports serie (Core/serie.cpp). */

#ifndef NOYAU_H
#define NOYAU_H

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "chaine.h"
#include "types.h"
#include "cpinti_noyau.h"

extern __Noyau_Cpcdos_OSx__ instance_noyau;	// Core/instance.cpp
inline __Noyau_Cpcdos_OSx__& noyau()	{ return instance_noyau; }

inline _SYSTEME_Cpcdos_OSx__& systeme()	{ return instance_noyau.SYSTEME_INSTANCE; }
inline _SHELL_Cpcdos_OSx__&   ccp()	{ return instance_noyau.SHELLCCP_INSTANCE; }
inline _SCI_Cpcdos_OSx__&     sci()	{ return instance_noyau.SCI_INSTANCE; }

inline bool        en_francais()				{ return instance_noyau.Utilisateur_Langage == 0; }
inline const char* selon_langue(const char* fr, const char* en)	{ return en_francais() ? fr : en; }

bool   debogage();							// get_DBG_DEBUG() > 0
Chaine lire_variable(const char* nom, int niveau, double cle);		// CCP_Lire_Variable
void   entrer_section_critique();					// bloque le changement de thread
void   sortir_section_critique();

/*  Un type du noyau en variable locale : champs a zero, nom libere a la fin.
    Seulement pour les types dont Nom est la seule ChaineFB. */
template <class T> struct Local : T
{
	Local()			{ memset(static_cast<void*>(this), 0, sizeof *this); }
	explicit Local(const T& o)
	{
		memcpy(static_cast<void*>(this), static_cast<const void*>(&o), sizeof *this);
		memset(static_cast<void*>(&this->Nom), 0, sizeof this->Nom);
		this->Nom = o.Nom;
	}
	Local(const Local&) = delete;
	Local& operator=(const Local&) = delete;
	~Local()		{ this->Nom.vider(); }
};

// Le contenu d'un dossier, en variable locale (lister_Repertoire)
struct ListeFichiers : _FICHER_DOSSIER_
{
	ListeFichiers();
	~ListeFichiers();
	ListeFichiers(const ListeFichiers&) = delete;
	ListeFichiers& operator=(const ListeFichiers&) = delete;
};

// Une chaine en argument de thread : prendre_argument() rend la copie et la libere
void*  argument(const ChaineFB& c);
Chaine prendre_argument(void* p);

// ---------------------------------------------------------------- journal

// Couleurs, fins de ligne et signatures : champs de DEBUG_INSTANCE (types.h)
inline const _DEBUG_Cpcdos_OSx__& dbg()	{ return instance_noyau.DEBUG_INSTANCE; }

struct Journal
{
	int ecran, fichier_log, couleur, retour, fin, date, signature;
	const char* sortie;	// variable, fichier ou client a qui envoyer le texte
};

// Tous les reglages de DEBUG(). `texte` n'est pas modifie
void journal(const ChaineFB& texte, const Journal& j);

// Cas courant : message du noyau, a l'ecran, sans date ; `suite` : ne pas aller a la ligne
void journal(const ChaineFB& texte, int couleur, bool suite = false);
void journal(const char* texte, int couleur, bool suite = false);
inline void journal(const char* texte, const Journal& j)	{ journal(Chaine(texte), j); }

// Autres reglages courants : journal(t, couleur, DATE | OBLIGATOIRE, sortie);
enum ModeJournal
{
	SIMPLE = 0,
	SUITE = 1,		// ne pas aller a la ligne
	DATE = 2,		// avec la date et l'heure
	OBLIGATOIRE = 4		// SIGN_AFF : affiche meme si le debogage est coupe
};
constexpr ModeJournal operator|(ModeJournal a, ModeJournal b)	{ return static_cast<ModeJournal>(static_cast<int>(a) | static_cast<int>(b)); }
void journal(const ChaineFB& texte, int couleur, ModeJournal mode, const char* sortie = "");
void journal(const char* texte, int couleur, ModeJournal mode, const char* sortie = "");

// ---------------------------------------------------------------- erreurs

Chaine erreur_avt(const ChaineFB& code);	// ERRAVT("ERR_001", 0), dans ErrAvt.cpp

// ---------------------------------------------------------------- pauses

void pause_demarrage(uint32_t ms);	// rien sans CPCDOS_PAUSES=ON
void pause_multitache(uint32_t us);	// 10 ms sans CPCDOS_PAUSES=ON
void ceder(uint32_t us);		// doevents()
void dormir(int ms);			// Sleep : une touche l'interrompt

// ---------------------------------------------------------------- images et ecran

struct InfosImage
{
	int largeur, hauteur, octets_pixel, pas;	// pas : octets d'une ligne a la suivante
	uint8_t* pixels;
};

void*      image_creer(int largeur, int hauteur, uint32_t couleur, int bits = 0);	// 0 : comme l'ecran
void       image_detruire(void* image);
InfosImage image_infos(void* image);							// tout a 0 si invalide
void       image_convertir_ligne(const void* source, int bits_source, void* dest, int bits_dest, int largeur);

struct Zone { int x1, y1, x2, y2; };	// coins compris

// Put. Les images sans canal alpha (16 bits et moins) : POSE_ALPHA sans
// valeur y saute la couleur transparente
enum Pose { POSE_TRANS, POSE_PSET, POSE_PRESET, POSE_AND, POSE_OR, POSE_XOR, POSE_ALPHA, POSE_ADD };
constexpr int SANS_VALEUR = INT32_MIN;	// opacite de chaque pixel
void image_poser(void* dest, int x, int y, void* source, Pose pose, int valeur = SANS_VALEUR);	// dest NULL : l'ecran
void image_poser(void* dest, int x, int y, void* source, const Zone& morceau, Pose pose, int valeur = SANS_VALEUR);

// effets de Memoire_MAP.Dessiner_ecran()
enum { EFFET_PSET, EFFET_PRESET, EFFET_AND, EFFET_OR, EFFET_XOR, EFFET_TRANS, EFFET_ALPHA, EFFET_ALPHA_VALUE, EFFET_ADD, EFFET_ADD_VALUE, EFFET_SHADOW_EFFECT };

void image_capturer(void* source, const Zone& morceau, void* dest);			// Get ; source NULL : l'ecran
void ecrire_pixels(void* dest, int x, int y, const ChaineFB& ligne, uint32_t couleur);	// Draw String

enum Trace { LIGNE, CADRE, PLEIN };
void tracer(void* dest, const Zone& z, uint32_t couleur, Trace forme = LIGNE);		// Line : rien, B ou BF
inline Zone zone_de(int x, int y, int dx, int dy)	{ return Zone{ x, y, x + dx, y + dy }; }	// (x, y)-step(dx, dy) : dx + 1 pixels
void image_retailler(void* source, void* dest, int largeur, int hauteur);		// sans lissage

inline uint32_t rvb(int r, int v, int b)
{
	return 0xFF000000u | static_cast<uint32_t>(r & 255) << 16 | static_cast<uint32_t>(v & 255) << 8 | static_cast<uint32_t>(b & 255);
}
inline uint32_t rvba(int r, int v, int b, int a)	{ return (rvb(r, v, b) & 0xFFFFFFu) | static_cast<uint32_t>(a & 255) << 24; }

struct InfosEcran { int32_t largeur, hauteur, bits, octets_pixel, pas, frequence; Chaine pilote; };
struct Souris     { int32_t x, y, molette, boutons, bornee; };
struct EvenementEcran { int32_t type, a, b, c, d; };	// EVENT ; type : EV_..., a : code ou bouton, b : caractere
enum { EV_APPUI = 1, EV_RELACHE, EV_REPETE, EV_SOURIS, EV_BOUTON, EV_BOUTON_RELACHE, EV_DOUBLE_CLIC, EV_MOLETTE };

void       ecran_texte();					// Screen 0
void       ecran_mode(int mode);				// Screen
void       ecran_resolution(int largeur, int hauteur, int bits, int pages);	// ScreenRes
InfosEcran ecran_infos();					// ScreenInfo
int32_t    ecran_modes(int bits);				// ScreenList(bits) ; 0 : le suivant
void*      ecran_pixels();					// ScreenPtr
void       ecran_pages(int travail, int visible);		// ScreenSet
void       ecran_basculer(int source, int dest);		// Flip
void       ecran_verrouiller();					// ScreenLock
void       ecran_deverrouiller(int debut = -1, int fin = -1);	// ScreenUnlock
void       ecran_vue(const Zone& z);				// View Screen
void       ecran_vue();						// View : tout l'ecran
int32_t    souris_placer(int x, int y, int curseur);		// SetMouse ; 0 si c'est fait
bool       souris_lire(Souris& s);				// GetMouse ; false : hors de l'ecran
bool       ecran_evenement(EvenementEcran* e);			// ScreenEvent

// Bureau : ne copie que les lignes changees (CPinti/core/affichage.cpp)
extern "C" int  cpc_ecran_debut(int travail, int visible, int forcer, const void* curseur, int x, int y, const void* curseur_2, int x_2, int y_2);
extern "C" void cpc_ecran_fin(void);

// Souris vue par la fenetre d'un programme : 0 clic, 1 x, 2 y (Core/wrapper.cpp)
extern "C" int32_t cpc_mouse_state(int32_t param);

// ---------------------------------------------------------------- console

void   afficher(const ChaineFB& ligne, bool suite = false);	// Print ; suite : ne pas aller a la ligne
inline void afficher(const char* ligne, bool suite = false)	{ afficher(Chaine(ligne), suite); }
Chaine nombre_affiche(int32_t n);				// Print d'un nombre : une espace a la place du signe +
void   placer_curseur(int ligne, int colonne = 0);		// Locate ; 0 : ne change pas
void   curseur_visible(bool visible);
void   couleurs_texte(int encre, int fond);			// Color
int    couleurs_texte();					// encre | fond << 16
void   effacer_ecran(bool tout = false);				// Cls, ou Cls 0 : meme hors de bornes_texte()
void   bornes_texte(int haut, int bas);				// View Print ; 0, 0 : tout l'ecran
int    curseur_ligne();						// CsrLin
int    curseur_colonne();					// Pos
int    taille_console();					// Width : colonnes | lignes << 16
Chaine lire_clavier();						// Inkey : vide si aucune touche
bool   touche_enfoncee(int code);				// MultiKey

// Ports serie, ouverts par CMD_SYS ; fichier : 1 a 4, le numero du port
void   com_ecrire(int fichier, const ChaineFB& t, bool suite);
Chaine com_lire(int fichier);					// une touche, ou vide
bool   com_ouvrir(int fichier, const ChaineFB& reglages);	// "COM1:9600,N,8,1"
void   com_fermer(int fichier);

// ---------------------------------------------------------------- machine et fichiers

double   chrono();						// Timer
double   hasard();						// Rnd : de 0 a 1
Chaine   date_dos();						// Date : MM-JJ-AAAA

// Fonctions CPC.* de calcul, avec les instructions du 387 (Core/calcul.cpp)
double sinus(double x);
double cosinus(double x);
double tangente(double x);
double arc_sinus(double x);
double arc_cosinus(double x);
double arc_tangente(double x);
double arc_tangente(double y, double x);
double logarithme(double x);
double exponentielle(double x);
double signe(double x);						// -1, 0 ou 1
double partie_entiere(double x);				// Fix : vers zero
double partie_decimale(double x);
int      arrondi(double x);					// un reel dans un Integer : au plus proche, pair si a egalite
uint32_t arrondi_u(double x);					// dans un UInteger
uint32_t memoire_libre();					// Fre
uint8_t  port_lire(int port);
void     port_ecrire(int port, int octet);

void   noyau_demarrer(int nombre, char** arguments);		// appele par main()
Chaine repertoire_courant();					// CurDir
Chaine repertoire_programme();					// ExePath
Chaine ligne_commande(int numero);				// Command ; 0 : le programme
bool   fichier_existe(const char* nom);				// FileExists
uint32_t taille_fichier(const char* nom);			// FileLen ; 0 s'il n'existe pas

enum { ATTR_LECTURE = 1, ATTR_CACHE = 2, ATTR_SYSTEME = 4, ATTR_DOSSIER = 0x10, ATTR_ARCHIVE = 0x20, ATTR_NORMAL = ATTR_LECTURE | ATTR_ARCHIVE };
Chaine dossier_premier(const ChaineFB& filtre, int attributs, uint32_t& trouves);	// Dir(filtre, attributs) ; vide : rien
Chaine dossier_suivant(uint32_t& trouves);			// Dir()
bool   dossier_creer(const char* nom);				// MkDir : true si c'est fait
bool   dossier_supprimer(const char* nom);			// RmDir
bool   fichier_supprimer(const char* nom);			// Kill
void   fichier_ajouter(const char* nom, const ChaineFB& ligne);	// une ligne a la fin
void   commande_dos(const ChaineFB& ligne);			// Shell
[[noreturn]] void quitter();					// End

#endif
