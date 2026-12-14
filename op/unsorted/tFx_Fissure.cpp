// Unit:      unsorted/tFx_Fissure.cpp
// Functions: 0x004f3c0d to 0x004f3c84, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

extern const float g_007aa2c0;

#include "unsorted/tFx_Fissure.h"
// The class is in unsorted/tFx_Fissure.h; empty lines keep the line numbers.
void fn_004f3be2();		// unsorted/fn_004F36FA.cpp: loads the rift texture once

// FUNCTION: STARFLEETOP 0x004f3c0d
tFx_Fissure::tFx_Fissure()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
	fn_004f3be2();
}




// FUNCTION: STARFLEETOP 0x004f3c7d
float tFx_Fissure::vfunction14()
{
    return g_007aa2c0;
}
