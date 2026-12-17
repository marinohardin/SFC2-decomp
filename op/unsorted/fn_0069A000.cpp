// Unit:      unsorted/fn_0069A000.cpp
// Functions: 0x0069a01a to 0x0069afc0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tApplication.h"

// HYPOTHESIS: the value this accessor answers lives in a global, not in the application object.
extern int g_00c69d08;

// FUNCTION: STARFLEETOP 0x0069aa00
int tApplication::fn_0069aa00()
{
	return g_00c69d08;
}
