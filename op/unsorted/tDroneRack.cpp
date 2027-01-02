#include "unsorted/tDroneRack.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tScrollText_Base.h"

void fn_0040e9df(long *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eac3(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eafc(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char mode, char *name);

// The constructor initializes this shared reload offset at 0x004dacd5.
extern long g_0083bb28;
extern int g_00855ff0[];
extern long g_00856044[];
extern int g_0085600c[];
extern const int g_007a6a5c[];

// FUNCTION: STARFLEETOP 0x004dade9
float tDroneRack::vfunction79()
{
	return 1.0f - field_484[0];
}

// FUNCTION: STARFLEETOP 0x004dadf2
float tDroneRack::vfunction109()
{
	return 1.0f - field_484[1];
}

// FUNCTION: STARFLEETOP 0x004dadfb
float tDroneRack::vfunction110()
{
	return 1.0f - field_484[2];
}

// FUNCTION: STARFLEETOP 0x004dae04
float tDroneRack::vfunction111()
{
	return 1.0f - field_484[3];
}

// FUNCTION: STARFLEETOP 0x004dae0e
unsigned tDroneRack::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tDroneRack::mStreamOutSystemSpecificData");

	aFlags = tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
	// HYPOTHESIS: the two identical blocks are the original's two cases, written out twice.
	if ((aFlags & 8) > 0)
	{
		aFlags = vfunction24((int)&s, aFlags, mode);
		fn_0040eac3(&field_470, s, mode, "fDroneAmmoType");
		fn_0040eac3(&field_471, s, mode, "fAmmoTypeFlags");
		fn_0040e9df(&field_474, s, mode, "fNumberOfRacks");
		fn_0040eafc((unsigned char *)&field_478, s, mode, "fFireAllAtOnce");
		long count = field_47c - g_0083bb28;
		fn_0040e9df(&count, s, mode, "fNumberLoaded");
		field_47c = count + g_0083bb28;
		count = field_480 - g_0083bb28;
		fn_0040e9df(&count, s, mode, "fReloads");
		field_480 = count + g_0083bb28;
		fn_0040eb35(&field_484[0], s, mode, "fTurnTimeLeftForReload0");
		fn_0040eb35(&field_484[1], s, mode, "fTurnTimeLeftForReload1");
		fn_0040eb35(&field_484[2], s, mode, "fTurnTimeLeftForReload2");
		fn_0040eb35(&field_484[3], s, mode, "fTurnTimeLeftForReload3");
		fn_0040eb35(&field_4b4, s, mode, "fDefaultTurnTimeForReload");
		fn_0040e9df(&field_4b8, s, mode, "fCapacity");
		fn_0040eac3(&field_4bc, s, mode, "fReloadMultiple");
	}
	else if ((aFlags & 0x20) <= 0 && (aFlags & 0x80) > 0)
	{
		aFlags = vfunction24((int)&s, aFlags, mode);
		fn_0040eac3(&field_470, s, mode, "fDroneAmmoType");
		fn_0040eac3(&field_471, s, mode, "fAmmoTypeFlags");
		fn_0040e9df(&field_474, s, mode, "fNumberOfRacks");
		fn_0040eafc((unsigned char *)&field_478, s, mode, "fFireAllAtOnce");
		long count = field_47c - g_0083bb28;
		fn_0040e9df(&count, s, mode, "fNumberLoaded");
		field_47c = count + g_0083bb28;
		count = field_480 - g_0083bb28;
		fn_0040e9df(&count, s, mode, "fReloads");
		field_480 = count + g_0083bb28;
		fn_0040eb35(&field_484[0], s, mode, "fTurnTimeLeftForReload0");
		fn_0040eb35(&field_484[1], s, mode, "fTurnTimeLeftForReload1");
		fn_0040eb35(&field_484[2], s, mode, "fTurnTimeLeftForReload2");
		fn_0040eb35(&field_484[3], s, mode, "fTurnTimeLeftForReload3");
		fn_0040eb35(&field_4b4, s, mode, "fDefaultTurnTimeForReload");
		fn_0040e9df(&field_4b8, s, mode, "fCapacity");
		fn_0040eac3(&field_4bc, s, mode, "fReloadMultiple");
	}
	return aFlags;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004db076 _$E3

// FUNCTION: STARFLEETOP 0x004db077
void tDroneRack::fn_004db077(int param_1)
{
	field_474 = param_1;
	vfunction57(param_1 << 7);
	vfunction55(field_474 << 7);
	fn_004db152();
}

long __fastcall fn_005c7fb3(char* param_1);

// FUNCTION: STARFLEETOP 0x004db0af
void tDroneRack::fn_004db0af()
{
	tObject_0090b730* settings = &gObject_0090b730;
	field_470 = 0;

	int state = settings->fn_0060ca4f();
	if (state == 5 || state == 4)
	{
		long level = fn_005c7fb3((char*) settings);
		if (level < 4)
			field_471 = 0;
		else if (level < 17)
			field_471 = 1;
		else
			field_471 = 2;
	}
	else
	{
		if (settings->fn_0060ca9e() == 0)
			field_471 = 0;
		else if (settings->fn_0060ca9e() == 1)
			field_471 = 1;
		else
			field_471 = 2;
	}

	if (fWeaponType == 45)
	{
		field_470 = 3;
		field_471 = 2;
	}
	else if (fWeaponType == 46)
	{
		field_470 = 4;
		field_471 = 1;
	}
	else if (fWeaponType == 47)
		field_470 = 2;
}

// FUNCTION: STARFLEETOP 0x004db152
void tDroneRack::fn_004db152()
{
	field_47c = g_0083bb28;
	float* reload = field_484;
	int count = 4;
	do {
		*reload++ = field_4b4;
	} while (--count);

	// MATCH-ONLY: the original reads the members again after storing field_480, and these two
	// references give that and its order of factors.
	long& done = field_480;
	long& number = field_4b8;
	done = field_474 * number * 4 / g_00856044[field_470]
		+ g_0083bb28 * 2 - field_47c;
	field_480 += (field_4bc - 1) * field_474 * number * 2 / g_00856044[field_470];
}

// FUNCTION: STARFLEETOP 0x004db1d8
int tDroneRack::fn_004db1d8()
{
	int count;
	if (field_478 == 1)
	{
		count = vfunction106();
		int left = field_47c - g_0083bb28;
		if (count > left)
			return left;
	}
	else
		count = field_47c - g_0083bb28 > 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x004db218
void tDroneRack::vfunction124(int param_1)
{
	fHolding = param_1;
}

// FUNCTION: STARFLEETOP 0x004db225
float tDroneRack::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	if (param_3 >= 11)
		param_3 = 10;
	return g_0085600c[field_470] * g_007a6a5c[param_3];
}

// FUNCTION: STARFLEETOP 0x004db253
float tDroneRack::vfunction118(unsigned char param_1)
{
	return g_0085600c[field_470];
}

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// FUNCTION: STARFLEETOP 0x004db264
void tDroneRack::vfunction148()
{
	// MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);

	float value = 0.0f;
	switch (field_471)
	{
		case 0:
			value = 16.0f;
			break;
		case 1:
			value = 24.0f;
			break;
		case 2:
			value = 32.0f;
			break;
	}
	value = g_00855ff0[field_470] * value * 10.0f;
	field_148.fn_004d6f22(&value, 1);
}

// FUNCTION: STARFLEETOP 0x004db2dc
int tDroneRack::vfunction149()
{
	return g_00855ff0[field_470];
}

// Included here: above, they change the code of mStreamOutSystemSpecificData.
#include "unsorted/tShipSystems.h"
#include "unsorted/tSensorGroupSystem.h"

// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_007a6a58[];
extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;

// HYPOTHESIS: the answers are the status codes of 0x004d87e3; 1 is too near.
// FUNCTION: STARFLEETOP 0x004db2eb
int tDroneRack::vfunction136(char param_1)
{
	int status = fn_004d87e3(0);
	if (status != 0x200)
		return status;

	// HYPOTHESIS: the object at 0x2c is the owner's tShipSystems, whose slot 80 is the helm
	// and slot 85 the sensors.
	fn_owner_slot79_result *helm = (fn_owner_slot79_result *)((tShipSystems *)field_2c)->vfunction80();
	if (helm && helm->fn_0043c019())
	{
		tID id = ((tEntity *)((tShipSystems *)field_2c)->vfunction108())->fID;
		if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
			g_0096908c->vfunction5("ErraticSeeking", 0, (long)g_007a6a58, 0.25f);
		return 4;
	}

	if (!vfunction134())
		return 8;

	tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)field_2c)->vfunction85();
	if (sensors && !sensors->field_18c)
	{
		tID id = ((tEntity *)((tShipSystems *)field_2c)->vfunction108())->fID;
		if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
			g_0096908c->vfunction5("NoLockOn", 0, (long)g_007a6a58, 0.25f);
		return 0x40;
	}

	if (fTarget == -1 || vfunction140() == 5)
		return 0x40;

	if (g_008e1060.mGetDistanceFromEntities((const tEntity *)vfunction33(), vfunction34()) < 5.0f)
		return 1;

	fn_004db420(0.0f);
	return 0;
}
