/*  Boucles de pixels en assembleur 486 (voir pixels.h ; reference en C dans
    pixels.cpp). Convention C : arguments sur la pile, ebx esi edi ebp gardes.  */

	.intel_syntax noprefix
	.text

/* Apres les 4 push de ENTREE, le premier argument est en [esp + 20] */
#define ARG(n) [esp + 20 + 4 * (n)]

	.macro ENTREE
	push	ebp
	push	edi
	push	esi
	push	ebx
	.endm

	.macro SORTIE
	pop	ebx
	pop	esi
	pop	edi
	pop	ebp
	ret
	.endm

/* void px_rvba(u32* dest, const u8* source, int nombre) */
	.globl	_px_rvba
	.p2align 4
_px_rvba:
	ENTREE
	mov	edi, ARG(0)
	mov	esi, ARG(1)
	mov	ecx, ARG(2)
	sub	ecx, 2
	jl	2f
	.p2align 4
1:	mov	eax, [esi]		/* A B V R */
	mov	edx, [esi + 4]
	bswap	eax			/* R V B A */
	bswap	edx
	ror	eax, 8			/* A R V B */
	add	esi, 8
	ror	edx, 8
	mov	[edi], eax
	mov	[edi + 4], edx
	add	edi, 8
	sub	ecx, 2
	jge	1b
2:	add	ecx, 2
	jle	3f
	mov	eax, [esi]
	bswap	eax
	ror	eax, 8
	mov	[edi], eax
3:	SORTIE

/* void px_rvb(u32* dest, const u8* source, int nombre, int pas) */
	.globl	_px_rvb
	.p2align 4
_px_rvb:
	ENTREE
	mov	edi, ARG(0)
	mov	esi, ARG(1)
	mov	ecx, ARG(2)
	mov	ebx, ARG(3)
	dec	ecx
	js	3f
	jz	2f
	.p2align 4
1:	mov	eax, [esi]		/* lit un octet de trop : ? B V R */
	add	esi, ebx
	bswap	eax			/* R V B ? */
	shr	eax, 8
	or	eax, 0xFF000000
	mov	[edi], eax
	add	edi, 4
	dec	ecx
	jnz	1b
2:	movzx	eax, byte ptr [esi]	/* dernier pixel : 3 octets, pas plus */
	movzx	edx, byte ptr [esi + 1]
	shl	eax, 16
	shl	edx, 8
	or	eax, edx
	movzx	edx, byte ptr [esi + 2]
	or	eax, edx
	or	eax, 0xFF000000
	mov	[edi], eax
3:	SORTIE

/* void px_ycc_ligne(u8* dest, const u8* y, const u8* cb, const u8* cr, int nombre, int pas) */
	.globl	_px_ycc_ligne
	.p2align 4
_px_ycc_ligne:
	ENTREE
	xor	ebp, ebp
	mov	edi, ARG(0)
	mov	esi, ARG(1)
	cmp	dword ptr ARG(4), 0
	jle	2f
	.p2align 4
1:	mov	ecx, ARG(2)
	mov	edx, ARG(3)
	movzx	eax, byte ptr [esi + ebp]
	movzx	ecx, byte ptr [ecx + ebp]
	movzx	edx, byte ptr [edx + ebp]
	mov	ebx, [_px_vert_cb + ecx * 4]
	add	ebx, [_px_vert_cr + edx * 4]
	mov	ecx, [_px_bleu_cb + ecx * 4]
	mov	edx, [_px_rouge_cr + edx * 4]
	sar	ebx, 16
	movzx	ecx, byte ptr [_px_borne + 256 + ecx + eax]
	movzx	edx, byte ptr [_px_borne + 256 + edx + eax]
	movzx	ebx, byte ptr [_px_borne + 256 + ebx + eax]
	shl	ecx, 16
	shl	ebx, 8
	or	edx, ecx
	or	edx, ebx
	or	edx, 0xFF000000
	inc	ebp
	mov	[edi], edx
	add	edi, ARG(5)
	cmp	ebp, ARG(4)
	jl	1b
2:	SORTIE

/* void px_lettre(u32* dest, const u32* source, int nombre, u32 couleur) */
	.globl	_px_lettre
	.p2align 4
_px_lettre:
	ENTREE
	mov	edi, ARG(0)
	mov	esi, ARG(1)
	mov	ecx, ARG(2)
	mov	ebx, ARG(3)
	and	ebx, 0x00FFFFFF
	test	ecx, ecx
	jle	2f
	.p2align 4
1:	mov	eax, [esi]
	add	esi, 4
	and	eax, 0xFF000000
	jz	3f			/* transparent : pixel a 0 */
	or	eax, ebx
3:	mov	[edi], eax
	add	edi, 4
	dec	ecx
	jnz	1b
2:	SORTIE

/* void px_colonnes(u32* dest, const u32* source, const int* colonnes, int nombre) */
	.globl	_px_colonnes
	.p2align 4
_px_colonnes:
	ENTREE
	mov	edi, ARG(0)
	mov	esi, ARG(1)
	mov	ebx, ARG(2)
	mov	ecx, ARG(3)
	sub	ecx, 2
	jl	2f
	.p2align 4
1:	mov	eax, [ebx]
	mov	edx, [ebx + 4]
	add	ebx, 8
	mov	eax, [esi + eax * 4]
	mov	edx, [esi + edx * 4]
	mov	[edi], eax
	mov	[edi + 4], edx
	add	edi, 8
	sub	ecx, 2
	jge	1b
2:	add	ecx, 2
	jle	3f
	mov	eax, [ebx]
	mov	eax, [esi + eax * 4]
	mov	[edi], eax
3:	SORTIE

/* void px_flou_ligne(u32* dest, int pas_dest, const u32* bord, int nombre, int rayon, const u8* moyenne)
   Deux sommes de 16 bits par registre : ebx = rouge et bleu, ebp = alpha et vert */
	.globl	_px_flou_ligne
	.p2align 4
_px_flou_ligne:
	ENTREE
	mov	edi, ARG(0)
	mov	esi, ARG(2)
	cmp	dword ptr ARG(3), 0
	jle	3f

	mov	ecx, ARG(4)
	lea	ecx, [ecx * 2 + 1]	/* largeur de la fenetre */
	mov	ARG(4), ecx
	xor	ebx, ebx
	xor	ebp, ebp
1:	mov	eax, [esi + ecx * 4 - 4]
	mov	edx, eax
	and	eax, 0x00FF00FF
	shr	edx, 8
	add	ebx, eax
	and	edx, 0x00FF00FF
	add	ebp, edx
	dec	ecx
	jnz	1b

	.p2align 4
2:	mov	ecx, ARG(5)
	mov	eax, ebx
	mov	edx, ebx
	and	eax, 0xFFFF
	shr	edx, 16
	movzx	eax, byte ptr [ecx + eax]	/* bleu */
	movzx	edx, byte ptr [ecx + edx]	/* rouge */
	shl	edx, 16
	or	eax, edx
	mov	edx, ebp
	and	edx, 0xFFFF
	movzx	edx, byte ptr [ecx + edx]	/* vert */
	shl	edx, 8
	or	eax, edx
	mov	edx, ebp
	shr	edx, 16
	movzx	edx, byte ptr [ecx + edx]	/* alpha */
	shl	edx, 24
	or	eax, edx
	mov	ecx, ARG(4)
	mov	[edi], eax
	add	edi, ARG(1)

	mov	eax, [esi + ecx * 4]	/* pixel entrant */
	mov	edx, eax
	and	eax, 0x00FF00FF
	shr	edx, 8
	add	ebx, eax
	and	edx, 0x00FF00FF
	mov	eax, [esi]		/* pixel sortant */
	add	ebp, edx
	mov	edx, eax
	and	eax, 0x00FF00FF
	shr	edx, 8
	sub	ebx, eax
	and	edx, 0x00FF00FF
	add	esi, 4
	sub	ebp, edx
	dec	dword ptr ARG(3)
	jnz	2b
3:	SORTIE
