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

// FUNCTION: STARFLEETOP 0x004aeaf5
void tCamera_OverTheShoulder::vfunction5( float arg1 )
{
	float angle = field_10 + arg1;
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
	field_10 = angle;
}

// FUNCTION: STARFLEETOP 0x004aeb67
void tCamera_OverTheShoulder::vfunction6( float arg1 )
{
	float delta = arg1 * 0.1f;
	float distance = field_14 + delta;
	if ( delta > 0.0f )
	{
		if ( distance > 100.0f )
			distance = 100.0f;
	}
	else if ( delta < 0.0f )
	{
		if ( distance < 1.0f )
			distance = 1.0f;
	}
	field_14 = distance;
}

}	// namespace tState_Namespace_Tactical
