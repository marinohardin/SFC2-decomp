#include "unsorted/tHellbore.h"
#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004e0a0a
unsigned tHellbore::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tHellbore::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e0a4e _$E2

extern const float g_00797558;
extern const float g_00798018;

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// FUNCTION: STARFLEETOP 0x004e0a4f
tHellbore::tHellbore(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("My hand is linked to the trigger!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	field_3c = 0.0f;
	vfunction65(0);
	vfunction124(0);
	field_18 = fn_00453c60("HellBore", 114450, 0);
	field_110 = 2;
	vfunction148();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e0b0f _$E4

// FUNCTION: STARFLEETOP 0x004e0b10
void tHellbore::vfunction124(int param_1)
{
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	fHolding = param_1;
	if (field_fc == 0)
		vfunction71((float)(param_1 * 2.5));
	else
		vfunction71((float)(param_1 * 4.5));
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004e0b67
float tHellbore::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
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
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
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

// Byte tables indexed directly by 0x004e0c03 and 0x004e0c8a.
extern unsigned char g_00856870[];
extern unsigned char g_00856878[];
extern unsigned char g_00856880[];
extern unsigned char g_00856888[];

// The difference after the lower-bound check indexes this single-precision table.
extern const float g_007a7cb0[];

// FUNCTION: STARFLEETOP 0x004e0c03
float tHellbore::vfunction114(unsigned char param_1, int, int param_3)
{
	unsigned char difference;
	if (param_1 >= 7)
		return 0.0f;
	difference = g_00856870[param_1] - (unsigned char)param_3;
	if (difference < 2)
		return 0.0f;

	float factor;
	if (difference > 12)
		factor = 1.0f;
	else
		factor = g_007a7cb0[(unsigned char)(difference - 2)];

	float damage = 0.0f;
	if (fWeaponType == 0x15)
	{
		switch ((unsigned char)field_fc)
		{
		case 1:
			damage = g_00856888[param_1];
			break;
		case 0:
			damage = g_00856878[param_1];
			break;
		}
	}
	else
	{
		damage = g_00856880[param_1];
	}
	return damage * factor;
}

// FUNCTION: STARFLEETOP 0x004e0c8a
float tHellbore::vfunction118(unsigned char param_1)
{
	if (fWeaponType == 0x15)
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
			return g_00856878[param_1];
		case 1:
			return g_00856888[param_1];
		}
	}
	else if (fWeaponType == 0x16)
	{
		return g_00856880[param_1];
	}
	return 0.0f;
}

// The mode transitions load these separate single-precision constants.
extern const float g_007a7cdc;
extern const float g_007a7ce0;

// HYPOTHESIS: table consumed by the object at offset 0x148.
extern unsigned char g_00856890[];

// FUNCTION: STARFLEETOP 0x004e0cef
void tHellbore::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	field_148.fn_004d6f22(g_00856890, 7);
}

// FUNCTION: STARFLEETOP 0x004e0d14
int tHellbore::vfunction136(char param_1)
{
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (!vfunction134())
		{
			result = 8;
			break;
		}
		if (fTarget == -1 || vfunction140() == 5)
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
		fn_004e1098(value);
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

// FUNCTION: STARFLEETOP 0x004e0e24
void tHellbore::vfunction65(char param_1)
{
	char previousMode = field_fc;
	float multiplier = 0.0f;
	field_fc = param_1;
	switch ((unsigned char)param_1)
	{
	case 0:
		if (previousMode == 1)
			multiplier = g_007a7cdc;
		field_38 = 5.0f;
		fMainWeaponPowerRequest = 2.5f;
		break;
	case 1:
		if (previousMode == 0)
			multiplier = g_007a7ce0;
		field_38 = 9.0f;
		fMainWeaponPowerRequest = 4.5f;
		break;
	}
	vfunction126(multiplier);
	vfunction124(fHolding);
}

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern const float g_007a7530;
extern const float g_007a7ce4;
extern const float g_0085689c;

#include "unsorted/fn_0090be9c_type.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_004e20f4_field2c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tDisruptorTube's 0x004da331 does, from the
// sum of two rolls of one to six. The step adjustment comes from slot 111 with the ship's own ID when the
// ship passes the 0x00419c87 test.
// HYPOTHESIS: slot 110 is called in two branches. The compiler merges them into one, but counts
// both, and with a single call it does not keep zero in ebx as the original does.
// FUNCTION: STARFLEETOP 0x004e0ea5
int tHellbore::fn_004e0ea5()
{
	int step = ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(6) + 1;
	step += 1 - ((tCRandomSequence *)g_0090be9c)->mGetRandomInteger(-6);
	float range = ((fn_004e20f4_field2c_type *)field_2c)->vfunction108(field_f4, 0);
	tEntityShip *ship = (tEntityShip *)vfunction33();
	int shift;
	if (ship != 0)
	{
		if (ship->fn_00419c87())
			shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction111((fn_004e20f4_field2c_type *)field_2c, ship->vfunction12());
		else
			shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	}
	else
		shift = ((fn_004e20f4_field2c_type *)field_2c)->vfunction110(0);
	step += shift;
	fn_004e5958_slot78_type *slot78 = ((fn_004e20f4_field2c_type *)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	int damage = fn_004e11e4(step, range);
	if (g_0092eabd)
	{
		fn_004e2b02_ship_type *owner = (fn_004e2b02_ship_type *)vfunction33();
		int shipID = -1;
		if (owner != 0)
			shipID = owner->field_1c;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, field_f4, damage, (int)"Hellbore");
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type *target = (fn_004e2b02_ship_type *)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
}

// FUNCTION: STARFLEETOP 0x004e102c
int tHellbore::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_fc == 1)
		return field_f4 > g_007a7530;
	if (field_f4 > g_007a7ce4)
		return 1;
	if (fWeaponType == 22 && field_f4 >= g_0085689c)
		return 1;
	return 0;
}
