// Unit:      unsorted/tState_Namespace_Tactical__tCamera_OverTheShoulder.cpp
// Functions: 0x004ae577 to 0x004aeb67, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: one degree in radians over pi (0x007a13a8), a const variable as in
// unsorted/tState_Namespace_Tactical__tCamera_CenteredShip.cpp.
const double gObject_007a13a8 = 1.0 / 180.0;

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004ae577
void tCamera_OverTheShoulder::vfunction2()
{
	field_04 = 0;
	field_0c = -1;
	field_08 = 0.0f;
	field_10 = (float)( gObject_007a13a8 * kPi * 80.0 );
	field_30 = -1;
	field_38 = false;
	field_14 = 68.0f;
	field_34 = 0.0f;
}

}	// namespace tState_Namespace_Tactical
