// Unit:      unsorted/tFx_Shockwave2.cpp
// Functions: 0x005067ee to 0x00506e94, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Shockwave2.h"

void fn_0050678f();	// 0x0050678f, defined in unsorted/fn_00506000.cpp

// FUNCTION: STARFLEETOP 0x005067ee
tFx_Shockwave2::tFx_Shockwave2()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_0050678f();
}
