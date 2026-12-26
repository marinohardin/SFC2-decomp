#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntity.h"
#include "unsorted/tObject_00918888.h"
#include <math.h>

extern "C" double fn_00737fa4( double );	// HYPOTHESIS: the C library's cos
extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern tState_Namespace_Tactical::tCameraMgrEx g_00918890;

void fn_004af706( const tPoint3 &eye, const tPoint3 &target, const tPoint3 &up, tMatrix &m );

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004ae067
void tCamera_TopDownAutoZoom::vfunction2()
{
	field_0c = -1;
	field_08 = 0.0f;
	field_04 = 0;
	field_14 = 100.0f;
	field_10 = 0.0f;
	field_18 = false;
	field_28 = false;
	field_1c = 0.0f;
	field_20 = 0.0f;
	field_24 = 0.0f;
}

// The original copies field_24 to field_20 through eax, the load before the clock's and the store
// after field_08's. Tried, worse: field_20 = field_24 before or after field_08's store, or in both
// branches; last declared after the branches; the clock in a float local.
// FUNCTION: STARFLEETOP 0x004ae097
void tCamera_TopDownAutoZoom::vfunction3( int arg1 )
{
	tEntity *ship = g_00918890.field_1d8;
	if( !ship )
		return;

	field_18 = false;

	int targetID = -1;
	tEntity *target = 0;
	// HYPOTHESIS: the object at 0x00918888 is the camera manager, as slot 1 of tState_Tactical has it.
	if( ( (tCameraMgr *) gObject_00918888 )->vfunction11() )
	{
		target = g_00918890.field_1dc;
		if( g_00918890.field_1dc )
			targetID = g_00918890.field_1dc->fID;
	}

	if( targetID != field_0c )
	{
		field_0c = targetID;
		float last = field_24;
		if( targetID >= 0 )
			field_04 = 3;
		else
			field_04 = 2;
		field_08 = g_00c7c150;
		field_20 = last;
	}

	float remaining;
	if( field_04 == 3 || field_04 == 2 )
	{
		float now = g_00c7c150;
		remaining = 1.0f - ( now - field_08 );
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

	const tPoint3 &pos = ship->fCurrPos;
	float zoom = field_14;
	if( field_04 == 3 || field_04 == 1 )
	{
		tPoint3 delta = target->fCurrPos - pos;
		float dx;
		float dy;
		if( field_28 )
		{
			float a = sin( -field_10 );
			float b = fn_00737fa4( -field_10 );
			dx = delta.x * a;
			dx -= delta.y * b;
			dy = delta.x * b + delta.y * a;
		}
		else
		{
			dx = delta.x;
			dy = delta.y;
		}
		dx = dx > 0.0f ? dx : -dx;
		dy = dy > 0.0f ? dy : -dy;

		float margin = target->vfunction14() * 0.5f + target->vfunction14();
		dx += margin;

		field_1c = 0.0f;
		float height = g_00918890.field_1d4;
		height *= dy + margin;
		if( height > field_1c )
			field_1c = height;
		if( g_00918890.field_1d0 * dx > field_1c )
			field_1c = g_00918890.field_1d0 * dx;
		if( field_1c > zoom )
			zoom = field_1c;
		if( zoom > 8050.0f )
			zoom = 8050.0f;
	}

	switch( field_04 )
	{
	case 0:
		zoom = field_14;
		break;
	case 1:
		field_18 = true;
		break;
	case 3:
		zoom = ( field_20 - zoom ) * remaining + zoom;
		field_18 = true;
		if( zoom < field_1c )
			field_1c = zoom;
		break;
	case 2:
		zoom = ( field_20 - field_14 ) * remaining + field_14;
		field_18 = true;
		if( zoom < field_1c )
			field_1c = zoom;
		break;
	}
	field_24 = zoom;

	tMatrix m;
	tPoint3 eye;
	if( field_28 )
	{
		m.mTranslate( pos.x, pos.y, pos.z );
		m.mRotZRadians( field_10 );
		eye.mSet( 0.0f, 0.0f, zoom );
		m.mTransform( eye );
	}
	else
		eye.mSet( pos.x, pos.y, pos.z + zoom );

	tPoint3 up( 0.0f, 1.0f, 0.0f );
	if( field_28 )
	{
		m.mIdentity();
		m.mRotZRadians( field_10 );
		m.mTransform( up );
	}
	// HYPOTHESIS: the argument is the view matrix to build.
	fn_004af706( eye, pos, up, *(tMatrix *) arg1 );
}

// FUNCTION: STARFLEETOP 0x004ae387
void tCamera_TopDownAutoZoom::vfunction4( float arg1 )
{
	if( field_28 )
		field_10 += arg1;
}

// FUNCTION: STARFLEETOP 0x004ae39a
void tCamera_TopDownAutoZoom::vfunction6( float arg1 )
{
	if( field_04 == 1 )
		return;

	if( field_14 >= 50.0f && field_14 < 100.0f )
		arg1 *= 2.0f;
	else if( field_14 >= 100.0f && field_14 < 300.0f )
		arg1 *= 4.0f;
	else if( field_14 >= 300.0f && field_14 < 600.0f )
		arg1 *= 8.0f;
	if( field_14 >= 600.0f )
		arg1 *= 16.0f;

	float zoom = field_14 + arg1;
	if( arg1 > 0.0f )
	{
		if( zoom > 8050.0f )
			zoom = 8050.0f;
	}
	else if( arg1 < 0.0f )
	{
		if( zoom < 10.0f )
			zoom = 10.0f;
		if( field_18 && zoom < field_1c )
			zoom = field_1c;
	}
	field_14 = zoom;
}

}
