// Unit:      unsorted/fn_00412F08.cpp
// Functions: 0x00412f08 to 0x00412f28, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Tiger/tvectormath.h"

// MATCH-ONLY: never called; the throw needs tPoint3's copy constructor (0x00412f08) out of line.
void fn_00412f08_emit(const tPoint3 &p)
{
	throw p;
}

// HYPOTHESIS: the float's value is not known; it is read from the global.
extern float g_00796ab0;
extern float g_008e0abc;

// FUNCTION: STARFLEETOP 0x00412f21
float fn_00412f21()
{
	return g_00796ab0;
}

// FUNCTION: STARFLEETOP 0x00412f28
float fn_00412f28()
{
	return g_008e0abc;
}
