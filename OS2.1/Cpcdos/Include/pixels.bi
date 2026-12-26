' Boucles de pixels en assembleur (CPinti/core/pixels_asm.S, pixels.cpp)
' Le role de chaque routine est decrit dans CPinti/include/pixels.h

#pragma once

extern "C"
	declare sub px_rvba		alias "px_rvba"		(byval dest as any ptr, byval source as any ptr, byval nombre as integer)
	declare sub px_rvb		alias "px_rvb"		(byval dest as any ptr, byval source as any ptr, byval nombre as integer, byval pas as integer)
	declare sub px_ycc		alias "px_ycc"		(byval dest as any ptr, byval y as any ptr, byval cb as any ptr, byval cr as any ptr, byval nombre as integer, byval pas as integer)
	declare sub px_lettre		alias "px_lettre"	(byval dest as any ptr, byval source as any ptr, byval nombre as integer, byval couleur as uinteger)
	declare sub px_flou		alias "px_flou"		(byval dest as any ptr, byval pas_dest as integer, byval source as any ptr, byval pas_source as integer, byval largeur as integer, byval hauteur as integer, byval rayon as integer)
	declare sub px_retailler	alias "px_retailler"	(byval dest as any ptr, byval pas_dest as integer, byval source as any ptr, byval pas_source as integer, _
									 byval colonnes as integer ptr, byval largeur as integer, byval lignes as integer ptr, byval hauteur as integer, byval octets_pixel as integer)
	declare function cpc_compter	alias "cpc_compter"	(byval texte as any ptr, byval taille as integer, byval motif as any ptr, byval taille_motif as integer) as integer
end extern

private sub px_poser(carte() as integer, byval position as integer, byval origine as integer, byval taille_source as integer)
	' Equivalent, sur un axe, d'un "Put (position), source, (origine)-(origine + 1), PSet" :
	' le pixel suivant est ecrit aussi, sauf au bord de la source
	if position > ubound(carte) then exit sub
	if origine > taille_source - 1 then origine = taille_source - 1
	carte(position) = origine
	if position < ubound(carte) then carte(position + 1) = iif(origine < taille_source - 1, origine + 1, -1)
end sub

private sub px_carte(carte() as integer, byval taille as integer, byval nouveau as integer, byval debut as integer)
	' Pour chaque pixel de la destination, celui de la source (-1 : aucun)
	Dim Boucle as single
	Dim Pas as single = taille / nouveau
	Dim Position as integer = 0

	for i as integer = 0 to ubound(carte) : carte(i) = -1 : next

	if nouveau < taille then
		' Reduction
		for Boucle = debut to taille step Pas
			px_poser(carte(), Position, Boucle, taille)
			Position += 1
		next
	elseif nouveau > taille then
		' Agrandissement
		for Boucle = 0 to nouveau
			px_poser(carte(), Position, Boucle / (nouveau / taille), taille)
			Position += 1
		next
	else
		for i as integer = 0 to ubound(carte) : if i < taille then carte(i) = i
		next
	end if
end sub

private sub px_image_retailler(byval source as any ptr, byval destination as any ptr, byval nouveau_x as integer, byval nouveau_y as integer)
	' Changer la taille d'une image, sans lissage
	Dim as integer Source_X, Source_Y, Source_octets, Source_pas, Dest_X, Dest_Y, Dest_octets, Dest_pas
	Dim as any ptr Source_px, Dest_px

	if ImageInfo(source, Source_X, Source_Y, Source_octets, Source_pas, Source_px) <> 0 then exit sub
	if ImageInfo(destination, Dest_X, Dest_Y, Dest_octets, Dest_pas, Dest_px) <> 0 then exit sub
	if Source_octets <> Dest_octets then exit sub

	' Rien a faire a taille egale
	if nouveau_x = Source_X and nouveau_y = Source_Y then exit sub

	Dim as integer Colonnes(0 to Dest_X - 1), Lignes(0 to Dest_Y - 1)
	' Une reduction en largeur part de la 2e colonne, sauf si la hauteur augmente
	px_carte(Colonnes(), Source_X, nouveau_x, iif(nouveau_y > Source_Y, 0, 1))
	px_carte(Lignes(), Source_Y, nouveau_y, 0)

	px_retailler(Dest_px, Dest_pas, Source_px, Source_pas, @Colonnes(0), Dest_X, @Lignes(0), Dest_Y, Dest_octets)
end sub

private function px_image_lettre(byval destination as any ptr, byval x as integer, byval source as any ptr, byval source_x as integer, byval source_y as integer, _
	byval largeur as integer, byval hauteur as integer, byval couleur as uinteger) as boolean
	' Copier une lettre de l'image d'une police en haut de la destination, dans la
	' couleur voulue. Le morceau doit etre dans la source. Faux si pas en 32 bits
	Dim as integer Dest_X, Dest_Y, Dest_octets, Dest_pas, Source_octets, Source_pas
	Dim as ubyte ptr Dest_px, Source_px

	if ImageInfo(source, , , Source_octets, Source_pas, Source_px) <> 0 then return false
	if ImageInfo(destination, Dest_X, Dest_Y, Dest_octets, Dest_pas, Dest_px) <> 0 then return false
	if Source_octets <> 4 or Dest_octets <> 4 or x < 0 then return false

	if largeur > Dest_X - x then largeur = Dest_X - x
	if hauteur > Dest_Y then hauteur = Dest_Y

	for y as integer = 0 to hauteur - 1
		px_lettre(Dest_px + y * Dest_pas + x * 4, Source_px + (source_y + y) * Source_pas + source_x * 4, largeur, couleur)
	next
	return true
end function
