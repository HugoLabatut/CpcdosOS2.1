/*  Informations sur le processeur (CPUID), affichees au demarrage et lues par
    les variables CPC.SYS.CPU.*

    Version C++ de cpu.bas (Sebastien FAVIER, merci a netaces2k), memes
    resultats : les bits lus et les noms affiches sont ceux d'origine. */

#include <string.h>

#include "noyau.h"

namespace {

enum Registre { EAX, EBX, ECX, EDX };
struct Regs { uint32_t r[4]; };

const uint32_t ETENDU = 0x80000000u;

Regs cpuid(uint32_t fonction)
{
	Regs c;
	asm volatile("cpuid" : "=a"(c.r[EAX]), "=b"(c.r[EBX]), "=c"(c.r[ECX]), "=d"(c.r[EDX]) : "a"(fonction), "c"(0));
	return c;
}

// CPUID existe si le bit 21 d'EFLAGS peut changer (absent des premiers 486)
bool cpuid_present()
{
	uint32_t avant, apres;
	asm volatile(
		"pushfl\n\t"
		"popl %0\n\t"
		"movl %0, %1\n\t"
		"xorl $0x200000, %1\n\t"
		"pushl %1\n\t"
		"popfl\n\t"
		"pushfl\n\t"
		"popl %1\n\t"
		"pushl %0\n\t"
		"popfl"
		: "=&r"(avant), "=&r"(apres) : : "cc");
	return ((avant ^ apres) >> 21) & 1;
}

uint32_t bits(uint32_t v, int haut, int bas)
{
	return (v << (31 - haut)) >> (31 - haut + bas);
}

struct Capacite
{
	bool _cpuid_::* champ;
	uint32_t fonction;
	Registre registre;
	int bit;
};

const Capacite CAPACITES[] = {
	{ &_cpuid_::_fpu,	1, EDX, 0 },
	{ &_cpuid_::_vme,	1, EDX, 1 },
	{ &_cpuid_::_de,	1, EDX, 2 },
	{ &_cpuid_::_pse,	1, EDX, 3 },
	{ &_cpuid_::_tsc,	1, EDX, 4 },
	{ &_cpuid_::_msr,	1, EDX, 5 },
	{ &_cpuid_::_pae,	1, EDX, 6 },
	{ &_cpuid_::_mce,	1, EDX, 7 },
	{ &_cpuid_::_cx8,	1, EDX, 8 },
	{ &_cpuid_::_gpe,	1, EDX, 9 },
	{ &_cpuid_::_apic,	1, EDX, 9 },
	{ &_cpuid_::_syse,	1, EDX, 11 },
	{ &_cpuid_::_mtrr,	1, EDX, 12 },
	{ &_cpuid_::_pge,	1, EDX, 13 },
	{ &_cpuid_::_mca,	1, EDX, 14 },
	{ &_cpuid_::_cmov,	1, EDX, 15 },
	{ &_cpuid_::_pat,	1, EDX, 16 },
	{ &_cpuid_::_pse36,	1, EDX, 17 },
	{ &_cpuid_::_psn,	1, EDX, 18 },
	{ &_cpuid_::_clfsh,	1, EDX, 19 },
	{ &_cpuid_::_dtes,	1, EDX, 21 },
	{ &_cpuid_::_mmx,	1, EDX, 23 },
	{ &_cpuid_::_fxsr,	1, EDX, 24 },
	{ &_cpuid_::_sse,	1, EDX, 25 },
	{ &_cpuid_::_sse2,	1, EDX, 26 },
	{ &_cpuid_::_ssnp,	1, EDX, 27 },
	{ &_cpuid_::_hht,	1, EDX, 28 },
	{ &_cpuid_::_tm1,	1, EDX, 29 },
	{ &_cpuid_::_pbe,	1, EDX, 31 },
	{ &_cpuid_::_mp,	1, EAX, 19 },
	// Certains bits n'ont pas le meme sens chez Intel et AMD : deux noms
	{ &_cpuid_::_sse3,	1, ECX, 0 },
	{ &_cpuid_::_LAHF,	1, ECX, 0 },
	{ &_cpuid_::_cmp,	1, ECX, 1 },
	{ &_cpuid_::_svm,	1, ECX, 2 },
	{ &_cpuid_::_mon,	1, ECX, 3 },
	{ &_cpuid_::_extas,	1, ECX, 3 },
	{ &_cpuid_::_dcpl,	1, ECX, 4 },
	{ &_cpuid_::_amc8,	1, ECX, 4 },
	{ &_cpuid_::_vmx,	1, ECX, 5 },
	{ &_cpuid_::_abm,	1, ECX, 5 },
	{ &_cpuid_::_smx,	1, ECX, 6 },
	{ &_cpuid_::_sse4a,	1, ECX, 6 },
	{ &_cpuid_::_masse,	1, ECX, 7 },
	{ &_cpuid_::_est,	1, ECX, 7 },
	{ &_cpuid_::_tm2,	1, ECX, 8 },
	{ &_cpuid_::_sse4,	1, ECX, 9 },
	{ &_cpuid_::_cid,	1, ECX, 10 },
	{ &_cpuid_::_cx16,	1, ECX, 13 },
	{ &_cpuid_::_xtpr,	1, ECX, 14 },
	{ &_cpuid_::_dca,	1, ECX, 18 },
	{ &_cpuid_::_rdtscp,	1, ECX, 27 },
	{ &_cpuid_::_raz,	1, ECX, 31 },
	{ &_cpuid_::_nx,	ETENDU + 1, EDX, 20 },
	{ &_cpuid_::_xd,	ETENDU + 1, EDX, 20 },
	{ &_cpuid_::_x64,	ETENDU + 1, EDX, 29 },
	{ &_cpuid_::_acc,	ETENDU + 1, EDX, 29 },
	{ &_cpuid_::_3dnow2,	ETENDU + 1, EDX, 30 },
	{ &_cpuid_::_ia64,	ETENDU + 1, EDX, 30 },
	{ &_cpuid_::_3dnow,	ETENDU + 1, EDX, 31 },
};

// Nom Intel d'apres l'identifiant de marque, ou la famille s'il est nul
Chaine nom_intel(const _cpuid_& c)
{
	switch (c.MarqueID)
	{
		case 0x00:
			switch (c.Famille)
			{
				case 4:  return " (Modele recent?) i468 processor";
				case 5:  return c._mmx ? " (Modele recent?) Pentium MMX processor" : " (Modele recent?) Pentium I processor";
				case 6:  return c._sse ? " (Modele recent?) Pentium III processor"
					: c._mmx ? " (Modele recent?) Pentium II processor" : " (Modele recent?) Pentium Pro processor";
				default: return " (Modele recent?)";
			}
		case 0x01: return " Intel(R) Celeron(R) processor";
		case 0x03: return c.Signature == 0x6B1 ? "Intel(R) Celeron(R) processor" : "Intel(R) Pentium(R) III Xeon(TM) processor";
		case 0x02:
		case 0x04: return "Intel(R) Pentium(R) III processor";
		case 0x06: return "Mobile Intel(R) Pentium(R) III processor-M";
		case 0x08:
		case 0x09: return "Intel(R) Pentium(R) 4 processor";
		case 0x0A: return "Intel(R) Celeron(R) processor";
		case 0x0B: return c.Signature == 0xF13 ? "Intel(R) Xeon(TM) processor MP" : "Intel(R) Xeon(TM) processor";
		case 0x0C: return "Intel(R) Xeon(TM) processor MP";
		case 0x0E: return c.Signature == 0xF13 ? "Intel(R) Xeon(TM) processor" : "Mobile Intel(R) Pentium(R) 4 processor-M";
		case 0x07:
		case 0x0F:
		case 0x13:
		case 0x17: return "Mobile Intel(R) Celeron(R) processor";
		case 0x16: return "Intel(R) Pentium(R) M processor";
		default:   return Chaine::nombre(c.MarqueID) + " ??";
	}
}

// Les AMD donnent leur nom depuis le K5 modele 1
Chaine nom_amd(const _cpuid_& c)
{
	if (c.NombreFonctions2 > ETENDU + 3)
	{
		char nom[49] = "";
		for (uint32_t i = 0; i < 3; i++)
		{
			const Regs r = cpuid(ETENDU + 2 + i);
			memcpy(nom + 16 * i, r.r, 16);
		}
		return nom;
	}
	switch (c.Famille)
	{
		case 4:  return "Am486/Am 5x86 (X5)";
		case 5:  return "K5 Family";
		case 6:  return "K6 Family";
		default: return "Unknown/New CPUID : " + Chaine::nombre(c.Famille);
	}
}

bool lire_cpuid(_cpuid_& c)
{
	c._cpuid = cpuid_present();
	if (!c._cpuid)
		return false;

	const Regs base = cpuid(0);
	c.NombreFonctions = base.r[EAX];

	char fabricant[13] = "";
	memcpy(fabricant, &base.r[EBX], 4);
	memcpy(fabricant + 4, &base.r[EDX], 4);
	memcpy(fabricant + 8, &base.r[ECX], 4);
	c.VendorID = fabricant;
	c.Vendor = c.VendorID == "GenuineIntel" ? c.CPU_Intel
		: c.VendorID == "AuthenticAMD" ? c.CPU_AMD
		: c.VendorID == "CyrixInstead" ? c.CPU_CYTRIX : c.CPU_Autre;

	const uint32_t etendu = cpuid(ETENDU).r[EAX];
	const Regs f1 = cpuid(1);
	const Regs fe = etendu > ETENDU ? cpuid(ETENDU + 1) : Regs();

	if (c.NombreFonctions)
	{
		c.Signature = f1.r[EAX];
		c.identifiant = bits(c.Signature, 3, 0);
		c.Modele = bits(c.Signature, 7, 4);
		c.Famille = bits(c.Signature, 11, 8);
		c.Modele_Etendu = bits(c.Signature, 19, 16);
		c.Famille_Etendu = bits(c.Signature, 27, 20);
		c.MarqueID = bits(f1.r[EBX], 7, 0);
		c.cacheTLB = bits(cpuid(2).r[EAX], 0, 0);

		if (c.Vendor == c.CPU_AMD)
		{
			c.NombreFonctions2 = etendu;
			if (etendu > ETENDU)
			{
				c.Signature2 = fe.r[EAX];
				c.Famille = bits(fe.r[EAX], 11, 8);
				c.Famille_Etendu = bits(fe.r[EAX], 27, 20);
			}
		}
	}

	// Regles d'Intel pour afficher la famille et le modele
	c.Famille_aff = c.Famille;
	c.Modele_aff = c.Modele;
	if (c.Famille == 0xF)
		c.Famille_aff += c.Famille_Etendu;
	if (c.Famille == 6 || c.Famille == 0xF)
		c.Modele_aff += c.Modele_Etendu;

	for (const Capacite& k : CAPACITES)
	{
		const Regs& r = k.fonction == 1 ? f1 : fe;
		if (bits(r.r[k.registre], k.bit, k.bit))
			c.*k.champ = true;
	}

	if (c.Vendor == c.CPU_Intel)
		c.NomProcesseur = "Intel :" + nom_intel(c);
	else if (c.Vendor == c.CPU_AMD)
		c.NomProcesseur = "AMD " + nom_amd(c);
	return true;
}

struct Ligne { const char* nom; bool _cpuid_::* champ; uint32_t pause; };	// pause : avant la ligne

const Ligne LIGNES[] = {
	{ "_cpuid",			&_cpuid_::_cpuid,	2000 },
	{ "_apic",			&_cpuid_::_apic,	200 },
	{ "_VirtualMachineExtx86",	&_cpuid_::_vmx,		0 },
	{ "_MultiProcessor",		&_cpuid_::_mp,		0 },
	{ "_MultiCore",			&_cpuid_::_cmp,		0 },
	{ "_rdtscp",			&_cpuid_::_rdtscp,	0 },
	{ "_tsc",			&_cpuid_::_tsc,		200 },
	{ "_cmov",			&_cpuid_::_cmov,	0 },
	{ "_clfsh",			&_cpuid_::_clfsh,	0 },
	{ "_PageSizeExtension",		&_cpuid_::_pse,		0 },
	{ "_pae",			&_cpuid_::_pae,		0 },
	{ "_cmpxchg8b",			&_cpuid_::_cx8,		0 },
	{ "_fxsr",			&_cpuid_::_fxsr,	0 },
	{ "_hht",			&_cpuid_::_hht,		0 },
	{ "_PageSizeExtension36bits",	&_cpuid_::_psn,		0 },
	{ "_fpu",			&_cpuid_::_fpu,		200 },
	{ "_mmx",			&_cpuid_::_mmx,		0 },
	{ "_sse",			&_cpuid_::_sse,		0 },
	{ "_sse2",			&_cpuid_::_sse2,	0 },
	{ "_sse3",			&_cpuid_::_sse3,	0 },
	{ "_sse4",			&_cpuid_::_sse4,	0 },
	{ "_sse4a",			&_cpuid_::_sse4a,	0 },
	{ "_3dnow",			&_cpuid_::_3dnow,	500 },
	{ "_3dnow2",			&_cpuid_::_3dnow2,	0 },
	{ "_HyperThreading",		&_cpuid_::_hht,		0 },
};

} // namespace

void Maj_CPUINFO()
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	_cpuid_& c = noyau().SYSTEME_INSTANCE.cpuid;

	journal(" * Recuperation des informations CPU ...", d.Couleur_Action);
	pause_multitache(500000);

	if (lire_cpuid(c))
	{
		journal(" Processeur ", d.Couleur_SURBRILLE, true);
		journal(c.VendorID, d.Couleur_SURBRILLE, true);
		journal(" " + c.NomProcesseur, d.Couleur_VALIDATION);
		journal("  Familly:", d.Couleur_SURBRILLE, true);
		journal(Chaine::nombre(c.Famille_aff), d.Couleur_OK, true);
		journal(" Model:", d.Couleur_SURBRILLE, true);
		journal(Chaine::nombre(c.Modele_aff), d.Couleur_OK, true);
		journal(" ID:", d.Couleur_SURBRILLE, true);
		journal(Chaine::nombre(c.identifiant), d.Couleur_OK);
	}
	else
	{
		journal(" Processeur x86 inconnu", d.Couleur_ERREUR);
		journal(" CPUID -> [ERROR]", d.Couleur_ERREUR);
	}

	for (const Ligne& l : LIGNES)
	{
		if (l.pause)
			pause_demarrage(l.pause);	// laisser le temps de lire
		const bool oui = c.*l.champ;
		journal(Chaine("  [") + l.nom + "] -> ", d.Couleur_SURBRILLE, true);
		journal(Chaine::oui_non(oui), oui ? d.Couleur_VALIDATION : d.Couleur_ERREUR);
	}
}
