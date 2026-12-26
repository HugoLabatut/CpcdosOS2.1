' Verifie les boucles de pixels du noyau (make pixels-test).
' Sur des images au hasard, trois versions doivent donner les memes octets :
' le FreeBASIC d'origine (recopie ici), la reference en C et l'assembleur.
' Affiche aussi leur vitesse.

#include once "fbgfx.bi"
#include once "crt.bi"
#include once "../../Cpcdos/Include/pixels.bi"

extern "C"
	declare sub px_rvba_c	alias "px_rvba_c"	(byval d as any ptr, byval s as any ptr, byval n as integer)
	declare sub px_rvb_c	alias "px_rvb_c"	(byval d as any ptr, byval s as any ptr, byval n as integer, byval p as integer)
	declare sub px_ycc_c	alias "px_ycc_c"	(byval d as any ptr, byval y as any ptr, byval cb as any ptr, byval cr as any ptr, byval n as integer, byval p as integer)
	declare sub px_lettre_c	alias "px_lettre_c"	(byval d as any ptr, byval s as any ptr, byval n as integer, byval c as uinteger)
	declare sub px_colonnes	alias "px_colonnes"	(byval d as any ptr, byval s as any ptr, byval c as any ptr, byval n as integer)
	declare sub px_colonnes_c alias "px_colonnes_c"	(byval d as any ptr, byval s as any ptr, byval c as any ptr, byval n as integer)
	declare sub px_flou_c	alias "px_flou_c"	(byval d as any ptr, byval pd as integer, byval s as any ptr, byval ps as integer, byval l as integer, byval h as integer, byval r as integer)
end extern

type tImage
	as integer width, height, pitch
	as integer bpp
	as long ptr pixels
end type

dim shared as integer Erreurs, Essais

' ---------------------------------------------------------------- Origine
Function ancien_flou(img As tImage, iRadius As Ubyte, iW as UShort, iH as UShort) As Any Ptr

   dIM AS UShort iW1 = iW - 1, iH1 = iH - 1
   
   Dim As Ulong Ptr srcPixels = img.pixels
   
   Dim pImage_blurred As Any Ptr = Imagecreate(img.height, img.width, RGBA(0, 0, 0, 0), 32)
   
   Dim As tImage img_b
   Imageinfo(pImage_blurred, img_b.Width, img_b.height, , img_b.pitch, img_b.pixels)
   Dim As Ulong Ptr dstPixels = img_b.pixels

   Dim As Long previousPixelIndex, sumAlpha, sumRed, sumGreen, sumBlue, i
   Dim As Ulong pixel, windowSize = iRadius * 2 + 1, radiusPlusOne = iRadius + 1, _
                srcIndex = 0, sumLookupTable(256 * windowSize), indexLookupTable(radiusPlusOne), _
                dstIndex, x, y, nextPixelIndex, nextPixel, previousPixel
               
   Dim as Integer pitch_img = img.pitch Shr 2, pitch_b = img_b.pitch Shr 2

   For i = 0 To Ubound(sumLookupTable) - 1
      sumLookupTable(i) = i \ windowSize
   Next
   
   If iRadius < iW Then
      For i = 0 To Ubound(indexLookupTable) - 1
         indexLookupTable(i) = i
      Next
   Else
      For i = 0 To iW - 1
         indexLookupTable(i) = i
      Next
      For i = iW To Ubound(indexLookupTable) - 1
         indexLookupTable(i) = iW1
      Next
   Endif
   
   For y = 0 To iH1
      sumAlpha = 0: sumRed = 0: sumGreen = 0: sumBlue = 0
      dstIndex = y
      
      pixel = srcPixels[srcIndex]
      sumAlpha += radiusPlusOne * ((pixel Shr 24) And &hFF)
      sumRed   += radiusPlusOne * ((pixel Shr 16) And &hFF)
      sumGreen += radiusPlusOne * ((pixel Shr  8) And &hFF)
      sumBlue  += radiusPlusOne * ( pixel         And &hFF)
      
      For i = 1 To iRadius
         pixel = srcPixels[srcIndex + indexLookupTable(i)]
         sumAlpha += ((pixel Shr 24) And &hFF)         
         sumRed   += ((pixel Shr 16) And &hFF)         
         sumGreen += ((pixel Shr  8) And &hFF)         
         sumBlue  += ( pixel         And &hFF)            
      Next
      
      For x = 0 To iW1
         dstPixels[dstIndex] = sumLookupTable(sumAlpha) Shl 24 Or _
                               sumLookupTable(sumRed)   Shl 16 Or _
                               sumLookupTable(sumGreen) Shl  8 Or _
                               sumLookupTable(sumBlue)
         
         dstIndex += pitch_b
         
         nextPixelIndex = x + radiusPlusOne
         If nextPixelIndex >= iW Then nextPixelIndex = iW1
         
         previousPixelIndex = x - iRadius
         If previousPixelIndex < 0 Then previousPixelIndex = 0
         
         nextPixel =    srcPixels[srcIndex + nextPixelIndex]
         previousPixel = srcPixels[srcIndex + previousPixelIndex]
         
         sumAlpha += (nextPixel      Shr 24) And &hFF
         sumAlpha -= (previousPixel   Shr 24) And &hFF
         
         sumRed += (nextPixel         Shr 16) And &hFF
         sumRed -= (previousPixel   Shr 16) And &hFF
         
         sumGreen += (nextPixel      Shr  8) And &hFF
         sumGreen -= (previousPixel   Shr  8) And &hFF
         
         sumBlue += (nextPixel            ) And &hFF
         sumBlue -= (previousPixel         ) And &hFF
      Next
   
      srcIndex += pitch_img
   Next
   
   Return pImage_Blurred
End Function

#define float2fixed(x) (int((x) * 65536 + 0.5))
sub ancien_ycc(ou as ubyte ptr, y as ubyte ptr, pcb as ubyte ptr, pcr as ubyte ptr, count as integer, psize as integer)
	dim as integer i
	for i=0 to count-1
		dim as integer y_fixed = (y[i] shl 16) + 32768 ' rounding
		dim as integer r,g,b
		dim as integer cr = pcr[i] - 128
		dim as integer cb = pcb[i] - 128
		r = y_fixed + cr*float2fixed(1.40200f)
		g = y_fixed - cr*float2fixed(0.71414f) - cb*float2fixed(0.34414f)
		b = y_fixed                            + cb*float2fixed(1.77200f)
		r shr= 16
		g shr= 16
		b shr= 16
		ou[0]= iif(r<0,0,iif(r>255,255,r))
		ou[1]= iif(g<0,0,iif(g>255,255,g))
		ou[2]= iif(b<0,0,iif(b>255,255,b))
		ou[3]= 255
		ou+=psize
	next
end sub

Function ancien_compter(ByVal Source as String, ByVal Caracteres as String) as Integer
	' Cette fonction permet de compter le nombre de caractere souhaite
	
	' Pour eviter la boucle fatale ahah
	if Source = "" or Caracteres = "" then return -1
	if 0 then
	End if

	Dim Taille_Source 		as integer = LEN(Source)
	Dim Taille_Caracteres	as integer = LEN(Caracteres)
	Dim POS_Caract 			as integer
	Dim Comptage			as integer = 0
	
	Dim DEBUT				as String
	Dim FIN					as String

	For Boucle as integer = 1 to Taille_Source
		POS_Caract = Instr(Source, Caracteres)
		
		IF POS_Caract > 0 Then
			Comptage = Comptage + 1
			DEBUT = MID(Source, 1, POS_Caract - 1)
			FIN = MID(Source, POS_Caract + Taille_Caracteres)
		Else
			Source = DEBUT & FIN
			exit for
		End if
		' Assemblage
		Source = DEBUT & FIN
	Next boucle
	

	function = Comptage
End Function

Sub ancien_taille(byval Source as any ptr, byval Destination as any ptr, Taille_X as integer, Taille_Y as integer, Nouveau_X as integer, Nouveau_Y as integer)
	Dim Calc_X				as single
	Dim Calc_Y				as single
	Dim Boucle_X			as single
	Dim Boucle_Y			as single
	Dim Action_X			as integer
	Dim Action_Y			as integer
	Dim Acc_X				as integer
	Dim Acc_Y				as integer
	Dim AccPSET_X			as integer
	Dim AccPSET_Y			as integer
	' Verifier si il faut agrandir l'image ou la retrecir
	IF Nouveau_X < Taille_X Then
		' ON retrecit en X
		Action_X = 1
		Calc_X = (Taille_X/(Taille_X-Nouveau_X))*10
	ElseIF Nouveau_X > Taille_X THEN
		' On agrandit en X
		Action_X = 2
		Calc_X = (Nouveau_X/(Nouveau_X-Taille_X))*10
	Else
		Action_X = 0
		' Change pas
	End if
	IF Nouveau_Y < Taille_Y Then
		' ON retrecit en Y
		Action_Y = 1
		Calc_Y = (Taille_Y/(Taille_Y-Nouveau_Y))*10
	ElseIF Nouveau_Y > Taille_Y THEN
		' On agrandit en Y
		Action_Y = 2
		Calc_Y = (Nouveau_Y/(Nouveau_Y-Taille_Y))*10
	Else
		' Change pas
		Action_Y = 0
	End if
	
	Calc_Y = ((Taille_Y/Nouveau_Y))
	Calc_X = ((Taille_X/Nouveau_X))
	
	' P'tite correction!
	if Calc_Y = 0 Then Calc_Y = 1
	if Calc_X = 0 Then Calc_X = 1

	
	IF Action_X = 1 Then
		IF Action_Y = 1 Then
			' *** Reduction en X et Y ***
			AccPSET_Y = 0
			For Boucle_Y = 0 to Taille_Y step Calc_Y
				AccPSET_X = 0
				For Boucle_X = 1 to Taille_X step Calc_X
					Put Destination, (AccPSET_X , AccPSET_Y), Source, (Boucle_X, Boucle_Y)-(Boucle_X+1, Boucle_Y+1), PSet
					AccPSET_X = AccPSET_X + 1
				Next Boucle_X
				AccPSET_Y = AccPSET_Y + 1
			Next Boucle_Y
		ElseIF Action_Y = 2 Then 
			' Reduction en X et Agrandissement en Y
			For Boucle_Y = 0 to Nouveau_Y
				AccPSET_X = 0
				For Boucle_X = 0 to Taille_X step Calc_X
					Put Destination, (AccPSET_X , Boucle_Y), Source, (Boucle_X, Boucle_Y / (Nouveau_Y/Taille_Y))-(Boucle_X+1, Boucle_Y / (Nouveau_Y/Taille_Y) + 1), PSet
					AccPSET_X = AccPSET_X + 1
				Next Boucle_X
			Next Boucle_Y
		ElseIF Action_Y = 0 Then
			' Reduction en X, hauteur identique
			AccPSET_X = 0
			For Boucle_X = 1 to Taille_X step Calc_X
				Put Destination, (AccPSET_X, 0), Source, (Boucle_X, 0)-(Boucle_X+1, Taille_Y-1), PSet
				AccPSET_X = AccPSET_X + 1
			Next Boucle_X
		End if
	ELSEIF Action_X = 2 Then
		IF Action_Y = 2 Then
			' Agrandissement en X et Y
			For Boucle_Y = 0 to Nouveau_Y
				For Boucle_X = 0 to Nouveau_X
					Put Destination, (Boucle_X , Boucle_Y), Source, (Boucle_X / (Nouveau_X/Taille_X), Boucle_Y / (Nouveau_Y/Taille_Y))-(Boucle_X / (Nouveau_X/Taille_X) + 1, Boucle_Y / (Nouveau_Y/Taille_Y) + 1), PSet
				Next Boucle_X
			Next Boucle_Y
		ELSEIF Action_Y = 1 Then
			' Agrandissement en X et Reduction en Y
			AccPSET_Y = 0

			For Boucle_Y = 0 to Taille_Y Step Calc_Y
				For Boucle_X = 0 to Nouveau_X
					Put Destination, (Boucle_X , AccPSET_Y), Source, (Boucle_X / (Nouveau_X/Taille_X), Boucle_Y)-(Boucle_X / (Nouveau_X/Taille_X) + 1, Boucle_Y+1), PSet
				Next Boucle_X
				AccPSET_Y = AccPSET_Y + 1
			Next Boucle_Y
		ELSEIF Action_Y = 0 Then
			' Agrandissement en X, hauteur identique
			For Boucle_X = 0 to Nouveau_X
				Put Destination, (Boucle_X, 0), Source, (Boucle_X / (Nouveau_X/Taille_X), 0)-(Boucle_X / (Nouveau_X/Taille_X) + 1, Taille_Y-1), PSet
			Next Boucle_X
		End IF
	ELSEIF Action_X = 0 Then
		' Largeur identique, transformation de la hauteur uniquement
		IF Action_Y = 1 Then
			' Meme largeur, reduction en Y
			AccPSET_Y = 0
			For Boucle_Y = 0 to Taille_Y step Calc_Y
				Put Destination, (0, AccPSET_Y), Source, (0, Boucle_Y)-(Taille_X-1, Boucle_Y+1), PSet
				AccPSET_Y = AccPSET_Y + 1
			Next Boucle_Y
		ELSEIF Action_Y = 2 Then
			' Meme largeur, agrandissement en Y
			For Boucle_Y = 0 to Nouveau_Y
				Put Destination, (0, Boucle_Y), Source, (0, Boucle_Y / (Nouveau_Y/Taille_Y))-(Taille_X-1, Boucle_Y / (Nouveau_Y/Taille_Y) + 1), PSet
			Next Boucle_Y
		End IF
	End if
	
End sub

Function color_font ( ByVal source_pixel As uinteger, ByVal destination_pixel As uinteger, ByVal parameter As Any Ptr ) As uinteger
    Dim g As UByte = CUByte((source_pixel Shr 24) And &hFF)
    If g = 0 Then Return 0
    Return (CUInt(g) Shl 24) Or (*cptr(uinteger ptr, parameter) And &h00FFFFFF)
End Function

sub ancien_rvba(dst as ubyte ptr, src as ubyte ptr, rowbytes as integer)
	for i as integer = 0 to rowbytes-1 step 4
		dst[0] = src[i+2]
		dst[1] = src[i+1]
		dst[2] = src[i+0]
		dst[3] = src[i+3]
		dst += 4
	next
	for i as integer = 0 to rowbytes-1 step 4
		dst -= 4
	next i
end sub

sub ancien_rvb(ImageDestination as any ptr, Tableau_RVB as ubyte ptr, Largeur as integer, Hauteur as integer, BitesParPixels as integer)
	for y as integer = 0 to Hauteur-1
		for x as integer = 0 to Largeur-1
			pset ImageDestination, (x,y), RGB(Tableau_RVB[0],Tableau_RVB[1],Tableau_RVB[2])
			Tableau_RVB+=BitesParPixels
		next
	next
end sub

' ---------------------------------------------------------------- Outils
sub remplir(byval p as any ptr, byval n as integer)
	dim as ubyte ptr o = p
	for i as integer = 0 to n - 1 : o[i] = int(rnd * 256) : next
end sub

sub verifier(nom as string, byval a as any ptr, byval b as any ptr, byval n as integer)
	Essais += 1
	if memcmp(a, b, n) <> 0 then
		Erreurs += 1
		if Erreurs < 20 then print #1, "ERREUR "; nom
	end if
end sub

function image(byval x as integer, byval y as integer, byval bits as integer, byref px as any ptr, byref pas as integer) as any ptr
	dim as any ptr i = ImageCreate(x, y, 0, bits)
	ImageInfo(i, , , , pas, px)
	return i
end function

' Memes octets partout pour comparer deux images
sub comparer(nom as string, byval a as any ptr, byval b as any ptr)
	dim as integer x, y, pas
	dim as any ptr pa, pb
	ImageInfo(a, x, y, , pas, pa)
	ImageInfo(b, , , , , pb)
	verifier(nom, pa, pb, pas * y)
end sub

const GARDE = 64

' ---------------------------------------------------------------- Lignes
sub essai_lignes(byval n as integer)
	dim as integer octets = 4 * n + GARDE
	dim as ubyte ptr s = allocate(octets), s2 = allocate(octets), s3 = allocate(octets)
	dim as ubyte ptr d(0 to 2)
	dim as integer c(0 to n)
	remplir(s, octets) : remplir(s2, octets) : remplir(s3, octets)
	for i as integer = 0 to n : c(i) = int(rnd * (n + 1)) : next
	' des alphas nuls et pleins
	for i as integer = 0 to n - 1
		if rnd < .3 then s2[4 * i + 3] = iif(rnd < .5, 0, 255)
	next
	for i as integer = 0 to 2 : d(i) = allocate(octets) : next

	#macro depart()
		for i as integer = 0 to 2 : memset(d(i), &h5A, octets) : next
	#endmacro
	depart()
	ancien_rvba(d(0), s, 4 * n) : px_rvba_c(d(1), s, n) : px_rvba(d(2), s, n)
	verifier("rvba FB/C " & n, d(0), d(1), octets) : verifier("rvba C/ASM " & n, d(1), d(2), octets)

	for pas as integer = 3 to 4
		depart()
		px_rvb_c(d(1), s, n, pas) : px_rvb(d(2), s, n, pas)
		verifier("rvb C/ASM " & n, d(1), d(2), octets)

		depart()
		ancien_ycc(d(0), s, s2, s3, n, pas) : px_ycc_c(d(1), s, s2, s3, n, pas) : px_ycc(d(2), s, s2, s3, n, pas)
		verifier("ycc FB/C " & n, d(0), d(1), octets) : verifier("ycc C/ASM " & n, d(1), d(2), octets)
	next

	depart()
	dim as uinteger couleur = int(rnd * &hFFFFFF) or &h7F000000
	px_lettre_c(d(1), s2, n, couleur) : px_lettre(d(2), s2, n, couleur)
	verifier("lettre C/ASM " & n, d(1), d(2), octets)

	depart()
	px_colonnes_c(d(1), s, @c(0), n) : px_colonnes(d(2), s, @c(0), n)
	verifier("colonnes C/ASM " & n, d(1), d(2), octets)

	for i as integer = 0 to 2 : deallocate(d(i)) : next
	deallocate(s) : deallocate(s2) : deallocate(s3)
end sub

sub essai_ycc_complet()
	' Toutes les chrominances, pour 5 luminances
	dim as ubyte y(0 to 255), cb(0 to 255), cr(0 to 255), a(0 to 1099), b(0 to 1099)
	for l as integer = 0 to 255 step 51
		for r as integer = 0 to 255
			for i as integer = 0 to 255 : y(i) = l : cb(i) = i : cr(i) = r : next
			ancien_ycc(@a(0), @y(0), @cb(0), @cr(0), 256, 4)
			px_ycc(@b(0), @y(0), @cb(0), @cr(0), 256, 4)
			verifier("ycc complet", @a(0), @b(0), 1024)
		next
	next
end sub

' ---------------------------------------------------------------- Images
sub essai_taille(byval bits as integer, byval x as integer, byval y as integer, byval nx as integer, byval ny as integer)
	dim as any ptr p, pa, pb
	dim as integer pas, pa_, pb_
	dim as any ptr s = image(x, y, bits, p, pas), a = image(nx, ny, bits, pa, pa_), b = image(nx, ny, bits, pb, pb_)
	remplir(p, pas * y)
	remplir(pa, pa_ * ny) : memcpy(pb, pa, pa_ * ny)
	ancien_taille(s, a, x, y, nx, ny)
	px_image_retailler(s, b, nx, ny)
	comparer("taille " & bits & " bits " & x & "x" & y & " -> " & nx & "x" & ny, a, b)
	ImageDestroy(s) : ImageDestroy(a) : ImageDestroy(b)
end sub

sub essai_flou(byval x as integer, byval y as integer, byval rayon as integer, byval plein as integer)
	dim as tImage s, r
	dim as any ptr p, pc, pa
	dim as integer pas, pasc, pasa
	dim as any ptr i = image(x, y, 32, p, pas), c = image(y, x, 32, pc, pasc), a = image(y, x, 32, pa, pasa)
	if plein then memset(p, 255, pas * y) else remplir(p, pas * y)
	ImageInfo(i, s.width, s.height, , s.pitch, s.pixels)
	dim as any ptr f = ancien_flou(s, rayon, x, y)
	px_flou_c(pc, pasc, p, pas, x, y, rayon)
	px_flou(pa, pasa, p, pas, x, y, rayon)
	dim as string n = "flou " & x & "x" & y & " rayon " & rayon
	comparer(n & " FB/C", f, c) : comparer(n & " C/ASM", c, a)
	ImageDestroy(i) : ImageDestroy(f) : ImageDestroy(c) : ImageDestroy(a)
end sub

sub essai_images_rvb(byval x as integer, byval y as integer)
	dim as any ptr pa, pb, pl
	dim as integer pas, pl_
	dim as any ptr a = image(x, y, 32, pa, pas), b = image(x, y, 32, pb, pas), l = image(x, y, 32, pl, pl_)
	dim as ubyte ptr s = allocate(4 * x * y + 4)
	for p as integer = 3 to 4
		remplir(s, 4 * x * y)
		ancien_rvb(a, s, x, y, p)
		for i as integer = 0 to y - 1 : px_rvb(pb + i * pas, s + i * x * p, x, p) : next
		comparer("rvb FB/ASM", a, b)
	next
	remplir(pl, pl_ * y)
	for i as integer = 0 to x * y \ 3 : pset l, (int(rnd * x), int(rnd * y)), int(rnd * &hFFFFFF) : next
	dim as uinteger couleur = int(rnd * &hFFFFFF)
	put a, (0, 0), l, custom, @color_font, @couleur
	for i as integer = 0 to y - 1 : px_lettre(pb + i * pas, pl + i * pl_, x, couleur) : next
	comparer("lettre FB/ASM", a, b)

	' Morceau d'une police, coupe au bord droit, comme Ecrire_ecran_font()
	dim as integer lx = 1 + int(rnd * x), ly = 1 + int(rnd * y), sx = int(rnd * (x - lx + 1)), sy = int(rnd * (y - ly + 1)), dx = int(rnd * (x + 2))
	dim as any ptr c = image(x, y, 32, pa, pas)
	get l, (sx, sy)-step(lx - 1, ly - 1), c
	put a, (dx, 0), c, (0, 0)-(lx - 1, ly - 1), custom, @color_font, @couleur
	px_image_lettre(b, dx, l, sx, sy, lx, ly, couleur)
	comparer("lettre coupee", a, b)
	ImageDestroy(c)
	deallocate(s) : ImageDestroy(a) : ImageDestroy(b) : ImageDestroy(l)
end sub

sub essai_compter()
	dim as string motifs(0 to 5) = { chr(13, 10), chr(13), chr(10), "aa", "aba", "ab" }
	for i as integer = 0 to 3000
		dim as string t = "", m = motifs(i mod 6)
		for j as integer = 1 to int(rnd * 40) : t += mid(chr(13, 10) & "ab", 1 + int(rnd * 4), 1) : next
		dim as integer avant = ancien_compter(t, m), apres = -1
		if t <> "" then apres = cpc_compter(strptr(t), len(t), strptr(m), len(m))
		verifier("compter", @avant, @apres, 4)
	next
end sub

' ---------------------------------------------------------------- Vitesse
#macro chrono(nom, instruction...)
	scope
		dim as double t0 = timer, t1
		do : t1 = timer : loop while t1 = t0
		dim as integer tours = 0, lot = 1
		do
			for tour_ as integer = 1 to lot : instruction : next
			tours += lot
			if lot < 64 then lot *= 2
		loop while timer - t1 < Duree
		print #1, using "  \             \ #####.### ms"; nom; (timer - t1) * 1000 / tours
	end scope
#endmacro

sub vitesse(byval Duree as double)
	const L = 640, H = 480
	dim as any ptr pa, pb
	dim as integer pas, pas2
	dim as any ptr a = image(L, H, 32, pa, pas), b = image(L, H, 32, pb, pas), t = image(H, L, 32, pb, pas2), pt, f, g, pg
	dim as uinteger couleur = &h123456
	ImageInfo(b, , , , , pb) : ImageInfo(t, , , , , pt)
	remplir(pa, pas * H)
	dim as tImage s
	ImageInfo(a, s.width, s.height, , s.pitch, s.pixels)
	g = image(300, 200, 32, pg, pas2)
	print #1, "Vitesse, image 640x480 :"
	chrono("PNG rvba   FB ", for i as integer = 0 to H - 1 : ancien_rvba(pb + i * pas, pa + i * pas, 4 * L) : next)
	chrono("PNG rvba   C  ", for i as integer = 0 to H - 1 : px_rvba_c(pb + i * pas, pa + i * pas, L) : next)
	chrono("PNG rvba   ASM", for i as integer = 0 to H - 1 : px_rvba(pb + i * pas, pa + i * pas, L) : next)
	chrono("JPG pixels FB ", ancien_rvb(b, pa, L, H, 3))
	chrono("JPG pixels C  ", for i as integer = 0 to H - 1 : px_rvb_c(pb + i * pas, pa + i * 3 * L, L, 3) : next)
	chrono("JPG pixels ASM", for i as integer = 0 to H - 1 : px_rvb(pb + i * pas, pa + i * 3 * L, L, 3) : next)
	chrono("JPG couleur FB ", for i as integer = 0 to H - 1 : ancien_ycc(pb + i * pas, pa, pa + L, pa + 2 * L, L, 3) : next)
	chrono("JPG couleur C  ", for i as integer = 0 to H - 1 : px_ycc_c(pb + i * pas, pa, pa + L, pa + 2 * L, L, 3) : next)
	chrono("JPG couleur ASM", for i as integer = 0 to H - 1 : px_ycc(pb + i * pas, pa, pa + L, pa + 2 * L, L, 3) : next)
	chrono("Lettres    FB ", put b, (0, 0), a, custom, @color_font, @couleur)
	chrono("Lettres    C  ", for i as integer = 0 to H - 1 : px_lettre_c(pb + i * pas, pa + i * pas, L, couleur) : next)
	chrono("Lettres    ASM", for i as integer = 0 to H - 1 : px_lettre(pb + i * pas, pa + i * pas, L, couleur) : next)
	chrono("Taille     FB ", ancien_taille(g, b, 300, 200, L, H))
	chrono("Taille     ASM", px_image_retailler(g, b, L, H))
	chrono("Flou r=4   FB ", f = ancien_flou(s, 4, L, H) : ImageDestroy(f))
	ImageInfo(t, , , , pas2)
	chrono("Flou r=4   C  ", px_flou_c(pt, pas2, pa, pas, L, H, 4))
	chrono("Flou r=4   ASM", px_flou(pt, pas2, pa, pas, L, H, 4))
	dim as string txt = "", m = chr(13, 10)
	for i as integer = 1 to 500 : txt += "une ligne de texte" & m : next
	chrono("500 lignes FB ", ancien_compter(txt, m))
	dim as string copie
	chrono("500 lignes C  ", copie = txt : cpc_compter(strptr(copie), len(copie), strptr(m), 2))
end sub

' ---------------------------------------------------------------- Programme
' Ecran fictif : seules les images en memoire comptent
ScreenRes 64, 64, 32, , fb.GFX_NULL
randomize 20261223, 3

' Lu par tools/dosrun.py
open "RESULTAT.TXT" for output as #1
on error goto souci

dim as integer rapide = instr(command, "RAPIDE") > 0
for n as integer = 0 to 40 : essai_lignes(n) : next
for i as integer = 1 to iif(rapide, 5, 40) : essai_lignes(41 + int(rnd * 1400)) : next
essai_ycc_complet()
for bits as integer = 16 to 32 step 16
	for i as integer = 1 to iif(rapide, 60, 400)
		essai_taille(bits, 1 + int(rnd * 70), 1 + int(rnd * 70), 1 + int(rnd * 90), 1 + int(rnd * 90))
	next
	for i as integer = 1 to iif(rapide, 10, 60)
		dim as integer x = 1 + int(rnd * 70), y = 1 + int(rnd * 70)
		essai_taille(bits, x, y, x, 1 + int(rnd * 90)) : essai_taille(bits, x, y, 1 + int(rnd * 90), y) : essai_taille(bits, x, y, x, y)
	next
	if rapide = 0 then essai_taille(bits, 1920, 1080, 1280, 1024) : essai_taille(bits, 300, 200, 1280, 1024) : essai_taille(bits, 1024, 768, 799, 1000)
next
for i as integer = 1 to iif(rapide, 20, 150) : essai_flou(1 + int(rnd * 60), 1 + int(rnd * 60), 1 + int(rnd * 20), i mod 5 = 0) : next
essai_flou(40, 30, 126, 1) : essai_flou(400, 5, 127, 1) : essai_flou(400, 5, 128, 1) : essai_flou(300, 5, 255, 1)
for i as integer = 1 to iif(rapide, 5, 40) : essai_images_rvb(1 + int(rnd * 90), 1 + int(rnd * 60)) : next
essai_compter()

print #1, Essais & " comparaisons, " & Erreurs & " erreur(s)"
vitesse(iif(rapide, .2, .5))
print #1, "FIN"
close #1
end

souci:
print #1, "ERREUR FreeBASIC "; err; " ligne "; erl; " dans "; *erfn
close #1
end 1
