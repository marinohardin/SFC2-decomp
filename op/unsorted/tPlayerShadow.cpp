// Unit:      unsorted/tPlayerShadow.cpp
// Functions: 0x004a1284 to 0x004a12a0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: the type of the global; tActualPlayer's allocation stores the new object in it.
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x004a1284
// FUNCTION: STARFLEETOP 0x004a12a0
tPlayerShadow::~tPlayerShadow()
{
	if (g_00917cdc == this)
		g_00917cdc = 0;
}
