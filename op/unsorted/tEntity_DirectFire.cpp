#include "unsorted/tEntity_Weapons.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040eafc(unsigned char *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041cae2
int tEntity_DirectFire::vfunction18()
{
	return 9;
}

// FUNCTION: STARFLEETOP 0x0041cb67
void tEntity_DirectFire::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity direct Fire:", s, mode);
	fn_0040e689(s);
	fn_0040eafc(&field_0x248, s, mode, "fHitShip");
	fn_0040e691(s);
}

extern double g_0090bef0;

// FUNCTION: STARFLEETOP 0x0041d280
int tEntity_DirectFire::vfunction21()
{
	double elapsed = g_0090bef0 - field_0x1e0;
	double duration = field_0x1e8;
	// HYPOTHESIS: the quotient is a float; the original compares a copy of it and pops it.
	float fraction = elapsed / duration;
	if (fraction < 0.12375)
		return 1;
	return 2;
}
