#include "unsorted/tDisruptorTube.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004d9ad9
unsigned tDisruptorTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tDisruptorTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// FUNCTION: STARFLEETOP 0x004d9bf4
int tDisruptorTube::vfunction146()
{
	return tBaseWeapon::vfunction146() * 4;
}

// FUNCTION: STARFLEETOP 0x004da0ba
float tDisruptorTube::vfunction119()
{
	return 10.0f;
}

// The original mode-0 load uses the separate 1.0f constant at 0x007a679c.
extern const float g_007a679c;

// FUNCTION: STARFLEETOP 0x004da0c1
float tDisruptorTube::vfunction120(unsigned char param_1)
{
	if (param_1 < field_470 && field_f8 != 0x1b)
	{
		// HYPOTHESIS: the original reads the mode byte unsigned.
		switch ((unsigned char)field_fc)
		{
		case 0:
			return g_007a679c;
		case 1:
			return 2.0f;
		}
	}
	return 0.0f;
}
