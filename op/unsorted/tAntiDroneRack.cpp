#include "unsorted/tAntiDroneRack.h"
#include "unsorted/fn_0040ce21_type.h"

void fn_0040e9df(long *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eac3(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char mode, char *name);

extern unsigned char g_00855ae8[];

// FUNCTION: STARFLEETOP 0x004d8dab
unsigned tAntiDroneRack::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tAntiDroneRack::mStreamOutSystemSpecificData");

	aFlags = tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
	// MATCH-ONLY: keep the two flag checks separate; VC6 folds a logical OR to one mask.
	if ((aFlags & 8) > 0)
		goto streamFields;
	if ((aFlags & 0x80) <= 0)
		return aFlags;

streamFields:
	aFlags = vfunction24(s, aFlags, mode);
	fn_0040e9df(&field_470, s, mode, "fNumberOfRacks");
	fn_0040e9df(&field_478, s, mode, "fNumberLoaded");
	fn_0040e9df(&field_47c, s, mode, "fReloads");
	fn_0040eb35(&field_480, s, mode, "fTurnTimeLeftForReload");
	fn_0040eb35(&field_484, s, mode, "fDefaultTurnTimeForReload");
	fn_0040e9df(&field_490, s, mode, "fCapacity");
	fn_0040eac3(&field_494, s, mode, "fReloadMultiple");
	return aFlags;
}

// FUNCTION: STARFLEETOP 0x004d8ea1
void tAntiDroneRack::vfunction102()
{
	if (field_478 > vfunction106() * field_490)
		field_478 = vfunction106() * field_490;
}

// FUNCTION: STARFLEETOP 0x004d8f59
float tAntiDroneRack::vfunction118(unsigned char param_1)
{
	if (param_1 >= 4)
		return 0.0f;
	return g_00855ae8[param_1];
}
