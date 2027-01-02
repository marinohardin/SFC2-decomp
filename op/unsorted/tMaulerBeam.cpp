#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tMaulerBeam.h"
#include "unsorted/fn_0040ce21_type.h"

extern const float g_007a7d2c;
extern const float g_007a7d30;

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// HYPOTHESIS: a global matrix at 0x0092ee70; its name is not known.
// FUNCTION: STARFLEETOP 0x004e156e
// FUNCTION: STARFLEETOP 0x004e157f
tMatrix g_0092ee70;

// FUNCTION: STARFLEETOP 0x004e1591
tMaulerBeam::tMaulerBeam(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("To be, or not to be?");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	fHolding = 0;
	field_18 = fn_00453c60("Mauler", 39067, 0);
	vfunction148();
	field_474 = 0;
	field_470 = 0.0f;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e1651 _$E7

// FUNCTION: STARFLEETOP 0x004e1652
unsigned tMaulerBeam::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tMaulerBeam::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e1696 _$E9

extern const float g_007a7d14;
extern const float g_007a7d18;
extern const float g_007a7d1c;

// MATCH-ONLY: the manifest tool reads no brace in a claimed definition.
#define g_0092eeb4_VALUE { g_007a7d14, g_007a7d18, g_007a7d1c }

// HYPOTHESIS: table consumed by the object at offset 0x148: the upper ends of the three ranges.
// FUNCTION: STARFLEETOP 0x004e169c
float g_0092eeb4[3] = g_0092eeb4_VALUE;

// FUNCTION: STARFLEETOP 0x004e16bb
void tMaulerBeam::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	field_148.fn_004d6f22(g_0092eeb4, 3);
}

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern const float g_007a7d1c;

// FUNCTION: STARFLEETOP 0x004e16e0
int tMaulerBeam::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_f4 < g_007a7d1c)
		return 0;
	return 1;
}

#include "unsorted/tEntity.h"

// FUNCTION: STARFLEETOP 0x004e171a
float tMaulerBeam::fn_004e171a()
{
	// HYPOTHESIS: the object at +0x2c is the one tEntity.h reaches at 0xad4 of a ship: its slot
	// at 0x168 returns an object whose slot at 0x138 returns a float.
	if (field_2c)
	{
		tObject_0042496f_member91* part = ((tObject_0042496f_member*)field_2c)->vfunction91();
		if (part)
			return part->vfunction79();
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004e173e
void tMaulerBeam::vfunction65(char)
{
	field_38 = 1.0f;
	fMainWeaponPowerRequest = g_007a7d2c;
}

// FUNCTION: STARFLEETOP 0x004e1751
float tMaulerBeam::vfunction143(char, unsigned char)
{
	return g_007a7d2c;
}

// FUNCTION: STARFLEETOP 0x004e175a
float tMaulerBeam::vfunction142(char, unsigned char)
{
	return g_007a7d30;
}

// FUNCTION: STARFLEETOP 0x004e1763
void tMaulerBeam::vfunction39(float param_1)
{
	// HYPOTHESIS: the same base update as tPhaserBank at 0x004e2b02.
	((tRepairableShipSystem*)this)->tRepairableShipSystem::vfunction39(param_1);
	if (field_470 > 0.0f)
	{
		field_470 -= param_1;
		if (field_470 < 0.0f)
			field_470 = 0.0f;
	}
	if (field_470 == 0.0f && field_3c != field_38 && fn_004e171a() > 0.0f)
		field_3c = field_38;
}

// FUNCTION: STARFLEETOP 0x004e17d5
bool tMaulerBeam::vfunction134()
{
	return field_470 == 0.0f && field_10 > 0 && fn_004e171a() > 0.0f && vfunction64();
}

// FUNCTION: STARFLEETOP 0x004e1816
float tMaulerBeam::vfunction135(unsigned char)
{
	return field_470;
}

#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: the double scale tPhaserA's 0x004e475a also applies to the global's count.
extern double g_00799f68;

// The upper ends of the first two ranges (g_007a7d1c is the third's) and the share of the power
// each of the three ranges gives.
extern const float g_007a7d14;
extern const float g_007a7d18;
extern const float g_007a7d20;
extern const float g_007a7d24;
extern const float g_007a7d28;

// MATCH-ONLY: the constant switch, whose case 1 is never taken, emits no code. As in 0x004e1a60 it
// keeps the multiplication and the return after the first range, with the other two jumping back.
// FUNCTION: STARFLEETOP 0x004e181f
int tMaulerBeam::fn_004e181f()
{
	int power = (int)fn_004e171a();
	float range = ((fn_004e20f4_field2c_type*)field_2c)->vfunction108(field_f4, 0);
	fn_0090be9c_type* first = g_0090be9c;
	int roll1 = (int)((double)first->vfunction7() * g_00799f68 / (double)first->field_20);
	fn_0090be9c_type* second = g_0090be9c;
	int roll2 = (int)((double)second->vfunction7() * g_00799f68 / (double)second->field_20);
	int step = ((fn_004e20f4_field2c_type*)field_2c)->vfunction110(0) + roll2 + roll1 + 2;
	if (((fn_004e20f4_field2c_type*)field_2c)->vfunction78()->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	float share;
	switch (0)
	{
	default:
		if (step > 12)
			return 0;
		if (range <= g_007a7d14)
		{
			share = g_007a7d20;
	case 1:
		L_share:
			return (int)(power * share);
		}
		if (range <= g_007a7d18)
		{
			share = g_007a7d24;
			goto L_share;
		}
		if (range < g_007a7d1c)
		{
			share = g_007a7d28;
			goto L_share;
		}
	}
	return 0;
}

// MATCH-ONLY: the constant switch, as in 0x004e181f.
// FUNCTION: STARFLEETOP 0x004e1974
float tMaulerBeam::vfunction118(unsigned char)
{
	int power = (int)fn_004e171a();
	float range = ((fn_004e20f4_field2c_type*)field_2c)->vfunction108(field_f4, 0);
	float share;
	switch (0)
	{
	default:
		if (range <= g_007a7d14)
		{
			share = g_007a7d20;
	case 1:
		L_share:
			return power * share;
		}
		if (range <= g_007a7d18)
		{
			share = g_007a7d24;
			goto L_share;
		}
		if (range < g_007a7d1c)
		{
			share = g_007a7d28;
			goto L_share;
		}
	}
	return 0.0f;
}

// MATCH-ONLY: the constant switch, as in 0x004e181f.
// FUNCTION: STARFLEETOP 0x004e19ea
float tMaulerBeam::vfunction114(unsigned char, int, int)
{
	int power = (int)fn_004e171a();
	float range = ((fn_004e20f4_field2c_type*)field_2c)->vfunction108(field_f4, 0);
	float share;
	switch (0)
	{
	default:
		if (range <= g_007a7d14)
		{
			share = g_007a7d20;
	case 1:
		L_share:
			return power * share;
		}
		if (range <= g_007a7d18)
		{
			share = g_007a7d24;
			goto L_share;
		}
		if (range < g_007a7d1c)
		{
			share = g_007a7d28;
			goto L_share;
		}
	}
	return 0.0f;
}
