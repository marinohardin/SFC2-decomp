#include "unsorted/tVisObject.h"
#include "unsorted/tStageBase.h"

#include "unsorted/tMapDisplay__tMapFrame.h"
#include "unsorted/tFillObj.h"
#include <string.h>
#include "unsorted/tEvtMgr.h"
#include "unsorted/tSurface.h"
#define TBLTPART_FURTHER_VIRTUALS	// MATCH-ONLY: 0x00693a00 calls three of them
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

// HYPOTHESIS: an entry of the list of dirty rectangles, as unsorted/fn_00694000.cpp has it.
struct fn_00693a00_Entry
{
	fn_00693a00_Entry *next;
	fn_00693a00_Entry **link;
	tRect rect;
};

// Draws what lies in the dirty rectangles, or everything, and has the blit part show it.
// The flag draw and the second read of the rectangle's top give the original's code.
// FUNCTION: STARFLEETOP 0x00693a00
void tStageBase::fn_00693a00( bool all )
{
	bool draw = true;
	if ( field_47c )
	{
		all = true;
		if ( field_480 )
			( (tObjBase *)field_480 )->vfunction8( 0 );
	}
	else if ( ( (fn_006942d0_owner *)&m464 )->fn_006942f0() )
	{
		for ( fn_00693a00_Entry *entry = (fn_00693a00_Entry *)m464.field_0C; entry != 0; entry = entry->next )
		{
			tRect *area = &entry->rect;
			tObjBase *back = (tObjBase *)field_474;
			if ( back && area->mIntersects( &back->field_34 ) )
				back->vfunction8( area );
			for ( tObjBase *child = field_28; child != 0; child = child->field_08 )
			{
				if ( ( child->field_40 & 1 ) && area->mIntersects( &child->field_34 ) )
					child->vfunction8( area );
			}
		}
	}
	else if ( !all )
		draw = false;

	if ( draw )
	{
		BindPart( tBltPart )->vfunction12();
		char flip = BindPart( tBltPart )->get_field_0d();
		if ( all )
		{
			const tRect &area = ( *(tSurface **)field_60 )->field_64;
			BindPart( tBltPart )->vfunction13(area.left, area.top, area.mWidth(), area.mHeight(), area.left, area.top );
		}
		else
		{
			int stageHeight = ( *(tSurface **)field_60 )->field_64.mHeight();
			for ( fn_00693a00_Entry *entry = (fn_00693a00_Entry *)m464.field_0C; entry != 0; entry = entry->next )
			{
				int top = entry->rect.top;
				int extent = entry->rect.bottom - top;
				int height = extent >= 0 ? extent : 0;
				int y;
				if ( flip )
					y = stageHeight - entry->rect.top - height;
				else
					y = top;
				BindPart( tBltPart )->vfunction13(entry->rect.left, entry->rect.top, entry->rect.mWidth(), height, entry->rect.left, y );
			}
		}
		BindPart( tBltPart )->vfunction14();
	}
	( (fn_006942d0_owner *)&m464 )->fn_006942d0();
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

// MATCH-ONLY: slot 8 through the frame's declaration, whose parameters are ints, as in 0x0067d6a0:
// the call sign-extends the four shorts, which tObjBase::vfunction9 as declared does not give.
// FUNCTION: STARFLEETOP 0x00693ef0
bool fn_00693ef0_Owner::fn_00693ef0( void *arg )
{
	tFillObj *obj = new tFillObj;
	if ( obj != 0 )
	{
		obj->m60 = arg;
		short *r = (short *)( m14 + 0x64 );
		( (tMapDisplay::tMapFrame *)(tObjBase *)obj )->vfunction9( r[0], r[1], r[2], r[3] );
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
