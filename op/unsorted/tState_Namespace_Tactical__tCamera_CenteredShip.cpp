// Unit:      unsorted/tState_Namespace_Tactical__tCamera_CenteredShip.cpp
// Functions: 0x004adeb9 to 0x004ae014, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: one degree in radians over pi (0x007a13a8), loaded from memory rather than folded
// into the pi product, so a const variable, as in unsorted/fn_004B2000.cpp.
const double gObject_007a13a8 = 1.0 / 180.0;

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004adfa8
void tCamera_CenteredShip::vfunction4( float arg1 )
{
	field_04 += arg1;
}

// FUNCTION: STARFLEETOP 0x004af245
tCamera_CenteredShip::tCamera_CenteredShip()
{
	field_04 = (float)( gObject_007a13a8 * kPi * 270.0 );
	field_08 = (float)( gObject_007a13a8 * kPi * 70.0 );
	field_0c = 132.0f;
}

// FUNCTION: STARFLEETOP 0x004af27f
void tCamera_CenteredShip::vfunction2()
{
	field_04 = (float)( gObject_007a13a8 * kPi * 270.0 );
	field_08 = (float)( gObject_007a13a8 * kPi * 70.0 );
	field_0c = 132.0f;
}

}	// namespace tState_Namespace_Tactical
