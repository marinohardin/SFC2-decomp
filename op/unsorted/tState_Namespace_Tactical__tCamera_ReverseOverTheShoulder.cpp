// Unit:      unsorted/tState_Namespace_Tactical__tCamera_ReverseOverTheShoulder.cpp
// Functions: 0x004aebc0 to 0x004aef7b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: one degree in radians over pi (0x007a13a8), a const variable as in
// unsorted/tState_Namespace_Tactical__tCamera_CenteredShip.cpp.
const double gObject_007a13a8 = 1.0 / 180.0;

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004aebc0
void tCamera_ReverseOverTheShoulder::vfunction2()
{
	field_04 = (float)( gObject_007a13a8 * kPi * 80.0 );
	field_0c = -1;
	field_14 = false;
	field_08 = 15.4f;
	field_10 = 0.0f;
}

}	// namespace tState_Namespace_Tactical
