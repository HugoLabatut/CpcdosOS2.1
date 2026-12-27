/*  Interruptions materielles : horloge (0), clavier (1), ports serie (3 et 4).

    Un gestionnaire est une fonction C++ ordinaire, avec sa propre pile et le
    387 sauvegarde. Elle et ses donnees doivent etre verrouillees en memoire
    (verrouiller_code, verrouiller_donnees) et ne rien appeler de la
    bibliotheque C.  */

#ifndef INTERRUPTIONS_H
#define INTERRUPTIONS_H

#include <stdlib.h>
#include <stdint.h>

// Rend 0 pour laisser la main au gestionnaire precedent, sinon l'interruption est finie
typedef int (*Gestionnaire)(unsigned irq);

bool irq_installer(int irq, Gestionnaire g);	// 0 a 7
void irq_retirer(int irq);			// le gestionnaire precedent reprend

// Peuvent s'emboiter ; sans effet pendant une interruption
void interruptions_couper();
void interruptions_retablir();

void verrouiller_code(const void* debut, size_t taille);	// utilisable pendant une interruption
void verrouiller_donnees(const void* debut, size_t taille);
void deverrouiller(const void* debut, size_t taille);

// Toujours integres, donc verrouilles avec la fonction qui les utilise
inline __attribute__((always_inline)) uint8_t port_entree(int port)
{
	uint8_t v;
	asm volatile("inb %w1, %b0" : "=a"(v) : "Nd"(static_cast<uint16_t>(port)));
	return v;
}

inline __attribute__((always_inline)) void port_sortie(int port, int octet)
{
	asm volatile("outb %b0, %w1" : : "a"(static_cast<uint8_t>(octet)), "Nd"(static_cast<uint16_t>(port)));
}

#endif
