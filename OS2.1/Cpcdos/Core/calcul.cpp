/*  Calculs des fonctions CPC.SIN(), CPC.ATAN()...

    Les memes instructions du 387 que FreeBASIC, dans le meme ordre : les
    scripts affichent les memes chiffres. */

#include "noyau.h"

static long double angle(long double y, long double x)
{
	long double r;
	asm("fpatan" : "=t"(r) : "0"(x), "u"(y) : "st(1)");
	return r;
}

double sinus(double x)
{
	long double r;
	asm("fsin" : "=t"(r) : "0"(static_cast<long double>(x)));
	return static_cast<double>(r);
}

double cosinus(double x)
{
	long double r;
	asm("fcos" : "=t"(r) : "0"(static_cast<long double>(x)));
	return static_cast<double>(r);
}

double tangente(double x)
{
	long double r;
	asm("fptan\n\tfstp %%st(0)" : "=t"(r) : "0"(static_cast<long double>(x)) : "st(7)");
	return static_cast<double>(r);
}

double arc_tangente(double y, double x)	{ return static_cast<double>(angle(y, x)); }
double arc_tangente(double x)		{ return arc_tangente(x, 1); }

// sqrtl() de DJGPP n'est pas utile ici : le 387 l'arrondit exactement
static long double cote(double x)
{
	long double r = 1 - static_cast<long double>(x) * x;
	asm("fsqrt" : "+t"(r));
	return r;
}

double arc_sinus(double x)	{ return static_cast<double>(angle(x, cote(x))); }
double arc_cosinus(double x)	{ return static_cast<double>(angle(cote(x), x)); }

double logarithme(double x)
{
	long double r;
	asm("fldln2\n\tfxch %%st(1)\n\tfyl2x" : "=t"(r) : "0"(static_cast<long double>(x)) : "st(7)");
	return static_cast<double>(r);
}

double exponentielle(double x)
{
	long double r;
	asm("fldl2e\n\tfmulp %%st, %%st(1)\n\tfld %%st(0)\n\tfrndint\n\tfsubr %%st, %%st(1)\n\tfxch %%st(1)\n\t"
	    "f2xm1\n\tfld1\n\tfaddp %%st, %%st(1)\n\tfscale\n\tfstp %%st(1)"
	    : "=t"(r) : "0"(static_cast<long double>(x)) : "st(6)", "st(7)");
	return static_cast<double>(r);
}

double signe(double x)			{ return x > 0 ? 1 : x < 0 ? -1 : 0; }
double partie_entiere(double x)		{ return x < 0 ? -floor(-x) : floor(x); }
double partie_decimale(double x)	{ return x - partie_entiere(x); }
