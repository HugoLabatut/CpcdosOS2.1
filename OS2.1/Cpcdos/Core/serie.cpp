/*  Ports serie COM1 a COM4 : com_ouvrir, com_ecrire, com_lire, com_fermer.

    La reception se fait par interruption, dans un tampon ; l'emission attend
    que la carte soit prete. Le numero du fichier est celui du port.  */

#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI

#include <go32.h>
#include <stdlib.h>
#include <sys/farptr.h>
#include <time.h>

#include "noyau.h"
#include "../Ecran/interruptions.h"

namespace {

// Registres d'un UART 8250 a 16550
enum { DONNEES = 0, DIVISEUR = 0, AUTORISER = 1, FILE_FIFO = 2, FORMAT = 3, MODEM = 4, ETAT = 5, ETAT_MODEM = 6, LIBRE = 7 };
enum { RECU = 1, EMISSION_PRETE = 0x20 };
const int MASQUE_IRQ = 0x21;

const unsigned PLACES = 4096;		// puissance de 2

struct Port {
	int base, irq;
	volatile unsigned entree, sortie;
	uint8_t tampon[PLACES];
};
Port* ports[5];				// 1 a 4 ; NULL : ferme
Port memoire[5];

int recevoir_octets(unsigned irq)
{
	for (int i = 1; i <= 4; i++) {
		Port* p = ports[i];
		if (p == nullptr || p->irq != static_cast<int>(irq)) continue;
		for (int n = 0; n < 64 && (port_entree(p->base + ETAT) & RECU) != 0; n++) {
			const uint8_t c = port_entree(p->base + DONNEES);
			if (p->entree - p->sortie < PLACES) {
				p->tampon[p->entree % PLACES] = c;
				p->entree = p->entree + 1;
			}
		}
		port_entree(p->base + FILE_FIFO);	// l'interruption est vue
		port_entree(p->base + ETAT_MODEM);
	}
	return 1;
}

Port* port_ouvert(int numero)	{ return numero >= 1 && numero <= 4 ? ports[numero] : nullptr; }

// `texte` a partir de la virgule numero `rang`
const char* champ(const char* t, int rang)
{
	for (; rang > 0 && *t != 0; t++)
		if (*t == ',') rang--;
	return t;
}

void tout_fermer()
{
	for (int i = 1; i <= 4; i++) com_fermer(i);
}

} // namespace

// "COM1:9600,N,8,1" : vitesse, parite (N E O M S), bits de donnees et d'arret
bool com_ouvrir(int fichier, const ChaineFB& reglages)
{
	static const int BASES[] = { 0, 0x3F8, 0x2F8, 0x3E8, 0x2E8 };
	static bool prepare;
	if (fichier < 1 || fichier > 4 || ports[fichier] != nullptr) return false;

	const int debut = reglages.cherche(":");
	if (debut == 0) return false;
	const char* r = reglages.texte() + debut;
	const long vitesse = atol(r);
	const char parite = static_cast<char>(*champ(r, 1) & ~32);
	const int bits = atoi(champ(r, 2));
	const char* arret = champ(r, 3);
	if (vitesse < 2 || vitesse > 115200 || (bits != 0 && (bits < 5 || bits > 8))) return false;

	int base = _farpeekw(_dos_ds, static_cast<unsigned long>(0x400 + (fichier - 1) * 2));	// table du BIOS
	if (base == 0) base = BASES[fichier];
	port_sortie(base + LIBRE, 0x5A);	// y a-t-il une carte ?
	const bool present = port_entree(base + LIBRE) == 0x5A || (port_entree(base + AUTORISER) & 0xF0) == 0;
	if (!present) return false;

	Port& p = memoire[fichier];
	p.base = base;
	p.irq = (fichier & 1) != 0 ? 4 : 3;
	p.entree = p.sortie = 0;
	if (!prepare) {
		prepare = true;
		verrouiller_donnees(ports, sizeof ports);
		verrouiller_donnees(memoire, sizeof memoire);
		verrouiller_code(reinterpret_cast<const void*>(recevoir_octets), 1024);
		atexit(tout_fermer);
	}

	int format = (bits != 0 ? bits : 8) - 5;
	if (atoi(arret) == 2 || atof(arret) == 1.5) format |= 4;
	format |= parite == 'O' ? 0x08 : parite == 'E' ? 0x18 : parite == 'M' ? 0x28 : parite == 'S' ? 0x38 : 0;
	const int diviseur = static_cast<int>(115200 / vitesse);

	if (!irq_installer(p.irq, recevoir_octets)) return false;
	interruptions_couper();
	port_sortie(base + AUTORISER, 0);
	port_sortie(base + FORMAT, 0x80);
	port_sortie(base + DIVISEUR, diviseur & 0xFF);
	port_sortie(base + DIVISEUR + 1, diviseur >> 8);
	port_sortie(base + FORMAT, format);
	port_sortie(base + FILE_FIFO, 0x87);	// 16550 : prevenir tous les 8 octets, ou apres un silence
	port_sortie(base + MODEM, 0x0B);	// DTR, RTS, interruptions
	for (int i = 0; i < 16 && (port_entree(base + ETAT) & RECU) != 0; i++) port_entree(base + DONNEES);
	port_entree(base + ETAT_MODEM);
	ports[fichier] = &p;
	port_sortie(MASQUE_IRQ, port_entree(MASQUE_IRQ) & ~(1 << p.irq));
	port_sortie(base + AUTORISER, 1);
	interruptions_retablir();
	return true;
}

void com_fermer(int fichier)
{
	Port* p = port_ouvert(fichier);
	if (p == nullptr) return;
	interruptions_couper();
	port_sortie(p->base + AUTORISER, 0);
	port_sortie(p->base + MODEM, 0);
	ports[fichier] = nullptr;
	bool encore = false;
	for (int i = 1; i <= 4; i++) encore = encore || (ports[i] != nullptr && ports[i]->irq == p->irq);
	if (!encore) {
		port_sortie(MASQUE_IRQ, port_entree(MASQUE_IRQ) | 1 << p->irq);
		irq_retirer(p->irq);
	}
	interruptions_retablir();
}

void com_ecrire(int fichier, const ChaineFB& t, bool suite)
{
	const Port* p = port_ouvert(fichier);
	if (p == nullptr) return;
	const Chaine l = suite ? Chaine(t) : t + "\r\n";
	for (int i = 0; i < l.longueur(); i++) {
		const uclock_t debut = uclock();
		while ((port_entree(p->base + ETAT) & EMISSION_PRETE) == 0)
			if (uclock() - debut > UCLOCKS_PER_SEC) return;	// rien au bout du fil
		port_sortie(p->base + DONNEES, l.donnees[i]);
	}
}

// Une touche a la fois, comme lire_clavier() ; vide si rien n'est arrive
Chaine com_lire(int fichier)
{
	Port* p = port_ouvert(fichier);
	if (p == nullptr || p->entree == p->sortie) return Chaine();
	const char c = static_cast<char>(p->tampon[p->sortie % PLACES]);
	p->sortie = p->sortie + 1;
	return Chaine(&c, 1);
}
