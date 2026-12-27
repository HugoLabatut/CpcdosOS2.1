#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI
#include "noyau.h"
#include <dpmi.h>
#include <go32.h>
#include <sys/movedata.h>
#include <time.h>

extern "C" void cpc_ecran_invalider(void);	// CPinti/core/affichage.cpp

// Media ID d'un disque, lu par le DOS (INT 21h AX=440Dh CX=0866h)
struct InfosDisque
{
	uint16_t niveau;	// toujours 0
	uint32_t numero_serie;
	char label[11];
	char systeme[8];	// FAT12, FAT16, FAT32
} __attribute__((packed));

// Contient des fonctions et variables concernant
// le systeme de Cpcdos

// Par Sebastien FAVIER
// Reecriture le 13/10/2016
// Mise a jour le 11-MAR-2020

// 18-JAN-2021	: Ajout de Lister_Drives()
// 10-MAR-2020	: Correction de AllouerString() - Viol memoire, depassement 1 octet
// 15-10-2018	: Refonte 2.1 beta 1.1
// 22-11-2017	: AJOUT des attributs de fichier, d'independances de DOS
// 21-11-2017	: AJOUT de la fonction lister_Repertoire()
// 18-05-2017	: Corrections de Zlib, et de Charger_PNG.
// 08-05-2017	: Ajout des arguments d'identifictions dans le _STRUCT_THREAD_Cpcdos_OSx__
// 22-03-2017	: Ajout des fonctions get_Cons_X et Y
// 17-02-2017	: Support PNG

char* _SYSTEME_Cpcdos_OSx__::AllouerString(ChaineFB& texte_)
{
	// Permet d'allouer de la memoire pour ZString et ajouter les donnees
	if (texte_.vide())
		texte_ = " ";
	char* tmp_alloc = static_cast<char*>(malloc(static_cast<size_t>(TailleString(texte_) + 1)));
	strcpy(tmp_alloc, texte_.texte());	// & chr(0) ' S'il y a un caractere bizarre, reduire la position de -1 le '0'

	return tmp_alloc;
}

int32_t _SYSTEME_Cpcdos_OSx__::DesAllouerString(char*& Pointeur)
{
	// Permet d'allouer de la memoire pour ZString et ajouter les donnees
	if (Pointeur != nullptr)
	{
		// Deallocate(Pointeur)
		free(Pointeur);
		return 0;
	}
	else
		return 1;
}

int32_t _SYSTEME_Cpcdos_OSx__::DesAllouerString(const char*& Pointeur)
{
	// Permet d'allouer de la memoire pour ZString et ajouter les donnees
	if (Pointeur != nullptr)
	{
		// Deallocate(@Pointeur)
		free(const_cast<char*>(Pointeur));
		return 0;
	}
	else
		return 1;
}

char* _SYSTEME_Cpcdos_OSx__::AllouerString_0(uint32_t& Taille)
{
	// Permet d'allouer de la memoire pour ZString
	// Dim tmp_alloc as Zstring ptr = CAllocate(1, Taille)
	// Dim tmp_alloc as Zstring ptr= CAllocate(Taille)
	return static_cast<char*>(calloc(static_cast<size_t>(static_cast<int32_t>(Taille)), 1));
	// return tmp_alloc
}

int32_t _SYSTEME_Cpcdos_OSx__::TailleString(ChaineFB& Texte)
{
	// Permet de calculer la taille d'une variable String
	// Dim Resultat as integer
	// Dim Taille as integer
	// Dim Texte_len as integer = Len(Texte)
	// if Texte_len <= 0 Then return 0

	// For Boucle as integer = 1 to Texte_len
	// Resultat = (255 AND ASC(Texte, Boucle))
	// IF Resultat <> 0 Then Taille += 1
	// Next Boucle
	// Function = Taille

	// O(1) : longueur() est deja O(1), la boucle octet par octet etait inutile
	return Texte.longueur();
}

void _SYSTEME_Cpcdos_OSx__::Update_memoire()
{
	// Permet de mettre a jour les attributs statiques contenant la memoire utilisee et restante

	entrer_section_critique();

	_Memoire_actuel = get_Memoire_libre(arrondi(noyau()._OCTETS));
	_Memoire__krnl_occupe = _Memoire_Libre_Depart - _Memoire_actuel;

	// Memoire libre en %
	_Memoire_LIBRE_Pourcent = arrondi_u(static_cast<double>(_Memoire_actuel) / _Memoire_Libre_Depart * 100);

	// En cas de depassements
	if (_Memoire_LIBRE_Pourcent > 100)
		_Memoire_LIBRE_Pourcent = 100;
	if (false)
		_Memoire_LIBRE_Pourcent = 0;

	// Memoire utilisee en %
	_Memoire_UTIL_Pourcent = arrondi_u(static_cast<double>(_Memoire__krnl_occupe) / _Memoire_Libre_Depart * 100);

	// En cas de depassements
	if (_Memoire_UTIL_Pourcent > 100)
		_Memoire_UTIL_Pourcent = 100;
	if (false)
		_Memoire_UTIL_Pourcent = 0;

	sortir_section_critique();
}

uint32_t _SYSTEME_Cpcdos_OSx__::get_cpu_pourcent()
{
	systeme().cpu_pourcentage = arrondi_u(fabs(100 - static_cast<double>(cpinti::gestionnaire_tache::get_cycle_cpu()) / cpinti::gestionnaire_tache::get_cycle_MAX_cpu() * 100));

	return systeme().cpu_pourcentage;
}

uint32_t _SYSTEME_Cpcdos_OSx__::get_Memoire_libre(int32_t Unite)
{
	// Permet de renvoyer la memoire restante en octets
	// _OCTETS		= 0
	// _KILO_OCTETS	= 1
	// _MEGA_OCTETS	= 2
	// _GIGA_OCTETS	= 3
	// _TERA_OCTETS	= 4

	return arrondi_u(static_cast<double>(memoire_libre()) / Unite);
}

int32_t _SYSTEME_Cpcdos_OSx__::get_DBG_DEBUG()
{
	// Permet d'obtenir l'etat actuel du debogeur
	return DBG_DEBUG;
}

void _SYSTEME_Cpcdos_OSx__::set_DBG_DEBUG(int32_t etat)
{
	// Permet de definir l'etat actuel du debogeur
	if (noyau().LOGGER_AU_DEMARRAGE)
		etat = 2;
	DBG_DEBUG = etat;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_CPINTI_DEBUG()
{
	// Permet d'obtenir l'etat actuel du debogeur
	return DBG_CPINTI;
}

void _SYSTEME_Cpcdos_OSx__::set_CPINTI_DEBUG(int32_t etat)
{
	// Permet de definir l'etat actuel du debogeur
	if (noyau().LOGGER_AU_DEMARRAGE)
		etat = 1;
	DBG_CPINTI = etat;
	cpinti_dbg::debug_mode(etat);
}

int32_t _SYSTEME_Cpcdos_OSx__::get_CPINTI_FD_DEBUG()
{
	// Permet d'obtenir l'etat actuel du debogeur
	return DBG_CPINTI_DATE;
}

void _SYSTEME_Cpcdos_OSx__::set_CPINTI_FD_DEBUG(int32_t etat)
{
	// Permet de definir l'etat actuel du debogeur
	DBG_CPINTI_DATE = etat;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_PRINTF_DEBUG()
{
	// Permet d'obtenir l'etat actuel du debogeur
	return DBG_PRINTF;
}

void _SYSTEME_Cpcdos_OSx__::set_PRINTF_DEBUG(int32_t etat)
{
	// Permet de definir l'etat actuel du debogeur
	DBG_PRINTF = etat;
}

uint8_t _SYSTEME_Cpcdos_OSx__::Convert_DCB_Binaire(uint8_t Valeur)
{
	return static_cast<uint8_t>((Valeur >> 4) * 10 + (Valeur & 0xF));
}

void _SYSTEME_Cpcdos_OSx__::get_RTC()
{
	entrer_section_critique();
	// Cette fonction permet de syncroniser l'heure de maniere treeeees precise!
	// Remerciement a Richard (forum FreeBasic)
	do
	{

		// Recuperer les informations depuis le BIOS

		port_ecrire(0x70, 0x80);	// Secondes
		sys_Secondes = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0x82);	// Minutes
		sys_Minutes = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0x84);	// Heures
		sys_Heures = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0x86);	// Numero semaine
		sys_Semaine = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0x87);	// Jour
		sys_Jour = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0x88);	// Mois
		sys_Mois = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0x89);	// Annee
		sys_Annee = Convert_DCB_Binaire(port_lire(0x71));
		port_ecrire(0x70, 0xB2);	// Siecle
		sys_Siecle = Convert_DCB_Binaire(port_lire(0x71));

		port_ecrire(0x70, 0x80);	// Verifier si les secondes change au court de la lecture
		// C'est pour eviter de lire en pleine modifications/calculs dans les registre
		// car on peut avoir 8:60 au lieu de 9:00
	} while (sys_Secondes != Convert_DCB_Binaire(port_lire(0x71)));

	sortir_section_critique();
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Time()	// Depuis 1970
{
	return arrondi(chrono());
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Millisecondes()
{
	return sys_Millisecondes;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Secondes()
{
	return sys_Secondes;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Minutes()
{
	return sys_Minutes;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Heures()
{
	return sys_Heures;
}

Chaine _SYSTEME_Cpcdos_OSx__::get_Semaine()	// Numero du jour de la semaine
{
	return Chaine(noyau().TYPES_INSTANCE._RTC_Nom_Jour[sys_Semaine]);
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Jour()
{
	return sys_Jour;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Mois()
{
	return sys_Mois;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Annee()
{
	return sys_Annee;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Siecle()
{
	return sys_Siecle;
}

Chaine _SYSTEME_Cpcdos_OSx__::get_ExeEnCours(int32_t ARG)
{
	// Permet de retourner le repertoire de:

	if (ARG == 0)
		return ligne_commande(0);	// Repertoire complet du noyau en cours
	else if (ARG == 1)
		return repertoire_programme();	// Repertoire du noyau en cous
	else if (ARG == 2)
		return repertoire_courant();	// Repertoire en cours
	else if (ARG == 3)
		return repertoire_courant();	// Repertoire "virtuel" en cours  /**** A FINIR !!!!!****/
	else
		return ligne_commande(0);	// Noyau en cours
}

bool _SYSTEME_Cpcdos_OSx__::test_Resolution(int32_t Res_X, int32_t Res_Y, int32_t Bits)	// Overloaded
{
	// Tester la compatibilite d'une resolution d'ecran

	return test_Resolution(texte(Res_X, "x", Res_Y), Bits);
}

bool _SYSTEME_Cpcdos_OSx__::test_Resolution(Chaine&& Resolution, int32_t Bits)
{
	// Cette fonction permet de tester la compatibilitee d'une resolution d'ecran sur le systeme
	// Resolution		= Resolution texte brute du type "llllxhhhh"
	// BitsParPixels		= Bits (16, 24, 32)
	// Retourne		1 = OK
	// 2 = Resolution non supporte
	// 3 = Bits non supporte
	// 4 = Erreur inconnu

	if (debogage())
		journal(en_francais()
			? texte("[SYSTEME] Test de l'existence de ", Resolution.minuscules(), "x", Bits, "...")
			: texte("[SYSTEM] Testing existence of ", Resolution.minuscules(), "x", Bits, "..."), dbg().Couleur_Action, DATE, RetourVAR_resolution.texte());

	// Verifier son existence en comparant la liste generee et la resolution demandee
	if (liste_Resolution(Bits).majuscules().cherche(Resolution.majuscules()) > 0)
	{

		if (debogage())
			journal(en_francais()
				? texte("[SYSTEME] ", Resolution.minuscules(), "x", Bits, " support\177775e par votre carte graphique!")
				: texte("[SYSTEM] ", Resolution.minuscules(), "x", Bits, " supported by your graphic card!"), dbg().Couleur_VALIDATION, DATE, RetourVAR_resolution.texte());

		return true;	// Resolution supportee
	}
	else
	{
		if (debogage())
			journal(en_francais()
				? texte("[SYSTEME] ", Resolution.minuscules(), "x", Bits, " N'EST PAS support\177775e par votre carte graphique!")
				: texte("[SYSTEM] ", Resolution.minuscules(), "x", Bits, " IS NOT supported by your graphic card!"), dbg().Couleur_AVERTISSEMENT, DATE, RetourVAR_resolution.texte());

		return false;	// Resolution non supportee
	}
}

Chaine _SYSTEME_Cpcdos_OSx__::liste_Resolution(int32_t Bits)
{
	// Cette fonction permet de lister les resolution compatibles au Bits de la carte graphique
	// BitsParPixels		= Bits (16, 24, 32)
	// Retourne		Une liste de resolutions dont le bit est compatible

	int32_t ModeBpp = ecran_modes(Bits);
	Chaine Retour;
	if (debogage())
		journal(en_francais()
			? texte("[SYSTEME] Listage des resolutions d'ecran en ", Bits, " bits")
			: texte("[SYSTEM] Listing screen resolutions in ", Bits, " bits"), dbg().Couleur_Action, DATE, RetourVAR_resolution.texte());

	// Accmuler toutes les resolutions 1 par 1
	while (ModeBpp != 0)
	{
		Retour += texte((ModeBpp >> 16) & 0xFFFF, "x", ModeBpp & 0xFFFF, " ");
		ModeBpp = ecran_modes(0);
	}

	return Chaine(Retour);
}

bool _SYSTEME_Cpcdos_OSx__::set_Resolution(int32_t ModeSCR)
{
	bool resultat = false;
	// Cette fonction permet d'appliquer une nouvelle resolution d'ecran en console
	// ModeSCR 	0 : Console par defaut

	if (noyau().Thread_BootScreen != 0)
	{
		entrer_section_critique();
		Chaine Resolution = ccp().CCP_Lire_Variable("cpc_sys.boot.bootscreen.scr_res", 5, systeme()._MAIN_CLE).majuscules();
		int32_t Res_X = arrondi(Resolution.milieu(1, Resolution.cherche("X") - 1).valeur());
		int32_t Res_Y = arrondi(Resolution.milieu(Resolution.cherche("X") + 1).valeur());
		systeme().set_Resolution(Res_X, Res_Y, systeme().get_BitsparPixels());
		sortir_section_critique();

		if (debogage())
			journal(en_francais()
				? texte("[SYSTEME] Boot screen : pas de changements '", ModeSCR, "' ... ")
				: texte("[SYSTEM] Boot screen : No changing '", ModeSCR, "' ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR_resolution.texte());
		return false;
	}

	if (debogage())
		journal(en_francais()
			? texte("[SYSTEME] Mode console '", ModeSCR, "' ... ")
			: texte("[SYSTEM] Console mode '", ModeSCR, "' ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR_resolution.texte());

	// Veerifier si le changement est interdit
	if (!noyau().NOGUI)
	{

		// Stopper le sheduler du kernel
		entrer_section_critique();

		// Changer la resolution
		noyau().CONSOLE_INSTANCE.Curseur_Affiche = false;
		ecran_mode(ModeSCR);

		// Blanc sur fond noir par defaut normalement ;)
		couleurs_texte(dbg().Couleur_Normal, dbg().Couleur_FOND_caractere);

		// Definir le flag
		resultat = true;
		if (debogage())
			journal("[OK]", dbg().Couleur_OK, SIMPLE, RetourVAR_resolution.texte());

		// Masquer le curseur FB
		souris_placer(0, 0, 0);

		// Et le curseur Custom
		systeme().CURSEUR_AFFICHER = false;

		ModeResolution = ModeSCR;

		// Relancer le sheduler du kernel
		sortir_section_critique();
	}
	else
	{
		// EN MODE DEBUG UNIQUEMENT

		sci().GUI_Mode = false;
		sci().GUI_Exec = true;

		journal(selon_langue("[SYSTEME] Vous etes en mode NOGUI, la resolution d'ecran n'a donc pas ete appliquee, mais validee !", "[SYSTEM] You are in NOGUI mode, screen resolution has no applied, but validated!"), dbg().Couleur_AVERTISSEMENT, SUITE | DATE, RetourVAR_resolution.texte());
	}

	// Obligatoirement mis en mode console
	sci().GUI_Mode = false;

	// Mettre a jour les informations d'affichage
	update_InformationEcran();
	return resultat;
}

bool _SYSTEME_Cpcdos_OSx__::set_Resolution(int32_t Res_X, int32_t Res_Y, int32_t Bits)
{
	bool resultat = false;
	// Cette fonction permet d'appliquer une nouvelle resolution d'ecran
	// Res_X = Largeur X
	// Res_Y = Hauteur Y
	// Bits  = Nombre de bits par pixels (Bits)
	// Retourne TRUE:OK  FALSE:Probleme

	// Pour le moment, se contenter du CRT0 de FreeBasic (DOS)

	if (noyau().Thread_BootScreen != 0)
	{
		if (debogage())
			journal(en_francais()
				? texte("[SYSTEME] Boot screen : pas de changements '", Res_X, "x", Res_Y, "x", Bits, "' ... ")
				: texte("[SYSTEM] Boot screen : No changing '", Res_X, "x", Res_Y, "x", Bits, "' ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR_resolution.texte());
		return false;
	}

	if (debogage())
		journal(en_francais()
			? texte("[SYSTEME] Changement en '", Res_X, "x", Res_Y, "x", Bits, "' ... ")
			: texte("[SYSTEM] Changing to '", Res_X, "x", Res_Y, "x", Bits, "' ... "), dbg().Couleur_Action, SUITE | DATE, RetourVAR_resolution.texte());

	if (!noyau().NOGUI)
	{

		// Stopper le sheduler du kernel
		entrer_section_critique();

		// Changer de resolution
		noyau().CONSOLE_INSTANCE.Curseur_Affiche = false;
		ecran_resolution(Res_X, Res_Y, Bits, 4);
		cpc_ecran_invalider();

		const InfosEcran infos = ecran_infos();
		Resolution_X = infos.largeur;
		Resolution_Y = infos.hauteur;
		Taille_memoire = infos.pas;
		Frequence = infos.frequence;
		DriverVideo = infos.pilote;

		// Correction du 08-11-2017 car le 24bits n'etait jamais affiche
		Bits_Par_Pixels = Bits;
		Octets_Par_Pixels = Bits;

		// 16-02-2014 IMPORTANT: ICI il faut inserer une CriticalSection()

		if (get_EcranPTR() != nullptr)
		{
			// La resolution s'est bien appliquee

			// Obligatoirement mis en mode graphique
			sci().GUI_Mode = true;
			sci().GUI_Exec = true;

			resultat = true;
			if (debogage())
				journal(texte("[OK] PTR:[0x", Chaine::hexa(reinterpret_cast<uint32_t>(get_EcranPTR()), 16), "]"), dbg().Couleur_OK, SIMPLE, RetourVAR_resolution.texte());

			// Afficher le curseur au centre de l'ecran
			if (systeme().UseFB_Mouse)
				souris_placer(arrondi(static_cast<double>(systeme().get_Resolution_X()) / 2), arrondi(static_cast<double>(systeme().get_Resolution_Y()) / 2), 1);
			else
			{
				souris_placer(arrondi(static_cast<double>(systeme().get_Resolution_X()) / 2), arrondi(static_cast<double>(systeme().get_Resolution_Y()) / 2), 0);
				systeme().CURSEUR_AFFICHER = true;
			}
		}
		else
		{
			// La resolution ne s'est pas bien appliquee
			resultat = false;
			if (debogage())
				journal(selon_langue("[ERREUR]", "[ERROR]"), dbg().Couleur_ERREUR, SIMPLE, RetourVAR_resolution.texte());
		}

		// Relancer le sheduler du kernel
		sortir_section_critique();
	}
	else
	{
		// EN MODE DEBUG UNIQUEMENT

		sci().GUI_Mode = false;
		sci().GUI_Exec = true;

		journal(selon_langue("[SYSTEME] Vous etes en mode NOGUI, la resolution d'ecran n'a donc pas ete appliquee, mais validee !", "[SYSTEM] YOu are un NOGUI mode, screen resolution has no applied, but validated!"), dbg().Couleur_AVERTISSEMENT, SUITE | DATE, RetourVAR_resolution.texte());

		resultat = false;
	}

	// Mettre a jour les informations d'affichage
	update_InformationEcran();

	// Correction du 08-11-2017 car le 24bits n'etait jamais affiche
	Bits_Par_Pixels = Bits;
	Octets_Par_Pixels = Bits;
	return resultat;
}

bool _SYSTEME_Cpcdos_OSx__::update_InformationEcran()
{
	// Met a jour les informations d'affichage

	// RESETer ces valeurs
	Resolution_X = -1;
	Resolution_Y = -1;
	CONS_X = -1;
	CONS_Y = -1;
	Bits_Par_Pixels = -1;
	Taille_memoire = -1;
	Octets_Par_Pixels = -1;
	Taille_memoire = -1;
	Frequence = -1;
	DriverVideo = "<Non installe/Not installed>";

	// Stocker ces valeurs en RECUPERANT DEPUIS le CRT de FreeBasic afin d'avoir une validation correcte
	const InfosEcran infos = ecran_infos();
	Resolution_X = infos.largeur;
	Resolution_Y = infos.hauteur;
	Bits_Par_Pixels = infos.bits;
	Octets_Par_Pixels = infos.octets_pixel;
	Taille_memoire = infos.pas;
	Frequence = infos.frequence;
	DriverVideo = infos.pilote;

	CONS_X = taille_console() & 0xFFFF;
	CONS_Y = (taille_console() >> 16) & 0xFFFF;

	return true;
}

Chaine _SYSTEME_Cpcdos_OSx__::get_EcranDRV()
{
	// Cette fonction permet de recuperer le nom du driver video

	return Chaine(DriverVideo);
}

int32_t _SYSTEME_Cpcdos_OSx__::get_EcranMemoire()
{
	// Cette fonction permet de recuperer le BPSL de la resolution

	return Taille_memoire;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_EcranHZ()
{
	// Cette fonction permet de recuperer la frequence en Hertz du moniteur

	return Frequence;
}

void* _SYSTEME_Cpcdos_OSx__::get_EcranPTR()
{
	// Cette fonction permet d'obtenir l'adresse memoire du pointeur video + page video actuel

	return ecran_pixels();
}

int32_t _SYSTEME_Cpcdos_OSx__::get_ResolutionMode()
{
	// Cette fonction permet d'obtenir le mode de resolution (Console)

	return ModeResolution;
}

Chaine _SYSTEME_Cpcdos_OSx__::get_Cons_XY()
{
	// Cette fonction permet d'obtenir la resolution CONSOLE actuel sous la forme de HHHHxVVVV

	return texte(CONS_X, "x", CONS_Y);
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Cons_X()
{
	// Cette fonction permet d'obtenir la resolution CONSOLE actuel HORIZONTALE

	return CONS_X;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Cons_Y()
{
	// Cette fonction permet d'obtenir la resolution CONSOLE actuel VERTICALE

	return CONS_Y;
}

Chaine _SYSTEME_Cpcdos_OSx__::get_Resolution()
{
	// Cette fonction permet d'obtenir la resolution graphique actuel sous la forme de HHHHxVVVVxBB

	return texte(Resolution_X, "x", Resolution_Y, "x", Bits_Par_Pixels);
}

Chaine _SYSTEME_Cpcdos_OSx__::get_Resolution_XY()
{
	// Cette fonction permet d'obtenir la resolution graphique actuel sous la forme de HHHHxVVVV

	return texte(Resolution_X, "x", Resolution_Y);
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Resolution_X()
{
	// Cette fonction permet d'obtenir la resolution graphique actuel HORIZONTALE

	return Resolution_X;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_Resolution_Y()
{
	// Cette fonction permet d'obtenir la resolution graphique actuel VERTICALE

	return Resolution_Y;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_BitsparPixels()
{
	// Cette fonction permet d'obtenir la resolution graphique actuel sous la forme de BB
	return Bits_Par_Pixels;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_BitsparPixels(bool compatibilite_24to32_)
{
	// Cette fonction permet d'obtenir la resolution graphique actuel sous la forme de BB
	// compatibilite_24to32_ : Permet la compatibilite avec la fonction CRT0 ImageCreate
	// En lui indiquant le format de pixels 16 ET 32 bits seulement
	// 24 etant un RGB pour le PNG mais non pour l'affichage

	if (Bits_Par_Pixels == 24)
	{
		if (compatibilite_24to32_)
			return 32;
		else
			return Bits_Par_Pixels;
	}
	else
		return Bits_Par_Pixels;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_OctetsParPixels()
{
	// Cette fonction permet de recuperer le nombre d'octets par pixels

	return Octets_Par_Pixels;
}

int32_t _SYSTEME_Cpcdos_OSx__::get_FPS(double temps_precedent, int32_t ACU)
{
	// Cette fonction permet d'obtenir le nombre de FPS entre un temps donne superieur ou egale a 1
	if (chrono() - temps_precedent >= 1)
	{
		temps_precedent = chrono();
		return ACU;	// Envoyer le nombre
	}
	else
		return -1;	// Attendre 1 seconde
}

int32_t _SYSTEME_Cpcdos_OSx__::cpc_GetMouse(int32_t& Pos_X, int32_t& Pos_Y)
{
	int32_t tmp1 = 0;
	int32_t tmp2 = 0;
	int32_t tmp3 = 0;
	return cpc_GetMouse(Pos_X, Pos_Y, tmp1, tmp2, tmp3);
}

int32_t _SYSTEME_Cpcdos_OSx__::cpc_GetMouse(int32_t& Pos_X, int32_t& Pos_Y, int32_t& Scroll_Weel, int32_t& TypeClic, int32_t& clip)
{
	// 0 : OK, 1 : la souris est hors de l'ecran

	Souris souris;
	const bool lue = souris_lire(souris);
	Scroll_Weel = souris.molette;
	TypeClic = souris.boutons;
	clip = souris.bornee;

	if (systeme().UseFB_Mouse)
	{
		Pos_X = souris.x;
		Pos_Y = souris.y;
		return lue ? 0 : 1;
	}
	if (!lue)
		return 1;

	// Souris avec inertie, par Maeiky le 10-MAR-2021 : la vraie est toujours ramenee en (400, 400)
	static const int32_t centre = 400;
	static double pos_mouseX = centre;
	static double pos_mouseY = centre;

	const double diffX = souris.x - centre;
	const double diffY = souris.y - centre;

	// Plus le deplacement est grand, plus le diviseur est petit
	double speed_calcX = Mouse_inertia_Speed / fabs(diffX);
	if (speed_calcX < Mouse_max_Speed) speed_calcX = Mouse_max_Speed;
	if (speed_calcX > Mouse_min_Speed) speed_calcX = Mouse_min_Speed;
	double speed_calcY = Mouse_inertia_Speed / fabs(diffY);
	if (speed_calcY < Mouse_max_Speed) speed_calcY = Mouse_max_Speed;
	if (speed_calcY > Mouse_min_Speed) speed_calcY = Mouse_min_Speed;

	pos_mouseX += diffX / (speed_calcX + Mouse_constant_Speed);
	pos_mouseY += diffY / (speed_calcY + Mouse_constant_Speed);

	if (pos_mouseX < 0) pos_mouseX = 0;
	if (pos_mouseY < 0) pos_mouseY = 0;
	if (pos_mouseX > get_Resolution_X()) pos_mouseX = get_Resolution_X();
	if (pos_mouseY > get_Resolution_Y()) pos_mouseY = get_Resolution_Y();

	Pos_X = arrondi(pos_mouseX);
	Pos_Y = arrondi(pos_mouseY);

	souris_placer(centre, centre, 0);
	return 0;
}

void _SYSTEME_Cpcdos_OSx__::ClearKeyboardBuffer()
{
	// Vider la file des touches et des evenements
	EvenementEcran e;
	while (ecran_evenement(&e))
		dormir(1);
}

int32_t _SYSTEME_Cpcdos_OSx__::creer_Repertoire(Chaine&& NomDossier, const Chaine& Attributs)
{
	// Cette fonction permet de creer les repertoire mais.. intelligement ! Cet a dire qu'il est capable de creer
	// toute l'arborescence ABSOLUE demandee si les dossiers sont manquants ;)

	int32_t TABLEAU_index = 1;
	int32_t TestSLASH = 0;
	const int32_t NombreSousRepertoire = 64;

	Chaine Path_Restant;
	Chaine TABLEAU_Dossiers[NombreSousRepertoire + 1];

	// Chercher le dernier '/' et le supprimer
	if (NomDossier.milieu(NomDossier.longueur()) == "/")
		NomDossier = NomDossier.milieu(1, NomDossier.longueur() - 1);	// On supprime le caractere

	// Reformaliser le path correctement
	NomDossier = systeme().check_NomAutorise(NomDossier.sans_espaces_gauche('\t').sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_gauche().sans_espaces_droite('\t').sans_espaces_droite(), true, true, false);

	Path_Restant = NomDossier;

	journal(en_francais()
		? texte("[SYSTEME] Creation du repertoire '", Path_Restant, "'")
		: texte("[SYSTEM] Creating path '", Path_Restant, "'"), dbg().Couleur_ERREUR, DATE);

	// Remplir un tableau de dossiers pour les creer
	for (int32_t Boucle = 1; Boucle <= NombreSousRepertoire; Boucle++)	// Nombre maximum de dossier sinon ca fais beaucoup!
	{

		// Tester la presence d'un SLASH
		TestSLASH = Path_Restant.cherche("\\");
		if (TestSLASH > 0)
		{

			// un '\' est present, on stocke le premier nom de dossier en accumulant les autres
			if (TABLEAU_index == 1)
				TABLEAU_Dossiers[TABLEAU_index] = Path_Restant.milieu(1, TestSLASH - 1);
			else
				TABLEAU_Dossiers[TABLEAU_index] = texte(TABLEAU_Dossiers[TABLEAU_index - 1], "\\", Path_Restant.milieu(1, TestSLASH - 1));

			// incremente le tableau
			TABLEAU_index++;

			// On supprime le dossier incrit
			Path_Restant = Path_Restant.milieu(TestSLASH + 1);
		}
		else
		{

			// Il n'y en a plus!
			if (TABLEAU_index == 1)
				TABLEAU_Dossiers[TABLEAU_index] = Path_Restant;	// Pas d'autres dossiers
			else
				TABLEAU_Dossiers[TABLEAU_index] = texte(TABLEAU_Dossiers[TABLEAU_index - 1], "\\", Path_Restant);	// Concat avec d'autres dossiers
			break;
		}
	}

	// On creer les repertoire 1 par 1
	for (int32_t Boucle = 1; Boucle <= TABLEAU_index; Boucle++)
	{
		if (TABLEAU_Dossiers[Boucle].longueur() > 128)
		{

			journal(selon_langue("[SYSTEME] Impossible de creer le repertoire, nom dossier trop long.", "[SYSTEM] Unable to create directory, folder name too large"), dbg().Couleur_ERREUR, DATE);
			return -1;
		}

		creer_Repertoire__fbcrt(TABLEAU_Dossiers[Boucle], Attributs);	// echoue si le dossier existe deja : sans consequence
	}

	return 1;
}

bool _SYSTEME_Cpcdos_OSx__::creer_Repertoire__fbcrt(const Chaine& NomDossier, const Chaine& /*Attributs*/)
{
	// Cette fonction va creer le repertoire depuis le CRT de FreeBasic

	return dossier_creer(NomDossier.texte());
}

bool _SYSTEME_Cpcdos_OSx__::lister_Repertoire(const Chaine& RepertoireSource, const Chaine& Filtre, _FICHER_DOSSIER_& instance_FICHIER_DOSSIER)
{
	return lister_Repertoire(RepertoireSource, Filtre, instance_FICHIER_DOSSIER, 0);
}

bool _SYSTEME_Cpcdos_OSx__::lister_Repertoire(const Chaine& RepertoireSource, const Chaine& Filtre, _FICHER_DOSSIER_& instance_FICHIER_DOSSIER, int32_t jump)
{
	// Cette fonction permet de lister le contenu d'un repertoire

	uint32_t retour_attributs = 0;
	Chaine NomElement;

	instance_FICHIER_DOSSIER.path = RepertoireSource;

	const _Attributs_io_& io = systeme().Attributs_IO_INSTANCE;
	NomElement = dossier_premier(texte(RepertoireSource, Filtre), io.attrib_Normal | io.attrib_Hidden | io.attrib_System | io.attrib_Directory, retour_attributs);

	if (NomElement.vide())
		instance_FICHIER_DOSSIER.Est_OK = false;
	else
		instance_FICHIER_DOSSIER.Est_OK = true;

	int32_t Sauts_ = 0;
	entrer_section_critique();
	while (NomElement.longueur() != 0)	// Boucle jsuqu'a qu'il n'y a plus d'elements
	{
		// If (NomElement <> ".") And (NomElement <> "..") Then ' Ignorer les "." et ".."

		Sauts_++;

		if (Sauts_ >= jump)
		{
			if (NomElement != ".")	// Ignorer le "." uniquement
			{

				// Si le nombre d'elements a memoriser sort de la limite, on arrete
				if (instance_FICHIER_DOSSIER.nb_elements >= instance_FICHIER_DOSSIER.nb_MAX_elements)
				{
					journal(selon_langue("[SYSTEME] Trop d'elements, veuillez filtrer.", "[SYSTEM] Too much elements, please to filter"), dbg().Couleur_Action, DATE, RetourVAR_resolution.texte());
					break;
				}

				// Incrementer le nombre d'elements
				instance_FICHIER_DOSSIER.nb_elements++;

				// Stocker le nom d'element actuel
				instance_FICHIER_DOSSIER.liste_Elements[instance_FICHIER_DOSSIER.nb_elements] = NomElement;

				auto& attributs = instance_FICHIER_DOSSIER.attributs_Elements[instance_FICHIER_DOSSIER.nb_elements];
				attributs.EstUnDossier = (retour_attributs & ATTR_DOSSIER) != 0;
				if (attributs.EstUnDossier)
					instance_FICHIER_DOSSIER.nb_dossiers++;
				else
				{
					instance_FICHIER_DOSSIER.nb_fichiers++;

					// Combler le probleme d'affichage des tailles a cause du chemin relatif qui se tranforme comme ceci "\Fichier.cpc"
					if (RepertoireSource.vide())
						attributs.Taille = noyau().Taille_Fichier(Chaine(NomElement));
					else
						attributs.Taille = noyau().Taille_Fichier(texte(RepertoireSource, "\\", NomElement));
				}

				// Les attributs absents gardent leur ancienne valeur
				attributs.attrib_Nombre = 0;
				if (retour_attributs & ATTR_NORMAL)		{ attributs.attrib_Normal = true;	attributs.attrib_Nombre++; }
				if (retour_attributs & ATTR_LECTURE)	{ attributs.attrib_ReadOnly = true;	attributs.attrib_Nombre++; }
				if (retour_attributs & ATTR_CACHE)		{ attributs.attrib_Hidden = true;	attributs.attrib_Nombre++; }
				if (retour_attributs & ATTR_SYSTEME)	{ attributs.attrib_System = true;	attributs.attrib_Nombre++; }
				if (retour_attributs & ATTR_ARCHIVE)	{ attributs.attrib_Archive = true;	attributs.attrib_Nombre++; }
			}
		}

		// Chercher le prochain nom d'element
		NomElement = dossier_suivant(retour_attributs);
	}
	sortir_section_critique();

	return instance_FICHIER_DOSSIER.Est_OK;
}

bool _SYSTEME_Cpcdos_OSx__::Display_all_drives()
{
	// Cette fonction permet d'afficher les proprietes de TOUS les lecteurs

	// Afficher tous les lecteurs
	for (int32_t index = 0; index <= drives_list.nb_drives; index++)
	{

		if (Ignore_FLOPPY_A)
		{
			if (drives_list.Drives_LETTER[index] == "A")
				continue;
		}

		if (Ignore_FLOPPY_B)
		{
			if (drives_list.Drives_LETTER[index] == "B")
				continue;
		}

		Display_drive(index);
	}

	return true;
}

bool _SYSTEME_Cpcdos_OSx__::Display_drive(int32_t index)
{
	// Cette fonction permet d'afficher les proprietes d'un lecteur

	if (index <= drives_list.nb_drives)
	{

		// Recuperer les informations
		Chaine _LETTER(drives_list.Drives_LETTER[index]);
		Chaine _LABEL(drives_list.Drives_LABEL[index]);
		Chaine _SYSFILE(drives_list.Drives_SYSFILE[index]);
		Chaine _SERIAL_No(drives_list.Drives_SERIAL_No[index]);
		int32_t _SIZE = drives_list.Drives_SIZE[index];
		int32_t _FREE_SIZE = drives_list.Drives_FREE_SIZE[index];

		if (!_LETTER.vide())
		{
			// Et les afficher
			journal(en_francais()
				? texte(" --> LECTEUR ", _LETTER, ": '", _LABEL, "' ", _SYSFILE, " Libre ", arrondi(_FREE_SIZE / noyau()._GIGA_OCTETS), "/", arrondi(_SIZE / noyau()._MEGA_OCTETS), " mo - 0x", _SERIAL_No.minuscules())
				: texte(" --> DRIVE ", _LETTER, ": '", _LABEL, "' ", _SYSFILE, " Free ", arrondi(_FREE_SIZE / noyau()._GIGA_OCTETS), "/", arrondi(_SIZE / noyau()._MEGA_OCTETS), " mb - 0x", _SERIAL_No.minuscules()), dbg().Couleur_SURBRILLE, OBLIGATOIRE);
			return true;
		}
		else
			return false;
	}
	else
	{
		journal(selon_langue("[SYSTEME] Display_drive() index introuvable", "[SYSTEME] Display_drive() Not found index"), dbg().Couleur_ERREUR, OBLIGATOIRE);

		return false;
	}
}

bool _SYSTEME_Cpcdos_OSx__::Drive_list_to_dir_instance(_FICHER_DOSSIER_& instance_FICHIER_DOSSIER)
{
	// Cette fonction permet de placer la liste des lecteurs dans l'instance d'affichage de dossier/fichier compatible pour l'explorer

	Chaine NomElement;
	int32_t index = 0;

	// if Ignore_FLOPPY_A = true Then index += 1
	// if Ignore_FLOPPY_B = true Then index += 1

	instance_FICHIER_DOSSIER.path.vider();
	instance_FICHIER_DOSSIER.Est_OK = true;

	// Remettre a zero la liste des elements
	instance_FICHIER_DOSSIER.nb_dossiers = 0;
	instance_FICHIER_DOSSIER.nb_elements = 0;

	NomElement = "NULL";

	entrer_section_critique();
	for (int32_t boucle = 0; boucle <= drives_list.nb_drives; boucle++)
	{

		// Recuperer la lettre du lecteur
		NomElement = drives_list.Drives_LETTER[index];

		// S'il n'y a plus d'elements
		if (!NomElement.vide())
		{

			// Incrementer le nombre d'elements
			instance_FICHIER_DOSSIER.nb_dossiers++;
			instance_FICHIER_DOSSIER.nb_elements++;

			// Ajouter a la liste
			instance_FICHIER_DOSSIER.liste_Elements[instance_FICHIER_DOSSIER.nb_elements] = texte(NomElement, ":\\");

			// Considerer comme un dossier
			instance_FICHIER_DOSSIER.attributs_Elements[instance_FICHIER_DOSSIER.nb_elements].EstUnDossier = true;

			index++;

			// Si le nombre d'elements a memoriser sort de la limite, on arrete
			if (instance_FICHIER_DOSSIER.nb_elements >= instance_FICHIER_DOSSIER.nb_MAX_elements)
			{
				journal(selon_langue("[SYSTEME] Trop d'elements, veuillez filtrer.", "[SYSTEM] Too much elements, please to filter"), dbg().Couleur_Action, DATE, RetourVAR_resolution.texte());
				break;
			}
		}
	}
	sortir_section_critique();

	return instance_FICHIER_DOSSIER.Est_OK;
}

bool _SYSTEME_Cpcdos_OSx__::update_drives()
{
	// Cette fonction permet de mettre a jour la liste des lecteurs
	// disponibles dans une structure

	entrer_section_critique();

	// Mettre a jour la lettre des lecteurs dispo
	get_Drives();

	// Afficher si les disquettes sont ignores
	if (en_francais())
	{
		if (Ignore_FLOPPY_A)
			journal("[SYSTEME] update_drives() Lecteur disquette A: ignore", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);

		if (Ignore_FLOPPY_B)
			journal("[SYSTEME] update_drives() Lecteur disquette B: ignore", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
	}
	else
	{
		if (Ignore_FLOPPY_A)
			journal("[SYSTEME] update_drives() Floppy drive A: ignored", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);

		if (Ignore_FLOPPY_B)
			journal("[SYSTEME] update_drives() Floppy drive B: ignored", dbg().Couleur_AVERTISSEMENT, DATE | OBLIGATOIRE);
	}

	// Mettre a jour les infos va leur MID
	for (int32_t index = 0; index <= drives_list.nb_drives; index++)
	{
		if (Ignore_FLOPPY_A)
		{
			if (drives_list.Drives_LETTER[index] == "A")
				continue;
		}

		if (Ignore_FLOPPY_B)
		{
			if (drives_list.Drives_LETTER[index] == "B")
				continue;
		}

		if (!drives_list.Drives_LETTER[index].vide())
		{

			// Update drive size in the cpcdos structure
			get_Size_drive(drives_list.Drives_LETTER[index], index);

			// Update drive MID in the cpcdos structure
			get_MID_drive(drives_list.Drives_LETTER[index], index);
		}
	}

	sortir_section_critique();

	return true;
}

bool _SYSTEME_Cpcdos_OSx__::get_Drives()
{
	// Cette fonction permet de retourner la liste des lecteurs

	// Utilisation du IOCTL (AH:0x44 & AL:0x09)
	// Si AX = 0Fh, lecteur non valide

	entrer_section_critique();

	__dpmi_regs Reg{};
	Chaine Lecteur;

	journal(selon_langue("[SYSTEME] get_Drives() Mise a jour de la liste des lecteurs ...", "[SYSTEME] get_Drives() Updating drives list ... '"), dbg().Couleur_Action, DATE | OBLIGATOIRE);

	// Remettre a zero
	drives_list.nb_drives = 0;

	for (int8_t index = 1; index <= 26; index++)
	{

		bool LectIgnore = false;

		// IOCTL : INT 21h AX=4409h, BX = lecteur ; retenue si le lecteur n'existe pas
		Reg.x.ax = 0x4409;
		Reg.x.bx = static_cast<uint16_t>(index);
		__dpmi_int(0x21, &Reg);
		if (Reg.x.flags & 1)
			continue;

		// Autrement on ajoute a la liste!
		Lecteur = caractere(64 + Reg.x.bx);

		if (!Lecteur.vide())
		{

			// Ignorer les lecteur disquettes
			if (Lecteur == "A")
			{
				if (Ignore_FLOPPY_A)
					LectIgnore = true;
			}

			if (Lecteur == "B")
			{
				if (Ignore_FLOPPY_B)
					LectIgnore = true;
			}

			// Si c'est une disquette ignoree
			if (LectIgnore)
			{
				if (en_francais())
				{
					journal(texte(" - ", drives_list.nb_drives, " [TROUVE] '", Lecteur, ":' (ID:", index, "') semble disponible"), dbg().Couleur_OK, SUITE | OBLIGATOIRE);
					journal(" LECTEUR IGNORE", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE);
				}
				else
				{
					journal(texte(" - ", drives_list.nb_drives, " [FOUND] '", Lecteur, ":' (ID:", index, "') seem avaiable"), dbg().Couleur_OK, SUITE | OBLIGATOIRE);
					journal(" IGNORED DRIVE", dbg().Couleur_AVERTISSEMENT, OBLIGATOIRE);
				}
			}
			else
			{
				journal(en_francais()
					? texte(" - ", drives_list.nb_drives, " [TROUVE] '", Lecteur, ":' (ID:", index, "') semble disponible")
					: texte(" - ", drives_list.nb_drives, " [FOUND] '", Lecteur, ":' (ID:", index, "') seem avaiable"), dbg().Couleur_OK, OBLIGATOIRE);

				// Ajouter jour 1 par 1
				drives_list.Drives_LETTER[drives_list.nb_drives] = Lecteur;
				drives_list.nb_drives++;
			}
		}
	}

	journal(en_francais()
		? texte("[SYSTEME] get_Drives() ", drives_list.nb_drives, " lecteurs trouves et indexes")
		: texte("[SYSTEME] get_Drives() ", drives_list.nb_drives, " drives found and indexed"), dbg().Couleur_Action, OBLIGATOIRE);

	sortir_section_critique();

	// Retourner la liste des lecteurs du PC
	return true;
}

bool _SYSTEME_Cpcdos_OSx__::get_Size_drive(const Chaine& lettre_lecteur, int32_t index)
{
	// Cette fonction permet de mettre a jour la taile d'un disque

	uint16_t numero_lecteur = static_cast<uint16_t>(lettre_lecteur.code() - 64);

	journal(texte("[SYSTEME] get_Size_drive() '", lettre_lecteur, ":' (id:", numero_lecteur, ") --> "), dbg().Couleur_Action, SUITE | OBLIGATOIRE);

	// INT 21h AH=36h : place d'un disque
	__dpmi_regs reg{};
	reg.h.ah = 0x36;
	reg.h.dl = static_cast<uint8_t>(numero_lecteur);
	__dpmi_int(0x21, &reg);
	const int32_t Secteurs_par_Clusters = reg.x.ax;
	const int32_t Clusters_Disponibles = reg.x.bx;
	const int32_t Octets_par_Clusters = reg.x.cx;
	const int32_t Clusters_Totaux = reg.x.dx;

	// Calculer le CHS (Cluster x Head x Sector)
	int32_t Taille_TOTALE = Octets_par_Clusters * Secteurs_par_Clusters * Clusters_Totaux;
	int32_t Taille_LIBRE = Octets_par_Clusters * Secteurs_par_Clusters * Clusters_Disponibles;

	// Stocker la taille totale
	drives_list.Drives_SIZE[index] = Taille_TOTALE;
	drives_list.Drives_FREE_SIZE[index] = Taille_LIBRE;

	journal(en_francais()
		? texte(Taille_TOTALE, " octets, dont ", Taille_LIBRE, " octets de libre.")
		: texte(Taille_TOTALE, " byte, including ", Taille_LIBRE, " free bytes."), dbg().Couleur_VALIDATION, OBLIGATOIRE);

	return true;
}

bool _SYSTEME_Cpcdos_OSx__::get_MID_drive(const Chaine& lettre_lecteur, int32_t index)
{
	// Cette fonction permet de recuperer la structure MID
	// Afin de recuperer les informations d'un lecteur
	// tel que le systeme de fichier, label, numero de serie etc...

	entrer_section_critique();

	// Recuperer la lettre du lecteur
	uint16_t numero_lecteur = static_cast<uint16_t>(lettre_lecteur.code() - 64);

	journal(en_francais()
		? texte("[SYSTEME] get_MID_drive() Obtention de la structure MID de '", lettre_lecteur, ":' (id:", numero_lecteur, ") ...")
		: texte("[SYSTEME] get_MID_drive() Getting MID structure for '", lettre_lecteur, ":' (id:", numero_lecteur, ") ..."), dbg().Couleur_Action, OBLIGATOIRE);

	// Le DOS remplit la structure dans un bloc de memoire basse
	int selecteur = 0;
	const int segment = __dpmi_allocate_dos_memory((sizeof(InfosDisque) + 15) / 16, &selecteur);
	if (segment < 0)
	{
		journal(selon_langue("[SYSTEME] get_MID_drive() Impossible d'allouer de la memoire", "[SYSTEM] get_MID_drive() Unable to allocate memory"), dbg().Couleur_ERREUR, OBLIGATOIRE);

		sortir_section_critique();
		return false;
	}

	// INT 21h AX=440Dh, CL=66h : lire le Media ID, CH=08h : disque
	__dpmi_regs reg{};
	reg.x.ax = 0x440D;
	reg.x.bx = numero_lecteur;
	reg.x.cx = 0x0866;
	reg.x.ds = static_cast<uint16_t>(segment);
	__dpmi_int(0x21, &reg);

	InfosDisque infos;
	movedata(static_cast<unsigned>(selecteur), 0, static_cast<unsigned>(_my_ds()), reinterpret_cast<unsigned>(&infos), sizeof infos);
	__dpmi_free_dos_memory(selecteur);

	if (reg.x.flags & 1)
	{
		journal(selon_langue("[SYSTEME] get_MID_drive() Erreur du Media ID", "[SYSTEM] get_MID_drive() Media ID error"), dbg().Couleur_ERREUR, OBLIGATOIRE);

		sortir_section_critique();
		return false;
	}

	journal(en_francais()
		? "[SYSTEME] get_MID_drive() [OK] - Mise a jour de la stucture depuis les resultats du MID"
		: texte("[SYSTEME] get_MID_drive() [OK] - Updating struct from MID results", lettre_lecteur, ":' (", index, ") ..."), dbg().Couleur_Action, OBLIGATOIRE);

	// Ajouter le numero de serie
	drives_list.Drives_SERIAL_No[index] = Chaine::hexa(infos.numero_serie).sans_espaces_gauche().sans_espaces_droite();

	journal(en_francais()
		? texte(" --> NUMERO DE SERIE '", drives_list.Drives_SERIAL_No[index], "'")
		: texte(" --> SERIAL NUMBER ", drives_list.Drives_SERIAL_No[index], "'"), dbg().Couleur_OK, OBLIGATOIRE);

	// Ajouter le nom du drive (Drives_LABEL)
	Chaine label;
	for (int32_t i = 0; i <= 10; i++)
		label += caractere(infos.label[i]);
	drives_list.Drives_LABEL[index] = label.sans_espaces_gauche().sans_espaces_droite();

	journal(texte(" --> LABEL '", drives_list.Drives_LABEL[index], "'"), dbg().Couleur_OK, OBLIGATOIRE);

	// Ajouter le nom du systeme de fichier
	Chaine sysfile;
	for (int32_t i = 0; i <= 7; i++)
		sysfile += caractere(infos.systeme[i]);
	drives_list.Drives_SYSFILE[index] = sysfile.sans_espaces_gauche().sans_espaces_droite();

	journal(en_francais()
		? texte(" --> SYSTEME DE FICHIER '", drives_list.Drives_SYSFILE[index], "'")
		: texte(" --> FILE SYSTEM ", drives_list.Drives_SYSFILE[index], "'"), dbg().Couleur_OK, OBLIGATOIRE);
	sortir_section_critique();

	return true;
}

Chaine _SYSTEME_Cpcdos_OSx__::check_NomAutorise(Chaine&& NomElement, bool PathComplet, bool Check_SFN, bool /*SFN*/)
{
	// Cette fonction va permettre de corriger les catacteres non autorise par '_'
	// Check_SFN permet de convertir en SFN seulement si le LFN n'est pas intalle
	// SFN va permettre de FORCER la conversion

	// Si le LFN est desactive, alors on converti le chemin en SFN
	if (Check_SFN)
	{
		// IF PathComplet = FALSE Then
		// if INSTR(NomElement, ".") > 0 Then
		// IF LEN(MID(NomElement, 1, INSTR(NomElement, ".") - 1) > 8 Then
		// ' Si le nom avant le '.' est plus grand que 8 alors on le coupe 2 avant
		// ' On recupere l'extension
		// Dim Extension as String = MID(NomElement, INSTR(NomElement, ".") + 1)
		// ' Couper le nom
		// NomElement = MID(NomElement, 1, INSTR(NomElement, ".") - 3)
		// ' Si l'extension est plus grand que 3 alors on le coupe a 3
		// IF LEN(Extension) > 3 Then Extension = MID(Extension, 1, 3)
		// End if
		// End if
		// End if
	}

	// Si trop grand, on decoupe!
	if (NomElement.longueur() > 250)
		NomElement = NomElement.milieu(1, 250);

	if (NomElement.cherche("<") > 0)
		NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "<", "_");
	if (NomElement.cherche(">") > 0)
		NomElement = noyau().remplacer_Caractere(Chaine(NomElement), ">", "_");
	if (NomElement.cherche("\"") > 0)
		NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "\"", "_");
	if (NomElement.cherche("|") > 0)
		NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "|", "_");
	if (NomElement.cherche("?") > 0)
		NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "?", "_");
	if (NomElement.cherche("*") > 0)
		NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "*", "_");

	// S'il s'agit d'un chemin d'acces
	if (PathComplet)
	{
		if (NomElement.cherche("/") > 0)
			NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "/", "\\");
		if (NomElement.cherche("//") > 0)	// Doublon
			NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "//", "\\");
		if (NomElement.cherche("///") > 0)
			NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "///", "\\");
		if (NomElement.cherche("////") > 0)	// Limite
			NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "////", "\\");
	}
	else
	{
		// Ou simplement d'un fichier
		if (NomElement.cherche("/") > 0)
			NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "_", "_");
		if (NomElement.cherche("\\") > 0)
			NomElement = noyau().remplacer_Caractere(Chaine(NomElement), "_", "_");
	}

	// On renvoie la correction
	return Chaine(NomElement);
}

bool _SYSTEME_Cpcdos_OSx__::check_NomAutorise(Chaine&& NomElement, bool PathComplet)
{
	// Renvoie TRUE pour dire OK le fichier ou le path est correct
	// Revoie FALSE pour dire que non

	if (NomElement.cherche("<") > 0)
		return false;
	if (NomElement.cherche(">") > 0)
		return false;
	if (NomElement.cherche("\"") > 0)
		return false;
	if (NomElement.cherche("|") > 0)
		return false;
	if (NomElement.cherche("?") > 0)
		return false;
	if (NomElement.cherche("*") > 0)
		return false;

	// S'il s'agit d'un chemin d'acces
	if (PathComplet)
	{
		if (NomElement.cherche("/") > 0)
			return false;
	}
	else
	{
		// Ou simplement d'un fichier
		if (NomElement.cherche("/") > 0)
			return false;
		if (NomElement.cherche("\\") > 0)
			return false;
	}

	// OK
	return true;
}

Chaine _SYSTEME_Cpcdos_OSx__::getHandleType(int32_t Numero_Handle)
{
	// Cette fonction permet de chercher a quoi correspond le handle
	// Fenetre, bouton, picturebox, instance....
	// Si retourne "NULL" c'est qu'il existe pas

	// 1111 = bootscreen

	// gui font
	// if Numero_Handle = 2222 Then
	// return "Font"
	// End if

	// Chercher les fenetres
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_FENETRE; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("Window(", sci().INST_INIT_GUI.GUI__FENETRE[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les boutons
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_BOUTON; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("Button(", sci().INST_INIT_GUI.GUI__BOUTON[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les picturebox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PICTUREBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("PictureBox(", sci().INST_INIT_GUI.GUI__PICTUREBOX[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les textbloc
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBLOCK; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("TextBloc(", sci().INST_INIT_GUI.GUI__TEXTBLOCK[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les TextBox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_TEXTBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("TextBox(", sci().INST_INIT_GUI.GUI__TEXTBOX[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les checkbox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_CHECKBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("CheckBox(", sci().INST_INIT_GUI.GUI__CHECKBOX[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les Progressbar
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_PROGRESSBAR; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("ProgressBar(", sci().INST_INIT_GUI.GUI__PROGRESSBAR[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les exporer
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_EXPLORER; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("Explorer(", sci().INST_INIT_GUI.GUI__EXPLORER[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	// Chercher les listbox
	for (int32_t boucle = 1; boucle <= noyau()._MAX_GUI_LISTBOX; boucle++)
	{
		if (sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.Handle == static_cast<uint32_t>(Numero_Handle))
		{

			return texte("Listbox(", sci().INST_INIT_GUI.GUI__LISTBOX[boucle].Identification_Objet.Nom, ") #", boucle);
		}
	}

	return Chaine("null");
}

bool _SYSTEME_Cpcdos_OSx__::Convert_TTF_to_PNG()
{
	// This function allow to convert TTF files to PNG file with Win32 x86 external program (for best performances and compatibilities)

	journal("Load_png_font() : Loading TTF files ...", dbg().Couleur_Action, OBLIGATOIRE);

	ccp().CpcdosCP_SHELL("exe/ /win32 KRNL/x86/ttf_gen.exe", systeme()._MAIN_CLE, 5, 0, "");

	// Verifier si le font s'est charge ICI

	return true;
}

bool _SYSTEME_Cpcdos_OSx__::Load_TTF_config()
{
	// This function allow to load PNG image to memory

	journal("Load_png_font()", dbg().Couleur_Action, OBLIGATOIRE);

	int32_t Position_Debut = 1;
	int32_t Position_FIN = 1;

	journal("Load_png_font() : Loading front list from " "KRNL\\CONFIG\\fonts.cfg", dbg().Couleur_Action, OBLIGATOIRE);

	Chaine Buffer_Fichier = noyau().Lire_fichier_complet("KRNL\\CONFIG\\fonts.cfg");
	Chaine Chaine_Ligne;

	systeme().font_manager.font_path_dir.vider();

	for (int32_t Nombre_police = 0; Nombre_police <= systeme().font_manager.fonts_number_MAX; Nombre_police++)
	{

		Position_FIN = Buffer_Fichier.cherche(CRLF, Position_Debut);

		if (Position_FIN < 1)
			Position_FIN = Buffer_Fichier.longueur();

		// Recuperer la ligne dans le fichier en supprimant le CRLF a la fin
		Chaine_Ligne = Buffer_Fichier.milieu(Position_Debut, Position_FIN - Position_Debut);

		if (Chaine_Ligne.vide())
			break;

		Position_Debut = Position_FIN + 2;

		// Media fonts
		if (systeme().font_manager.font_path_dir.longueur() == 0 && Nombre_police == 0)	// premiere ligne
		{
			systeme().font_manager.font_path_dir = Chaine_Ligne.milieu(Chaine_Ligne.cherche("SRC=") + 4).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

			// Ne fait pas partie de la liste
			Nombre_police--;
		}
		else
		{

			// Recuperer le nom de la police
			systeme().font_manager.font_name[Nombre_police] = Chaine_Ligne.milieu(1, Chaine_Ligne.cherche("=") - 1).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();

			systeme().font_manager.font_path_ttf[Nombre_police] = texte(systeme().font_manager.font_path_dir, "\\", systeme().font_manager.font_name[Nombre_police], ".TTF");
			systeme().font_manager.font_path_png[Nombre_police] = texte("TEMP\\FONTS\\", systeme().font_manager.font_name[Nombre_police], ".PNG");
			systeme().font_manager.font_path_ini[Nombre_police] = texte("TEMP\\FONTS\\", systeme().font_manager.font_name[Nombre_police], ".INI");

			// Recuperer la liste des sizes
			Chaine Liste_sizes = Chaine_Ligne.milieu(Chaine_Ligne.cherche("=") + 1).sans_espaces_droite('\r').sans_espaces_droite('\n').sans_espaces_droite();
			Chaine list_sizes_tmp(Liste_sizes);

			Chaine Nombre_STR;
			int32_t index_array = 0;
			for (int32_t boucle = 1; boucle <= 128; boucle++)
			{

				// DEBUG("Load_png_font() : " & CPCDOS_INSTANCE.SYSTEME_INSTANCE.font_manager.font_sizes(Nombre_police, boucle), CPCDOS_INSTANCE.DEBUG_INSTANCE.Ecran, CPCDOS_INSTANCE.DEBUG_INSTANCE.NonLog, CPCDOS_INSTANCE.DEBUG_INSTANCE.Couleur_ACTION, 0, CPCDOS_INSTANCE.DEBUG_INSTANCE.CRLF, CPCDOS_INSTANCE.DEBUG_INSTANCE.SansDate, CPCDOS_INSTANCE.DEBUG_INSTANCE.SIGN_AFF, "")

				if (list_sizes_tmp.milieu(boucle, 1) == ",")
				{

					if (index_array >= 0 && index_array <= 24)
						systeme().font_manager.font_sizes[Nombre_police][index_array] = arrondi(Nombre_STR.valeur());

					if (index_array < 24)
						index_array++;
					else
						break;
					Nombre_STR.vider();
				}
				else
				{
					// Si on arrive a la fin
					if (list_sizes_tmp.milieu(boucle, 1).vide())
					{
						if (index_array >= 0 && index_array <= 24)
						{
							systeme().font_manager.font_sizes[Nombre_police][index_array] = arrondi(Nombre_STR.valeur());
							systeme().font_manager.font_nb_sizes[Nombre_police] = index_array;
						}

						break;	// bye bye pelo !
					}
					else
					{
						// On cumule lettre par lettre, par ce que "Chiffres et des Lettres". C'etait pas drole... Mais drole d'emission...
						Nombre_STR += list_sizes_tmp.milieu(boucle, 1);
					}
				}
			}

			// Increment fonts number
			systeme().font_manager.fonts_number++;

			// Display informations about font
			journal(texte("Load_png_font() : Font name : '", systeme().font_manager.font_name[Nombre_police], "'"), dbg().Couleur_OK, OBLIGATOIRE);
			journal("Load_png_font() : Sizes     : '", dbg().Couleur_Normal, SUITE | OBLIGATOIRE);

			for (int32_t boucle = 0; boucle <= systeme().font_manager.font_nb_sizes[Nombre_police]; boucle++)
				journal(texte(systeme().font_manager.font_sizes[Nombre_police][boucle], " "), dbg().Couleur_VALIDATION, SUITE | OBLIGATOIRE);

			journal("'", dbg().Couleur_Normal, OBLIGATOIRE);
		}

		if (Position_FIN == Buffer_Fichier.longueur())
			break;
	}

	// Fix: only decrement if at least one font has been parsed.
	if (systeme().font_manager.fonts_number > 0)
		systeme().font_manager.fonts_number--;

	bool loaded_ttf_config = false;

	// Load INI file by font
	for (int32_t Nombre_police = 0; Nombre_police <= systeme().font_manager.fonts_number; Nombre_police++)
	{

		journal(texte("Load_png_font() : Loading fonts configuration from '", systeme().font_manager.font_path_ini[Nombre_police], "'"), dbg().Couleur_Action, OBLIGATOIRE);

		for (int32_t boucle = 0; boucle <= systeme().font_manager.font_nb_sizes[Nombre_police]; boucle++)
		{

			// Read INI values from font file
			Chaine test = noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "width");

			// If this works, we continue ! We put coordinates values by fonts
			if (!test.vide())
			{
				// WIDTH
				systeme().font_manager.font_pos[Nombre_police][boucle].width = arrondi(noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "width").valeur());

				// HEIGHT
				systeme().font_manager.font_pos[Nombre_police][boucle].height = arrondi(noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "height").valeur());

				// ORG_X
				systeme().font_manager.font_pos[Nombre_police][boucle].org_x = arrondi(noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "org_x").valeur());

				// ORG_Y
				systeme().font_manager.font_pos[Nombre_police][boucle].org_y = arrondi(noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "org_y").valeur());

				// SIZE_X
				systeme().font_manager.font_pos[Nombre_police][boucle].size_x = arrondi(noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "size_x").valeur());

				// SIZE_Y
				systeme().font_manager.font_pos[Nombre_police][boucle].size_y = arrondi(noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "size_y").valeur());

				Chaine Nombre_STR;
				int32_t index_array = 0;
				Chaine char_values = noyau().Read_INI_value(systeme().font_manager.font_path_ini[Nombre_police], texte("FONT_SIZE_", systeme().font_manager.font_sizes[Nombre_police][boucle]), "char_size");
				for (int32_t char_index = 1; char_index <= 1024; char_index++)
				{

					if (char_values.milieu(char_index, 1) == ",")
					{

						if (Nombre_STR.valeur() < 800)
						{
							if (index_array >= 0 && index_array <= 128)
								systeme().font_manager.font_pos[Nombre_police][boucle].size_char[index_array] = arrondi(Nombre_STR.valeur());
						}

						if (index_array < 128)
							index_array++;
						else
							break;
						Nombre_STR.vider();
					}
					else
					{
						// Si on arrive a la fin
						if (char_values.milieu(char_index, 1).vide())
						{
							if (index_array >= 0 && index_array <= 128)
								systeme().font_manager.font_pos[Nombre_police][boucle].size_char[index_array] = arrondi(Nombre_STR.valeur());

							break;	// bye bye pelo !
						}
						else
						{
							// On cumule lettre par lettre
							Nombre_STR += char_values.milieu(char_index, 1);
						}
					}
				}

				loaded_ttf_config = true;
			}
			else
			{
				// NEXT !
				continue;
			}
		}
	}

	if (loaded_ttf_config)
	{
		journal("Load_png_font() : TTF font configuration loaded !", dbg().Couleur_OK, OBLIGATOIRE);
		return true;
	}
	else
		journal("Load_png_font() : Unable to load TTF font configuration.", dbg().Couleur_ERREUR, OBLIGATOIRE);
	return false;
}

bool _SYSTEME_Cpcdos_OSx__::Load_TTF_Map()
{
	// This function allow to load PNG image to memory

	journal("Load_TTF_Map() : Loading TTF bitmap", dbg().Couleur_VALIDATION, DATE | OBLIGATOIRE);

	for (int32_t Nombre_police = 0; Nombre_police <= systeme().font_manager.fonts_number; Nombre_police++)
	{

		journal(texte("Load_TTF_Map() : Loading converted '", systeme().font_manager.font_name[Nombre_police], "' font"), dbg().Couleur_Action, SUITE | OBLIGATOIRE);

		// Load png bitmap to memory
		systeme().font_manager.font_img_id[Nombre_police] = systeme().Memoire_MAP.Creer_BITMAP_depuis_FILE(Chaine(systeme().font_manager.font_path_png[Nombre_police]), systeme().font_id_handle);

		if (systeme().font_manager.font_img_id[Nombre_police] == 0)
		{
			journal(texte("[ERROR] Unable to load FONT map ", systeme().font_manager.font_path_png[Nombre_police], ". Index (", Nombre_police, ") "), dbg().Couleur_ERREUR, OBLIGATOIRE);
			return false;
		}
		else
			journal("[OK]", dbg().Couleur_OK, OBLIGATOIRE);
	}

	journal("Load_TTF_Map() : Finish!", dbg().Couleur_VALIDATION, DATE | OBLIGATOIRE);

	return true;
}

int32_t _SYSTEME_Cpcdos_OSx__::font_len(ChaineFB& text, const Chaine& police_name, int32_t police_size)
{
	// This function allow to calculate size of font text

	int32_t police_size_index = police_size;
	int32_t police_name_index = -1;
	systeme().font_check_array(police_size_index, Chaine(police_name), police_name_index);

	return font_len(text, police_size_index, police_name_index);
}

int32_t _SYSTEME_Cpcdos_OSx__::font_len(ChaineFB& text, int32_t police_size_index, int32_t police_name_index)
{
	// This function allow to calculate size of font text

	if (police_name_index >= 0 && police_size_index >= 0)
	{
		int32_t SizeChar = 0;
		int32_t index_char = 0;
		int32_t text_len = text.longueur();
		if (text_len <= 0)
			return 0;

		for (int32_t boucle_char = 1; boucle_char <= text_len; boucle_char++)
		{
			// Getting ASCII number char per char

			index_char = text.code(boucle_char) - 32;
			if (index_char < 0)
				index_char = 0;
			if (index_char > 128)
				index_char = 0;

			SizeChar += systeme().font_manager.font_pos[police_name_index][police_size_index].size_char[index_char];
		}

		return SizeChar;
	}

	return -1;
}

void _SYSTEME_Cpcdos_OSx__::font_check_array(int32_t& font_size, Chaine&& font_name, int32_t& font_name_index)
{
	// This function allow to convert
	// --> font_size : value to array index SIZE
	// --> font_name : name to array index NAME

	if (font_name_index < 0)
	{
		if (font_name.longueur() > 0)
		{
			for (int32_t Nombre_police = 0; Nombre_police <= systeme().font_manager.fonts_number; Nombre_police++)
			{
				if (systeme().font_manager.font_name[Nombre_police].majuscules() == font_name.majuscules())
				{
					font_name_index = Nombre_police;

					break;
				}
			}
		}
	}

	// Si pas trouve
	if (font_name_index < 0)
	{
		journal(texte("font_check_array() : Not found font into memory ! '", font_name, "'"), dbg().Couleur_ERREUR, DATE | OBLIGATOIRE);
		return;
	}

	if (font_size > 0)
	{
		bool found_size = false;
		for (int32_t Nombre_sizes = 0; Nombre_sizes <= systeme().font_manager.font_nb_sizes[font_name_index]; Nombre_sizes++)
		{
			if (systeme().font_manager.font_sizes[font_name_index][Nombre_sizes] == font_size)
			{
				// Mettre a jour la valeur directement dans la reference memoire
				font_size = Nombre_sizes;
				found_size = true;
				break;
			}
		}

		if (!found_size)
			font_size = -1;
	}
}

void _SYSTEME_Cpcdos_OSx__::debug_font(int32_t police_index, int32_t size_index)
{
	// Guard : n'afficher les infos de fonte qu'une seule fois par paire (police, taille)
	// Evite de dumper 128 tailles de caracteres a chaque appel de rendu texte
	static bool _printed[17][17];
	if (police_index >= 0 && police_index <= 16 && size_index >= 0 && size_index <= 16)
	{
		if (_printed[police_index][size_index])
			return;
		_printed[police_index][size_index] = true;
	}
	journal(texte(" === ", systeme().font_manager.font_name[police_index], " ==="), dbg().Couleur_Action, OBLIGATOIRE);

	// WIDTH
	journal(texte(" - WIDTH:", systeme().font_manager.font_pos[police_index][size_index].width), dbg().Couleur_Action, OBLIGATOIRE);

	// HEIGHT
	journal(texte(" - HEIGHT:", systeme().font_manager.font_pos[police_index][size_index].height), dbg().Couleur_Action, OBLIGATOIRE);

	// ORG_X
	journal(texte(" - ORG_X:", systeme().font_manager.font_pos[police_index][size_index].org_x), dbg().Couleur_Action, OBLIGATOIRE);

	// ORG_Y
	journal(texte(" - ORG_Y:", systeme().font_manager.font_pos[police_index][size_index].org_y), dbg().Couleur_Action, OBLIGATOIRE);

	// SIZE_X
	journal(texte(" - SIZE_X:", systeme().font_manager.font_pos[police_index][size_index].size_x), dbg().Couleur_Action, OBLIGATOIRE);

	// SIZE_Y
	journal(texte(" - SIZE_Y:", systeme().font_manager.font_pos[police_index][size_index].size_y), dbg().Couleur_Action, OBLIGATOIRE);

	journal(" - CHAR_SIZES :", dbg().Couleur_Action, SUITE | OBLIGATOIRE);

	Chaine chaine;
	for (int32_t index_array = 0; index_array <= 128; index_array++)
		chaine += texte(systeme().font_manager.font_pos[police_index][size_index].size_char[index_array], ",");

	journal(chaine, dbg().Couleur_Action, OBLIGATOIRE);
}
