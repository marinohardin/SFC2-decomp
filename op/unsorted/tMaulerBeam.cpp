#include "unsorted/tMaulerBeam.h"
#include "unsorted/fn_0040ce21_type.h"

extern const float g_007a7d2c;
extern const float g_007a7d30;

int __cdecl fn_00453c60(const char* name, int a2, int a3);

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

// FUNCTION: STARFLEETOP 0x004e1652
unsigned tMaulerBeam::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tMaulerBeam::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// HYPOTHESIS: table consumed by the object at offset 0x148.
extern unsigned char g_0092eeb4[];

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
