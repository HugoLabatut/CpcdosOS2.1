/*  Gestion de l'energie par le BIOS (Advanced Power Management, INT 15h) :
    presence au demarrage, veille, arret et redemarrage du PC.

    Version C++ de bios_apm.bas (Sebastien FAVIER), memes messages et memes
    choix : _CPU_idle recoit aussi l'etat 0Ch, _BIOS_power_management est vrai
    des qu'un des bits 0, 2 ou 3 l'est. */

#include "noyau.h"

namespace {

struct Reponse
{
	bool     erreur;	// retenue du BIOS, code dans AH
	uint16_t ax, bx, cx;
};

Reponse int15(uint16_t ax, uint16_t bx, uint16_t cx)
{
	Reponse r;
	uint32_t a = ax, b = bx, c = cx;
	uint8_t retenue;
	asm volatile("int $0x15\n\tsetc %3" : "+a"(a), "+b"(b), "+c"(c), "=qm"(retenue) : : "edx", "cc", "memory");
	r.erreur = retenue != 0;
	r.ax = static_cast<uint16_t>(a);
	r.bx = static_cast<uint16_t>(b);
	r.cx = static_cast<uint16_t>(c);
	return r;
}

void message(const Chaine& texte, int couleur, bool suite = false)
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(texte, Journal{ d.Ecran, d.NonLog, couleur, 0, suite ? d.NoCRLF : d.CRLF, d.SansDate, d.SIGN_AFF, "" });
}

// "[SYSTEM._interface_APM_(0x01)] texte", mais 0x08 en anglais
void message_signal(const Chaine& texte, int couleur)
{
	message(selon_langue("[SYSTEM._interface_APM_(0x01)] ", "[SYSTEM._interface_APM_(0x08)] ") + texte, couleur);
}

void message_erreur(uint8_t code)
{
	message(selon_langue("[SYSTEM._interface_APM_] APM v1.0+ ERREUR [0x", "[SYSTEM._interface_APM_] APM v1.0+ ERROR [0x")
		+ Chaine::nombre(static_cast<int32_t>(code)) + "]", dbg().Couleur_ERREUR);
}

// Note une capacite annoncee par le BIOS et l'affiche
struct Capacite
{
	int masque;
	bool _interface_APM_::* champ;
	int32_t _DEBUG_Cpcdos_OSx__::* couleur_oui;
	int32_t _DEBUG_Cpcdos_OSx__::* couleur_non;
	const char *oui_fr, *oui_en, *non_fr, *non_en;
	bool ralentit;
};

typedef _interface_APM_ A;
typedef _DEBUG_Cpcdos_OSx__ D;

const Capacite CAPACITES[] = {
	{ 1, &A::_interface_PM_16, &D::Couleur_VALIDATION, &D::Couleur_AVERTISSEMENT,
		"(0x01)] Interface mode protege 16 bits supporte", "(0x01)] 16 bits protect mode interface supported",
		"(0x01)] Interface mode protege 16 bits NON supporte", "(0x01)] 16 bits protect mode interface NOT supported", false },
	{ 2, &A::_interface_PM_32, &D::Couleur_VALIDATION, &D::Couleur_AVERTISSEMENT,
		"(0x02)] Interface mode protege 32 bits supporte", "(0x02)] 32 bits protect mode interface supported",
		"(0x02)] Interface mode protege 32 bits NON supporte", "(0x02)] 32 bits protect mode interface NOT supported", false },
	{ 4, &A::_CPU_idle, &D::Couleur_VALIDATION, &D::Couleur_VALIDATION,
		"(0x04)] CPU IDLE : ACTIVE", "(0x04)] CPU IDLE : ENABLED",
		"(0x04)] CPU IDLE : DESACTIVE", "(0x04)] CPU IDLE : DISABLE", true },
	{ 12, &A::_CPU_idle, &D::Couleur_VALIDATION, &D::Couleur_VALIDATION,
		"(0x0C)] Power state : ACTIVE", "(0x0C)] Power state : ENABLED",
		"(0x0C)] Power state : DESACTIVE", "(0x0C)] Power state : DISABLE", true },
	{ 13, &A::_BIOS_power_management, &D::Couleur_AVERTISSEMENT, &D::Couleur_AVERTISSEMENT,
		"(0x0C)] BIOS Power Management : DESACTIVE", "(0x0C)] BIOS Power Management : DISABLED",
		"(0x0C)] BIOS Power Management : ACTIVE", "(0x0C)] BIOS Power Management : ENABLE", false },
	{ 16, &A::_BIOS_power_management_dev, &D::Couleur_AVERTISSEMENT, &D::Couleur_AVERTISSEMENT,
		"(0x0F)] BIOS Power Management desengagee (APM 1.1) : DESACTIVE", "(0x0F)] BIOS Power Management disengaged (APM 1.1) : DISABLED",
		"(0x0F)] BIOS Power Management desengagee (APM 1.1) : ACTIVE", "(0x0F)] BIOS Power Management disengaged (APM 1.1) : ENABLED", false },
};

} // namespace

bool _interface_APM_::check_APM_PM()
{
	entrer_section_critique();
	bool bavard = debogage();

	if (bavard)
		message(selon_langue("[SYSTEME._interface_APM_] Advanced Power Management : Initialisation ... ",
			"[SYSTEM._interface_APM_] Advanced Power Management : Initialisation ... "), dbg().Couleur_Action, true);

	Reponse r = int15(0x5300, 0, 0);	// APM installe ?
	uint8_t code = r.erreur ? static_cast<uint8_t>(r.ax >> 8) : 0;

	if (code)
		message_erreur(code);
	else
	{
		uint8_t majeure = 0, mineure = 0, donnees = 0;
		uint16_t signature = 0;
		if (!r.erreur)
		{
			majeure = static_cast<uint8_t>(r.ax >> 8);
			mineure = static_cast<uint8_t>(r.ax);
			donnees = static_cast<uint8_t>(r.cx);
			signature = r.bx;		// "PM"
		}
		const char lettres[2] = { static_cast<char>(signature >> 8), static_cast<char>(signature) };

		Version_Majeure_apm = majeure;
		Version_Mineure_apm = mineure;
		Signature = Chaine(lettres, 2);
		Version = Chaine::hexa(majeure) + "." + Chaine::hexa(mineure);
		DATA_apm = donnees;
		ERR_apm = code;
		SIGN_apm = signature;

		if (bavard)
			message("[OK] Signature:" + Signature + "[0x" + Chaine::hexa(signature >> 8) + Chaine::hexa(signature & 255) + "]"
				+ selon_langue(" APMv", " v") + Version, dbg().Couleur_Action);

		for (const Capacite& c : CAPACITES)
		{
			bool oui = (donnees & c.masque) != 0;
			if (oui)
				this->*c.champ = true;
			if (!bavard)
				continue;
			message(Chaine("[SYSTEM._interface_APM_") + (oui ? selon_langue(c.oui_fr, c.oui_en) : selon_langue(c.non_fr, c.non_en)),
				dbg().*(oui ? c.couleur_oui : c.couleur_non));
			if (oui && c.ralentit)
				message(selon_langue("Avertissement : Cette option reduit la vitesse du CPU", "Caution : Ths option reduce CPU speed"),
					dbg().Couleur_AVERTISSEMENT);
		}
	}

	sortir_section_critique();
	pause_demarrage(1000);
	return !code;
}

// mode : 1 veille, 2 suspension, 3 arret, 4 redemarrage
bool _interface_APM_::signal_systeme(uint8_t mode)
{
	if (debogage())
		message_signal("Connect read mode (APM v1.0+)", dbg().Couleur_AVERTISSEMENT);

	dormir(500);
	entrer_section_critique();

	Reponse r = int15(0x5301, 0, 0);	// connexion en mode reel
	uint8_t code = r.erreur ? static_cast<uint8_t>(r.ax >> 8) : 0;

	if (code && code != 2)			// 2 : deja connecte
		message_erreur(code);
	else if (Version_Majeure_apm >= 1 && Version_Mineure_apm >= 2)
	{
		static const char* const ACTIONS[][2] = {
			{ "Mise en veille", "Stand-by mode" }, { "Suspension du systeme", "System suspend mode" },
			{ "Arret du systeme", "Shutdown system" }, { "Redemarrage du systeme", "Restarting system" },
		};
		Chaine cx = Chaine::nombre(static_cast<int32_t>(mode));
		if (mode >= 1 && mode <= 4)
			message_signal("CX=" + cx + " - " + selon_langue(ACTIONS[mode - 1][0], ACTIONS[mode - 1][1]), dbg().Couleur_AVERTISSEMENT);

		if (mode != 4)
		{
			message_signal("Interruption 0x15 -> ax=0x5307 cx=" + cx + " bx=1", dbg().Couleur_Action);
			dormir(2000);
			int15(0x5307, 1, mode);
		}
	}

	if (mode == 4)
	{
		message_signal("Interruption 0x19 -> jmp 0x0FFF0", dbg().Couleur_Action);
		dormir(2000);
		asm volatile("int $0x19\n\tjmp 0xfff0" : : : "eax", "ebx", "ecx", "edx", "cc", "memory");
	}

	message_signal(selon_langue("Reprise d'execution", "Resumption of execution"), dbg().Couleur_OK);
	sortir_section_critique();
	return true;
}

Chaine _interface_APM_::get_Signature()	{ return Signature; }
Chaine _interface_APM_::get_Version()	{ return Version; }

void Maj_APM_info()
{
	static const struct { const char* nom; bool A::* champ; } CHAMPS[] = {
		{ " [0x00] -> _installation_check:",		&A::_installation_check },
		{ " [0x01] -> _interface_RM:",			&A::_interface_RM },
		{ " [0x02] -> _interface_PM_16:",		&A::_interface_PM_16 },
		{ " [0x03] -> _interface_PM_32:",		&A::_interface_PM_32 },
		{ " [0x04] -> _interface_deconnecte:",		&A::_interface_deconnecte },
		{ " [0x05] -> _CPU_idle:",			&A::_CPU_idle },
		{ " [0x06] -> _CPU_busy:",			&A::_CPU_busy },
		{ " [0x0C] -> _APM_power_state:",		&A::_APM_power_state },
		{ " [0x0D] -> _BIOS_power_management:",		&A::_BIOS_power_management },
		{ " [0x0F] -> _BIOS_power_management_dev:",	&A::_BIOS_power_management_dev },
	};
	_interface_APM_& apm = noyau().SYSTEME_INSTANCE.InterfaceAPM;

	journal(" * Initialisation de l'interface BIOS APM (Advanced Power Management) ...", dbg().Couleur_Action);
	pause_multitache(500000);

	bool ok = apm.check_APM_PM();
	int nom = ok ? dbg().Couleur_SURBRILLE : dbg().Couleur_AVERTISSEMENT;
	int valeur = ok ? dbg().Couleur_VALIDATION : dbg().Couleur_ERREUR;

	journal(ok ? " APM -> [OK]" : " APM -> [ERROR]", valeur);
	journal(" [0x5300] -> 15h interrupt", nom);
	for (const auto& c : CHAMPS)
	{
		journal(c.nom, nom, true);
		journal(Chaine::oui_non(apm.*c.champ), valeur);
	}
}
