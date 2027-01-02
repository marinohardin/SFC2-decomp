// Unit:      unsorted/tState_Namespace_Tactical__tCamera_OverTheShoulder.cpp
// Functions: 0x004ae577 to 0x004aeb67, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_00918888.h"
#include "Source/entity/entity_physical.h"

extern double g_00c7c150;	// HYPOTHESIS: the game clock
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

// FUNCTION: STARFLEETOP 0x004ae5ae
void tCamera_OverTheShoulder::vfunction3( int arg1 )
{
	// HYPOTHESIS: the followed entity and its target are physical entities (0x004130d0 and
	// 0x00413b34 are called on them).
	// MATCH-ONLY: the tests and the ids read the manager's member, the rest the local: with the local
	// everywhere it takes a register the original gives to targetID.
	tPhysicalEntity *ship = (tPhysicalEntity *) g_00918890.field_1d8;
	if( !g_00918890.field_1d8 )
		return;

	bool first = false;
	bool changed = false;
	if( field_30 != g_00918890.field_1d8->fID )
	{
		field_30 = g_00918890.field_1d8->fID;
		changed = true;
		field_34 = ship->vfunction14();
		field_04 = 0;
		field_0c = -1;
		if( !field_38 )
		{
			field_38 = true;
			field_14 = 9.4f;
			first = true;
		}
	}

	int targetID = -1;
	tPhysicalEntity *other = 0;
	// HYPOTHESIS: the object at 0x00918888 is the camera manager, as slot 1 of tState_Tactical has it.
	if( ( (tCameraMgr *) gObject_00918888 )->vfunction11() )
	{
		other = (tPhysicalEntity *) g_00918890.field_1dc;
		if( g_00918890.field_1dc )
		{
			targetID = g_00918890.field_1dc->fID;
			if( first )
			{
				tMatrix *matrix = ship->fn_00413b34( false );
				tPoint3 origin;
				matrix->mTransform( origin, tPoint3( 0.0f, 0.0f, 0.0f ) );
				matrix->mTransform( field_18, tPoint3( 1.0f, 0.0f, 0.0f ) );
				field_18 -= origin;
			}
		}
	}

	if( targetID != field_0c )
	{
		field_0c = targetID;
		if( targetID >= 0 )
		{
			if( changed )
				field_04 = 1;
			else
				field_04 = 3;
		}
		else
		{
			if( changed )
				field_04 = 0;
			else
				field_04 = 2;
		}
		field_08 = g_00c7c150;
		field_24 = field_18;
	}

	float remaining;
	if( field_04 == 3 || field_04 == 2 )
	{
		float now = g_00c7c150;
		remaining = 1.0f - ( now - field_08 ) * 0.5f;
		if( remaining <= 0.0f )
		{
			switch( field_04 )
			{
			case 3:
				field_04 = 1;
				break;
			case 2:
				field_04 = 0;
				break;
			}
		}
	}

	tPoint3 offset = ship->fn_004130d0();
	tPoint3 target = ship->fCurrPos + offset;
	( (tCameraMgr *) gObject_00918888 )->vfunction17( offset.z );

	tPoint3 forward;
	switch( field_04 )
	{
	case 3:
		{
			tPoint3 direction = other->fCurrPos + offset - target;
			forward = direction + ( field_24 - direction ) * remaining;
		}
		break;
	case 2:
		{
			tMatrix *matrix = ship->fn_00413b34( false );
			tPoint3 origin;
			tPoint3 direction;
			matrix->mTransform( origin, tPoint3( 0.0f, 0.0f, 0.0f ) );
			matrix->mTransform( direction, tPoint3( 1.0f, 0.0f, 0.0f ) );
			direction -= origin;
			forward = direction + ( field_24 - direction ) * remaining;
		}
		break;
	case 1:
		{
			tPoint3 position = other->fCurrPos + offset;
			forward = position - target;
		}
		break;
	case 0:
		{
			tMatrix *matrix = ship->fn_00413b34( false );
			tPoint3 origin;
			matrix->mTransform( origin, tPoint3( 0.0f, 0.0f, 0.0f ) );
			matrix->mTransform( forward, tPoint3( 1.0f, 0.0f, 0.0f ) );
			forward -= origin;
		}
		break;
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

	float distance = field_14 * field_34;
	if( field_34 != 0.0f )
	{
		float nearest = field_34 * 3.0f;
		if( distance < nearest )
		{
			distance = nearest;
			field_14 = distance / field_34;
		}
		else if( distance > 300.0f )
		{
			distance = 300.0f;
			field_14 = distance / field_34;
		}
	}

	m.mRotXRadians( field_10 );
	tPoint3 eye( 0.0f, 0.0f, distance );
	m.mTransform( eye );
	if( eye.x == target.x && eye.y == target.y && forward.x == 0.0f && other )
	{
		eye.x += distance;
		forward.x = -1.0f;
	}
	// HYPOTHESIS: the argument is the view matrix to build.
	fn_004af706( eye, target, forward, *(tMatrix *) arg1 );
	// MATCH-ONLY: a double local: field_34 in the expression is subtracted from memory instead.
	double radius = field_34;
	( (tMatrix *) arg1 )->mPostTranslate( 0.0f, -( distance * g_00918a80 - radius ), 0.0f );
	field_18 = forward;
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004aeaf4 _$E3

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
