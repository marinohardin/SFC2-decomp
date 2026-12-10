#include "unsorted/tFusionCannon.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tIndividualShipSystem.h"

// FUNCTION: STARFLEETOP 0x004de303
unsigned tFusionCannon::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tFusionCannon::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// FUNCTION: STARFLEETOP 0x004de41d
void tFusionCannon::vfunction124(int param_1)
{
	float& level = field_d4;
	float rest = (4 - param_1) * level;
	field_e8 = param_1;
	// HYPOTHESIS: slot 71 takes a float, as tIndividualShipSystem (tBaseWeapon's real base)
	// declares it; tBaseWeapon.h has it as an int.
	// MATCH-ONLY: without the (float) cast the reference is folded into the member accesses.
	((tIndividualShipSystem *)this)->vfunction71((float)(level * 0.5f) * param_1);
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004de8ed
float tFusionCannon::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= field_e8 || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 1.0f;
		break;
	case 1:
		result = 2.0f;
		break;
	case 7:
		result = 3.5f;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004de946
float tFusionCannon::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= field_e8 || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 2.0f;
		break;
	case 1:
		result = 4.0f;
		break;
	case 7:
		result = 7.0f;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004deeca
void tFusionCannon::vfunction103()
{
	field_3c = 0.0f;
	field_46 = 1;
}

// FUNCTION: STARFLEETOP 0x004deed4
float tFusionCannon::vfunction135(unsigned char param_1)
{
	float base = tBaseWeapon::vfunction135(param_1);
	float result = 0.0f;
	if (param_1 == 0)
		result = field_470[0] * 0.01f;
	else if (param_1 == 1)
		result = field_470[1] * 0.01f;
	else if (param_1 == 2)
		result = field_470[2] * 0.01f;
	else if (param_1 == 3)
		result = field_470[3] * 0.01f;
	if (base > result)
		result = base;
	return result;
}
