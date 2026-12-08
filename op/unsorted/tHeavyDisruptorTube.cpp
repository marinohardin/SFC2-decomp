#include "unsorted/tHeavyDisruptorTube.h"

// The original loads the separate 20.0f constant at 0x007a7560.
extern const float g_007a7560;

// FUNCTION: STARFLEETOP 0x004df7ca
float tHeavyDisruptorTube::vfunction119()
{
	return g_007a7560;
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
