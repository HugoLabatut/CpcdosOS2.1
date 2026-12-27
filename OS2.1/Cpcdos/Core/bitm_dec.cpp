/*  Images : lecture PNG et JPEG, enregistrement PNG, effet de flou.

    Version C++ de bitm_dec.bas (Sebastien FAVIER). Memes pixels que l'original,
    sauf les images en niveaux de gris et les PNG de 16 bits par couleur, qui
    etaient deformees ou ecrivaient hors de l'image. */

#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <png.h>

#include "jpeg.h"
#include "noyau.h"
#include "pixels.h"

namespace {

void message(const Chaine& texte, int couleur, int signature, const char* sortie = "")
{
	const _DEBUG_Cpcdos_OSx__& d = dbg();
	journal(texte, Journal{ d.Ecran, d.NonLog, couleur, 0, d.CRLF, d.AvecDate, signature, sortie });
}

// ---------------------------------------------------------------- lecture PNG

struct LecturePng
{
	FILE* fichier;
	png_structp png;
	png_infop info;
	uint8_t* ligne;
	void* image;
	bool section;		// section critique en cours
};

// Appelee par libpng, qui revient ensuite au setjmp
void erreur_libpng(png_structp, png_const_charp cause)
{
	Chaine texte = "[SYSTEME] " + erreur_avt(Chaine("ERR_046")) + " (" + cause + ")";
	message(texte, dbg().Couleur_Action, dbg().SIGN_CPCDOS);
	ecran_texte();
	afficher(texte + " check for not use interlaced PNG");
}

void echec_png(const char* code, const ChaineFB& nom)
{
	message("[SYSTEME] " + erreur_avt(Chaine(code)) + " \"" + nom + "\".", dbg().Couleur_AVERTISSEMENT, dbg().SIGN_AFF);
}

// Vrai si l'image est entiere. Ce qui est ouvert ou alloue dans `l` est rendu par l'appelant
bool lire_png(LecturePng& l, const ChaineFB& nom, int bits, int32_t* rend_hauteur, int32_t* rend_largeur)
{
	png_byte entete[8];
	if (!l.fichier)
	{
		echec_png("ERR_015", nom);
		return false;
	}
	if (fread(entete, 1, 8, l.fichier) != 8)
	{
		echec_png("AVT_043", nom);
		return false;
	}
	if (png_sig_cmp(entete, 0, 8))
	{
		echec_png("AVT_044", nom);
		return false;
	}
	l.png = png_create_read_struct(PNG_LIBPNG_VER_STRING, nullptr, erreur_libpng, nullptr);
	if (!l.png)
	{
		echec_png("AVT_045", nom);
		return false;
	}
	l.info = png_create_info_struct(l.png);
	if (!l.info)
	{
		echec_png("AVT_046", nom);
		return false;
	}

	// Une erreur de libpng revient ici : aucune Chaine ne doit vivre pendant un appel a png_*
	if (setjmp(png_jmpbuf(l.png)))
	{
		echec_png("ERR_046", nom);
		return false;
	}

	png_init_io(l.png, l.fichier);
	png_set_sig_bytes(l.png, 8);
	png_read_info(l.png, l.info);

	const int largeur = static_cast<int>(png_get_image_width(l.png, l.info));
	const int hauteur = static_cast<int>(png_get_image_height(l.png, l.info));
	const int profondeur = png_get_bit_depth(l.png, l.info);
	const int canaux = png_get_channels(l.png, l.info);
	const int type = png_get_color_type(l.png, l.info);
	*rend_largeur = largeur;
	*rend_hauteur = hauteur;

	if (type != PNG_COLOR_TYPE_RGB && type != PNG_COLOR_TYPE_RGB_ALPHA && type != PNG_COLOR_TYPE_GRAY)
	{
		if (debogage())
			message(selon_langue("[SYSTEME] Format de couleurs non supportes", "[SYSTEM] Color format not supported"),
				dbg().Couleur_AVERTISSEMENT, dbg().SIGN_AFF);
		return false;
	}
	if (debogage())
	{
		const char* fr = type == PNG_COLOR_TYPE_RGB ? "[SYSTEME] Information du PNG charge RVB resolution:"
			: type == PNG_COLOR_TYPE_GRAY ? "[SYSTEME] Information du PNG chargee Nuances de gris resolution:"
			: "[SYSTEME] Information du PNG charge RVBA resolution:";
		const char* en = type == PNG_COLOR_TYPE_RGB ? "[SYSTEM] PNG info. RGB Size"
			: type == PNG_COLOR_TYPE_GRAY ? "[SYSTEM] PNG info. Grade of grey Size" : "[SYSTEM] PNG info. RGBA Size";
		message(selon_langue(fr, en) + Chaine::nombre(largeur) + "x" + Chaine::nombre(hauteur) + "x" + Chaine::nombre(profondeur * canaux)
			+ selon_langue(" profondeur:", " depth:") + Chaine::nombre(profondeur) + " canal:" + Chaine::nombre(canaux),
			dbg().Couleur_ERREUR, dbg().SIGN_CPCDOS);
	}

	// Toujours 8 bits par couleur, et les gris en rouge, vert, bleu
	if (profondeur == 16)
		png_set_strip_16(l.png);
	else if (profondeur < 8)
		png_set_expand_gray_1_2_4_to_8(l.png);
	if (type == PNG_COLOR_TYPE_GRAY)
		png_set_gray_to_rgb(l.png);

	l.image = image_creer(largeur, hauteur, 0);
	if (l.image)
	{
		png_read_update_info(l.png, l.info);
		l.ligne = static_cast<uint8_t*>(calloc(png_get_rowbytes(l.png, l.info), 1));
	}
	if (!l.image || !l.ligne)
	{
		if (debogage())
			message(selon_langue("[SYSTEME] Memoire insuffisante", "[SYSTEME] Out of memory"), dbg().Couleur_ERREUR, dbg().SIGN_CPCDOS);
		return false;
	}
	const InfosImage image = image_infos(l.image);
	message(" Source PTR 0x" + Chaine::hexa(reinterpret_cast<uint32_t>(l.ligne), 8) + " "
		+ Chaine::nombre(static_cast<int32_t>(png_get_rowbytes(l.png, l.info))) + " rowbytes. Pitch " + Chaine::nombre(image.pas),
		dbg().Couleur_Normal, dbg().SIGN_CPCDOS);

	sortir_section_critique();
	l.section = false;

	uint8_t* dest = image.pixels;
	for (int y = 0, depuis = 0; y < hauteur; y++, dest += image.pas)
	{
		// Laisser les autres threads avancer
		if (++depuis * 6.0 > static_cast<double>(hauteur) * largeur)
		{
			depuis = 0;
			ceder(0);
		}
		png_read_row(l.png, l.ligne, nullptr);

		if (type != PNG_COLOR_TYPE_RGB_ALPHA)
			image_convertir_ligne(l.ligne, 24, dest, bits, largeur);
		else if (image.octets_pixel == 4)
			px_rvba(reinterpret_cast<u32*>(dest), l.ligne, largeur);
		else
		{
			// Pas de canal alpha a l'arrivee : les pixels plutot transparents prennent
			// la couleur transparente (magenta)
			for (uint8_t* p = l.ligne; p < l.ligne + largeur * 4; p += 4)
				if (p[3] < 128)
				{
					p[0] = p[2] = 255;
					p[1] = 0;
				}
			image_convertir_ligne(l.ligne, 32, dest, bits, largeur);
		}
	}

	message("Deallocation", dbg().Couleur_AVERTISSEMENT, dbg().SIGN_CPCDOS);
	png_read_end(l.png, l.info);
	return true;
}

// ---------------------------------------------------------------- enregistrement PNG

struct EcriturePng
{
	FILE* fichier;
	png_structp png;
	png_infop info;
	uint8_t* ligne;
};

void echec_enregistrement(const char* fr, const char* en)
{
	message(selon_langue(fr, en), dbg().Couleur_ERREUR, dbg().SIGN_AFF);
}

bool ecrire_png(EcriturePng& e, _memoire_bitmap& memoire, int id)
{
	e.png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
	if (!e.png)
	{
		echec_enregistrement("[SYSTEME] Erreur ! Impossible d'initialiser libpng", "[SYSTEM] Error ! Unable to initialize libpng");
		return false;
	}
	e.info = png_create_info_struct(e.png);
	if (!e.info)
	{
		echec_enregistrement("[SYSTEME] Erreur ! Impossible d'initialiser les metadonnees PNG", "[SYSTEM] Error ! Unable to initialize PNG metadata");
		return false;
	}
	if (setjmp(png_jmpbuf(e.png)))
	{
		echec_enregistrement("[SYSTEME] Erreur ! Impossible d'ecrire le fichier PNG", "[SYSTEM] Error ! Unable to write PNG file");
		return false;
	}

	const int largeur = memoire.Recuperer_BITMAP_x(id), hauteur = memoire.Recuperer_BITMAP_y(id);
	void* const image = memoire.Recuperer_BITMAP_PTR(id);
	if (!image || largeur <= 0 || hauteur <= 0)
	{
		echec_enregistrement("[SYSTEME] Erreur ! Bitmap source invalide", "[SYSTEM] Error ! Invalid source bitmap");
		return false;
	}

	png_init_io(e.png, e.fichier);
	png_set_IHDR(e.png, e.info, static_cast<png_uint_32>(largeur), static_cast<png_uint_32>(hauteur), 8, PNG_COLOR_TYPE_RGB,
		PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
	png_write_info(e.png, e.info);

	e.ligne = static_cast<uint8_t*>(malloc(3 * static_cast<size_t>(largeur)));
	if (!e.ligne)
	{
		echec_enregistrement("[SYSTEME] Erreur ! Memoire insuffisante", "[SYSTEM] Error ! Out of memory");
		return false;
	}
	const InfosImage infos = image_infos(image);
	if (infos.octets_pixel != 4)
	{
		echec_enregistrement("[SYSTEME] Erreur ! Seulement le format 4bpp est supporte", "[SYSTEM] Error 4bpp is supported");
		return false;
	}
	for (int y = 0; y < hauteur; y++)
	{
		const uint8_t* source = infos.pixels + y * infos.pas;
		for (int x = 0; x < largeur; x++, source += 4)
		{
			e.ligne[x * 3] = source[2];
			e.ligne[x * 3 + 1] = source[1];
			e.ligne[x * 3 + 2] = source[0];
		}
		png_write_row(e.png, e.ligne);
	}
	png_write_end(e.png, nullptr);
	return true;
}

// ---------------------------------------------------------------- lecture JPEG

void message_jpg(const char* fr, const char* en, const char* sortie)
{
	if (debogage())
		message(selon_langue(fr, en), dbg().Couleur_ERREUR, dbg().SIGN_CPCDOS, sortie);
}

// Contenu d'un fichier, a liberer avec free() ; nullptr apres un message
uint8_t* lire_fichier(const ChaineFB& nom, int& taille, const char* sortie)
{
	FILE* f = fopen(nom.texte(), "rb");
	if (!f)
	{
		message_jpg("[SYSTEME] Fichier introuvable", "[SYSTEME] File not found", sortie);
		return nullptr;
	}
	if (debogage())
		message(selon_langue("[SYSTEME] Chargement d'une image JPG '", "[SYSTEME] Loading JPG image '") + nom + "' ...",
			dbg().Couleur_Action, dbg().SIGN_CPCDOS, sortie);

	fseek(f, 0, SEEK_END);
	taille = static_cast<int>(ftell(f));
	fseek(f, 0, SEEK_SET);

	uint8_t* donnees = nullptr;
	if (taille < 1)
		message_jpg("[SYSTEME] Le fichier est vide", "[SYSTEME] The file is empty", sortie);
	else if (!(donnees = static_cast<uint8_t*>(malloc(static_cast<size_t>(taille)))))
		message_jpg("[SYSTEME] Memoire insuffisante", "[SYSTEME] Out of memory", sortie);
	else
		taille = static_cast<int>(fread(donnees, 1, static_cast<size_t>(taille), f));
	fclose(f);
	return donnees;
}

void* lire_jpg(const ChaineFB& nom, int bits, int32_t* rend_hauteur, int32_t* rend_largeur, const char* sortie)
{
	int taille = 0, largeur = 0, hauteur = 0;
	uint8_t* fichier = lire_fichier(nom, taille, sortie);
	if (!fichier)
		return nullptr;

	uint8_t* const rvb = jpeg_decoder(fichier, taille, largeur, hauteur);
	free(fichier);
	if (!rvb)
	{
		message_jpg("[SYSTEME] Erreur durant le decodage JPEG", "[SYSTEME] Error during JPEG decodage", sortie);
		return nullptr;
	}
	*rend_largeur = largeur;
	*rend_hauteur = hauteur;

	const int normal = dbg().Couleur_Normal, signature = dbg().SIGN_CPCDOS;
	const Chaine fin = selon_langue(" octets", " bytes");
	const Chaine sur = selon_langue(" sur ", " with ") + Chaine::nombre(bits) + " bits";
	message(selon_langue("[SYSTEME] Composantes RVB [0x", "[SYSTEM] RGB component [0x") + Chaine::hexa(reinterpret_cast<uint32_t>(rvb), 8)
		+ "] " + Chaine::nombre(taille) + fin + sur, normal, signature, sortie);

	void* image = image_creer(largeur, hauteur, 0xFFFF00FFu, bits);
	if (!image)
	{
		free(rvb);
		return nullptr;
	}

	sortir_section_critique();
	const InfosImage infos = image_infos(image);
	const uint8_t* source = rvb;
	double depuis = 0;
	for (int y = 0; y < hauteur; y++, source += 3 * largeur)
	{
		uint8_t* dest = infos.pixels + y * infos.pas;
		if (infos.octets_pixel == 4)
			px_rvb(reinterpret_cast<u32*>(dest), source, largeur, 3);
		else
			image_convertir_ligne(source, 24, dest, bits, largeur);
		// Laisser les autres threads avancer
		depuis += largeur;
		if (depuis * 4 > static_cast<double>(hauteur) * largeur)
		{
			depuis = 0;
			ceder(0);
		}
	}
	entrer_section_critique();

	message(selon_langue("[SYSTEME] PTR final [0x", "[SYSTEM] Final PTR [0x") + Chaine::hexa(reinterpret_cast<uint32_t>(image), 8)
		+ "] " + Chaine::nombre(taille) + fin + " (" + Chaine::nombre(largeur) + "x" + Chaine::nombre(hauteur) + ")" + sur,
		normal, signature, sortie);
	free(rvb);
	message(selon_langue("[SYSTEME] Composantes RVB [0x", "[SYSTEM] RGB components [0x") + Chaine::hexa(reinterpret_cast<uint32_t>(rvb), 8)
		+ selon_langue("] supprimees.", "] deleted."), normal, signature, sortie);
	return image;
}

// ---------------------------------------------------------------- flou

// Une passe : flou horizontal, image tournee d'un quart de tour
void* passe_de_flou(void* source, int rayon)
{
	const InfosImage s = image_infos(source);
	void* dest = image_creer(s.hauteur, s.largeur, 0, 32);
	if (!dest)
		return nullptr;
	const InfosImage d = image_infos(dest);
	px_flou(reinterpret_cast<u32*>(d.pixels), d.pas, reinterpret_cast<const u32*>(s.pixels), s.pas, s.largeur, s.hauteur, rayon);
	return dest;
}

} // namespace

// Les deux chargements rendent une image (Ecran/images.cpp), ou nullptr. `prio` ne sert pas
void* _SYSTEME_Cpcdos_OSx__::charger_PNG(Chaine&& fichier, int32_t bits, int32_t, int32_t& hauteur, int32_t& largeur)
{
	LecturePng l = {};
	l.fichier = fopen(fichier.texte(), "rb");
	entrer_section_critique();
	l.section = true;

	if (debogage())
		message(selon_langue("[SYSTEME] Chargement d'une image PNG(v" PNG_LIBPNG_VER_STRING ") '", "[SYSTEM] Loading PNG(v" PNG_LIBPNG_VER_STRING ") image '")
			+ fichier + "' ...", dbg().Couleur_Action, dbg().SIGN_CPCDOS);

	bool ok = lire_png(l, fichier, bits, &hauteur, &largeur);
	if (ok && debogage())
		message(selon_langue("[SYSTEME] Chargement du PNG termine!", "[SYSTEM] PNG Loaded!"), dbg().Couleur_OK, dbg().SIGN_AFF);

	free(l.ligne);
	if (l.png)
		png_destroy_read_struct(&l.png, &l.info, nullptr);
	if (l.fichier)
		fclose(l.fichier);
	if (l.section)
		sortir_section_critique();
	if (!ok && l.image)
	{
		image_detruire(l.image);
		l.image = nullptr;
	}
	return l.image;
}

void* _SYSTEME_Cpcdos_OSx__::charger_JPG(Chaine&& fichier, int32_t bits, int32_t, int32_t& hauteur, int32_t& largeur)
{
	if (fichier.vide())
		return nullptr;
	const Chaine sortie(RetourVAR_PNG);
	entrer_section_critique();
	void* image = lire_jpg(fichier, bits, &hauteur, &largeur, sortie.texte());
	sortir_section_critique();
	return image;
}

// Enregistre le bitmap numero `id`
bool _SYSTEME_Cpcdos_OSx__::Save_png(int32_t id, const Chaine& fichier)
{
	if (debogage())
		message(selon_langue("[SYSTEME] Enregistrement d'une image PNG(v" PNG_LIBPNG_VER_STRING ") '", "[SYSTEM] Writing PNG(v" PNG_LIBPNG_VER_STRING ") image '")
			+ fichier + "' ...", dbg().Couleur_Action, dbg().SIGN_AFF);

	EcriturePng e = {};
	e.fichier = fopen(fichier.texte(), "wb");
	if (!e.fichier)
	{
		message("[SYSTEME] " + erreur_avt(Chaine("ERR_033")) + " \"" + fichier + "\".", dbg().Couleur_ERREUR, dbg().SIGN_AFF);
		return false;
	}
	bool ok = ecrire_png(e, Memoire_MAP, id);
	free(e.ligne);
	if (e.png)
		png_destroy_write_struct(&e.png, &e.info);
	fclose(e.fichier);
	if (ok)
		message(selon_langue("[SYSTEME] Fichier PNG enregistre !", "[SYSTEM] PNG file recorded!"), dbg().Couleur_OK, dbg().SIGN_AFF);
	return ok;
}

// Nouvelle image, floue ; intensite : rayon de 1 a 255
void* _SYSTEME_Cpcdos_OSx__::buffer_to_blurry(void*& image, int32_t intensite)
{
	const Chaine sortie(RetourVAR_PNG);
	const bool bavard = debogage();
	if (bavard)
		message(selon_langue("[SYSTEME] Application de l'effet de flou x", "[SYSTEM] Applying blurry  x") + Chaine::nombre(intensite)
			+ "% (Image source 0x" + Chaine::hexa(reinterpret_cast<uint32_t>(image)) + ") ...",
			dbg().Couleur_Action, dbg().SIGN_CPCDOS, sortie.texte());

	const double debut = chrono();
	int rayon = intensite & 255;
	if (rayon < 1)
		rayon = 1;
	void* resultat = nullptr;
	if (void* tournee = passe_de_flou(image, rayon))
	{
		resultat = passe_de_flou(tournee, rayon);
		image_detruire(tournee);
	}

	if (bavard)
	{
		const _DEBUG_Cpcdos_OSx__& d = dbg();
		journal("[OK] " + Chaine::nombre(chrono() - debut) + " ms (New source 0x" + Chaine::hexa(reinterpret_cast<uint32_t>(resultat)) + ")",
			Journal{ d.Ecran, d.NonLog, d.Couleur_VALIDATION, 0, d.CRLF, d.SansDate, d.SIGN_CPCDOS, sortie.texte() });
	}
	return resultat;
}
