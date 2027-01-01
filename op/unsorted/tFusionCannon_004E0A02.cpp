#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tFusionCannon.h"

// HYPOTHESIS: a global matrix at 0x0092ee18; its name is not known.
// FUNCTION: STARFLEETOP 0x004e09df
// FUNCTION: STARFLEETOP 0x004e09f0
tMatrix g_0092ee18;

// FUNCTION: STARFLEETOP 0x004e0a02
int tFusionCannon::vfunction146()
{
	return tBaseWeapon::vfunction146() * 2;
}
