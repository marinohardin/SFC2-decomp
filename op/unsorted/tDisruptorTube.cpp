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

// The mode overrides load a separate copy of 2.0f at 0x007977c0.
extern float g_007977c0;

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

// FUNCTION: STARFLEETOP 0x004da20b
void tDisruptorTube::vfunction65(char param_1)
{
	char previousMode = field_fc;
	float multiplier = 0.0f;
	float level;
	field_fc = param_1;
	switch ((unsigned char)param_1)
	{
	case 0:
		if (previousMode == 1)
			multiplier = 0.5f;
		level = g_007977c0;
		break;
	case 1:
		if (previousMode == 0)
			multiplier = g_007977c0;
		level = 4.0f;
		break;
	default:
		goto update;
	}
	field_d4 = field_38 = level;
update:
	vfunction126(multiplier);
	vfunction124(field_e8);
}

// FUNCTION: STARFLEETOP 0x004da27f
float tDisruptorTube::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= field_e8 || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
	case 4:
	case 5:
		result = g_007977c0;
		break;
	case 1:
	case 6:
		result = 4.0f;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004da2d8
float tDisruptorTube::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < field_e8 || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
	case 4:
	case 5:
		result = g_007977c0;
		break;
	case 1:
	case 6:
		result = 4.0f;
		break;
	}
	return result;
}
