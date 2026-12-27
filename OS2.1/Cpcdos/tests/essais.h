/*  Outils des programmes de test DOS (make pixels-test, make socle-test).
    Leur resultat, RESULTAT.TXT, est lu par tools/dosrun.py.  */

#ifndef ESSAIS_H
#define ESSAIS_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE* rapport;
static int essais, erreurs;

// Toujours la meme suite
static uint32_t graine = 20261227;
static uint32_t hasard()
{
	graine ^= graine << 13;
	graine ^= graine >> 17;
	graine ^= graine << 5;
	return graine;
}

static int entier(int mini, int maxi)	{ return mini + static_cast<int>(hasard() % static_cast<uint32_t>(maxi - mini + 1)); }

inline void remplir(void* p, int octets)
{
	unsigned char* o = static_cast<unsigned char*>(p);
	while (octets-- > 0) *o++ = static_cast<unsigned char>(hasard() >> 11);
}

static bool verifier(bool juste, const char* quoi, int a = 0, int b = 0)
{
	essais++;
	if (!juste && ++erreurs < 30) fprintf(rapport, "ERREUR %s (%d, %d)\n", quoi, a, b);
	return juste;
}

// Somme FNV-1a de tous les resultats d'une famille d'essais
struct Somme
{
	const char* nom;
	uint32_t attendue, valeur;

	void ajouter(const void* p, int octets)
	{
		const unsigned char* o = static_cast<const unsigned char*>(p);
		while (octets-- > 0) valeur = (valeur ^ *o++) * 16777619u;
	}
	void verifier_somme()
	{
		essais++;
		if (valeur == attendue) return;
		erreurs++;
		fprintf(rapport, "ERREUR somme %-12s 0x%08X au lieu de 0x%08X\n", nom, static_cast<unsigned>(valeur), static_cast<unsigned>(attendue));
	}
};

static int terminer()
{
	fprintf(rapport, "%d verifications, %d erreur(s)\nFIN\n", essais, erreurs);
	fclose(rapport);
	return erreurs != 0;
}

#endif
