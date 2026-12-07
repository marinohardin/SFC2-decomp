//	tPhotonTube.cpp: tPhotonTube, a photon tube.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPhotonTube.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004e65a5
unsigned tPhotonTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tPhotonTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// HYPOTHESIS: a float constant; name not known.
extern float g_007a8a28;

// FUNCTION: STARFLEETOP 0x004e69a0
float tPhotonTube::vfunction119()
{
	return g_007a8a28;
}

// FUNCTION: STARFLEETOP 0x004e69a7
float tPhotonTube::vfunction120(unsigned char param_1)
{
	if (param_1 <= field_470 && field_f8 != 0x10)
	{
		// HYPOTHESIS: the mode byte is read unsigned here; tBaseWeapon declares it as a char.
		switch ((unsigned char)field_fc)
		{
		case 0:
			return 2.0f;
		case 1:
			return 4.0f;
		}
	}
	return 0.0f;
}
