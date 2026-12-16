// Unit:      unsorted/tFx_Fissure.cpp
// Functions: 0x004f3c0d to 0x004f3c84, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

extern const float g_007aa2c0;

#include "unsorted/tFx_Fissure.h"
#include "unsorted/tFx_Corpses.h"
void fn_004f3be2();		// unsorted/fn_004F36FA.cpp: loads the rift texture once

// FUNCTION: STARFLEETOP 0x004f3c0d
tFx_Fissure::tFx_Fissure()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
	fn_004f3be2();
}

// Folded: tFx_ProximityDetonation, tFx_Pulsar, tFx_Shockwave and others share this body.
// FUNCTION: STARFLEETOP 0x004f3c55
void tFx_Corpses::vfunction12(const tPoint3 &aPoint1, const tPoint3 &aPoint2, float aValue)
{
	vfunction5();
	field_20 = aPoint1;
	field_2c = aValue;
}


// FUNCTION: STARFLEETOP 0x004f3c7d
float tFx_Fissure::vfunction14()
{
    return g_007aa2c0;
}
