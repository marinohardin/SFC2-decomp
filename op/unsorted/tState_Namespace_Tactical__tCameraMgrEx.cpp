//	tState_Namespace_Tactical__tCameraMgrEx.cpp: tCameraMgrEx, the tactical camera manager.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_all_members

#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_004addff_owner.h"
#include "unsorted/fn_004ade17_owner.h"
#include <string.h>

// HYPOTHESIS: a double global of unknown name, the divisor in slot 2.
extern double g_00918a80;
// HYPOTHESIS: a double constant of unknown name, the repeat rate of the two turning axes.
extern const double g_007a1398;
extern tEntityMgr g_008e1060;

// The bytes from +0x104 on, as slots 4 and 5 (0x004af618, 0x004af61f) address field_10c and field_150.
#define field_104	( (unsigned char *)&field_f4 + 0x10 )

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004aefd4
tCameraMgrEx::tCameraMgrEx()
	: field_04( tPoint3( 0.0f, 0.0f, 1.0f ), tPoint3( 0.0f, 0.0f, 0.0f ) ),
	field_4c( 10.0f )
{
	memset( field_30, 0, sizeof( field_30 ) );
	field_30[0] = &field_50;
	field_30[1] = &field_60;
	field_30[2] = &field_8c;
	field_30[3] = &field_f4;
	field_30[5] = &field_c8;
	field_48 = 5;
	field_2c = field_30[field_48];
	( (fn_004addff_owner *)&field_16c )->fn_004addff( g_007a1398 * 0.25, g_007a1398, 1.25f );
	( (fn_004addff_owner *)&field_18c )->fn_004addff( g_007a1398 * 0.25, g_007a1398, 1.25f );
	( (fn_004addff_owner *)&field_1ac )->fn_004addff( 100.0f, 200.0f, 1.25f );
	field_1d8 = 0;
	field_1dc = 0;
	field_1e0 = -1;
	field_1e4 = -1;
	field_1d0 = 0.0f;
	field_1d4 = 0.0f;
	field_1e8 = -1;
}

// FUNCTION: STARFLEETOP 0x004af1c3
void fn_004af1c3_Object::fn_004af1c3( const tPoint3 &arg1, const tPoint3 &arg2 )
{
	field_00 = arg1;
	field_0c = arg2;
	fn_004af1f4();
}

// FUNCTION: STARFLEETOP 0x004af1f4
void fn_004af1c3_Object::fn_004af1f4()
{
	field_18 = -( field_00 * field_0c );
	if ( field_00.z != 0.0f )
	{
		field_1c = -( field_00.x / field_00.z );
		field_20 = -( field_00.y / field_00.z );
		field_24 = -( field_18 / field_00.z );
	}
	else
	{
		field_24 = 0.0f;
		field_20 = 0.0f;
		field_1c = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x004af2f0
void tCameraMgrEx::vfunction2( int arg1 )
{
	for ( int i = 0; i < 6; i++ )
	{
		if ( field_30[i] )
		{
			field_30[i]->vfunction2();
		}
	}
	vfunction8( arg1 );
	field_1d8 = 0;
	field_1dc = 0;
	field_1e0 = -1;
	field_1e4 = -1;
	field_1e8 = -1;
	field_1cc = true;
}

// FUNCTION: STARFLEETOP 0x004af347
void tCameraMgrEx::vfunction15( int arg1 )
{
	field_1e8 = arg1;
}

// FUNCTION: STARFLEETOP 0x004af354
int tCameraMgrEx::vfunction16()
{
	return field_1e8;
}

// FUNCTION: STARFLEETOP 0x004af35b
void tCameraMgrEx::vfunction3( int arg1, int arg2 )
{
	field_1d4 = 1.0 / g_00918a80;
	field_1d0 = (float)arg2 / (float)arg1 * ( 1.0 / g_00918a80 );
}

// FUNCTION: STARFLEETOP 0x004af384
void tCameraMgrEx::vfunction4()
{
	if ( field_1e8 < 0 )
		field_1d8 = (tEntity *)g_008e1060.fn_00424a24( g_008e1060.mGetPlayersControledEntity() );
	else
		field_1d8 = (tEntity *)g_008e1060.fn_00424a24( g_008e1060.mFindID( field_1e8 ) );
	if ( !field_1d8 )
		field_1d8 = (tEntity *)g_008e1060.fn_00424a24( g_008e1060.fn_00424a37( field_1e0 ) );
	else if ( field_1d8->fID != field_1e0 )
		field_1e4 = -1;
	if ( !field_1d8 )
		return;

	field_1e0 = field_1d8->fID;
	field_1dc = (tEntity *)g_008e1060.fn_00424a24( g_008e1060.fn_00424a37( field_1d8->vfunction12() ) );
	if ( field_1dc )
		field_1e4 = field_1dc->fID;
	else if ( field_1e4 >= 0 )
	{
		field_1dc = (tEntity *)g_008e1060.fn_00424a24( g_008e1060.fn_00424a37( field_1e4 ) );
		if ( field_1dc )
			field_1e4 = field_1dc->fID;
		else
			field_1e4 = -1;
	}

	float delta = ( (fn_004ade17_owner *)&field_16c )->fn_004ade17();
	field_2c->vfunction4( delta );
	delta = ( (fn_004ade17_owner *)&field_18c )->fn_004ade17();
	field_2c->vfunction5( delta );
	delta = ( (fn_004ade17_owner *)&field_1ac )->fn_004ade17();
	field_2c->vfunction6( delta );
	field_2c->vfunction3( (int)&field_10c );

	field_150.mSet( 0.0f, 0.0f, 0.0f );
	field_10c.mInverseTransform( field_150 );
	tPoint3 end( 0.0f, 0.0f, 100000.0f );
	field_10c.mInverseTransform( end );
	tPoint3 direction = end - field_150;

	fn_004af1c3_Object plane( field_04 );
	tPoint3 normal( 0.0f, 0.0f, 1.0f );
	tPoint3 point( 0.0f, 0.0f, field_4c );
	plane.fn_004af1c3( normal, point );
	field_168 = plane.fn_004af55f( direction, field_150, field_15c );
}

// FUNCTION: STARFLEETOP 0x004af55f
bool fn_004af1c3_Object::fn_004af55f( const tPoint3 &direction, const tPoint3 &origin, tPoint3 &out )
{
	float denom = direction * field_00;
	if ( denom == 0.0f )
		return false;
	float t = ( ( field_0c - origin ) * field_00 ) / denom;
	tPoint3 point = origin + direction * t;
	out = point;
	return true;
}

// FUNCTION: STARFLEETOP 0x004af5d5
fn_004af1c3_Object *fn_004af1c3_Object::fn_004af5d5( const fn_004af1c3_Object &other )
{
	field_00 = other.field_00;
	field_0c = other.field_0c;
	field_18 = other.field_18;
	field_1c = other.field_1c;
	field_20 = other.field_20;
	field_24 = other.field_24;
	return this;
}

// FUNCTION: STARFLEETOP 0x004af618
int tCameraMgrEx::vfunction5()
{
	// HYPOTHESIS: the address of a member at +0x10c, type not recovered.
	return (int)&field_104[0x10c - 0x104];
}

// FUNCTION: STARFLEETOP 0x004af61f
int tCameraMgrEx::vfunction6()
{
	// HYPOTHESIS: the address of a member at +0x150, type not recovered.
	return (int)&field_104[0x150 - 0x104];
}

// FUNCTION: STARFLEETOP 0x004af626
bool tCameraMgrEx::vfunction7( tPoint3 *arg1 )
{
	*arg1 = field_15c;
	return field_168;
}

// FUNCTION: STARFLEETOP 0x004af64f
void tCameraMgrEx::vfunction8( int arg1 )
{
	if ( arg1 >= 0 && arg1 < 6 && arg1 != field_48 )
	{
		field_48 = arg1;
		field_2c = field_30[arg1];
		field_16c.Reset();
		field_18c.Reset();
		field_1ac.Reset();
	}
}

// FUNCTION: STARFLEETOP 0x004af6b8
void tCameraMgrEx::vfunction10( bool arg1 )
{
	field_1cc = arg1 != false;
}

// FUNCTION: STARFLEETOP 0x004af6c9
bool tCameraMgrEx::vfunction11()
{
	return field_1cc;
}

// FUNCTION: STARFLEETOP 0x004af6d0
void tCameraMgrEx::vfunction12( int arg1 )
{
	field_16c.fn_004adde5( arg1 );
}

// FUNCTION: STARFLEETOP 0x004af6e2
void tCameraMgrEx::vfunction13( int arg1 )
{
	field_18c.fn_004adde5( arg1 );
}

// FUNCTION: STARFLEETOP 0x004af6f4
void tCameraMgrEx::vfunction14( int arg1 )
{
	field_1ac.fn_004adde5( arg1 );
}

}	// namespace tState_Namespace_Tactical
