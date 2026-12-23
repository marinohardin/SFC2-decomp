#include "unsorted/tHeavyDisruptorTube.h"
#include "unsorted/fn_0040ce21_type.h"

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// The original loads the separate 20.0f constant at 0x007a7560.
extern const float g_007a7560;

// FUNCTION: STARFLEETOP 0x004df63f
tHeavyDisruptorTube::tHeavyDisruptorTube(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("blah");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	vfunction124(0);
	field_18 = fn_00453c60("Disruptor", 39067, 0);
	vfunction148();
	field_470 = (unsigned char)field_148.fn_004d7099(g_007a7560);
	field_110 = 0;
}

// FUNCTION: STARFLEETOP 0x004df715
unsigned tHeavyDisruptorTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tHeavyDisruptorTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}


// HYPOTHESIS: table consumed by the object at offset 0x148.
extern unsigned char g_00856684[];

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern const float g_00856694;
extern const float g_008566a4;

// FUNCTION: STARFLEETOP 0x004df75a
int tHeavyDisruptorTube::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_fc == 1)
		return field_f4 > g_00856694;
	return field_f4 > g_008566a4;
}

// FUNCTION: STARFLEETOP 0x004df7a5
void tHeavyDisruptorTube::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	field_148.fn_004d6f22(g_00856684, 9);
}

// FUNCTION: STARFLEETOP 0x004df7ca
float tHeavyDisruptorTube::vfunction119()
{
	return g_007a7560;
}

extern float g_00795bf4;
extern float g_007961a8;

extern float g_007959c8;
extern float g_007977c0;

// FUNCTION: STARFLEETOP 0x004df7d1
void tHeavyDisruptorTube::vfunction124(int param_1)
{
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	fHolding = param_1;
	// MATCH-ONLY: the product and the cast keep the member's address in a register for both reads.
	vfunction71((float)param_1 * (float)(fMainWeaponPowerRequest * 1.0f));
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004df817
void tHeavyDisruptorTube::vfunction65(char param_1)
{
	char previousMode = field_fc;
	float multiplier = 0.0f;
	float level;
	field_fc = param_1;
	switch ((unsigned char)param_1)
	{
	case 0:
		if (previousMode == 1)
			multiplier = g_007959c8;
		level = g_00795bf4;
		break;
	case 1:
		if (previousMode == 0)
			multiplier = g_007977c0;
		level = g_007961a8;
		break;
	default:
		goto update;
	}
	fMainWeaponPowerRequest = field_38 = level;
update:
	vfunction126(multiplier);
	vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004df88b
float tHeavyDisruptorTube::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
	case 4:
	case 5:
		result = g_00795bf4;
		break;
	case 1:
	case 6:
		result = g_007961a8;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004df8e4
float tHeavyDisruptorTube::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
	case 4:
	case 5:
		result = g_00795bf4;
		break;
	case 1:
	case 6:
		result = g_007961a8;
		break;
	}
	return result;
}

// HYPOTHESIS: byte tables with nine columns, as indexed by 0x004df961.
extern unsigned char g_00856614[][9];
extern unsigned char g_0085664c[][9];

extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004df961
float tHeavyDisruptorTube::vfunction114(unsigned char param_1, int, int param_3)
{
	if (param_1 >= 9)
		return 0.0f;

	unsigned char nextRow = (unsigned char)param_3 + 1;
	float sum = 0.0f;
	if (nextRow <= 6)
	{
		char mode = field_fc;
		do
		{
			unsigned char row = nextRow - 1;
			if (mode == 0)
				sum += g_00856614[row][param_1];
			else if (mode == 1)
				sum += g_0085664c[row][param_1];
		} while (++nextRow <= 6);
	}
	return sum * g_0079bc20;
}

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
