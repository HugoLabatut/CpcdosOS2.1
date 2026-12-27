/*  Commandes CpcdosC+ (dossier CpcdosCP) : objets C++ au-dessus des types
    _CCP_CMD__ et _CCP_IUG__. */

#ifndef COMMANDE_H
#define COMMANDE_H

#include "noyau.h"
#include "valeurs.h"
#include "ccpck.h"

/*  Un type du noyau a plusieurs chaines, avec ses valeurs de depart ; ses
    chaines sont liberees a la fin. */
template <class T> struct Objet : T
{
	Objet()		{ memset(static_cast<void*>(this), 0, sizeof *this); valeurs_initiales(*this); }
	~Objet()	{ liberer(*this); }
	Objet(const Objet&) = delete;
	Objet& operator=(const Objet&) = delete;
};

using CommandeCCP = Objet<_CCP_CMD__>;
using EtatObjets = Objet<_CCP_IUG__>;

// Numero dans la table des commandes (CCP_CMD.cpp) de l'entree `index` de Liste_CMD_FR et Liste_CMD_EN
int numero_commande(int index);

// Avertit une seule fois par commande : la syntaxe francaise va disparaitre
void avertir_syntaxe_francaise(int index, const ChaineFB& sortie);

void journal_tentative(const _CCP_CMD__& c);

#endif
