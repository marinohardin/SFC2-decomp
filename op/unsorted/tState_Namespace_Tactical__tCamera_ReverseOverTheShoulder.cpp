// Unit:      unsorted/tState_Namespace_Tactical__tCamera_ReverseOverTheShoulder.cpp
// Functions: 0x004aebc0 to 0x004aef7b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_00918888.h"
#include "Source/entity/entity_physical.h"

// HYPOTHESIS: a double global of unknown name, as in
// unsorted/tState_Namespace_Tactical__tCameraMgrEx.cpp.
extern double g_00918a80;
extern tState_Namespace_Tactical::tCameraMgrEx g_00918890;

void fn_004af706( const tPoint3 &eye, const tPoint3 &target, const tPoint3 &up, tMatrix &m );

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

// FUNCTION: STARFLEETOP 0x004aebea
void tCamera_ReverseOverTheShoulder::vfunction3( int arg1 )
{
	// HYPOTHESIS: the followed entity and its target are physical entities (0x004130d0 and
	// 0x00413b34 are called on them).
	tPhysicalEntity *ship = (tPhysicalEntity *) g_00918890.field_1d8;
	if( !ship )
		return;

	tPhysicalEntity *other = 0;
	// HYPOTHESIS: the object at 0x00918888 is the camera manager, as slot 1 of tState_Tactical has it.
	if( ( (tCameraMgr *) gObject_00918888 )->vfunction11() )
	{
		other = (tPhysicalEntity *) g_00918890.field_1dc;
		if( g_00918890.field_1dc )
		{
			tPhysicalEntity *swap = ship;
			ship = (tPhysicalEntity *) g_00918890.field_1dc;
			other = swap;
		}
	}

	if( ship->fID != field_0c )
	{
		field_0c = ship->fID;
		field_10 = ship->vfunction14();
		field_10 += 5.0f;
	}
	if( !field_14 )
	{
		field_14 = true;
		field_08 = 9.4f;
	}

	tPoint3 offset = ship->fn_004130d0();
	tPoint3 target = ship->fCurrPos + offset;
	( (tCameraMgr *) gObject_00918888 )->vfunction17( offset.z );

	tPoint3 forward;
	if( other )
	{
		tPoint3 position = other->fCurrPos + offset;
		forward = position - target;
	}
	else
	{
		tMatrix *matrix = ship->fn_00413b34( false );
		tPoint3 origin;
		matrix->mTransform( origin, tPoint3( 0.0f, 0.0f, 0.0f ) );
		matrix->mTransform( forward, tPoint3( 1.0f, 0.0f, 0.0f ) );
		forward -= origin;
	}

	static tPoint3 up( 0.0f, 0.0f, 1.0f );
	tPoint3 side = forward % up;
	side.mNormalize();
	forward = up % side;

	tMatrix m;
	tMtx4x4 &mtx = m.mGetMtx4x4();
	mtx[0][0] = side.x;
	mtx[1][0] = side.y;
	mtx[2][0] = side.z;
	mtx[0][1] = forward.x;
	mtx[1][1] = forward.y;
	mtx[2][1] = forward.z;
	mtx[0][2] = up.x;
	mtx[1][2] = up.y;
	mtx[2][2] = up.z;
	mtx[0][3] = target.x;
	mtx[1][3] = target.y;
	mtx[2][3] = target.z;

	float distance = field_10 * field_08;
	if( field_10 != 0.0f )
	{
		float nearest = field_10 * 3.0f;
		float farthest = 300.0f > nearest ? 300.0f : nearest + 100.0f;
		if( distance < nearest )
		{
			distance = nearest;
			field_08 = distance / field_10;
		}
		else if( distance > farthest )
		{
			distance = farthest;
			field_08 = distance / field_10;
		}
	}

	m.mRotXRadians( field_04 );
	tPoint3 eye( 0.0f, 0.0f, distance );
	m.mTransform( eye );
	if( eye.x == target.x && eye.y == target.y && forward.x == 0.0f && other )
	{
		eye.x -= distance;
		forward.x = 1.0f;
	}
	// HYPOTHESIS: the argument is the view matrix to build.
	// The last call pushes its second argument's slot one instruction early. Tried, no change: the
	// value or its negation in a float local, the value in a double local or cast to float, the product
	// in a float local (also with -=), 0.0f minus the value. Worse: field_10 - distance * g_00918a80,
	// and * -1.0f.
	fn_004af706( eye, target, forward, *(tMatrix *) arg1 );
	( (tMatrix *) arg1 )->mPostTranslate( 0.0f, -( distance * g_00918a80 - field_10 ), 0.0f );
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

// FUNCTION: STARFLEETOP 0x004aef7b
void tCamera_ReverseOverTheShoulder::vfunction6( float arg1 )
{
	float delta = arg1 * 0.1f;
	float distance = field_08 + delta;
	if ( delta > 0.0f )
	{
		if ( distance > 1000.0f )
			distance = 1000.0f;
	}
	else if ( delta < 0.0f )
	{
		if ( distance < 1.0f )
			distance = 1.0f;
	}
	field_08 = distance;
}

}	// namespace tState_Namespace_Tactical
