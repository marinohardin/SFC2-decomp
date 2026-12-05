// Unit:      unsorted/tRealitiveFlightPath.cpp
// Functions: 0x00526a77 to 0x005277b0, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

// HYPOTHESIS: a method of an unnamed class (a double time at +0x20 and a byte flag at +0x878, set
// when the time changes); with no class to name it is written as a __fastcall function.
// FUNCTION: STARFLEETOP 0x00526ac3
void __fastcall fn_00526ac3(void* p)
{
	char* object = (char*)p;
	double now = g_00c7c148;
	if (now != *(double*)(object + 0x20))
	{
		object[0x878] = 1;
		*(double*)(object + 0x20) = now;
	}
}

// HYPOTHESIS: wraps a 13-bit value (an angle) into 0..0x1fff; the callee pops its argument and
// reads no this, so it is written as a __stdcall function.
// FUNCTION: STARFLEETOP 0x00527012
void __stdcall fn_00527012(unsigned short* angle)
{
	if ((short)*angle < 0)
	{
		*angle += 0x2000;
	}
	*angle &= 0x1fff;
}

// HYPOTHESIS: the argument types of fn_00524c17 and of this function; the callee pops its arguments
// here and reads no this, so it is written as a __stdcall function.
short fn_00524c17(int a, int b, int c);

// FUNCTION: STARFLEETOP 0x00527417
int __stdcall fn_00527417(int a, int b, int c)
{
	return abs(fn_00524c17(a, b, c));
}
