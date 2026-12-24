// Unit:      unsorted/fn_004C3000.cpp
// Functions: 0x004c3dc9 to 0x004c3e46, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGauge.h"
#include "unsorted/tVertGauge.h"

// HYPOTHESIS: the return type; the object pointer is left in eax on both paths.
// FUNCTION: STARFLEETOP 0x004c3dc9
tGauge *fn_004c3dc9()
{
	return new tGauge;
}

// HYPOTHESIS: the return type; the object pointer is left in eax on both paths.
// FUNCTION: STARFLEETOP 0x004c3dfe
tVertGauge *fn_004c3dfe()
{
	return new tVertGauge;
}

// FUNCTION: STARFLEETOP 0x004c3e46
int tGauge::vfunction20()
{
	return (int)field_94;
}
