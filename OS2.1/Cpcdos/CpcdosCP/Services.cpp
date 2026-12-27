#include "commande.h"

// Moteur/SHELL CpcdosC+ -

// Par Sebastien FAVIER
// Reecriture le 16/01/2017
// Mise a jour le 16/10/2018

// 16-10-2018	: Adaptation 2.1 Beta 1.1
// 08-05-2017	: Ameliorations du systemes de niveaux.
// 30-03-2017	: Ajout de CPC.SYS.NET.ACT, CPC.SYS.NET.SND/ENV, CPC.SYS.NET.REC, CPC.SYS.NET.CLT.
// 23-02-2017	: Ajout de la gestion des tableaux
// 22-02-2017	: Ajout de CONS x et Y
// + Ajout des fonction
// - LEN()/TAILLE() 	: Obtenir la taille d'une chaine de caracteres.
// - MAJ()/MIN() 		: Convertir en MAJuscules / MINuscules.
// - SIGNE()/SIGN() 	: Obtenir le signe d'un nombre.
// - ENTIER()/INT()/INTEGER: Convertir en nombre entier (Sans virgule).
// - FRAC()			: FRACtionner un chiffre a virgule (Juste apres virgule)
// - VAL()				: Convertir un nombre Binaire/octal/hexa en decimale
// - CHR()/CAR()/CARACTERE(): Convertir une valeur en caractere ASCII.
// - ASC()/ASCII()		: Convertir un caractere ASCII en valeur.
// - HEX()/HEXA()/
// HEXADECIMAL()
// HEXADECIMALE()	: Convertir un valeur en hexadecimal.
// - ABS()				: Obtenir la valeur ABSolue d'une valeur.
// - LOG,() EXP(), RAC(), COS(), SIN(), TAN(), ACOS(), ASIN(), ATAN(), ATANR()
// - FICHIER_EXISTE()
// FILE_EXIST()	: Tester l'existence d'un fichier.
// - TAILLE_FICHIER()
// FILE_SIZE()		: Retourner la taille d'un fichier.
// - LIRE_FICHIER()
// READ_FILE()		: Lire le contenu d'un fichier.
// - NET.PING()		: Pinger une machine

void _SHELL_Cpcdos_OSx__::CCP_Trace(Chaine&& Type_EVT, Chaine&& Champ_1, Chaine&& Champ_2, Chaine&& Champ_3)
{
	// Mode trace CCPC (phase 0, voir CCPC/LANGAGE.md section 12)
	// Ecrit une ligne "TYPE<TAB>champ1<TAB>champ2<TAB>champ3" dans TRACE.LOG
	// CR, LF et TAB des champs sont echappes en \r \n \t
	// Types : L (ligne lue par EXE/), C (commande reconnue), V (ecriture variable), R (retour)

	if (TRACE_ACTIF == 0)
		return;
	if (TRACE_ACTIF == 2 && Type_EVT != "V" && Type_EVT != "#")
		return;

	Chaine Champs[4];
	Chaine Resultat;
	int32_t Caractere = 0;

	Champs[1] = Champ_1;
	Champs[2] = Champ_2;
	Champs[3] = Champ_3;

	Resultat = Type_EVT;

	for (int32_t Index_Champ = 1; Index_Champ <= 3; Index_Champ++)
	{
		Resultat += "\t";
		const int32_t fin1 = Champs[Index_Champ].longueur();
		for (int32_t Index_Car = 1; Index_Car <= fin1; Index_Car++)
		{
			Caractere = Champs[Index_Champ].code(Index_Car);
			if (Caractere == 13)
				Resultat += "\\r";
			else if (Caractere == 10)
				Resultat += "\\n";
			else if (Caractere == 9)
				Resultat += "\\t";
			else
				Resultat += caractere(Caractere);
		}
	}

	entrer_section_critique();
	fichier_ajouter("TRACE.LOG", Resultat);

	sortir_section_critique();
}

bool _SHELL_Cpcdos_OSx__::En_Section_Critique()
{
	// CCP/ /BEGIN_CRITICAL_SECTION : les scripts ne rendent plus la main
	return SECTION_CRITIQUE;
}

int32_t _SHELL_Cpcdos_OSx__::CCP_Verifier_Syntaxe(const Chaine& Commande, int32_t PositionCommande)
{
	// Cette fonction permet de tester si il ya un "caractere intru" entre la ligne de debut et
	// la commande
	// Commande 			= La commande
	// PositionCommande 	= Position de la commande
	// Retour -> 0:OK 1:Probleme! -3:Variable -2:dans un fichier -1:Fantome
	// Rien ici ne rend la main : pas besoin de section critique

	int32_t boucle = 0;

	bool Arrbs = false;
	bool Diese = false;
	int32_t PosDiese = 0;
	bool Dollar = false;
	int32_t PosDollar = 0;
	bool pPoint = false;
	bool Slash = false;
	bool AntiSlash = false;
	bool DeuxPoints = false;

	int32_t RechercheEspace = 0;
	int32_t Pos_Com_err = 0;
	const Chaine Entre_Commande = Commande.milieu(1, PositionCommande).majuscules();

	if (PositionCommande < 2)
	{
		return 0;	// Colle a la ligne (optimisation!)
	}
	if (Entre_Commande.vide())
	{
		return 0;	// S'il y a rien bah ca sert a rien.. x)
	}

	{
		for (boucle = 1; boucle <= 255; boucle++)
		{
			if (boucle == 9)	// Tab
				boucle++;
			if (boucle == 10)	// CF
				boucle++;
			if (boucle == 13)	// LF
				boucle++;
			if (boucle == 32)	// Espaces
				boucle++;
			if (boucle == 35)	// # --> variable
			{
				boucle++;
				PosDiese = Entre_Commande.cherche("#");
				if (PosDiese > 0)
					Diese = true;
			}
			if (boucle == 36)	// $ --> fichier
			{
				boucle++;
				PosDollar = Entre_Commande.cherche("$");
				if (PosDollar > 0)
					Dollar = true;
			}
			if (boucle == 46)	// .
			{
				boucle++;
				if (Entre_Commande.cherche(".") > 0)
					pPoint = true;
			}
			if (boucle == 47)	// Slash unix /
			{
				boucle++;
				if (Entre_Commande.cherche("/") > 0)
					Slash = true;
			}
			if (boucle == 58)	// Slash unix /
			{
				boucle++;
				if (Entre_Commande.cherche(":") > 0)
					DeuxPoints = true;
			}
			if (boucle == 92)	// Anti-Slash
			{
				boucle++;
				if (Entre_Commande.cherche("\\") > 0)
					AntiSlash = true;
			}
			if (boucle == 64)	// @ --> fantome
			{
				boucle++;
				if (Entre_Commande.cherche("@") > 0)
					Arrbs = true;
			}
			if (boucle == 209)	// bug
				boucle++;
			if (boucle == 211)	// bug
				boucle++;
			if (boucle == 254)
				break;
			if (Arrbs)	// Verifier si il y a @, @# ou @$
			{
				if (Diese)	// Redirection dans une variable
				{
					if (DeuxPoints)	// Pas de : sur une variable
						goto erreur;
					if (AntiSlash)	// Pas de \ sur une variable
						goto erreur;
					if (Slash)	// Pas de / sur une variable
						goto erreur;
					RechercheEspace = Commande.cherche(" ", Entre_Commande.cherche("@"));
					// RechercheEspace = INSTR(Commande, " ")
					if (RechercheEspace < 1)	// Oups!
						return boucle + 10;
					noyau().DEBUG_INSTANCE.LeRetour = Commande.milieu(PosDiese + 1, RechercheEspace - (PosDiese + 1));
					return 3;	// Redirection dans une variable
				}
				else if (Dollar)	// Redirection dans un fichier
				{
					// / : \ et . autorise
					RechercheEspace = Commande.cherche(" ");
					if (RechercheEspace < 1)	// Oups!
						return boucle + 10;
					noyau().DEBUG_INSTANCE.LeRetour = Commande.milieu(PosDollar + 1, RechercheEspace - (PosDollar + 1));
					return 2;	// Redirection dans un fichier
					// Rien afficher du tout !
				}
			}
			Pos_Com_err = Entre_Commande.cherche(caractere(boucle).majuscules());
			if (Pos_Com_err > 0)
				goto erreur;
		}
		// Pas de @$ ni @# alors / : \ et . interdit
		if (DeuxPoints)
			goto erreur;
		if (AntiSlash)
			goto erreur;
		if (Slash)
			goto erreur;
		if (pPoint)
			goto erreur;
		if (Arrbs)	// Affichage fantome
			return 1;
		return 0;	// Wesh ok ma gueule!
	}
	erreur:
	return boucle + 10;
}

Chaine _SHELL_Cpcdos_OSx__::Recherche_Fonction_Var(Chaine&& Buffer_lecture_VAR, double _CLE_)
{
	Chaine resultat;
	// Cette fonction permet de rechercher si l'utlisateur a demande une fonction
	// Buffer_lecture_VAR		= Nom de la variable
	// Retourne = resultat de la fonction si existe

	entrer_section_critique();

	Chaine Contenu_Variable;

	// ======================= CONTEXTES =======================
	if (Buffer_lecture_VAR == "CPC.CR")
		Contenu_Variable = "\r";	// Retour chariot
	else if (Buffer_lecture_VAR == "CPC.LF")
		Contenu_Variable = "\n";	// Retour chariot
	else if (Buffer_lecture_VAR == "CPC.CRLF")
		Contenu_Variable = "\r" "\n";	// Retour chariot
	else if (Buffer_lecture_VAR == "CPC.LFCR")
		Contenu_Variable = "\r" "\n";	// Retour chariot
	else if (Buffer_lecture_VAR == "CPC.RND")
		Contenu_Variable = texte(hasard() * 1024);
	else if (Buffer_lecture_VAR == "CPC.HEURE")
	{
		// ======================= TEMPS DATE ET HEURE =======================
		Contenu_Variable = texte(systeme().get_Heures());	// Retourne l'heure seulement
	}
	else if (Buffer_lecture_VAR == "CPC.HOUR")
		Contenu_Variable = texte(systeme().get_Heures());	// Retourne l'heure seulement
	else if (Buffer_lecture_VAR == "CPC.MIN")
		Contenu_Variable = texte(systeme().get_Minutes());	// Retourne les minutes seulement
	else if (Buffer_lecture_VAR == "CPC.MINUTE")
		Contenu_Variable = texte(systeme().get_Minutes());	// Retourne les minutes seulement
	else if (Buffer_lecture_VAR == "CPC.MINUTES")
		Contenu_Variable = texte(systeme().get_Minutes());	// Retourne les minutes seulement
	else if (Buffer_lecture_VAR == "CPC.SEC")
		Contenu_Variable = texte(systeme().get_Secondes());	// Retourne les secondes seulement
	else if (Buffer_lecture_VAR == "CPC.SECOND")
		Contenu_Variable = texte(systeme().get_Secondes());	// Retourne les secondes seulement
	else if (Buffer_lecture_VAR == "CPC.SECONDS")
		Contenu_Variable = texte(systeme().get_Secondes());	// Retourne les secondes seulement
	else if (Buffer_lecture_VAR == "CPC.SECONDE")
		Contenu_Variable = texte(systeme().get_Secondes());	// Retourne les secondes seulement
	else if (Buffer_lecture_VAR == "CPC.SECONDES")
		Contenu_Variable = texte(systeme().get_Secondes());	// Retourne les secondes seulement
	else if (Buffer_lecture_VAR == "CPC.JOUR")
		Contenu_Variable = texte(systeme().get_Jour());	// Retourne le jour seulement
	else if (Buffer_lecture_VAR == "CPC.DAY")
		Contenu_Variable = texte(systeme().get_Jour());	// Retourne le jour seulement
	else if (Buffer_lecture_VAR == "CPC.MOIS")
		Contenu_Variable = texte(systeme().get_Mois());	// Retourne le mois seulement
	else if (Buffer_lecture_VAR == "CPC.MONTH")
		Contenu_Variable = texte(systeme().get_Mois());	// Retourne le mois seulement
	else if (Buffer_lecture_VAR == "CPC.ANNEE")
		Contenu_Variable = texte(systeme().get_Annee());	// Retourne l'annee seulement
	else if (Buffer_lecture_VAR == "CPC.YEAR")
		Contenu_Variable = texte(systeme().get_Annee());	// Retourne l'annee seulement
	else if (Buffer_lecture_VAR == "CPC.CENTURY")
		Contenu_Variable = texte(systeme().get_Siecle());	// Retourne l'annee seulement
	else if (Buffer_lecture_VAR == "CPC.SIECLE")
		Contenu_Variable = texte(systeme().get_Siecle());	// Retourne l'annee seulement
	else if (Buffer_lecture_VAR == "CPC.TIME")
		Contenu_Variable = noyau().get_Heure(noyau().get_Time_format());	// Retourne l'heure, minute, seconde (Faire sorte a ce qu'on puisse la personnaliser)
	else if (Buffer_lecture_VAR == "CPC.DATE")
		Contenu_Variable = noyau().get_Date(noyau().get_Date_format());	// Retourne la date actuel
	else if (Buffer_lecture_VAR == "CPC.TIMER")
		Contenu_Variable = texte(chrono());	// Retourne le nombre de secondes ecoule depuis 1970
	else if (Buffer_lecture_VAR == "CPC.TEMPS")
		Contenu_Variable = texte(chrono());	// Retourne le nombre de secondes ecoule depuis 1970
	else if (Buffer_lecture_VAR == "CPC.DATE")
		Contenu_Variable = date_dos();	// Retourne la date (Faire sorte a ce qu'on puisse la personnaliser)
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.P")
	{
		// ======================= SYSTEME : MEMOIRE UTILISEE =======================
		Contenu_Variable = texte(_Memoire_UTIL_Pourcent);	// Memoire utilisee en pourcent
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU")
		Contenu_Variable = texte(_Memoire__krnl_occupe);	// Memoire utilisee en Octets par defaut
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.O")
		Contenu_Variable = texte(_Memoire__krnl_occupe);	// Memoire utilisee en Octets
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.B")
		Contenu_Variable = texte(_Memoire__krnl_occupe);	// Memoire utilisee en Octets (Bytes)
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.K")
		Contenu_Variable = texte(static_cast<double>(_Memoire__krnl_occupe) / 1024);	// Memoire utilisee en Ko
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.M")
		Contenu_Variable = texte(_Memoire__krnl_occupe / pow(1024, 2));	// Memoire utilisee en Mo
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.G")
		Contenu_Variable = texte(_Memoire__krnl_occupe / pow(1024, 3));	// Memoire utilisee en Go
	else if (Buffer_lecture_VAR == "CPC.SYS.MEMU.T")
		Contenu_Variable = texte(_Memoire__krnl_occupe / pow(1024, 4));	// Memoire utilisee en To
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.P")
	{
		// ======================= SYSTEME : MEMOIRE LIBRE =======================
		Contenu_Variable = texte(_Memoire_LIBRE_Pourcent);	// Memoire libre en pourcent
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM")
		Contenu_Variable = texte(_Memoire_actuel);	// Memoire libre en Octets par defaut
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.O")
		Contenu_Variable = texte(_Memoire_actuel);	// Memoire libre en Octets
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.B")
		Contenu_Variable = texte(_Memoire_actuel);	// Memoire libre en Octets (Bytes)
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.K")
		Contenu_Variable = texte(static_cast<double>(_Memoire_actuel) / 1024);	// Memoire libre en Ko
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.M")
		Contenu_Variable = texte(_Memoire_actuel / pow(1024, 2));	// Memoire libre en Mo
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.G")
		Contenu_Variable = texte(_Memoire_actuel / pow(1024, 3));	// Memoire libre en Go
	else if (Buffer_lecture_VAR == "CPC.SYS.MEM.T")
		Contenu_Variable = texte(_Memoire_actuel / pow(1024, 4));	// Memoire libre en To
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.ACT")	// Activite de tous les CPU en %
	{
		// ======================= SYSTEME : CPU =======================
		Contenu_Variable = texte(systeme().get_cpu_pourcent());
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.CPUID")	// CPUID supporte
		Contenu_Variable = texte(systeme().cpuid._cpuid);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.FPU")	// _fpu supporte
		Contenu_Variable = texte(systeme().cpuid._fpu);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.VME")	// VirtualMachineEXT supporte
		Contenu_Variable = texte(systeme().cpuid._vme);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.SSE")	// SSE supporte
		Contenu_Variable = texte(systeme().cpuid._sse);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.SSE2")	// SSE2 supporte
		Contenu_Variable = texte(systeme().cpuid._sse2);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.SSE3")	// _sse3 supporte
		Contenu_Variable = texte(systeme().cpuid._sse3);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.SSE4")	// _sse4 supporte
		Contenu_Variable = texte(systeme().cpuid._sse4);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.SSE4A")	// _sse4a supporte
		Contenu_Variable = texte(systeme().cpuid._sse4a);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.3DNOW")	// _3dnow supporte
		Contenu_Variable = texte(systeme().cpuid._3dnow);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.3DNOW2")	// _3dnow2 supporte
		Contenu_Variable = texte(systeme().cpuid._3dnow2);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MMX")	// _mmx supporte
	{

		Contenu_Variable = texte(systeme().cpuid._mmx);
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.RDTSCP")	// CPUID supporte
		Contenu_Variable = texte(systeme().cpuid._rdtscp);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.PAE")	// CPUID supporte
		Contenu_Variable = texte(systeme().cpuid._pae);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.HYPERTHREADING")	// HyperThreading supporte
		Contenu_Variable = texte(systeme().cpuid._hht);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MULTIPROCESSOR")	// Multiprocesseur supporte
		Contenu_Variable = texte(systeme().cpuid._mp);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MULTIPROCESSEUR")	// Multiprocesseur supporte
		Contenu_Variable = texte(systeme().cpuid._mp);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MULTICORE")	// MultiCORE supporte
		Contenu_Variable = texte(systeme().cpuid._cmp);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MULTICOEUR")	// MultiCORE supporte
		Contenu_Variable = texte(systeme().cpuid._cmp);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.X64")	// x68 supporte
		Contenu_Variable = texte(systeme().cpuid._x64);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.FAMILLY")	// Famille du proc
		Contenu_Variable = texte(systeme().cpuid.Famille_aff);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.FAMILLE")	// Famille du proc
		Contenu_Variable = texte(systeme().cpuid.Famille_aff);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MODEL")	// Modele du proc
		Contenu_Variable = texte(systeme().cpuid.Modele_aff);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.MODELE")	// Modele du proc
		Contenu_Variable = texte(systeme().cpuid.Modele_aff);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.ID")	// ID du proc
		Contenu_Variable = texte(systeme().cpuid.identifiant);
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.VENDOR")	// Vendeur du proc
		Contenu_Variable = systeme().cpuid.VendorID;
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.VENDEUR")	// Vendeur du proc
		Contenu_Variable = systeme().cpuid.VendorID;
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.NAME")	// Nom du proc
		Contenu_Variable = systeme().cpuid.NomProcesseur;
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.NOM")	// Nom du proc
		Contenu_Variable = systeme().cpuid.NomProcesseur;
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.NB")	// Nombre de CPU detectes
		Contenu_Variable = texte(1);	// Temporaire
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.NB.ACT")	// Nombre de CPU en activites
		Contenu_Variable = texte(1);	// Temporaire
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.APIC")	// Si APIC supporte
		Contenu_Variable = texte(systeme().cpuid._apic);	// Temporaire
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.APIC.OK")	// Si driver APIC installe
		Contenu_Variable = texte(0);	// Temporaire
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.APIC.VER")	// Version du APIC
		Contenu_Variable = texte(-1);	// Temporaire
	else if (Buffer_lecture_VAR == "CPC.SYS.CPU.APIC.BAT")	// Etat de la batterie en %
		Contenu_Variable = texte(100);	// Temporaire
	else if (Buffer_lecture_VAR == "CPC.SYS.APM")	// Etat APM
	{
		// ======================= SYSTEME : APM =======================
		Contenu_Variable = texte(systeme().InterfaceAPM._installation_check);
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.OK")	// Etat APM
		Contenu_Variable = texte(systeme().InterfaceAPM._installation_check);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.RM")	// Real mode
		Contenu_Variable = texte(systeme().InterfaceAPM._interface_RM);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.PM16")	// Protect mode 16 bits
		Contenu_Variable = texte(systeme().InterfaceAPM._interface_PM_16);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.PM32")	// Protect mode 32 bits
		Contenu_Variable = texte(systeme().InterfaceAPM._interface_PM_32);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.CPU_IDLE")	// Etat IDLE
		Contenu_Variable = texte(systeme().InterfaceAPM._CPU_idle);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.CPU_BUSY")	// busy
		Contenu_Variable = texte(systeme().InterfaceAPM._CPU_busy);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.STATE")	// Etat
		Contenu_Variable = texte(systeme().InterfaceAPM._APM_power_state);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.POWER_MANAGEMENT")	// Power management desactive/active
		Contenu_Variable = texte(systeme().InterfaceAPM._BIOS_power_management);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.POWER_MANAGEMENT_DEVICE")	// Egage/desengage pour un device specifique
		Contenu_Variable = texte(systeme().InterfaceAPM._BIOS_power_management_dev);
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.SIGNATURE")	// Signature bios
		Contenu_Variable = systeme().InterfaceAPM.get_Signature();
	else if (Buffer_lecture_VAR == "CPC.SYS.APM.VERSION")	// Version APM
		Contenu_Variable = systeme().InterfaceAPM.get_Version();
	else if (Buffer_lecture_VAR == "CPC.SYS.ISR.INST")	// Routine ISR installe ? (0x0029 = OK)
	{
		// ======================= SYSTEME : INTERUPT SERVICE ROUTINE =======================
		// Contenu_Variable = "0x" & Hex((Gestion_ISR.isr_donnees + Gestion_ISR.isr_demarre), 4)
		Contenu_Variable = "0x0000";
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.ISR.DEM")	// Routine ISR executee ?
		Contenu_Variable = "0x0000";
	else if (Buffer_lecture_VAR == "CPC.SYS.ISR")	// Routine ISR activee ?
	{
		// Contenu_Variable = Str(Not No_ISR)
		Contenu_Variable = "0";
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.THREAD.NB")	// Nombre de threads en cours
	{
		// ======================= SYSTEME : THREADS =======================
		Contenu_Variable = texte(cpinti::gestionnaire_tache::cpinti_get_nombre_threads());
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.THREAD.ID")	// ID Thread en cours d'exec
		Contenu_Variable = texte(noyau().get_id_TID(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.PROCESSUS.ID")	// ID Processus en cours d'exec
		Contenu_Variable = texte(noyau().get_id_PID(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.PROCESS.ID")	// ID Processus en cours d'exec
		Contenu_Variable = texte(noyau().get_id_PID(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.UTILISATEUR.ID")	// ID Utilisateur en cours d'exec
		Contenu_Variable = texte(noyau().get_id_Utilisateur(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.USER.ID")	// ID Utilisateur en cours d'exec
		Contenu_Variable = texte(noyau().get_id_Utilisateur(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.OS.ID")	// ID Processus en cours d'exec
		Contenu_Variable = texte(noyau().get_id_OS(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.KERNEL.ID")	// ID Processus en cours d'exec
		Contenu_Variable = texte(noyau().get_id_kernel(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.NOYAU.ID")	// ID Processus en cours d'exec
		Contenu_Variable = texte(noyau().get_id_kernel(_CLE_));
	else if (Buffer_lecture_VAR == "CPC.SYS.THREAD.NOM")	// ID Thread en cours d'exec
		Contenu_Variable = "<THREAD.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.THREAD.NAME")	// ID Thread en cours d'exec
		Contenu_Variable = "<THREAD.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.PROCESSUS.NOM")	// Nom du processus en cours d'exec
		Contenu_Variable = "<PROCESSUS.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.PROCESSUS.NAME")	// Nom du processus en cours d'exec
		Contenu_Variable = "<PROCESSUS.NAME A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.PROCESS.NOM")	// Nom du processus en cours d'exec
		Contenu_Variable = "<PROCESS.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.PROCESS.NAME")	// Nom du processus en cours d'exec
		Contenu_Variable = "<PROCESS.NAME A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.UTILISATEUR.NOM")	// Nom de l'utilisateur en cours d'exec
		Contenu_Variable = "<UTILISATEUR.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.UTILISATEUR.NAME")	// Nom de l'utilisateur en cours d'exec
		Contenu_Variable = "<UTILISATEUR.NAME A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.USER.NOM")	// Nom de l'utilisateur en cours d'exec
		Contenu_Variable = "<USER.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.USER.NAME")	// Nom de l'utilisateur en cours d'exec
		Contenu_Variable = "<USER.NAME A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.NOYAU.NOM")	// Nom du noyau en cours d'exec
		Contenu_Variable = "<NOYAU.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.NOYAU.NAME")	// Nom du noyau en cours d'exec
		Contenu_Variable = "<NOYAU.NAME A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.KERNEL.NOM")	// Nom du noyau en cours d'exec
		Contenu_Variable = "<KERNEL.NOM A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.KERNEL.NAME")	// Nom du noyau en cours d'exec
		Contenu_Variable = "<KERNEL.NAME A FAIRE>";
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.INST")	// Verifier presence pilote reseau
	{
		// ======================= SYSTEME : RESEAU =======================
		Contenu_Variable = texte(noyau().NETWORK_DRIVERCARD);
	}
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.LOCAL")	// Verifier presence du reseau local
		Contenu_Variable = texte(noyau().NETWORK_LOCAL);
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.GATEWAY")	// Verifier presence de la passerelle/routeur
		Contenu_Variable = texte(noyau().NETWORK_ROUTER);
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.INTERNET")	// Verifier presence du reseau internet
		Contenu_Variable = texte(noyau().NETWORK_INTERNET);
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.INTERNET_DNS")	// Verifier presence du reseau internet et DNS
		Contenu_Variable = texte(noyau().NETWORK_INTERNET_AND_DNS);
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.DRV")	// Nom du pilote utilise
		Contenu_Variable = "<Chuck norris>";
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.ACT")	// Activite en % du reseau
		Contenu_Variable = texte(abs(0));	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_activite()))
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.THREAD")	// Thread utilisant le reseau actuellement
		Contenu_Variable = "<Nom du thread utilisant le reseau/Thread name using network>";
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.REC")	// Nombre de paquets recus par secondes
		Contenu_Variable = texte(abs(0));	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_recu()))
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.SND")	// Nombre de paquets envoye par secondes
		Contenu_Variable = texte(abs(0));	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_envoye()))
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.ENV")	// Nombre de paquets envoye par secondes
		Contenu_Variable = texte(abs(0));	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_envoye()))
	else if (Buffer_lecture_VAR == "CPC.SYS.NET.CLT")	// Nombre de machines connectes
		Contenu_Variable = texte(abs(0));	// CPCDOS_INSTANCE.CPintiCore_INSTANCE.cpinti_get_net_machines()))
	else if (Buffer_lecture_VAR == "CPC.REP")	// Repertoire courant du noyau
	{
		// ======================= SYSTEME : Autres =======================
		Contenu_Variable = _REPERTOIRE_DU_NOYAU_;
	}
	else if (Buffer_lecture_VAR == "CPC.DIR")	// Repertoire courant du noyau
		Contenu_Variable = _REPERTOIRE_DU_NOYAU_;
	else if (Buffer_lecture_VAR == "CPC.REP.KRNL")	// Repertoire du KRNL
		Contenu_Variable = "KRNL";
	else if (Buffer_lecture_VAR == "CPC.REP.KRNL.INIT")	// Repertoire du KRNL\INIT
		Contenu_Variable = "KRNL\\INIT";
	else if (Buffer_lecture_VAR == "CPC.DIR.KRNL")	// Repertoire du KRNL
		Contenu_Variable = "KRNL";
	else if (Buffer_lecture_VAR == "CPC.DIR.KRNL.INIT")	// Repertoire du KRNL\INIT
		Contenu_Variable = "KRNL\\INIT";
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.SCR.CONS.X")
	{
		// ======================= AFFICHAGE =======================
		// CONSOLE
		Contenu_Variable = texte(systeme().get_Cons_X());
	}
	else if (Buffer_lecture_VAR == "CPC.SCR.CONS.Y")
		Contenu_Variable = texte(systeme().get_Cons_Y());
	else if (Buffer_lecture_VAR == "CPC.SCR.CONS.XY")
		Contenu_Variable = systeme().get_Cons_XY();
	else if (Buffer_lecture_VAR == "CPC.SCR.CONS.YX")
		Contenu_Variable = texte(systeme().get_Cons_Y(), "x", systeme().get_Resolution_X());
	else if (Buffer_lecture_VAR == "CPC.SCR.X")
	{
		// GRAPHIQUE
		Contenu_Variable = texte(systeme().get_Resolution_X());
	}
	else if (Buffer_lecture_VAR == "CPC.SCR.Y")
		Contenu_Variable = texte(systeme().get_Resolution_Y());
	else if (Buffer_lecture_VAR == "CPC.SCR.XY")
		Contenu_Variable = systeme().get_Resolution_XY();
	else if (Buffer_lecture_VAR == "CPC.SCR.YX")
		Contenu_Variable = texte(systeme().get_Resolution_Y(), "x", systeme().get_Resolution_X());
	else if (Buffer_lecture_VAR == "CPC.SCR.BITS")
		Contenu_Variable = texte(systeme().get_BitsparPixels());
	else if (Buffer_lecture_VAR == "CPC.SCR.MEM")
		Contenu_Variable = texte(systeme().get_EcranMemoire());
	else if (Buffer_lecture_VAR == "CPC.SCR.MEM.KO")
		Contenu_Variable = texte(floor(static_cast<double>(systeme().get_EcranMemoire()) / 1024));
	else if (Buffer_lecture_VAR == "CPC.SCR.MEM.MO")
		Contenu_Variable = texte(floor(static_cast<double>(systeme().get_EcranMemoire()) / 1024) / 1024);
	else if (Buffer_lecture_VAR == "CPC.SCR.HZ")
		Contenu_Variable = texte(systeme().get_EcranHZ());
	else if (Buffer_lecture_VAR == "CPC.SCR.DRV")
		Contenu_Variable = systeme().get_EcranDRV();
	else if (Buffer_lecture_VAR == "CPC.SCR.PTR")
		Contenu_Variable = texte(reinterpret_cast<uint32_t>(systeme().get_EcranPTR()));
	else if (Buffer_lecture_VAR == "CPC.SCR.MODE")
		Contenu_Variable = texte(systeme().get_ResolutionMode());
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.VER")
	{
		// ======================= CPCDOS =======================
		Contenu_Variable = texte(_VERSION_MAJEUR, " ", _VERSION_MINEUR, " CCP:", _VERSION_CCP, " CONSOLE:", _VERSION_CONSOLE, " SCI:", _VERSION_SCI, " DATE:", _VERSION_DATEV);
	}
	else if (Buffer_lecture_VAR == "CPC.VER.BUILD")
		Contenu_Variable = _VERSION_BUILD;
	else if (Buffer_lecture_VAR == "CPC.VER.MAJ")
		Contenu_Variable = _VERSION_MAJEUR;
	else if (Buffer_lecture_VAR == "CPC.VER.MIN")
		Contenu_Variable = _VERSION_MINEUR;
	else if (Buffer_lecture_VAR == "CPC.VER.DATE")
		Contenu_Variable = _VERSION_DATEV;
	else if (Buffer_lecture_VAR == "CPC.VER.CCP")
		Contenu_Variable = _VERSION_CCP;
	else if (Buffer_lecture_VAR == "CPC.VER.SCI")
		Contenu_Variable = _VERSION_SCI;
	else if (Buffer_lecture_VAR == "CPC.VER.CONSOLE")
		Contenu_Variable = _VERSION_CONSOLE;
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.##")
		Contenu_Variable.vider();
	else if (Buffer_lecture_VAR == "CPC.ABOUT")
		Contenu_Variable = _ABOUT;
	else	// Pas trouve, on quitte
	{
		if (en_francais())
			resultat = " #Fonction Cpcdos non disponible#";
		else
			resultat = " #Cpcdos function not avaiable#";
		return static_cast<Chaine&&>(resultat);
	}

	resultat = Contenu_Variable;

	sortir_section_critique();
	return static_cast<Chaine&&>(resultat);
}

Chaine _SHELL_Cpcdos_OSx__::Recherche_Fonction_CPCDOS(Chaine&& CCP_Fonction_EXEC, Chaine&& Arguments, int32_t /* P1 */, int32_t NIVEAU_CCP, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID, Chaine&& RetourVAR)
{
	Chaine resultat;
	// Cette fonction permet d'executer une fonction Cpcdos interne depuis le CpcdosC+ (Apres avoir declare!)
	// CCP_Fonction_EXEC 	= Nom de la fonction (non sensible a la case))
	// Arguments			= Les arguments
	// P1					= non utilise
	// Retourne le resultat en string

	double _CLE_ = noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
	int32_t Position_1erParenthese = Arguments.cherche("(");
	int32_t Position_2emParenthese = Arguments.cherche_fin(")");

	// Declarer les attributs qui vont permettre la recherche
	int32_t Pos_Virgule_DEBUT = 0;
	int32_t Pos_Virgule_FIN = 0;

	int32_t CCP_Fonction_ARGS_N = 0;
	Chaine CCP_Fonction_ARGS[MEMOIRE_CCP._MAX_FONCTION_ARGS + 1];
	Chaine CCP_Fonction_DATA[MEMOIRE_CCP._MAX_FONCTION_ARGS + 1];
	Chaine Message_erreur;

	{
		// Recuperer les arguments pour les placer dans un tableau
		if (Position_1erParenthese == Position_2emParenthese - 1)
		{
			// S'il s'agit d'une fonction sans arguments
			if (debogage())
				journal(selon_langue("[CpcdosC+] Recherche : Fonction sans arguments.", "[CpcdosC+] Search : Function without arguments."), dbg().Couleur_SURBRILLE, SIMPLE, RetourVAR.texte());
		}
		else
		{
			if (debogage())
				journal(selon_langue("[CpcdosC+] Recherche : Fonction avec argument(s).", "[CpcdosC+] Search : Function with argument(s)."), dbg().Couleur_SURBRILLE, SIMPLE, RetourVAR.texte());
			// Une fonction avec 1 ou plusieurs arguments
			for (int32_t Boucle_ARGS = 1; Boucle_ARGS <= MEMOIRE_CCP._MAX_FONCTION_ARGS; Boucle_ARGS++)
			{
				// Recuperer les positions
				Pos_Virgule_DEBUT = Pos_Virgule_FIN + 1;
				Pos_Virgule_FIN = Arguments.cherche(",", Pos_Virgule_DEBUT);

				// Verifier la presence d'une vigule
				if (Pos_Virgule_FIN > 0)
				{
					// Virgule presente!
					CCP_Fonction_ARGS[Boucle_ARGS] = Arguments.milieu(Pos_Virgule_DEBUT, Pos_Virgule_FIN - Pos_Virgule_DEBUT).sans_espaces_gauche();
				}
				else
				{
					// Hop on recupere le dernier argument avant la parenthese
					CCP_Fonction_ARGS[Boucle_ARGS] = Arguments.milieu(Pos_Virgule_DEBUT, Position_2emParenthese - Pos_Virgule_DEBUT).sans_espaces_gauche();

					// Ah .. C'est finis mon gros ;)
					CCP_Fonction_ARGS_N = Boucle_ARGS;
					break;
				}
			}
		}

		// On recupere si possible les donnees des variables
		for (int32_t boucle_rempl = 0; boucle_rempl <= CCP_Fonction_ARGS_N; boucle_rempl++)
		{
			Chaine Test_Remplace;
			// Si c'est une variable

			if (Arguments.cherche_fin("%") > Arguments.cherche("%"))
			{
				Test_Remplace = CCP_Rempl_VAR(Chaine(CCP_Fonction_ARGS[boucle_rempl]), NIVEAU_CCP, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID, Chaine(RetourVAR));

				// Si ce n'est pas une variable, alors se sont des donnees brutes ?
				if (Test_Remplace != noyau()._CONTENU_IMPROPABLE)
				{
					// On recupere les donnees
					CCP_Fonction_DATA[boucle_rempl] = Test_Remplace;
				}
				else
				{
					Message_erreur = ERRAVT("AVT_008", 0);
					journal(en_francais()
						? texte("[CpcdosC+] AVT_008:", Message_erreur, " --> '", CCP_Fonction_ARGS[boucle_rempl], "' depuis l'appel de fonction ", CCP_Fonction_EXEC, ". (KRNL_ID:", Auth_Kernel, " OS:", Auth_OS, " USER:", Auth_Utilisateur, " PID:", Auth_PID, " TID:", Auth_TID, ") CleID: &", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10))
						: texte("[CpcdosC+] AVT_008:", Message_erreur, " --> '", CCP_Fonction_ARGS[boucle_rempl], "' from calling function ", CCP_Fonction_EXEC, ". (KRNL_ID:", Auth_Kernel, " OS:", Auth_OS, " USER:", Auth_Utilisateur, " PID:", Auth_PID, " TID:", Auth_TID, ") CleID: &", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10)), dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE, RetourVAR.texte());
				}
			}
			else
			{
				// Donnees/arguments brutes
				CCP_Fonction_DATA[boucle_rempl] = CCP_Fonction_ARGS[boucle_rempl];
			}
		}

		if (debogage())
			journal(en_francais()
				? texte("[CpcdosC+] Appelle de la fonction '", CCP_Fonction_EXEC, "()'...")
				: texte("[CpcdosC+] Calling function '", CCP_Fonction_EXEC, "()'..."), dbg().Couleur_Normal, DATE, RetourVAR.texte());

	}

	int32_t ERR_NB_ARG_MIN = 0;
	int32_t ERR_NB_ARG_MAX = 0;
	int32_t ERR_NB_ARG_ACT = 0;

	{
		{
			// ==================================== FONCTION CPCDOS ====================================

			// ----- MANIPULATION DE CHAINES -------

			// ** INSTR : Chercher position caractere(s) dans une chaine
			if (CCP_Fonction_EXEC == "CPC.INSTR")
			{
				if (CCP_Fonction_ARGS_N == 2)
				{

					// INSTR(CHAINE SOURCE, CARACTERE(S) A CHERCHER)
					resultat = texte(CCP_Fonction_DATA[1].cherche(CCP_Fonction_DATA[2]));
					goto fin_scope2;
				}
				else if (CCP_Fonction_ARGS_N == 3)
				{

					// INSTR(POSITION DEBUT, CHAINE SOURCE, CARACTERE(S) A CHERCHER)
					resultat = texte(CCP_Fonction_DATA[2].cherche(CCP_Fonction_DATA[3], arrondi(CCP_Fonction_DATA[1].valeur())));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 2;
					ERR_NB_ARG_MAX = 3;
					goto fin_scope;
				}
			}

			// ** INSTR : Chercher position caractere(s) dans une chaine DEPUIS LA FIN
			if (CCP_Fonction_EXEC == "CPC.INSTRREV")
			{
				if (CCP_Fonction_ARGS_N == 2)
				{

					// INSTR(CHAINE SOURCE, CARACTERE(S) A CHERCHER)
					resultat = texte(CCP_Fonction_DATA[1].cherche_fin(CCP_Fonction_DATA[2]));
					goto fin_scope2;
				}
				else if (CCP_Fonction_ARGS_N == 3)
				{

					// INSTR(POSITION DEBUT, CHAINE SOURCE, CARACTERE(S) A CHERCHER)
					resultat = texte(CCP_Fonction_DATA[1].cherche_fin(CCP_Fonction_DATA[2], arrondi(CCP_Fonction_DATA[3].valeur())));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 2;
					ERR_NB_ARG_MAX = 3;
					goto fin_scope;
				}
			}

			// ** MID : Recupere un bloc de texte a partir a partir des positions
			if (CCP_Fonction_EXEC == "CPC.MID")
			{
				if (CCP_Fonction_ARGS_N == 2)
				{

					// MID(CHAINE SOURCE, POSITION DEBUT)
					resultat = CCP_Fonction_DATA[1].milieu(arrondi(CCP_Fonction_DATA[2].valeur()));
					goto fin_scope2;
				}
				else if (CCP_Fonction_ARGS_N == 3)
				{

					// MID(CHAINE SOURCE, POSITION DEBUT, POSITION FIN RELATIF)
					resultat = CCP_Fonction_DATA[1].milieu(arrondi(CCP_Fonction_DATA[2].valeur()), arrondi(CCP_Fonction_DATA[3].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 2;
					ERR_NB_ARG_MAX = 3;
					goto fin_scope;
				}
			}

			// ** MIDA : Recupere un bloc de texte a partir a partir des positions ABSOLUE
			if (CCP_Fonction_EXEC == "CPC.MIDA")
			{
				if (CCP_Fonction_ARGS_N == 2)
				{

					// MID(CHAINE SOURCE, POSITION DEBUT)
					resultat = CCP_Fonction_DATA[1].milieu(arrondi(CCP_Fonction_DATA[2].valeur()));
					goto fin_scope2;
				}
				else if (CCP_Fonction_ARGS_N == 3)
				{

					// MID(CHAINE SOURCE, POSITION DEBUT, POSITION FIN RELATIF)
					resultat = CCP_Fonction_DATA[1].milieu(arrondi(CCP_Fonction_DATA[2].valeur()), arrondi(CCP_Fonction_DATA[3].valeur() - CCP_Fonction_DATA[2].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 2;
					ERR_NB_ARG_MAX = 3;
					goto fin_scope;
				}
			}

			// ** STING : Repeter un caractere x fois
			if (CCP_Fonction_EXEC == "CPC.STR")
			{
				if (CCP_Fonction_ARGS_N == 2)
				{

					// STR(CHAINE SOURCE, Nombre de repetitions)
					resultat = repeter(arrondi(CCP_Fonction_DATA[2].valeur()), CCP_Fonction_DATA[1]);
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 2;
					ERR_NB_ARG_MAX = 2;
					goto fin_scope;
				}
			}

			// ** LEN : Obtenir la taille d'une chaine
			if (CCP_Fonction_EXEC == "CPC.LEN" || CCP_Fonction_EXEC == "CPC.TAILLE")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{
					resultat = texte(CCP_Fonction_DATA[1].longueur());

					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** MAJ : Convertir une chaine en MAJuscule
			if (CCP_Fonction_EXEC == "CPC.MAJ")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = CCP_Fonction_DATA[1].majuscules();
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** MIN : Convertir une chaine en MINuscules
			if (CCP_Fonction_EXEC == "CPC.MIN")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = CCP_Fonction_DATA[1].minuscules();
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** SIGNE ou SIGN : Connaitre le signe d'un nombre
			if (CCP_Fonction_EXEC == "CPC.SIGNE" || CCP_Fonction_EXEC == "CPC.SIGN")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(signe(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ----- CONVERSIONS NUMERIQUES -------

			// ** INT/LONG : Convertir en valeur entiere (32 bits)
			if (((CCP_Fonction_EXEC == "CPC.INT" || CCP_Fonction_EXEC == "CPC.INTEGER") || CCP_Fonction_EXEC == "CPC.ENTIER") || CCP_Fonction_EXEC == "CPC.LONG")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(arrondi(partie_entiere(CCP_Fonction_DATA[1].valeur())));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** FRAC : Recuperer les chiffres APRES la virgule
			if ((CCP_Fonction_EXEC == "CPC.FRAC" || CCP_Fonction_EXEC == "CPC.FRAC") || CCP_Fonction_EXEC == "CPC.ENTIER")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(partie_decimale(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** VAL : Convertir une valeur (&B : Binaire / &O : Octale / &H : Hexa) en decimale)
			if (CCP_Fonction_EXEC == "CPC.VAL")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					// COMPATIBILITE : Remplace le "0x" par "&h"
					if (CCP_Fonction_DATA[1].majuscules().cherche("0X") > 0)
						CCP_Fonction_DATA[1] = noyau().remplacer_Caractere(CCP_Fonction_DATA[1].majuscules(), "0X", "&h");

					resultat = texte(CCP_Fonction_DATA[1].valeur());
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** CHR : Convertir une valeur en caractere ASCII
			if ((CCP_Fonction_EXEC == "CPC.CHR" || CCP_Fonction_EXEC == "CPC.CAR") || CCP_Fonction_EXEC == "CPC.CARACTERE")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = caractere(arrondi(floor(CCP_Fonction_DATA[1].valeur())));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** ASC : Convertir une valeur en caractere ASCII
			if (CCP_Fonction_EXEC == "CPC.ASC" || CCP_Fonction_EXEC == "CPC.ASCII")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(CCP_Fonction_DATA[1].code());
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** HEX : Convertir en valeur ENTIER (INTEGER)
			if (((CCP_Fonction_EXEC == "CPC.HEX" || CCP_Fonction_EXEC == "CPC.HEXA") || CCP_Fonction_EXEC == "CPC.HEXADECIMAL") || CCP_Fonction_EXEC == "CPC.HEXADECIMALE")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = Chaine::hexa(CCP_Fonction_DATA[1].valeur());
					goto fin_scope2;
				}
				else if (CCP_Fonction_ARGS_N == 2)
				{
					resultat = Chaine::hexa(CCP_Fonction_DATA[1].valeur(), arrondi(floor(CCP_Fonction_DATA[2].valeur())));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 2;
					goto fin_scope;
				}
			}

			// ** ABS : Convertir en valeur ABSOLUE
			if (CCP_Fonction_EXEC == "CPC.ABS")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(fabs(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ----- FONCTIONS MATHEMATIQUES -------

			// ** LOG : Obtenir la valeur LOGARITHMIQUE
			if (CCP_Fonction_EXEC == "CPC.LOG")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(logarithme(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** EXP : Obtenir la valeur EXPONENTIEL
			if (CCP_Fonction_EXEC == "CPC.EXP")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(exponentielle(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** SQR : Obtenir la valeur Racine carre
			if (CCP_Fonction_EXEC == "CPC.SQR" || CCP_Fonction_EXEC == "CPC.RAC")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(sqrt(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** COS : Cosinus
			if (CCP_Fonction_EXEC == "CPC.COS")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(cosinus(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** ACOS : ArcCosinus
			if (CCP_Fonction_EXEC == "CPC.ACOS")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(arc_cosinus(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** SIN : Sinus
			if (CCP_Fonction_EXEC == "CPC.SIN")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(sinus(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** ASIN : ArcSinus
			if (CCP_Fonction_EXEC == "CPC.ASIN")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(arc_sinus(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** TAN : Tangeante
			if (CCP_Fonction_EXEC == "CPC.TAN")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(tangente(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** ATAN : ArcTangeante
			if (CCP_Fonction_EXEC == "CPC.ATAN")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(arc_tangente(CCP_Fonction_DATA[1].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** ATAN : ArcTangeante d'un ratio
			if (CCP_Fonction_EXEC == "CPC.ATAN")
			{
				if (CCP_Fonction_ARGS_N == 2)
				{

					resultat = texte(arc_tangente(CCP_Fonction_DATA[1].valeur(), CCP_Fonction_DATA[2].valeur()));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 2;
					ERR_NB_ARG_MAX = 2;
					goto fin_scope;
				}
			}

			// ----- AUTRES FONCTIONS INTERNE -------

			// ** FICHIER_EXISTE ou FILE_EXIST : Tester l'existence d'un fichier
			if (CCP_Fonction_EXEC == "CPC.FICHIER_EXISTE" || CCP_Fonction_EXEC == "CPC.FILE_EXIST")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{
					if (noyau().Fichier_Existe(Chaine(CCP_Fonction_DATA[1])))
						resultat = texte(1);	// Fichier existe
					else
						resultat = texte(0);	// Fichier existe pas
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** TAILLE_FICHIER FILE_SIZE : Obtenir la taille d'un fichier
			if (CCP_Fonction_EXEC == "CPC.TAILLE_FICHIER" || CCP_Fonction_EXEC == "CPC.FILE_SIZE")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(noyau().Taille_Fichier(Chaine(CCP_Fonction_DATA[1])));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** LIRE_FICHIER READ_FILE : Obtenir le contenu complet d'un fichier
			if (CCP_Fonction_EXEC == "CPC.LIRE_FICHIER" || CCP_Fonction_EXEC == "CPC.READ_FILE")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = noyau().Lire_fichier_complet(Chaine(CCP_Fonction_DATA[1]));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** LIRE_FICHIER READ_FILE : Obtenir le contenu complet d'un fichier
			if (CCP_Fonction_EXEC == "CPC.NET.PING")
			{
				if (CCP_Fonction_ARGS_N == 1)
				{

					resultat = texte(noyau().RESEAU_INSTANCE.Ping(CCP_Fonction_DATA[1], _CLE_));
					goto fin_scope2;
				}
				else
				{
					// Erreur !
					ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N;
					ERR_NB_ARG_MIN = 1;
					ERR_NB_ARG_MAX = 1;
					goto fin_scope;
				}
			}

			// ** Executer un fichier CpcdosC+ avec des arguments
			// IF CCP_Fonction_EXEC = "CPC.EXECUTION" Then
			// IF CCP_Fonction_ARGS_N = 1 Then

			// CCP_Fonction_DATA(1)
			// CPCDOS_INSTANCE.SHELLCCP_INSTANCE.CpcdosCP_SHELL(", This._CLE_, 3, 0, " , _CLE_)

			// Recherche_Fonction_CPCDOS =
			// Exit _scope2
			// ELSE
			// ' Erreur !
			// ERR_NB_ARG_ACT = CCP_Fonction_ARGS_N
			// ERR_NB_ARG_MIN = 1
			// ERR_NB_ARG_MAX = 1
			// Exit _scope2, _scope
			// END IF

			// End if

		}
		fin_scope2:;
		// et quitter
		return static_cast<Chaine&&>(resultat);

		// et afficher l'erreur
	}
	fin_scope:;

	journal(texte("Le nombre d'arguments pour ", CCP_Fonction_EXEC, " est MAX:", ERR_NB_ARG_MAX, " MIN:", ERR_NB_ARG_MIN, ", vous avez mis ", ERR_NB_ARG_ACT, " argument(s)"), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourVAR.texte());

	return Chaine("#ERRARGN");
}

Chaine _SHELL_Cpcdos_OSx__::CCP_Function(const Chaine& Commande, ChaineFB& Fichier, double _CLE_, int32_t NIVEAU_CCP, int32_t P3, const Chaine& P4)
{
	// Cette fonction permet d'executer des fonctions CpcdosC+ utile pour la programmation

	// Indiquer au sheduler qu'on se trouve dans une grosse fonction gourmande
	// CPCDOS_INSTANCE.En_Charge(true)

	int32_t Position_Fonction = Commande.majuscules().cherche("/F:") + 3;
	int32_t Position_1erParenthese = Commande.cherche("(");
	int32_t Position_2emParenthese = Commande.cherche(")");
	Chaine RetourCCP;
	Chaine NomFonction = Commande.milieu(Position_Fonction, Position_1erParenthese - Position_Fonction);

	Chaine Arguments = Commande.milieu(Position_1erParenthese + 1, Position_2emParenthese - (Position_1erParenthese + 1));
	Chaine Contenu_Retour_Fonction;
	Chaine commande_Finale(Commande);

	// OPTIMISATION !!
	// IF Instr(Ucase(MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table)), "CPC.") > 0 Then
	// C'est une fonction declare qui appartient au noyau

	// IF Arguments_CCP_FONCT_exec = "" Then

	// Si il n'y a pas d'arguments, on cherche si c'est pas une fonction VAR
	// Retour_Fonction_ = Recherche_Fonction_Var(MEMOIRE_CCP.TAB_FONCTION_CCP_NOM(Boucle_table))

	if (Fichier.vide())
	{

		int32_t Deja_Trouve = 0;
		Chaine Fonction_a_test = commande_Finale.milieu(commande_Finale.majuscules().cherche("/F:") + 3);
		Fonction_a_test = Fonction_a_test.milieu(1, Fonction_a_test.cherche("(") - 1);

		for (int32_t Boucle_Cherche = 1; Boucle_Cherche <= MEMOIRE_CCP._MAX_FONCTION_PUBLIC; Boucle_Cherche++)
		{
			if (MEMOIRE_CCP.TAB_FONCTION_CCP_NOM[Boucle_Cherche].cherche(Fonction_a_test.majuscules()) > 0 && commande_Finale.cherche(")") > commande_Finale.cherche("("))
			{
				Fichier = MEMOIRE_CCP.TAB_FONCTION_CCP_SRC[Boucle_Cherche];

				// Executer le /FN de l'executeur CpcdosC+
				RetourCCP = CpcdosCP_SHELL(texte("EXE/ ", Fichier, " /FN:", NomFonction, "(", Arguments, ")->", _CLE_), _CLE_, NIVEAU_CCP, P3, Chaine(P4));
				Deja_Trouve = 1;
				break;
			}
		}

		if (Deja_Trouve == 0)
		{
			// S'il y a pas de fichier (Genre ecrit depuis la console ccp)
			// on lui donne un fichier vide pour ne pas bloquer les fonctions

			Fichier = texte(Recherche_Fonction_Var("CPC.REP.KRNL", _CLE_), "\\NULL.CPC");

			// Executer le /FN de l'executeur CpcdosC+
			RetourCCP = CpcdosCP_SHELL(texte("##FONCTION=:", Fichier, ":=##EXE/ ", Fichier, " /FN:", NomFonction, "(", Arguments, ")->", _CLE_), _CLE_, NIVEAU_CCP, P3, Chaine(P4));
		}
	}
	else
	{
		// Executer le /FN de l'executeur CpcdosC+
		RetourCCP = CpcdosCP_SHELL(texte("EXE/ ", Fichier, " /FN:", NomFonction, "(", Arguments, ")->", _CLE_), _CLE_, NIVEAU_CCP, P3, Chaine(P4));
	}

	// Recuperer le contenu du retour de fonction si presente
	if (RetourCCP.cherche("FONCTION-RETOUR:") > 0)
	{
		Contenu_Retour_Fonction = RetourCCP.milieu(17);
		commande_Finale = texte(Commande.milieu(1, Position_Fonction - 4), Contenu_Retour_Fonction);
	}
	else
	{
		// Simplement enlever le /F: ...
		commande_Finale = Commande.milieu(1, Position_Fonction - 4);
	}

	if (RetourCCP == "ERR_050")
		return Chaine(RetourCCP);
	else
		return Chaine(commande_Finale);

	// Indiquer au sheduler qu'on viens de quitter cette fonction gourmande
	// CPCDOS_INSTANCE.En_Charge(false)
}

Chaine _SHELL_Cpcdos_OSx__::get_DonneesQuotesPROP_GUI(const Chaine& Donnees)
{
	// Cette fonction permet de recuperer les donnees qui se trouve entre les
	// quotes dans les commandes CpcdosC+ du type proprietes graphiques
	// Donnees 	= Contenant la commande du type ' = "Valeur" '
	// Retourne
	// OK 		= une chaine de caracteres
	// -1~#ERR	= Erreur!

	int32_t PositionEgale = Donnees.cherche("=");
	int32_t PositionQuote1 = Donnees.cherche("\"");
	int32_t PositionQuote2 = Donnees.cherche_fin("\"");
	Chaine Message_erreur;
	// Verifier les bonnes positions
	if (PositionEgale < PositionQuote1 && PositionQuote1 < PositionQuote2)
	{
		// Le '=' est avant les deux '""'
		if (PositionQuote1 != PositionQuote2)
		{
			// Si le premier " N'EST PAS a la meme positon que la 2eme "
			// ce qui veut dire qu'il y en a 2 de position differentes.
			if (PositionQuote1 < PositionQuote2)
			{
				// Egalite quasiment toujours vraie
				// On recupere le contenu des quotes

				return Donnees.milieu(PositionQuote1 + 1, PositionQuote2 - (PositionQuote1 + 1));
			}
		}
		else
		{
			// Il y a qu'une seule quote
			return Chaine("-1~#ERR");
		}
	}
	else
	{
		// Unes des quotes sont places avant le '='
		return Chaine("-1~#ERR");
	}
	return Chaine();
}

Chaine _SHELL_Cpcdos_OSx__::CCP_Calcul(const Chaine& Commande)
{
	// Cette fonction permet d'effectuer des calculs si elle suit du Parametre /C
	// Style d'algorithme calculatoire en ligne

	// Petit bemol : Probleme soustraction d'un nombre negatif
	// Pas possible de placer du texte APRES l'operation

	int32_t PositionSlashCP_CMD = Commande.majuscules().cherche("/C(");
	Chaine Resultat_Final = Commande.milieu(Commande.majuscules().cherche("/C("));
	int32_t PositionSlashCP = Resultat_Final.majuscules().cherche("/C(");	// Premier
	int32_t EspaceDansAlgo = 0;
	int32_t PosOperateur = 0;

	Chaine CapurePartie1;
	Chaine CapurePartie2;

	for (int32_t BoucleCalc = 1; BoucleCalc <= 1024; BoucleCalc++)
	{
		EspaceDansAlgo = Resultat_Final.cherche(" ");
		if (EspaceDansAlgo > 0)
		{
			// Capturer avant l'espace
			CapurePartie1 = Resultat_Final.milieu(1, EspaceDansAlgo - 1);

			// Et apres l'espace
			CapurePartie2 = Resultat_Final.milieu(EspaceDansAlgo + 1);

			// Puis assembler les deux morceaux
			Resultat_Final = texte(CapurePartie1, CapurePartie2);
		}
		else if (EspaceDansAlgo == 1)
		{
			// Si l'espace est au debut
			Resultat_Final = Resultat_Final.milieu(2);
		}
		else
		{
			// Il y a plus d'espaces on repart!
			break;
		}
	}

	int32_t Continuue = 0;
	if (PositionSlashCP > 0)	// Dernier
	{
		int32_t Action = 0;	// 1:* 2:/ 3:+ 4:-
		int32_t PosOperateur_AP = 0;
		int32_t PosOperateur_AV = 0;
		int32_t AjoutLeSigneMoins = 0;

		// Va chercher le dernier '('
		int32_t DerniereParenthese = 0;
		int32_t ProchaineParenthese = 0;
		Chaine AlgoCapture;
		Chaine AlgoCapture_AV;

		for (int32_t Boucle_Operation = 1; Boucle_Operation <= 1024; Boucle_Operation++)
		{
			EspaceDansAlgo = 0;
			PosOperateur = 0;
			CapurePartie1.vider();
			CapurePartie2.vider();
			AjoutLeSigneMoins = 0;
			DerniereParenthese = Resultat_Final.cherche_fin("(") + 1;
			ProchaineParenthese = Resultat_Final.cherche(")", DerniereParenthese);

			// Si elle est presente alors on va chercher le premier ')' APRES cette derniere trouvaille
			if (DerniereParenthese > 0)
			{
				// Recherche AVEC parenthese
				if (ProchaineParenthese > 0)
					AlgoCapture = Resultat_Final.milieu(DerniereParenthese, ProchaineParenthese - DerniereParenthese);
			}
			if (AlgoCapture.longueur() < 3)	// SECURITE:S'il reste 1 ou 2 chiffres ou 1 chiffre et 1 signe alors on quitte
				break;

			Action = 0;
			// On commence par chercher un multiplicateur "*"
			PosOperateur = AlgoCapture.cherche("*");
			if (PosOperateur <= 0)
			{
				PosOperateur = AlgoCapture.cherche("/");
				if (PosOperateur <= 0)
				{
					PosOperateur = AlgoCapture.cherche("+");
					if (PosOperateur <= 0)
					{
						PosOperateur = AlgoCapture.cherche("-");
						if (PosOperateur <= 0)
							Action = 0;
						else
						{
							// On appliquera la soustraction
							Action = 4;
						}
					}
					else
					{
						// On appliquera l'addition
						Action = 3;
					}
				}
				else
				{
					// On appliquera la division
					Action = 2;
				}
			}
			else
			{
				// On appliquera la multiplication
				Action = 1;
			}
			// si marqueur non present
			if (PosOperateur_AV != -2316)
			{
				PosOperateur_AP = 0;
				PosOperateur_AV = 0;
			}
			else
			{
				PosOperateur = PosOperateur_AP;
				PosOperateur_AV = 0;
				PosOperateur_AP = 0;
				if (AlgoCapture.cherche("-") == 1)
				{
					Action = 3;
					AjoutLeSigneMoins = 1;
				}
			}

			int32_t AjoutDoubleSigne = 0;
			if (AlgoCapture.cherche("*-") > 0)
			{
				Action = 1;
				AjoutDoubleSigne = 1;
				// J'essaie de faire une exclusion sur les *- /- +- --
				// Donc il faut compater capturepartie1 et 2 pour voir s'il sont corrects
				// EQ : /c(8 * (-5 * 5))
			}
			if (PosOperateur < 2)	// l'operateur au debut comme le '-'
			{
				// Dim AvaitContinue as integer = Continuue
				if (Continuue == 3)
					break;
				Continuue = 3;
				// Verifier si il y a pas d'autres signe
				if (Resultat_Final.cherche("*", DerniereParenthese) > 0)
					Continuue = 1;
				if (Resultat_Final.cherche("/", DerniereParenthese) > 0)
					Continuue = 1;
				if (Resultat_Final.cherche("+", DerniereParenthese) > 0)
					Continuue = 1;
				if (Resultat_Final.cherche("-", DerniereParenthese) > DerniereParenthese)
					Continuue = 1;
				// Si present, on quitte
				// (4 * (-8 * 8) + 4 - 3) = -255 PROBLEME!!
				// Sinon on continue
			}

			int32_t Tableau_PosOP[9] = {};
			// On definit sur quoi quel operateur on va appliquer l'action

			Tableau_PosOP[1] = AlgoCapture.cherche("*", PosOperateur + 1 + AjoutDoubleSigne);
			Tableau_PosOP[2] = AlgoCapture.cherche("/", PosOperateur + 1 + AjoutDoubleSigne);
			Tableau_PosOP[3] = AlgoCapture.cherche("+", PosOperateur + 1 + AjoutDoubleSigne);
			Tableau_PosOP[4] = AlgoCapture.cherche("-", PosOperateur + 1 + AjoutDoubleSigne);
			Tableau_PosOP[5] = AlgoCapture.cherche_fin("*", PosOperateur - 1);
			Tableau_PosOP[6] = AlgoCapture.cherche_fin("/", PosOperateur - 1);
			Tableau_PosOP[7] = AlgoCapture.cherche_fin("+", PosOperateur - 1);
			Tableau_PosOP[8] = AlgoCapture.cherche_fin("-", PosOperateur - 1);
			int32_t PlusPetit = 255;
			int32_t PlusGrand = 0;
			int32_t Boucle_PosOP = 0;
			for (Boucle_PosOP = 1; Boucle_PosOP <= 8; Boucle_PosOP++)
			{
				if (Boucle_PosOP < 5)
				{
					if (Tableau_PosOP[Boucle_PosOP] > 0)
					{
						if (Tableau_PosOP[Boucle_PosOP] < PlusPetit)
							PlusPetit = Tableau_PosOP[Boucle_PosOP];
					}
				}
				else
				{
					if (Tableau_PosOP[Boucle_PosOP] > 0)
					{
						if (Tableau_PosOP[Boucle_PosOP] > PlusGrand)
							PlusGrand = Tableau_PosOP[Boucle_PosOP];
					}
				}
			}
			PosOperateur_AP = PlusPetit;
			PosOperateur_AV = PlusGrand;
			if (PosOperateur == 0)
			{
				if (PosOperateur_AP == 255)
				{
					if (PosOperateur_AV == 0)
						break;
				}
			}

			// S'il n'y a plus d'operations a effectuer donc on quitte :)
			if (PosOperateur <= 0)
			{
				// On recupere les deux cotes afin de supprimer ce '/C'
				CapurePartie1 = AlgoCapture.milieu(1, PositionSlashCP - 1);
				CapurePartie2 = AlgoCapture.milieu(PositionSlashCP + 3);

				// On rassemble et hop!
				Resultat_Final = texte(CapurePartie1, CapurePartie2);
				break;
			}

			// On recupere le premier chiffre
			AlgoCapture_AV = texte(AlgoCapture, ")");
			if (PosOperateur_AV > 0)
				CapurePartie1 = AlgoCapture.milieu(PosOperateur_AV + 1, PosOperateur - PosOperateur_AV - 1);
			else
			{
				CapurePartie1 = AlgoCapture.milieu(1, PosOperateur - 1);
				if (CapurePartie1.vide())
				{
					if (Tableau_PosOP[4] > 0)
					{
						// creer temporairement un marqueur
						// PosOperateur_AP = PosOperateur_AP
						PosOperateur_AV = -2316;
					}
				}
			}
			if (CapurePartie1.valeur() == 0)
				CapurePartie1 = "0";
			// On recupere le deuxieme chiffre

			if (PosOperateur_AP < 255)
			{
				if (PosOperateur_AP > PosOperateur + 1)
				{
					if (PosOperateur_AP > 0)
						CapurePartie2 = AlgoCapture.milieu(PosOperateur + 1, PosOperateur_AP - PosOperateur - 1);
					else
						CapurePartie2 = AlgoCapture.milieu(PosOperateur + 1);
				}
				else
					CapurePartie2 = AlgoCapture.milieu(PosOperateur + 1);
			}
			else
				CapurePartie2 = AlgoCapture.milieu(PosOperateur + 1);
			if (AjoutLeSigneMoins == 1)
			{
				CapurePartie1 = texte("-", CapurePartie1);
				AjoutLeSigneMoins = 0;
			}

			if (CapurePartie1.majuscules() == "/C(*")
				CapurePartie1 = "0";
			if (CapurePartie1.majuscules() == "/C(/")
				CapurePartie1 = "0";
			if (CapurePartie1.majuscules() == "/C(+")
				CapurePartie1 = "0";
			if (CapurePartie1.majuscules() == "/C(-")
				CapurePartie1 = "0";
			// (4 * (-8 * 8) + 4 - 3) = -255
			// Et on applique le calcul!
			if (AlgoCapture.majuscules().cherche("-") == 1)
			{
				if (Action == 3)	// si le '-' est au debut
					Action = 4;
			}

			if (Action == 1)
				AlgoCapture = texte(CapurePartie1.valeur() * CapurePartie2.valeur());
			else if (Action == 2)
				AlgoCapture = texte(CapurePartie1.valeur() / CapurePartie2.valeur());
			else if (Action == 3)
				AlgoCapture = texte(CapurePartie1.valeur() + CapurePartie2.valeur());
			else if (Action == 4)
				AlgoCapture = texte(CapurePartie1.valeur() - CapurePartie2.valeur());

			int32_t RefPasse = 0;
			Chaine P1_Calc;
			if (PosOperateur_AV > 0)
			{
				P1_Calc = Resultat_Final.milieu(1, DerniereParenthese + PosOperateur_AV - 1);
				if (P1_Calc.cherche_fin("(") >= P1_Calc.longueur())
					P1_Calc = P1_Calc.milieu(1, P1_Calc.longueur() - 1);
			}
			else
			{
				P1_Calc = Resultat_Final.milieu(1, DerniereParenthese - 1);
				if (P1_Calc.cherche_fin("(") >= P1_Calc.longueur())
				{
					if (P1_Calc.cherche_fin("C(") >= P1_Calc.longueur() - 1)
					{
						// P1_Calc = MID(P1_Calc, 1, Len(P1_Calc) - 1)
						RefPasse = 1;
					}
					else if (P1_Calc.cherche_fin("*(") >= P1_Calc.longueur() - 1)
					{
						RefPasse = 1;
						P1_Calc = P1_Calc.milieu(1, P1_Calc.longueur() - 1);
					}
					else if (P1_Calc.cherche_fin("/(") >= P1_Calc.longueur() - 1)
					{
						RefPasse = 1;
						P1_Calc = P1_Calc.milieu(1, P1_Calc.longueur() - 1);
					}
					else if (P1_Calc.cherche_fin("+(") >= P1_Calc.longueur() - 1)
					{
						RefPasse = 1;
						P1_Calc = P1_Calc.milieu(1, P1_Calc.longueur() - 1);
					}
					else if (P1_Calc.cherche_fin("-(") >= P1_Calc.longueur() - 1)
					{
						RefPasse = 1;
						P1_Calc = P1_Calc.milieu(1, P1_Calc.longueur() - 1);
					}
				}
			}

			if (RefPasse == 0)
			{
				if (P1_Calc.cherche_fin("*(-") > 0)
					P1_Calc = texte(P1_Calc.milieu(1, P1_Calc.longueur() - 3), "*-");
				if (P1_Calc.cherche_fin("/(-") > 0)
					P1_Calc = texte(P1_Calc.milieu(1, P1_Calc.longueur() - 3), "/-");
				if (P1_Calc.cherche_fin("+(-") > 0)
					P1_Calc = texte(P1_Calc.milieu(1, P1_Calc.longueur() - 3), "-");
				if (P1_Calc.cherche_fin("-(-") > 0)
					P1_Calc = texte(P1_Calc.milieu(1, P1_Calc.longueur() - 3), "+");
			}
			RefPasse = 0;

			Chaine P2_Calc(AlgoCapture);

			Chaine P3_Calc;
			if (PosOperateur_AP > 0)
			{
				if (!Resultat_Final.milieu(ProchaineParenthese + 1).vide())
					P3_Calc = Resultat_Final.milieu(ProchaineParenthese + 1);
				else
					P3_Calc = AlgoCapture_AV.milieu(PosOperateur_AP);
			}
			else
				P3_Calc = Resultat_Final.milieu(ProchaineParenthese);

			if (P1_Calc.cherche_fin("((") >= P1_Calc.longueur() - 1)
			{
				int32_t PosInstrREV1 = P1_Calc.cherche_fin("((");
				P1_Calc = texte(P1_Calc.milieu(1, PosInstrREV1), "0+", P1_Calc.milieu(PosInstrREV1 + 1));
			}
			if (!P3_Calc.vide())
			{
				if (P3_Calc.cherche("))") >= P3_Calc.longueur() - 1)
				{
					int32_t PosInstrREV3 = P3_Calc.cherche_fin("))");
					P3_Calc = texte(P3_Calc.milieu(1, PosInstrREV3), "+0", P3_Calc.milieu(PosInstrREV3 + 1));
				}
			}

			// Rassembler
			if (P1_Calc.majuscules() == "/C(-")
			{
				// Probleme, garder le /C( (ou pas)
				if (P2_Calc.cherche("-") == 1)
				{
					P1_Calc.vider();
					P2_Calc = P2_Calc.milieu(2);
				}
			}
			Resultat_Final = texte(P1_Calc, P2_Calc, P3_Calc);
			if (Resultat_Final.cherche("(") > 0)
			{
				if (Resultat_Final.cherche(")") <= 0)
					Resultat_Final += ")";
			}
			// Et retester
		}
	}

	// On renvoie le resultat final
	if (Resultat_Final.majuscules().cherche("/C(") > 0)
	{
		Resultat_Final = Resultat_Final.milieu(Resultat_Final.majuscules().cherche("/C(") + 3);
		if (Resultat_Final.cherche(")") >= Resultat_Final.longueur())
			Resultat_Final = Resultat_Final.milieu(1, Resultat_Final.longueur() - 1);
	}
	Chaine Resultat_FIN = texte(Commande.milieu(1, PositionSlashCP_CMD - 1), Resultat_Final);
	return Chaine(Resultat_FIN);
}

Chaine _SHELL_Cpcdos_OSx__::CCP_Rempl_VAR(Chaine&& Commande, int32_t niveau, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID, Chaine&& RetourVAR)
{
	Chaine resultat;
	// Cette fonction permet de remplacer toutes les variables par leur contenu et renvoyer la commande
	// Commande		= Commande CpcdosC+ contenant des variables du type %variable%

	entrer_section_critique();

	double _CLE_ = noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);

	int32_t Position_DEBUT = 0;
	int32_t Position_FIN = 0;
	int32_t Nombre_Variable = 0;
	int32_t PremierPourcent = 0;
	int32_t SlashParam = 0;

	int32_t Autoriser_Reformatage = 0;
	int32_t SI_Present = 0;

	int32_t TestFormat[5] = {};

	Chaine Contenu_Variable;
	Chaine Partie1;
	Chaine Partie2;

	Chaine Buffer_COPIE;
	Chaine Buffer_lecture;

	Chaine Message_erreur;

	// Ceci permet de rechercher a nouveau la chaine de variable concatene entre %%
	// pour chaque variable trouve (pouvant avoir des variables dans une variable)
	TestFormat[1] = Commande.majuscules().cherche("\\#REFORMAT-VAR");
	TestFormat[2] = Commande.majuscules().cherche("\\#VAR-REFORMAT");
	TestFormat[3] = Commande.majuscules().cherche("\\#REFORMATER-VAR");
	TestFormat[4] = Commande.majuscules().cherche("\\#VAR-REFORMATER");

	// Savoir si il s'agit de la commande si afin d'ajoter des exceptions
	if (Commande.majuscules().cherche("SI/") > 0)
	{
		if (Commande.majuscules().cherche("SI/") < Commande.majuscules().cherche("ALORS:"))
		{
			// le 'si/ alors:' est present - Donc EXCEPTION
			SI_Present = 1;
		}
		else if (Commande.majuscules().cherche("SI/") < Commande.majuscules().cherche("THEN:"))
		{
			// le 'si/ then:' est present - Donc EXCEPTION
			SI_Present = 1;
		}
	}
	else if (Commande.majuscules().cherche("IF/") > 0)
	{
		if (Commande.majuscules().cherche("IF/") < Commande.majuscules().cherche("THEN:"))
		{
			// le 'if/ then:' est present - Donc EXCEPTION
			SI_Present = 1;
		}
		else if (Commande.majuscules().cherche("IF/") < Commande.majuscules().cherche("ALORS:"))
		{
			// le 'if/ alors:' est present - Donc EXCEPTION
			SI_Present = 1;
		}
	}
	for (int32_t b = 1; b <= 4; b++)
	{
		if (TestFormat[b] > 5)
		{
			Autoriser_Reformatage = 1;
			Commande = Commande.milieu(1, TestFormat[b] - 1);
			break;
		}
	}

	Buffer_COPIE = Commande;

	while (Buffer_COPIE.longueur() - Position_DEBUT > 0)
	{

		if (PremierPourcent == 0)
		{
			// On cherche le premier %
			Position_DEBUT++;
			Buffer_lecture = Buffer_COPIE.milieu(Position_DEBUT, 1);	// recuperer 1 caractere par 1
		}
		else
		{
			// On cherche le 2eme %
			Position_FIN++;
			if (Buffer_COPIE.longueur() + 2 - Position_FIN < 1)
				break;
			Buffer_lecture = Buffer_COPIE.milieu(Position_FIN, 1);
		}

		// Capturer le caractere
		if (Buffer_lecture.cherche(" ") > 0)	// interdit d'utiliser les espaces dans les nom de variables.
		{
			if (PremierPourcent > 0)
			{
				Buffer_lecture.vider();
				PremierPourcent = 0;
				Position_FIN = Position_DEBUT;
			}
		}

		if (Buffer_lecture.cherche("\\") > 0)	// detection du '\%'
			SlashParam = 2;
		if (Buffer_lecture.cherche("%") > 0)	// si %
		{
			if (SlashParam == 1)	// si on veut avoir % sur la commande
			{
				Partie1 = Buffer_COPIE.milieu(1, Position_DEBUT - 2);
				Partie2 = Buffer_COPIE.milieu(Position_DEBUT + 1);
				Buffer_COPIE = texte(Partie1, "%", Partie2);
				PremierPourcent = 0;
				Position_DEBUT--;
				Position_FIN = Position_DEBUT;
				SlashParam = 0;
			}
			else
			{
				SlashParam = 0;
				if (PremierPourcent == 0)	// Si c'est notre premier %
				{
					Position_FIN = Position_DEBUT;
					PremierPourcent = 1;	// On ira chercher le 2eme % avec Position_FIN
				}
				else
				{

					// On trouve le 2eme %
					PremierPourcent = 0;
					if (Position_DEBUT == Position_FIN - 1)
						Position_DEBUT++;
					else
					{
						Nombre_Variable++;	// Nombre de variables
						// Recuperation du nom de variable entre les %%
						Buffer_lecture = Buffer_COPIE.milieu(Position_DEBUT + 1, Position_FIN - Position_DEBUT - 1).majuscules();	// Recuperer le nom entre les %
						if (Buffer_lecture.longueur() > 0)
						{
							// Maintenant on remplace la chaine de cette variable par le contenu
							Partie1 = Buffer_COPIE.milieu(1, Position_DEBUT - 1);	// Capture la 1ere partie
							Partie2 = Buffer_COPIE.milieu(Position_FIN + 1);	// Capture la 2eme

							// Chercher si le nom de variable correspond a une fonction
							// Afin d'optimiser, si les 4 premiers caracteres sont "CPC." alors on
							// cherche si c'est une fonction Cpcdos
							if (Buffer_lecture.milieu(1, 4).majuscules() == "CPC.")
							{

								Contenu_Variable = Recherche_Fonction_Var(Buffer_lecture.majuscules(), _CLE_);
							}
							else
							{

								// S'il s'agit d'un initialisateur de tableaux
								if (Buffer_lecture.majuscules().cherche(" A ") > 0 || Buffer_lecture.majuscules().cherche(" TO ") > 0)
								{
								}
								else
								{
									// Ne rien faire
									// Non c'est une variable utilisateur
									Contenu_Variable = Gest_variables_LIRE(Buffer_lecture, niveau, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
								}
							}
							if (Contenu_Variable == noyau()._CONTENU_IMPROPABLE)	// Si la variable n'existe pas
							{
								if (SI_Present == 1)
								{
									// Si l'exception du SI est present alors on cherche la cause de l'erreur
									if (Buffer_lecture.cherche("\"" " ") > 0)
									{
										// Et si l'erreur ressemble a '%" ' (Pourcent guillemet espace)
										// Alors on saute cette exception
										// SI_Present = 0
										// Et on reporte cette "soit disant" variable introuvable
										// pour la reecrire a la suite
										Contenu_Variable = Buffer_lecture;
										Position_DEBUT = Position_FIN;
									}
									else
									{
										Message_erreur = ERRAVT("AVT_008", 0);
										journal(texte("[CpcdosC+] CCP_Rempl_VAR() ", Message_erreur, " " "\"" "%", Buffer_lecture, "%" "\"" ". (LEVEL:", niveau, " KRNL_ID:", Auth_Kernel, " OS:", Auth_OS, " USER:", Auth_Utilisateur, " PID:", Auth_PID, " TID:", Auth_TID, ") CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10)), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourVAR.texte());
										resultat = noyau()._CONTENU_IMPROPABLE;
										sortir_section_critique();
										return static_cast<Chaine&&>(resultat);
									}
								}
								if (SI_Present == 0)
								{
									Message_erreur = ERRAVT("AVT_008", 0);
									journal(texte("[CpcdosC+] CCP_Rempl_VAR() ", Message_erreur, " " "\"" "%", Buffer_lecture, "%" "\"" ". (LEVEL:", niveau, " KRNL_ID:", Auth_Kernel, " OS:", Auth_OS, " USER:", Auth_Utilisateur, " PID:", Auth_PID, " TID:", Auth_TID, ") CleID:", _CLE_, " [&B", Chaine::binaire(_CLE_, 36), "] -> 0x", Chaine::hexa(_CLE_, 10)), dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE, RetourVAR.texte());
									resultat = noyau()._CONTENU_IMPROPABLE;
									sortir_section_critique();
									return static_cast<Chaine&&>(resultat);
								}
							}
							if (Contenu_Variable == "\\#NULL")
								Buffer_COPIE = texte(Partie1, Partie2);	// Concatenation
							else
							{
								// fprintf(STDOUT, "\nAVANT\n")
								// fprintf(STDOUT, "P1:0x%p P2:0x%p P3:0x%p\n", strptr(Partie1), strptr(Contenu_Variable), strptr(Partie2))
								// fprintf(STDOUT, "P1:%s P2:%s P3:%s\n", strptr(Partie1), strptr(Contenu_Variable), strptr(Partie2))
								// fflush(STDOUT)

								// if strptr(Partie1) = null Then Partie1 = chr(0)
								// if strptr(Contenu_Variable) = null Then Contenu_Variable = chr(0)
								// if strptr(Partie2) = null Then Partie2 = chr(0)
								// Buffer_COPIE = ""
								// Buffer_COPIE = chr(0)

								// fprintf(STDOUT, "\nAPRES\n")
								// fprintf(STDOUT, "P1:0x%p P2:0x%p P3:0x%p\n", strptr(Partie1), strptr(Contenu_Variable), strptr(Partie2))
								// fprintf(STDOUT, "P1:%s P2:%s P3:%s\n", strptr(Partie1), strptr(Contenu_Variable), strptr(Partie2))
								// fflush(STDOUT)

								// DEBUG(" ****** Partie1 & Contenu_Variable & Partie2:" & Partie1 & "+" & Contenu_Variable & "+" & Partie2 & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
								Buffer_COPIE = texte(Partie1, Contenu_Variable, Partie2);	// Concatenation

								// DEBUG(" ****** P1:" & Buffer_COPIE & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
							}
							// Position_FIN = Position_FIN + LEN(Contenu_Variable) ' On se recalibre
						}
						Buffer_lecture.vider();
						if (Autoriser_Reformatage == 1)
							Position_DEBUT = 0;	// Ce TRUC LA QUI M'A FAIT CHIER PENDANT 32h!!!
						Position_FIN = 0;
					}
				}
			}
			SlashParam = 0;
		}
		else
		{
			if (SlashParam == 1)
				SlashParam = 0;
			if (SlashParam == 2)
				SlashParam = 1;
		}
	}
	// DEBUG(" ****** Buffer_COPIE FINAL:" & Buffer_COPIE & ".", CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.AvecDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_CPCDOS, "")
	resultat = Buffer_COPIE;
	sortir_section_critique();
	return static_cast<Chaine&&>(resultat);
}

int32_t _SHELL_Cpcdos_OSx__::Gest_variables_ENREG(const Chaine& Nom_Var, const Chaine& donnees, int32_t niveau, double _CLE_)
{
	uint32_t Auth_Kernel = noyau().get_id_kernel(_CLE_);
	uint32_t Auth_OS = noyau().get_id_OS(_CLE_);
	uint32_t Auth_Utilisateur = noyau().get_id_Utilisateur(_CLE_);
	uint32_t Auth_PID = noyau().get_id_PID(_CLE_);
	uint32_t Auth_TID = noyau().get_id_TID(_CLE_);

	return Gest_variables_ENREG(Nom_Var, donnees, niveau, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
}

int32_t _SHELL_Cpcdos_OSx__::Gest_variables_ENREG(const Chaine& Nom_recu, const Chaine& donnees, int32_t niveau, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID)
{
	// Cette fonction permet d'enregistrer dans la memoire une variable avec une donnee et un niveau
	// Nom_Var		= Nom de la variable a creer / modifier
	// donnees		= Contenu a transmettre dans la memoire
	// niveau		= Niveau a attribuer, si elle n'existe pas deja a un autre niveau
	// Auth_	= Cle d'authentification binaire pour le flux d'attribution des donnees
	// Retourne 1 si la variable est creee/modifiee
	// Les variables sont dans la VM CCPC, communes aux deux moteurs (CCPC/src/vm/vars.c)

	// Mettre en majuscules
	const Chaine Nom_Var = Nom_recu.majuscules();

	if (niveau < 1 || niveau > 5)
	{
		Chaine Message_erreur = ERRAVT("ERR_011", 0);
		journal(en_francais()
			? texte("[CpcdosC+] ", Message_erreur, " Gest_variables_ENREG() : Niveau CCP non trouve. Redemarrez votre machine")
			: texte("[CpcdosC+] ", Message_erreur, " Gest_variables_ENREG() : CCP level not found. Please restart your computer."), dbg().Couleur_ERREUR, DATE);
		return 0;
	}

	// Retourne le niveau effectif
	niveau = ccpc_k_set(Nom_Var.donnees, donnees.donnees, donnees.longueur(), niveau, noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID));
	if (niveau == 0)
		return 0;

	// Trace CCPC : ecriture de variable (niveau effectif apres resolution)
	if (TRACE_ACTIF > 0)
		CCP_Trace("V", texte(niveau), Chaine(Nom_Var), Chaine(donnees));

	return 1;
}

Chaine _SHELL_Cpcdos_OSx__::CCP_Lire_Variable(const Chaine& Nom, int32_t niveau, double _CLE_)
{
	// Cette fonction permet de lire le contenu d'une variable de niveau choisis
	// Nom		= Nom de la variable
	// Retourne le contenu de la variable

	uint32_t Auth_Kernel = noyau().get_id_kernel(_CLE_);
	uint32_t Auth_OS = noyau().get_id_OS(_CLE_);
	uint32_t Auth_Utilisateur = noyau().get_id_Utilisateur(_CLE_);
	uint32_t Auth_PID = noyau().get_id_PID(_CLE_);
	uint32_t Auth_TID = noyau().get_id_TID(_CLE_);

	return Gest_variables_LIRE(Nom.majuscules(), niveau, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
}

Chaine _SHELL_Cpcdos_OSx__::Gest_variables_LIRE(const Chaine& Nom_recu, int32_t niveau, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID)
{
	// Cette fonction permet de lire le contenu d'une variable en fonction de son niveau
	// Nom 			= Nom de la variable a lire. "T[x]" : x est un nombre ou une variable
	// niveau		= Niveau actuel : une variable d'un niveau inferieur est invisible
	// Retourne le contenu de la variable, ou _CONTENU_IMPROPABLE

	const char* Donnees = nullptr;
	int32_t Taille = 0;

	// Nom de variable mise en majuscules
	const Chaine Nom = Nom_recu.majuscules();

	if (Nom.cherche("[") > 0 && Nom.cherche("[") >= Nom.cherche_fin("]"))
	{
		Chaine Message_erreur = ERRAVT("AVT_073", 0);
		journal(en_francais()
			? texte("[AVT_073]:", Message_erreur, " votre nom de variable '", Nom, "'")
			: texte("[AVT_073]:", Message_erreur, " your variable name '", Nom, "'"), dbg().Couleur_AVERTISSEMENT, DATE);
		return Chaine(noyau()._CONTENU_IMPROPABLE);
	}

	Taille = ccpc_k_get(Nom.donnees, niveau, noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID), &Donnees);

	if (Taille < 0)
		return Chaine(noyau()._CONTENU_IMPROPABLE);
	if (Taille == 0)
		return Chaine("");

	return Chaine(Donnees, Taille);
}

int32_t _SHELL_Cpcdos_OSx__::Gest_variables_Suppr(const Chaine& Nom_recu, int32_t niveau, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID)
{
	// Cette fonction permet de supprimer de la memoire, une variable specifie
	// Nom 			= Nom de la variable a supprimer
	// niveau		= Niveau actuel de la variable
	// Retourne 1:OK 0:Introuvable

	const Chaine Nom = Nom_recu.majuscules();
	return ccpc_k_delete(Nom.donnees, niveau, noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID));
}

int32_t _SHELL_Cpcdos_OSx__::Gest_variables_GrapNIV(const Chaine& Nom, int32_t niveau, int32_t niveauDEST, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID)
{
	// Cette fonction permet de changer le niveau d'une variable
	// Nom 			= Nom de la variable
	// niveau		= Niveau actuel de la variable
	// niveau DEST 	= Niveau destination de la variable
	// Retourne 1:OK 0:Introuvable

	Chaine Donnees = Gest_variables_LIRE(Nom, niveau, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);

	if (Donnees == noyau()._CONTENU_IMPROPABLE)
		return 0;
	Gest_variables_Suppr(Nom, niveau, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
	return Gest_variables_ENREG(Nom, Donnees, niveauDEST, Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID);
}

double _SHELL_Cpcdos_OSx__::Gest_variables_Verif(const Chaine& Nom_recu, int32_t /* niveau */, uint32_t Auth_Kernel, uint32_t Auth_OS, uint32_t Auth_Utilisateur, uint32_t Auth_PID, uint32_t Auth_TID)
{
	// Cette fonction permet de verifier si la variable specifiee existe
	// Nom_verif	= Nom de la variable a chercher, a tous les niveaux
	// Retourne 0 si elle n'existe pas, sinon 1 + son niveau en centiemes

	const Chaine Nom_verif = Nom_recu.majuscules();
	const int Niveau_trouve = ccpc_k_level(Nom_verif.donnees, noyau().Generer_cle(Auth_Kernel, Auth_OS, Auth_Utilisateur, Auth_PID, Auth_TID));

	if (Niveau_trouve == 0)
		return 0;
	return 1 + Niveau_trouve * 0.01;
}
