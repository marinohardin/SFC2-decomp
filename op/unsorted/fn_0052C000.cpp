// Unit:      unsorted/fn_0052C000.cpp
// Functions: 0x0052c03b to 0x0052cf9c, 35 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: tObject_0096ed60.h places none of the object's members, so these accessors read
// them by offset: a count at +0x324, entries of 0x28 bytes from +0x194, and the ints at +0x188,
// +0x18c and +0x190.

// HYPOTHESIS: per team, two flag bytes from +0xbd and +0xd1 and the race as an int from +0xe8.
// FUNCTION: STARFLEETOP 0x0052c64e
void tObject_0096ed60::fn_0052c64e(int32 aTeam, int32 aRace)
{
	*((char *)this + aTeam + 0xbd) = 1;
	*((char *)this + aTeam + 0xd1) = 0;
	*(int32 *)((char *)this + 0xe8 + aTeam * 4) = aRace;
}

// HYPOTHESIS: a dword at 0x0090b670 compared with 2; a guard on the object at +0x48, and the
// record pointer is at +0x54.
extern int32 gValue_0090b670;

// FUNCTION: STARFLEETOP 0x0052ccf9
C_0052ccf9 *tObject_0096ed60::fn_0052ccf9()
{
	if (gValue_0090b670 != 2 && *(int32 *)((char *)this + 0x48))
	{
		return *(C_0052ccf9 **)((char *)this + 0x54);
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0052ce1a
int tObject_0096ed60::fn_0052ce1a()
{
	return *(int *)((char *)this + 0x324);
}

// FUNCTION: STARFLEETOP 0x0052ce21
int tObject_0096ed60::fn_0052ce21(int index)
{
	return (int)((char *)this + 0x194 + index * 0x28);
}

// FUNCTION: STARFLEETOP 0x0052ce32
int tObject_0096ed60::fn_0052ce32()
{
	return *(int *)((char *)this + 0x188);
}

// FUNCTION: STARFLEETOP 0x0052ce39
int tObject_0096ed60::fn_0052ce39()
{
	return *(int *)((char *)this + 0x18c);
}

// FUNCTION: STARFLEETOP 0x0052ce40
int tObject_0096ed60::fn_0052ce40()
{
	return *(int *)((char *)this + 0x190);
}
