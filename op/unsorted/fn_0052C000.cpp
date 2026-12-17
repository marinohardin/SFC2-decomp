// Unit:      unsorted/fn_0052C000.cpp
// Functions: 0x0052c03b to 0x0052cf9c, 35 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: tObject_0096ed60.h places none of the object's members, so these accessors read
// them by offset: a count at +0x324, entries of 0x28 bytes from +0x194, and the ints at +0x188,
// +0x18c and +0x190.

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
