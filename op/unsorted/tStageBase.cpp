#include "unsorted/tVisObject.h"
#include "unsorted/tStageBase.h"

// The class is in unsorted/tFillObj.h; empty lines keep the line numbers.
#include "unsorted/tFillObj.h"
#include <string.h>
#include "unsorted/tEvtMgr.h"
#include "unsorted/tSurface.h"
#include "unsorted/tTigerQ3BltPart.h"

// HYPOTHESIS: the owner's class and layout are not recovered; +0x14 points at a record whose
// +0x64 holds four shorts.
class fn_00693ef0_Owner
{
public:
	char pad_00[0x10];
	void *m10;
	char *m14;
	char pad_18[0x474 - 0x18];
	tObjBase *m474;	// HYPOTHESIS: this is tStageBase's field_474
	void fn_00693fc0( int a, int b, int c, int d, short *r, int m );
	bool fn_00693ef0( void *arg );
	tObjBase *fn_00693e90( tObjBase *obj );
};

// FUNCTION: STARFLEETOP 0x006934f0
tStageBase::tStageBase()
{
	field_474 = 0;
	field_478 = 0;
	field_47c = false;
	field_480 = 0;
	field_484 = 0;
	*(tObjBase **)field_60 = 0;
	memset( field_64, 0, sizeof( field_64 ) );
}

// FUNCTION: STARFLEETOP 0x00693590
// FUNCTION: STARFLEETOP 0x006935b0
tStageBase::~tStageBase()
{
	if ( field_10 )
		vfunction35( 0 );
	// HYPOTHESIS: +0x60 holds an object that the stage owns.
	tObjBase *&object = *(tObjBase **)field_60;
	if ( object )
	{
		delete object;
		object = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00693640
void tStageBase::fn_00693640()
{
	int width = BindPart( tBltPart )->get_field_18();
	int height = BindPart( tBltPart )->get_field_1c();
	tSurface *surface = new tSurface( BindPart( tBltPart )->get_field_10(), 0, 0, width, height,
		BindPart( tBltPart )->get_field_14(), 0, BindPart( tBltPart )->get_field_0d() != 0 );
	*(tObjBase **)field_60 = surface;
	field_14 = surface;
	field_10 = (c_tObjBase_Field10 *)this;
	( (fn_006942d0_owner *)&m464 )->fn_006942d0();
	m464.field_04.mSet( 0, 0, width, height );
}

// FUNCTION: STARFLEETOP 0x00693950
void tStageBase::fn_00693950()
{
	c_tListBox_Base_Event event;
	while ( g_00c69828.fn_00693350( (fn_006932f0_Event *)&event ) )
		g_00c69828.vfunction4( (fn_006932f0_Event *)&event );
}

// FUNCTION: STARFLEETOP 0x00693990
bool tStageBase::fn_00693990()
{
	g_00c69828.fn_00693150( 0, true );
	return true;
}

// FUNCTION: STARFLEETOP 0x006939b0
void tStageBase::fn_006939b0()
{
	c_tListBox_Base_Event event;
	while ( g_00c69828.fn_00693350( (fn_006932f0_Event *)&event ) )
	{
		vfunction31( &event );
		g_00c69828.vfunction4( (fn_006932f0_Event *)&event );
	}
}

// FUNCTION: STARFLEETOP 0x00693e90
tObjBase *fn_00693ef0_Owner::fn_00693e90( tObjBase *obj )
{
	tObjBase *previous = m474;
	m474 = obj;
	if ( obj != 0 )
	{
		obj->field_44 = 0x7fffffff;
		obj->vfunction35( (c_tObjBase_Field10 *)this );
		if ( obj->field_0C != 0 )
		{
			const tRect &r = obj->field_34;
			if ( r.left < r.right && r.top < r.bottom )
				obj->field_0C->vfunction32( &r );
		}
	}
	return previous;
}

// HYPOTHESIS: only the four loads differ (movsx in the original, mov here): slot 9 (0x0067cc70) takes
// int, not short. With int there and in its overrides 0x004c56b9 and 0x0068b860 this is exact.
// FUNCTION: STARFLEETOP 0x00693ef0
bool fn_00693ef0_Owner::fn_00693ef0( void *arg )
{
	tFillObj *obj = new tFillObj;
	if ( obj != 0 )
	{
		obj->m60 = arg;
		short *r = (short *)( m14 + 0x64 );
		obj->vfunction9( (int)r[0], (int)r[1], (int)r[2], (int)r[3] );
		fn_00693e90( obj );
		return true;
	}
	return false;
}

// HYPOTHESIS: the callee's real class and parameter types are not recovered.
void fn_006969c0( int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, char l, char m );

// FUNCTION: STARFLEETOP 0x00693fb0
bool tStageBase::fn_00693fb0()
{
	return ( (fn_00693ef0_Owner *)this )->fn_00693ef0( 0 );
}

// FUNCTION: STARFLEETOP 0x00693fc0
void fn_00693ef0_Owner::fn_00693fc0( int a, int b, int c, int d, short *r, int m )
{
	if ( m10 != 0 )
	{
		char *p = m14;
		if ( p != 0 )
		{
			int w = *(short *)( p + 0x6a ) - *(short *)( p + 0x66 );
			fn_006969c0( a, b, c, d, r[0], r[1], r[2], r[3], *(int *)( p + 0x60 ), *(int *)( p + 0x70 ), w < 0 ? 0 : w, *(char *)( p + 0x74 ), m );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00694030
bool tStageBase::vfunction2( tObjBase *a )
{
	if ( field_30 )
	{
		if ( vfunction3() )
		{
			if ( a != this )
				field_30 = a;
			return true;
		}
		return false;
	}
	if ( a != this )
		field_30 = a;
	return true;
}
