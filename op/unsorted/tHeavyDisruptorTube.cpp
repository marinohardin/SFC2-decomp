#include "unsorted/tHeavyDisruptorTube.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004df715
unsigned tHeavyDisruptorTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tHeavyDisruptorTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The original loads the separate 20.0f constant at 0x007a7560.
extern const float g_007a7560;

// FUNCTION: STARFLEETOP 0x004df7ca
float tHeavyDisruptorTube::vfunction119()
{
	return g_007a7560;
}

// HYPOTHESIS: byte tables with nine columns, as indexed by 0x004df961.
extern unsigned char g_00856614[][9];
extern unsigned char g_0085664c[][9];

// FUNCTION: STARFLEETOP 0x004df9d6
float tHeavyDisruptorTube::vfunction116(unsigned char param_1)
{
	char mode = field_fc;
	if (mode == 0)
		return g_00856614[5][param_1];
	if (mode == 1)
		return g_0085664c[5][param_1];
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004dfa17
float tHeavyDisruptorTube::vfunction118(unsigned char param_1)
{
	char mode = field_fc;
	if (mode == 0)
		return g_00856614[0][param_1];
	if (mode == 1)
		return g_0085664c[0][param_1];
	return 0.0f;
}

// The original loads the separate 4.0f constant at 0x007a7564.
extern const float g_007a7564;

// FUNCTION: STARFLEETOP 0x004dfbf9
float tHeavyDisruptorTube::vfunction120(unsigned char param_1)
{
	if (param_1 <= field_470)
		return g_007a7564;
	return 0.0f;
}
