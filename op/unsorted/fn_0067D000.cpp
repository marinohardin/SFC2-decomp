// Unit:      unsorted/fn_0067D000.cpp
// Functions: 0x0067d660 to 0x0067d9b0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tAsset.h"
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_0067d660_Object.h"
#include "unsorted/tMapDisplay__tMapFrame.h"

extern short g_00882e16;
tString* fn_00675f70( int id );

// HYPOTHESIS: the object is a tVisObject: the first of its visible children, from +0x24 on,
// whose slot 35 (vfunction36) takes the two words.
// FUNCTION: STARFLEETOP 0x0067d660
fn_0067d660_Object *fn_0067d660_Object::fn_0067d660( int x, int y )
{
	tVisObject *child = ( (tVisObject*) this )->field_24;
	for ( ; child; child = child->field_04 )
	{
		if ( ( child->field_40 & 1 ) && ( (tVisGroup*) child )->vfunction36( x, y ) )
			break;
	}
	return (fn_0067d660_Object*) child;
}

// Fits the rectangle to the children.
// HYPOTHESIS: only the low byte of the argument is read, so the original's parameter was a bool or
// a char; the declaration its callers share says int. The comparison takes each new edge against the
// opposite one of the old rectangle, as the original does.
// FUNCTION: STARFLEETOP 0x0067d6a0
void tVisGroup::fn_0067d6a0( int a )
{
	tRect r( 0x7fff, 0x7fff, -0x8000, -0x8000 );
	for ( tVisObject *child = field_24; child; child = child->field_04 )
	{
		if ( child->field_34.left < r.left )
			r.left = child->field_34.left;
		if ( child->field_34.top < r.top )
			r.top = child->field_34.top;
		if ( child->field_34.right > r.right )
			r.right = child->field_34.right;
		if ( child->field_34.bottom > r.bottom )
			r.bottom = child->field_34.bottom;
	}
	if ( r.left != field_34.right || r.top != field_34.bottom || r.right != field_34.left || r.bottom != field_34.top )
	{
		// MATCH-ONLY: slot 8 through the frame's declaration, whose parameters are ints: the call
		// sign-extends the four shorts, which tObjBase::vfunction9 as declared does not give.
		if ( (char) a )
			( (tMapDisplay::tMapFrame*) (tObjBase*) this )->vfunction9( r.left, r.top, r.right, r.bottom );
		else
		{
			field_34 = r;
			if ( field_0C )
				field_34 = field_0C->vfunction34( field_34 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0067d930
unsigned short c_tInterpreter_Owner::fn_0067d930()
{
	c_00677060_Result *asset = g_00c69100.fn_00677060( field_48 );
	if ( asset )
		return ( (tAsset*) asset )->field_5A;
	return g_00882e16;
}

// FUNCTION: STARFLEETOP 0x0067d950
tString fn_0067d950( int id )
{
	return *fn_00675f70( id );
}
