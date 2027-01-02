#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tDisruptorTube.h"
#include "unsorted/fn_0040ce21_type.h"

// HYPOTHESIS: a global tMatrix at 0x0092eb58; its name is not known.
// FUNCTION: STARFLEETOP 0x004d9ab6
// FUNCTION: STARFLEETOP 0x004d9ac7
tMatrix g_0092eb58;

// FUNCTION: STARFLEETOP 0x004d9ad9
unsigned tDisruptorTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tDisruptorTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004d9b1d _$E7

int __cdecl fn_00453c60(const char* name, int a2, int a3);

extern const float g_007a6798;

// FUNCTION: STARFLEETOP 0x004d9b1e
tDisruptorTube::tDisruptorTube(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("Pack Fack!");
	field_471 = 0;
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	vfunction124(0);
	field_18 = fn_00453c60("Disruptor", 39067, 0);
	vfunction148();
	field_470 = (unsigned char)field_148.fn_004d7099(g_007a6798);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004d9bf3 _$E9

// FUNCTION: STARFLEETOP 0x004d9bf4
int tDisruptorTube::vfunction146()
{
	return tBaseWeapon::vfunction146() * 4;
}

// HYPOTHESIS: byte tables with nine columns, as indexed by 0x004d9ca6.
extern unsigned char g_00855ca4[][9];
extern unsigned char g_00855cdc[][9];
extern unsigned char g_00855d14[][9];
extern unsigned char g_00855d4c[][9];
extern unsigned char g_00855d84[][9];
extern unsigned char g_00855dbc[][9];
extern unsigned char g_00855df4[][9];
extern unsigned char g_00855e2c[][9];
extern unsigned char g_00855e64[][9];

extern float g_0079bc20;

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern const float g_00855e54[];
extern const float g_00855ea8;
extern const float g_00855eac;

// MATCH-ONLY: the jumps give VC6 one return of each value, in the original's order.
// FUNCTION: STARFLEETOP 0x004d9bfd
int tDisruptorTube::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (fWeaponType == 27)
	{
		if (field_f4 >= g_00855ea8)
			goto L_outside;
	L_inside:
		return 0;
	}
	if (field_fc == 1)
	{
		if (field_f4 <= g_00855eac)
			goto L_inside;
	}
	else if (field_f4 <= g_00855e54[fWeaponType])
		goto L_inside;
L_outside:
	return 1;
}

// FUNCTION: STARFLEETOP 0x004d9c60
void tDisruptorTube::vfunction124(int param_1)
{
	fHolding = param_1;
	float held = (float)param_1;
	float request = fMainWeaponPowerRequest;
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	vfunction71(held * request);
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004d9ca6
float tDisruptorTube::vfunction114(unsigned char param_1, int, int param_3)
{
	if (param_1 >= 9)
		return 0.0f;

	unsigned char nextRow = (unsigned char)param_3 + 1;
	float sum = 0.0f;
	if (nextRow <= 6)
	{
		int type = fWeaponType;
		do
		{
			unsigned char row = nextRow - 1;
			switch (type)
			{
			case 0x17:
				if (field_fc == 0)
					sum += g_00855ca4[row][param_1];
				else if (field_fc == 1)
					sum += g_00855d14[row][param_1];
				break;
			case 0x18:
				if (field_fc == 0)
					sum += g_00855d4c[row][param_1];
				else if (field_fc == 1)
					sum += g_00855d84[row][param_1];
				break;
			case 0x19:
				if (field_fc == 0)
					sum += g_00855dbc[row][param_1];
				else if (field_fc == 1)
					sum += g_00855df4[row][param_1];
				break;
			case 0x1a:
				if (field_fc == 0)
					sum += g_00855e2c[row][param_1];
				else if (field_fc == 1)
					sum += g_00855e64[row][param_1];
				break;
			case 0x1b:
				sum += g_00855cdc[row][param_1];
				break;
			}
		} while (++nextRow <= 6);
	}
	return sum * g_0079bc20;
}

// FUNCTION: STARFLEETOP 0x004d9e47
float tDisruptorTube::vfunction116(unsigned char param_1)
{
	switch (fWeaponType)
	{
	case 0x17:
		if (field_fc == 0)
			return g_00855ca4[5][param_1];
		if (field_fc == 1)
			return g_00855d14[5][param_1];
		break;
	case 0x18:
		if (field_fc == 0)
			return g_00855d4c[5][param_1];
		if (field_fc == 1)
			return g_00855d84[5][param_1];
		break;
	case 0x19:
		if (field_fc == 0)
			return g_00855dbc[5][param_1];
		if (field_fc == 1)
			return g_00855df4[5][param_1];
		break;
	case 0x1a:
		if (field_fc == 0)
			return g_00855e2c[5][param_1];
		if (field_fc == 1)
			return g_00855e64[5][param_1];
		break;
	case 0x1b:
		return g_00855cdc[5][param_1];
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004d9f6e
float tDisruptorTube::vfunction118(unsigned char param_1)
{
	switch (fWeaponType)
	{
	case 0x17:
		if (field_fc == 0)
			return g_00855ca4[0][param_1];
		if (field_fc == 1)
			return g_00855d14[0][param_1];
		break;
	case 0x18:
		if (field_fc == 0)
			return g_00855d4c[0][param_1];
		if (field_fc == 1)
			return g_00855d84[0][param_1];
		break;
	case 0x19:
		if (field_fc == 0)
			return g_00855dbc[0][param_1];
		if (field_fc == 1)
			return g_00855df4[0][param_1];
		break;
	case 0x1a:
		if (field_fc == 0)
			return g_00855e2c[0][param_1];
		if (field_fc == 1)
			return g_00855e64[0][param_1];
		break;
	case 0x1b:
		return g_00855cdc[0][param_1];
	}
	return 0.0f;
}

// HYPOTHESIS: table consumed by the object at offset 0x148.
extern unsigned char g_00855e9c[];

// FUNCTION: STARFLEETOP 0x004da095
void tDisruptorTube::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	field_148.fn_004d6f22(g_00855e9c, 9);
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
	if (param_1 < field_470 && fWeaponType != 0x1b)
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

// FUNCTION: STARFLEETOP 0x004da0fe
int tDisruptorTube::vfunction136(char param_1)
{
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (field_3c < field_38 || vfunction106() <= 0)
		{
			result = 8;
			break;
		}
		if (fTarget == -1)
		{
			result = 0x40;
			break;
		}
		if (!vfunction132(0))
		{
			result = 4;
			break;
		}
		if (!vfunction64())
		{
			result = 0x20;
			break;
		}
		int status = vfunction133();
		if (status != 0)
		{
			result = (status >= 0) + 1;
			break;
		}
		float value = fn_004d786e();
		vfunction103();
		fn_004da4b6(value);
		fired = true;
		vfunction65(field_fc);
		vfunction147();
		++count;
		if (!param_1 || count >= 5)
			break;
	}
	if (fired)
		result = 0;
	return result;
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
	fMainWeaponPowerRequest = field_38 = level;
update:
	vfunction126(multiplier);
	vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004da27f
float tDisruptorTube::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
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
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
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
