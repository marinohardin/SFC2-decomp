#include "unsorted/tEntity_Weapons.h"

// FUNCTION: STARFLEETOP 0x0041cae2
int tEntity_DirectFire::vfunction18()
{
	return 9;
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
