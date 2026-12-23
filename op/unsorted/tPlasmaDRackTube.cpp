//	tPlasmaDRackTube.cpp: tPlasmaDRackTube, the plasma-D rack.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tPlasmaDRackTube.h"
#include "unsorted/fn_0040ce21_type.h"

void fn_0040e9df(long *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eac3(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char mode, char *name);

// MATCH-ONLY: the fields it streams lie in tPlasmaLauncher's unnamed padding.
// FUNCTION: STARFLEETOP 0x004e9c07
unsigned tPlasmaDRackTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
	static fn_0040ce21_type marker("tPlasmaDRackTube::mStreamOutSystemSpecificData");

	aFlags = tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
	// MATCH-ONLY: keep the two flag checks separate; VC6 folds a logical OR to one mask.
	if ((aFlags & 8) > 0)
		goto streamFields;
	if ((aFlags & 0x80) <= 0)
		return aFlags;

streamFields:
	aFlags = vfunction24(s, aFlags, mode);
	fn_0040e9df((long *)&field_470, s, mode, "fNumberOfRacks");
	fn_0040e9df((long *)&pad471[0x478 - 0x471], s, mode, "fNumberLoaded");
	fn_0040e9df((long *)&pad471[0x47c - 0x471], s, mode, "fReloads");
	fn_0040eb35((float *)&pad471[0x480 - 0x471], s, mode, "fTurnTimeLeftForReload");
	fn_0040eb35((float *)&pad471[0x484 - 0x471], s, mode, "fDefaultTurnTimeForReload");
	fn_0040e9df((long *)&field_494, s, mode, "fCapacity");
	fn_0040eac3((unsigned char *)&field_498, s, mode, "fReloadMultiple");
	return aFlags;
}

// HYPOTHESIS: caps the count at +0x478 at the bank count times the int at +0x494.
// MATCH-ONLY: +0x478 lies in tPlasmaLauncher's unnamed padding, and +0x494 is declared there
// as a float although this function multiplies it as an int.
// FUNCTION: STARFLEETOP 0x004e9cfd
void tPlasmaDRackTube::vfunction102()
{
	if (*(int *)&pad471[0x478 - 0x471] > vfunction106() * *(int *)&field_494)
		*(int *)&pad471[0x478 - 0x471] = vfunction106() * *(int *)&field_494;
}

// FUNCTION: STARFLEETOP 0x004e9d8f
float tPlasmaDRackTube::vfunction118(unsigned char param_1)
{
	if (param_1 >= 70)
		return 0.0f;
	return 8.0f;
}

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx for this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// HYPOTHESIS: clears the object at 0x148 and fills it with no table and a count of 70, the
// bound vfunction118 tests.
// FUNCTION: STARFLEETOP 0x004e9da7
void tPlasmaDRackTube::vfunction148()
{
	// MATCH-ONLY: the cast of the function; it passes the 0x148 object in ecx and keeps the
	// symbol table's name.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(0, 70);
}

// FUNCTION: STARFLEETOP 0x004e9dc9
int tPlasmaDRackTube::vfunction136(char param_1)
{
	return 0x20;
}
