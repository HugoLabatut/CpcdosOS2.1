/*  L'instance du noyau : sa memoire, ses valeurs de depart et les messages du
    demarrage et de l'arret.

    Elle ne contient que des zeros au lancement. Les autres valeurs de depart
    viennent de valeurs_initiales() (Include/valeurs.h). */

#include "noyau.h"
#include "valeurs.h"
#include "../Ecran/ecran.h"

alignas(16) __Noyau_Cpcdos_OSx__ instance_noyau;

// Variables communes a tout le noyau
ChaineFB ZERO_FILL, LA_DATE, L_HEURE;
ChaineFB _REPERTOIRE_DU_NOYAU_, _REPERTOIRE_ET_NOYAU;
uint32_t _Memoire_Libre_Depart, _Memoire_actuel, _Memoire__krnl_occupe, _Memoire_UTIL_Pourcent, _Memoire_LIBRE_Pourcent;
uint8_t  CX_APM_MODE;

namespace {

// Le module Debug n'a pas encore ses reglages : tout est donne ici
void message(const ChaineFB& t, int couleur)
{
	journal(t, Journal{ 1, 1, couleur, 0, 0, 1, 0, "" });
}

template <class T> void creation(const char* nom, const T& o, const char* fin = " octets")
{
	message(texte(" * Instanciation ", nom, " --> Allocation offset:0x", adresse(&o),
		" Taille:", static_cast<int32_t>(sizeof o), fin), 2);
}

template <class T> void destruction(const char* nom, const T& o)
{
	message(texte(" * De-instanciation ", nom, " --> Desallocation offset:0x", adresse(&o)), 6);
}

// Avant les autres constructeurs
__attribute__((constructor(101))) void depart()
{
	console_preparer();
	_Memoire_Libre_Depart = memoire_libre();
	message(Chaine(" * Preparation du demarrage des modules du noyau"), 15);
	afficher("");

	LA_DATE = "28/03/95";
	L_HEURE = "17:23:16";
}

__attribute__((constructor)) void creer_instance()
{
	__Noyau_Cpcdos_OSx__& n = instance_noyau;
	valeurs_initiales(n);

	creation("du debogeur noyau", n.DEBUG_INSTANCE);
	creation("des Types", n.TYPES_INSTANCE, " octets ");
	creation("du module console", n.CONSOLE_INSTANCE);
	creation("du module UTF-8", n.SCI_INSTANCE.UTF8_INSTANCE);
	creation("du SCI", n.SCI_INSTANCE);
	creation("des fonctions systeme", n.SYSTEME_INSTANCE);
	creation("du noyau Cpcdos", n);
}

__attribute__((destructor)) void detruire_instance()
{
	__Noyau_Cpcdos_OSx__& n = instance_noyau;
	destruction("du noyau Cpcdos", n);
	destruction("des fonctions systeme", n.SYSTEME_INSTANCE);

	// Eteindre ou relancer la machine
	if (CX_APM_MODE > 0)
		n.SYSTEME_INSTANCE.InterfaceAPM.signal_systeme(CX_APM_MODE);

	destruction("du SCI", n.SCI_INSTANCE);
	destruction("du module UTF-8", n.SCI_INSTANCE.UTF8_INSTANCE);
	destruction("du module console", n.CONSOLE_INSTANCE);
	destruction("des Types", n.TYPES_INSTANCE);
	destruction("du debogeur noyau", n.DEBUG_INSTANCE);
}

void fin()
{
	message(Chaine(" * Dechargement des modules du noyau... [OK]"), 6);
}

// Priorite 65535, que gcc confondrait avec l'absence de priorite
__attribute__((section(".dtors.00000"), used)) void (*const appel_fin)() = fin;

} // namespace
