#include "unsorted/tFusionCannon.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004de303
unsigned tFusionCannon::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tFusionCannon::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// FUNCTION: STARFLEETOP 0x004deeca
void tFusionCannon::vfunction103()
{
	field_3c = 0.0f;
	field_46 = 1;
}
