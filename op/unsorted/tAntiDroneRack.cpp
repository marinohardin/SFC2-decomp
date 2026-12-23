#include "unsorted/tAntiDroneRack.h"
#include "unsorted/fn_0040ce21_type.h"

void fn_0040e9df(long *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eac3(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char mode, char *name);

extern unsigned char g_00855ae8[];

// HYPOTHESIS: the table passed with its entry count, of the same kind as tPhaserBank's tables.
extern const float g_00855aec[];

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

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

// FUNCTION: STARFLEETOP 0x004d8f7f
void tAntiDroneRack::vfunction148()
{
	// MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(g_00855aec, 4);
}

// FUNCTION: STARFLEETOP 0x004d90b9
float tAntiDroneRack::vfunction79()
{
	if (!vfunction106())
	{
		fFourthCharge = 0.0f;
		fThirdCharge = 0.0f;
		fSecondCharge = 0.0f;
		field_3c = 0.0f;
		return 0.0f;
	}

	if (field_478 > 0)
	{
		long loaded = field_478;
		long capacity = field_490;
		if (loaded < capacity)
		{
			field_3c = (float)loaded / capacity;
			loaded = 0;
		}
		else
		{
			loaded -= capacity;
			field_3c = 1.0f;
		}

		if (loaded < capacity)
		{
			fSecondCharge = (float)loaded / capacity;
			loaded = 0;
		}
		else
		{
			loaded -= capacity;
			fSecondCharge = 1.0f;
		}

		if (loaded < capacity)
		{
			fThirdCharge = (float)loaded / capacity;
			loaded = 0;
		}
		else
		{
			loaded -= capacity;
			fThirdCharge = 1.0f;
		}

		fFourthCharge = loaded < capacity ? (float)loaded / capacity : 1.0f;
		return field_3c;
	}

	return field_3c = fSecondCharge = fThirdCharge = fFourthCharge =
		(1.0 - field_480 / field_484) * field_38;
}
