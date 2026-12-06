//	tPlasmaDRackTube.cpp: tPlasmaDRackTube, the plasma-D rack.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tPlasmaDRackTube.h"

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
