/*  Decodeur JPEG (Core/jpeg.cpp) */

#ifndef JPEG_H
#define JPEG_H

#include <stdint.h>

// Decode une image JPEG (pas les "progressive"). Rend des pixels R, V, B sans espace entre
// les lignes, a liberer avec free(), ou nullptr. Les erreurs vont dans le journal
uint8_t* jpeg_decoder(const uint8_t* donnees, int taille, int& largeur, int& hauteur);

#endif
