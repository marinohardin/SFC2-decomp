#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tHeavyDisruptorTube.h"
#include "unsorted/fn_0040ce21_type.h"

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// The original loads the separate 20.0f constant at 0x007a7560.
extern const float g_007a7560;

// HYPOTHESIS: a global matrix at 0x0092ed60; its name is not known.
// FUNCTION: STARFLEETOP 0x004df61c
// FUNCTION: STARFLEETOP 0x004df62d
tMatrix g_0092ed60;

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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004df714 _$E7

// FUNCTION: STARFLEETOP 0x004df715
unsigned tHeavyDisruptorTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tHeavyDisruptorTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004df759 _$E9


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
	fHolding = param_1;
	float held = (float)param_1;
	float request = fMainWeaponPowerRequest;
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	vfunction71(held * request);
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

#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern double g_00799f68;
// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tPhaserA's 0x004e475a does: a roll from the global's
// count and total, adjusted by the conditions below, picks the table's row and the range its column.
// FUNCTION: STARFLEETOP 0x004dfa58
int tHeavyDisruptorTube::fn_004dfa58()
{
	int column = 0;
	fn_0090be9c_type *source = g_0090be9c;
	int roll = (int)(source->vfunction7() * g_00799f68 / source->field_20);
	float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
	int step = roll + 1 + ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	if (step > 6)
		return 0;
	if (step < 3)
		field_110 = 14;
	else
		field_110 = 0;
	while (range >= ((const float *)g_00856684)[column])
	{
		column++;
		if (column >= 9)
			return 0;
	}
	int damage;
	// MATCH-ONLY: the row of nine is split into eight and one; the original keeps the first sum for
	// both tables.
	column += (step - 1) * 8;
	if (field_fc == 1)
		damage = g_0085664c[0][step - 1 + column];
	else
		damage = g_00856614[0][step - 1 + column];
	if (g_0092eabd)
	{
		fn_004e2b02_ship_type *owner = (fn_004e2b02_ship_type *)vfunction33();
		int shipID = -1;
		if (owner != 0)
			shipID = owner->field_1c;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, field_f4, damage, (int)"HeavyDisruptor");
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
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
