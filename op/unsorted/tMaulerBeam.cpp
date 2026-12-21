#include "unsorted/tMaulerBeam.h"
#include "unsorted/fn_0040ce21_type.h"

extern const float g_007a7d2c;
extern const float g_007a7d30;

// FUNCTION: STARFLEETOP 0x004e1652
unsigned tMaulerBeam::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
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

// FUNCTION: STARFLEETOP 0x004e173e
void tMaulerBeam::vfunction65(char)
{
	field_38 = 1.0f;
	field_d4 = g_007a7d2c;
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
