#include <math.h>
#include "Tiger/tvectormath.h"
#include "Tiger/tinifile.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/Object_004c5b85.h"

// HYPOTHESIS: two constants loaded from memory rather than folded into the pi product, so
// declared as const variables: one degree in radians over pi (0x007a13a8) and a half (0x007977c8).
const double gObject_007a13a8 = 1.0 / 180.0;
const double gObject_007977c8 = 0.5;

#include "unsorted/fn_004b2cd3_View.h"
// The class is in unsorted/fn_004b2cd3_View.h; empty lines keep the line numbers.


















// FUNCTION: STARFLEETOP 0x004b2cd3
void fn_004b2cd3_View::fn_004b2cd3(float fov, float distance, float width, float height)
{
	float halfY = (float)tan(fov * kPi * gObject_007a13a8 * gObject_007977c8) * distance;
	float halfX = width / height * halfY;
	m38 = width * 0.5f;
	m3c = 0.5f * height;
	m30 = -((distance + distance) / (halfX - -halfX) * m38);
	m34 = (distance + distance) / (halfY - -halfY) * m3c;
	m00 = 0;
	m04 = 0;
	m08 = 0;
}

// Takes the view's origin and builds the three planes a screen point is tested against, from
// the origin and its neighbours one unit along x and y, transformed and scaled.
// FUNCTION: STARFLEETOP 0x004b2d5c
void fn_004b2cd3_View::fn_004b2d5c(tPoint3 *point, tMatrix *matrix)
{
	m00 = point->x;
	m04 = point->y;
	m08 = point->z;
	tPoint3 origin = *point;
	tPoint3 right(origin.x + 1.0f, origin.y, origin.z);
	tPoint3 up(origin.x, origin.y + 1.0f, origin.z);
	matrix->mTransform(origin);
	matrix->mTransform(right);
	matrix->mTransform(up);
	right = right - origin;
	up = up - origin;
	origin.x *= m30;
	right.x *= m30;
	up.x *= m30;
	origin.y *= m34;
	right.y *= m34;
	up.y *= m34;
	m0c = origin % up;
	m18 = right % origin;
	m24 = up % right;
}

// FUNCTION: STARFLEETOP 0x004b2eb9
bool fn_004b2cd3_View::fn_004b2eb9(int sx, int sy, tPoint2 *out)
{
	tPoint3 p;
	p.x = sx - m38;
	p.y = sy - m3c;
	p.z = 1;
	float x = p * m0c;
	float y = p * m18;
	float z = p * m24;
	if (z != 0)
	{
		out->x = 1 / z * x + m00;
		out->y = 1 / z * y + m04;
		return true;
	}
	return false;
}

// HYPOTHESIS: the object at 0x00919b44 is created on demand by 0x004b3055, and 0x004c5f0a is
// a member of its class (declared in unsorted/tState_Tactical.h), still called here as a free
// function taking the object in ecx.
void fn_004b3055();
void __fastcall fn_004c5f0a( void *self );

// FUNCTION: STARFLEETOP 0x004b2f6c
void fn_004b2f6c()
{
	if ( !g_00919b44 )
	{
		fn_004b3055();
		if ( !g_00919b44 )
			return;
	}
	fn_004c5f0a( g_00919b44 );
}

// HYPOTHESIS: a table of three longs per entry, ended by a negative first long: a binding id,
// the INI key it is written under, and a third long not read here.
struct fn_004b2fe6_Binding
{
	long id;
	const char *key;
	long field_08;
};
extern fn_004b2fe6_Binding g_008524d8[];


// HYPOTHESIS: the current sub-state of the tactical state; only its sixth slot, which says whether
// it took the message, is used here. The name is this project's own.
class fn_004b2f8b_SubState
{
public:
	virtual void vfunction1() = 0;
	virtual void vfunction2() = 0;
	virtual void vfunction3() = 0;
	virtual void vfunction4() = 0;
	virtual void vfunction5() = 0;
	virtual bool vfunction6( c_0046aa10_message *msg ) = 0;
};

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004b2f8b
void tState_Tactical::vfunction15( c_0046aa10_message *param_1 )
{
	if ( field_48c && field_478.vfunction3()
		&& !( (fn_004b2f8b_SubState *)field_478.vfunction3() )->vfunction6( param_1 ) )
	{
		if ( !g_00919b44 )
		{
			fn_004b3055();
			if ( !g_00919b44 )
				return;
		}
		( (Object_004c5b85 *)g_00919b44 )->fn_004c5ca1( (int)param_1 );
	}
}

}	// namespace tState_Namespace_Tactical

// FUNCTION: STARFLEETOP 0x004b2fe6
void fn_004b2fe6()
{
	tINIFile *file = tINIFile::mNewINIFile( "assets/specs/bindings.ini", 0 );
	if ( file )
	{
		tINISection *section = file->mGetSection( "Bindings", 0 );
		if ( section )
		{
			fn_004b2fe6_Binding *entry = g_008524d8;
			while ( 1 )
			{
				if ( entry->id < 0 )
					break;
				const char *text = (const char *)( (Object_004c5b85 *)g_00919b44 )->fn_004c5d2e( entry->id, 0 );
				if ( !text )
					text = " ";
				section->mPutString( entry->key, text );
				entry++;
			}
		}
		file->mFlush();
		file->mRelease();
	}
}
