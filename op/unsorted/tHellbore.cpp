#include "unsorted/tHellbore.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004e0a0a
unsigned tHellbore::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tHellbore::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

extern const float g_00797558;
extern const float g_00798018;

// FUNCTION: STARFLEETOP 0x004e0b67
float tHellbore::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= field_e8 || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = g_00797558;
		break;
	case 1:
		result = g_00798018;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004e0bb5
float tHellbore::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < field_e8 || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = g_00797558;
		break;
	case 1:
		result = g_00798018;
		break;
	}
	return result;
}
