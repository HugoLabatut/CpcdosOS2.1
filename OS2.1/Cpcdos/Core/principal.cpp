/*  Point d'entree de CPCLDR.EXE.

    A ce stade l'instance du noyau existe deja (Core/instance.cpp) et
    __CPCDOS_INIT_1 (Core/loader.cpp) fait tout le reste. */

#include "noyau.h"

// Lu par le demarrage de DJGPP : 16 Mo de pile
extern "C" unsigned _stklen;
unsigned _stklen = 16384u * 1024u;

int main(int nombre, char** arguments)
{
	noyau_demarrer(nombre, arguments);
	__CPCDOS_INIT_1(0);
	return 1;
}
