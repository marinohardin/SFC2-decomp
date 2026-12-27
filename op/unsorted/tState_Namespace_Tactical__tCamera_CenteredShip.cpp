// Unit:      unsorted/tState_Namespace_Tactical__tCamera_CenteredShip.cpp
// Functions: 0x004adeb9 to 0x004ae014, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: one degree in radians over pi (0x007a13a8), loaded from memory rather than folded
// into the pi product, so a const variable, as in unsorted/fn_004B2000.cpp.
const double gObject_007a13a8 = 1.0 / 180.0;

void __stdcall fn_004ae497( tPoint3 *point, float *radius );
void fn_004af706( const tPoint3 &eye, const tPoint3 &target, const tPoint3 &up, tMatrix &m );

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004adeb9
void tCamera_CenteredShip::vfunction3( int arg1 )
{
	tPoint3 center;
	float radius;
	fn_004ae497( &center, &radius );
	if( radius != 0.0f && field_0c < radius )
		field_0c = radius;

	float rotZ = field_04;
	float rotX = field_08;
	tMatrix m;
	m.mTranslate( center.x, center.y, center.z );
	m.mRotZRadians( rotZ );
	m.mRotXRadians( rotX );

	tPoint3 eye( 0.0f, 0.0f, field_0c );
	tPoint3 up( 0.0f, 1.0f, eye.z );
	m.mTransform( eye );
	m.mTransform( up );
	tPoint3 direction = up - eye;
	// HYPOTHESIS: the argument is the view matrix to build.
	fn_004af706( eye, center, direction, *(tMatrix *) arg1 );
}

// FUNCTION: STARFLEETOP 0x004adfa8
void tCamera_CenteredShip::vfunction4( float arg1 )
{
	field_04 += arg1;
}

// FUNCTION: STARFLEETOP 0x004adfb5
void tCamera_CenteredShip::vfunction5( float arg1 )
{
	float value = field_08 + arg1;
	if( arg1 > 0.0f )
	{
		float limit = (float)( gObject_007a13a8 * kPi * 177.0 );
		if( value > limit )
			value = limit;
	}
	else if( arg1 < 0.0f )
	{
		if( value < 0.0f )
			value = 0.0f;
	}
	field_08 = value;
}

// FUNCTION: STARFLEETOP 0x004ae014
void tCamera_CenteredShip::vfunction6( float arg1 )
{
	float value = field_0c + arg1;
	if( arg1 > 0.0f )
	{
		if( value > 460.0f )
			value = 460.0f;
	}
	else if( arg1 < 0.0f )
	{
		if( value < 10.0f )
			value = 10.0f;
	}
	field_0c = value;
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
