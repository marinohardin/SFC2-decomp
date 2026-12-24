// Unit:      unsorted/tFx_NatExplosion.cpp
// Functions: 0x004fed50 to 0x004fef80, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_NatExplosion.h"

void fn_004fed0a();	// 0x004fed0a, defined in unsorted/fn_004FE832.cpp

// FUNCTION: STARFLEETOP 0x004fed50
tFx_NatExplosion::tFx_NatExplosion()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_004fed0a();
}
