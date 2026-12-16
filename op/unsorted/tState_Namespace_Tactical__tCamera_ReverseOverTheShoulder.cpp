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

// FUNCTION: STARFLEETOP 0x004aef09
void tCamera_ReverseOverTheShoulder::vfunction5( float arg1 )
{
	float angle = field_04 + arg1;
	if ( arg1 > 0.0f )
	{
		float limit = (float)( gObject_007a13a8 * kPi * 86.0 );
		if ( angle > limit )
			angle = limit;
	}
	else if ( arg1 < 0.0f )
	{
		float limit = (float)( gObject_007a13a8 * kPi * 75.0 );
		if ( angle < limit )
			angle = limit;
	}
	field_04 = angle;
}

}	// namespace tState_Namespace_Tactical
