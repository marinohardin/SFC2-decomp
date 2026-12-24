// Unit:      unsorted/tFx_Pulsar.cpp
// Functions: 0x00505133 to 0x00505182, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Pulsar.h"

void fn_005050ed();	// 0x005050ed, defined in unsorted/fn_00505000.cpp

// FUNCTION: STARFLEETOP 0x00505133
tFx_Pulsar::tFx_Pulsar()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_005050ed();
}
