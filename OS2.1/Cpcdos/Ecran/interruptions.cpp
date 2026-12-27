//  Interruptions materielles : voir interruptions.h

#undef __STRICT_ANSI__		// DJGPP cache sinon les fonctions DPMI

#include <dpmi.h>
#include <stdlib.h>
#include <sys/segments.h>

#include "interruptions.h"

namespace {

const int NOMBRE = 8, TAILLE_PILE = 16384, PREMIER_VECTEUR = 8;
bool sortie_prevue;
bool installee[NOMBRE];
volatile int coupures;

} // namespace

extern "C" {
	Gestionnaire cpc_irq_fonction[NOMBRE];
	uint32_t cpc_irq_ancien[NOMBRE][2];	// adresse, selecteur
	uint8_t* cpc_irq_pile[NOMBRE];		// le haut
	int32_t  cpc_irq_occupee[NOMBRE];
	int      cpc_irq_appeler(unsigned irq);
	extern char cpc_irq_debut[], cpc_irq_fin[], cpc_irq_entree[];
}

/*  Une entree de 16 octets par interruption : elle reserve la place de l'adresse
    de l'ancien gestionnaire et y met son numero.

    DS vise le selecteur de secours de DJGPP : celui du programme est rendu
    invalide quand un signal attend.  */
asm(	".text\n\t.balign 16\n"
	"_cpc_irq_debut:\n"
	"_cpc_irq_entree:\n"
	".irp n, 0, 1, 2, 3, 4, 5, 6, 7\n\t"
	".balign 16\n\t"
	"pushl $0\n\t"
	"pushl $\\n\n\t"
	"jmp cpc_irq_commun\n"
	".endr\n"
	"cpc_irq_commun:\n\t"
	"pushl %ds\n\t"
	"pushl %es\n\t"
	"pushl %fs\n\t"
	"pushl %gs\n\t"
	"pushal\n\t"
	"cld\n\t"
	"movw %cs:___djgpp_ds_alias, %ax\n\t"
	"movw %ax, %ds\n\t"
	"movw %ax, %es\n\t"
	"movl 48(%esp), %ebx\n\t"
	"cmpl $0, _cpc_irq_fonction(,%ebx,4)\n\t"
	"je 1f\n\t"
	"cmpl $0, _cpc_irq_occupee(,%ebx,4)\n\t"
	"jne 1f\n\t"
	"movl $1, _cpc_irq_occupee(,%ebx,4)\n\t"

	"movl %esp, %esi\n\t"			// changer de pile
	"movw %ss, %di\n\t"
	"movl _cpc_irq_pile(,%ebx,4), %ecx\n\t"
	"movw %ax, %ss\n\t"
	"movl %ecx, %esp\n\t"
	"subl $108, %esp\n\t"
	"fnsave (%esp)\n\t"
	"pushl %ebx\n\t"
	"call _cpc_irq_appeler\n\t"
	"addl $4, %esp\n\t"
	"frstor (%esp)\n\t"
	"movw %di, %ss\n\t"
	"movl %esi, %esp\n\t"

	"movl $0, _cpc_irq_occupee(,%ebx,4)\n\t"
	"testl %eax, %eax\n\t"
	"je 1f\n\t"
	"movb $0x20, %al\n\t"
	"outb %al, $0x20\n\t"
	"popal\n\t"
	"popl %gs\n\t"
	"popl %fs\n\t"
	"popl %es\n\t"
	"popl %ds\n\t"
	"addl $8, %esp\n\t"
	"sti\n\t"
	"iret\n"

	"1:\n\t"				// passer la main a l'ancien gestionnaire
	"movl _cpc_irq_ancien(,%ebx,8), %eax\n\t"
	"movl %eax, 48(%esp)\n\t"
	"movl _cpc_irq_ancien+4(,%ebx,8), %eax\n\t"
	"movl %eax, 52(%esp)\n\t"
	"popal\n\t"
	"popl %gs\n\t"
	"popl %fs\n\t"
	"popl %es\n\t"
	"popl %ds\n\t"
	"lret\n"
	"_cpc_irq_fin:\n");

// Une fonction du gestionnaire qui coupe puis retablit les interruptions ne les retablit pas
int cpc_irq_appeler(unsigned irq)
{
	coupures = coupures + 1;
	const int r = cpc_irq_fonction[irq](irq);
	coupures = coupures - 1;
	return r;
}

void interruptions_couper()
{
	asm volatile("cli" : : : "memory");
	coupures = coupures + 1;
}

void interruptions_retablir()
{
	coupures = coupures - 1;
	if (coupures == 0) asm volatile("sti" : : : "memory");
}

// ---------------------------------------------------------------- memoire

static bool region(const void* debut, size_t taille, __dpmi_meminfo& m)
{
	unsigned long base;
	if (__dpmi_get_segment_base_address(_my_ds(), &base) != 0) return false;
	m.handle = 0;
	m.address = base + reinterpret_cast<unsigned long>(debut);
	m.size = taille;
	return true;
}

void verrouiller_code(const void* debut, size_t taille)
{
	verrouiller_donnees(debut, taille);	// code et donnees ont la meme base
}

void verrouiller_donnees(const void* debut, size_t taille)
{
	__dpmi_meminfo m;
	if (region(debut, taille, m)) __dpmi_lock_linear_region(&m);
}

void deverrouiller(const void* debut, size_t taille)
{
	__dpmi_meminfo m;
	if (region(debut, taille, m)) __dpmi_unlock_linear_region(&m);
}

// ---------------------------------------------------------------- installation

// A la fin du programme : sinon l'interruption appellerait du code disparu
static void tout_rendre()
{
	interruptions_couper();
	for (int i = 0; i < NOMBRE; i++) {
		if (!installee[i]) continue;
		__dpmi_paddr p;
		p.offset32 = cpc_irq_ancien[i][0];
		p.selector = static_cast<uint16_t>(cpc_irq_ancien[i][1]);
		__dpmi_set_protected_mode_interrupt_vector(PREMIER_VECTEUR + i, &p);
		installee[i] = false;
	}
	interruptions_retablir();
}

bool irq_installer(int irq, Gestionnaire g)
{
	if (irq < 0 || irq >= NOMBRE) return false;
	if (!sortie_prevue) {
		sortie_prevue = true;
		verrouiller_code(cpc_irq_debut, static_cast<size_t>(cpc_irq_fin - cpc_irq_debut));
		verrouiller_code(reinterpret_cast<const void*>(cpc_irq_appeler), 1024);
		verrouiller_donnees(cpc_irq_fonction, sizeof cpc_irq_fonction);
		verrouiller_donnees(cpc_irq_ancien, sizeof cpc_irq_ancien);
		verrouiller_donnees(cpc_irq_pile, sizeof cpc_irq_pile);
		verrouiller_donnees(cpc_irq_occupee, sizeof cpc_irq_occupee);
		verrouiller_donnees(const_cast<int*>(&coupures), sizeof coupures);
		atexit(tout_rendre);
	}
	if (!installee[irq]) {
		__dpmi_paddr p;
		uint8_t* pile = static_cast<uint8_t*>(malloc(TAILLE_PILE));
		if (pile == nullptr || __dpmi_get_protected_mode_interrupt_vector(PREMIER_VECTEUR + irq, &p) != 0) {
			free(pile);
			return false;
		}
		verrouiller_donnees(pile, TAILLE_PILE);
		cpc_irq_pile[irq] = pile + (TAILLE_PILE - 16);
		cpc_irq_ancien[irq][0] = p.offset32;
		cpc_irq_ancien[irq][1] = p.selector;
		p.offset32 = reinterpret_cast<unsigned long>(cpc_irq_entree) + static_cast<unsigned long>(irq) * 16;
		p.selector = static_cast<uint16_t>(_my_cs());
		if (__dpmi_set_protected_mode_interrupt_vector(PREMIER_VECTEUR + irq, &p) != 0) {
			free(pile);
			return false;
		}
		installee[irq] = true;
	}
	cpc_irq_fonction[irq] = g;
	return true;
}

// L'entree reste en place : un autre programme a pu s'accrocher apres elle
void irq_retirer(int irq)
{
	if (irq >= 0 && irq < NOMBRE) cpc_irq_fonction[irq] = nullptr;
}
