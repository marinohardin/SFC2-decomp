// Unit:      unsorted/fn_004F1000.cpp
// Functions: 0x004f1732 to 0x004f1732, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_ESG.h"

// HYPOTHESIS: the name is unknown; a factory for the effect.
// FUNCTION: STARFLEETOP 0x004f1732
tFx_ESG *fn_004f1732(float a, int b)
{
	return new tFx_ESG(a, b);
}
