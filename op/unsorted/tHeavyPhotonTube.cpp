// Unit:      unsorted/tHeavyPhotonTube.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHeavyPhotonTube.h"
#include "unsorted/fn_0040ce21_type.h"

// Float constants at fixed exe addresses.
extern float g_007a77d8;
extern float g_007a77dc;

// FUNCTION: STARFLEETOP 0x004dff7f
unsigned tHeavyPhotonTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tHeavyPhotonTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// FUNCTION: STARFLEETOP 0x004e02ef
float tHeavyPhotonTube::vfunction119()
{
	return g_007a77d8;
}

// FUNCTION: STARFLEETOP 0x004e02f6
float tHeavyPhotonTube::vfunction120(unsigned char param_1)
{
	if (param_1 <= field_470)
	{
		// HYPOTHESIS: the byte at tBaseWeapon offset 0x30, in its pad_30.
		if (pad_30[0] == 1)
			return g_007a77dc;
		return g_007a77dc * 0.5f;
	}
	return 0.0f;
}
