// Unit:      unsorted/tRealitiveFlightPath.cpp
// Functions: 0x00526a77 to 0x005277b0, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tEntityMgr.h"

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

// HYPOTHESIS: a method of an unnamed class (ship IDs at +0x10 and +0x87c), written as a
// __fastcall function like the one above: true when either ship's docking object (slot 76 of its
// 0xad4 object) holds the other's ID at +0x144.
// FUNCTION: STARFLEETOP 0x00526adf
bool __fastcall fn_00526adf(void* p)
{
	char* object = (char*)p;
	tObject_0042496f* ship = (tObject_0042496f*)((tEntityMgr*)&gObject_008e1060)->fn_0042496f(*(int*)(object + 0x10));
	tObject_0042496f* other = (tObject_0042496f*)((tEntityMgr*)&gObject_008e1060)->fn_0042496f(*(int*)(object + 0x87c));
	if (ship && other)
	{
		char* docking = (char*)ship->field_0xad4->vfunction76();
		char* otherDocking = (char*)other->field_0xad4->vfunction76();
		if (docking && otherDocking)
		{
			if (*(int*)(docking + 0x144) == *(int*)(object + 0x87c) || *(int*)(otherDocking + 0x144) == *(int*)(object + 0x10))
			{
				return true;
			}
		}
	}
	return false;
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
