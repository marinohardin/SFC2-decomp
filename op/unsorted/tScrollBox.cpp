// Unit:      unsorted/tScrollBox.cpp
// Functions: 0x00688730 to 0x00688cf0, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "Tiger/tsay.h"
#include "unsorted/tScrollBox.h"
#include "unsorted/tAsset.h"
#define TMAINSTAGE_FN_00674800	// MATCH-ONLY: has tUIStage.h declare 0x00674800
#include "unsorted/tUIStage.h"

extern tMainStage *g_00c690d0;
extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)
int fn_00675ec0( const tString &name );	// defined in unsorted/tCastMgr.cpp

// The asset names the object to put in the box, or gives its id.
// FUNCTION: STARFLEETOP 0x00688730
void tScrollBox::vfunction37( tAsset *asset )
{
	tScrollBoxAsset *box = dynamic_cast< tScrollBoxAsset * >( asset );
	tControl::vfunction37( asset );
	if ( box )
	{
		field_34.mSet( 0, 0, box->field_B0, box->field_B2 );
		field_10C.m28 = this;
		field_138.m28 = this;
		field_164.m28 = this;
		int height = field_34.mHeight();
		int width = field_34.mWidth();
		field_10C.m20.x = (short)width;
		field_10C.m20.y = (short)height;
		int id = 0;
		if ( box->field_BC.mStrLen() )
		{
			id = fn_00675ec0( box->field_BC );
			if ( id == 0 && !g_00c69414 )
			{
				( (fn_006c9980_Message)LogThreadEvent )( "scrollbox %d does not recognize '%s'\n", field_48, box->field_BC.mCharStr() );
				g_00c693a0.mSay( "scrollbox %d does not recognize '%s'\n", field_48, box->field_BC.mCharStr() );
			}
		}
		else if ( box->field_B8 )
			id = fn_0067cc50( box->field_B8 );
		if ( id )
		{
			tVisObject *object = g_00c690d0 ? g_00c690d0->fn_00674840( id, (tVisGroup *)(tVisObject *)this, 0, 0, -1 ) : 0;
			// HYPOTHESIS: the object answers slot 39, which tVisGroup and tControl declare.
			if ( object )
				( (tVisGroup *)object )->vfunction40();
		}
	}
}

// FUNCTION: STARFLEETOP 0x00688880
void tScrollBox::vfunction8( const tRect *area )
{
	tRect rect = field_34;
	if ( rect.left < area->left )
		rect.left = area->left;
	if ( rect.top < area->top )
		rect.top = area->top;
	if ( rect.right > area->right )
		rect.right = area->right;
	if ( rect.bottom > area->bottom )
		rect.bottom = area->bottom;
	tObjBase::vfunction8( &rect );
}

// FUNCTION: STARFLEETOP 0x00688900
void tScrollBox::vfunction32( const tRect *area )
{
	tRect rect = *area;
	rect.mClip( &field_34 );
	if ( !rect.mIsEmpty() )
		tObjBase::vfunction32( &rect );
}

// While the box is shown, the area goes through the box's rectangle.
// FUNCTION: STARFLEETOP 0x00688990
void tScrollBox::vfunction33( tRect *area )
{
	if ( field_40 & 1 )
		area->fn_006985f0( &field_34 );
}

// A mouse event outside the box goes on with a position outside the content, so that no child
// takes it.
// FUNCTION: STARFLEETOP 0x006889b0
bool tScrollBox::vfunction31( c_tListBox_Base_Event *event )
{
	if ( !vfunction14() && ( field_40 & 1 ) )
	{
		if ( event->field_00 >= 1 && event->field_00 <= 7 )
		{
			int x = event->field_04;
			int y = event->field_08;
			const tRect *rect = &field_34;
			if ( rect->left <= (short)x && rect->top <= (short)y
				&& rect->right > (short)x && rect->bottom > (short)y )
				return tControl::vfunction31( event );
			event->field_04 = field_10C.m18 + field_34.left - 10;
			event->field_08 = field_10C.m1a + field_34.top - 10;
			tControl::vfunction31( event );
			event->field_04 = x;
			event->field_08 = y;
		}
		else
			return tControl::vfunction31( event );
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00688a40
tObjBase *tScrollBox::vfunction5( tObjBase *child )
{
	child->vfunction7( field_10C.m18 - child->field_34.left + child->field_3C.x + field_34.left,
		field_10C.m1a - child->field_34.top + child->field_3C.y + field_34.top );
	tObjBase::vfunction5( child );
	fn_006884c0();
	return child;
}

// Makes the object of an id and adds it below the content.
// FUNCTION: STARFLEETOP 0x00688aa0
tVisObject *tScrollBox::fn_00688aa0( int id )
{
	tVisObject *child = g_00c690d0 ? g_00c690d0->fn_00674800( id, 0 ) : 0;
	if ( child )
		child->vfunction7( field_10C.m18 - child->field_34.left + child->field_3C.x + field_34.left,
			field_10C.m1c.y - child->field_34.top + field_10C.m1a + child->field_3C.y + field_34.top );
	tObjBase::vfunction5( child );
	fn_006884c0();
	return child;
}

// FUNCTION: STARFLEETOP 0x00688b30
tObjBase *tScrollBox::vfunction6( tObjBase *child, char flag )
{
	tObjBase::vfunction6( child, flag );
	fn_006884c0();
	return child;
}

// FUNCTION: STARFLEETOP 0x00688b60
tRect tScrollBox::vfunction34( tRect r )
{
	tPoint offset = fn_006884c0();
	r.mOffset( offset.x, offset.y );
	return r;
}

// FUNCTION: STARFLEETOP 0x00688bb0
int tScrollBox::fn_00688bb0( const tString &name )
{
	return name == "scrollx" || name == "scrolly";
}

// FUNCTION: STARFLEETOP 0x00688bf0
bool tScrollBox::fn_00688bf0( const tString &name, int value )
{
	if ( name == "scrollx" )
	{
		fn_006883e0( -value, field_10C.get_m18().y );
		return true;
	}
	if ( name == "scrolly" )
	{
		fn_006883e0( field_10C.get_m18().x, -value );
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00688c80
bool tScrollBox::fn_00688c80( const tString &name, int *value )
{
	if ( name == "scrollx" )
	{
		*value = -field_10C.m18;
		return true;
	}
	if ( name == "scrolly" )
	{
		*value = -field_10C.m1a;
		return true;
	}
	*value = 0;
	return false;
}

// Adds the notifiee to the part of the box that the name stands for.
// FUNCTION: STARFLEETOP 0x00688cf0
void tScrollBox::fn_00671820( tNotifiee *notifiee, tString &name )
{
	if ( name == "" || name == "box" )
		field_10C.fn_00671300( notifiee );
	else if ( name == "vertical" )
		field_164.fn_00671300( notifiee );
	else if ( name == "horizontal" )
		field_138.fn_00671300( notifiee );
	else if ( !g_00c69414 )
	{
		( (fn_006c9980_Message)LogThreadEvent )( "ScrollBox does not know '%s'\n", name.mCharStr() );
		g_00c693a0.mSay( "ScrollBox does not know '%s'\n", name.mCharStr() );
	}
}
