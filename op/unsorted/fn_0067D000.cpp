// Unit:      unsorted/fn_0067D000.cpp
// Functions: 0x0067d660 to 0x0067d9b0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TOBJBASE_FN_0067D7B0
#include "Tiger/tstring.h"
#include "Tiger/tStream.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tAsset.h"
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_0067d660_Object.h"
#include "unsorted/tMapDisplay__tMapFrame.h"

extern short g_00882e16;
tString* fn_00675f70( int id );

// HYPOTHESIS: the six words 0x0067d9b0 reads from a stream; the original's type is not known.
struct fn_0067d9b0_Object
{
	unsigned short field_00;
	unsigned short field_02;
	unsigned short field_04;
	unsigned short field_06;
	unsigned short field_08;
	unsigned short field_0A;
};

// HYPOTHESIS: the original expands the read of a word here; its name is not known.
inline void fn_0067d9b0_read( tStream& stream, unsigned short& value )
{
	stream.fn_slot2( &value, 2 );
	if ( stream.fSwap )
	{
		unsigned short v = value;
		value = (unsigned short)( ( v >> 8 ) | ( v << 8 ) );
	}
}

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

// Moves a child behind another one, or to the end of the list when none is given.
// FUNCTION: STARFLEETOP 0x0067d7b0
void tObjBase::fn_0067d7b0( tVisObject *pChild, tVisObject *pAfter )
{
	if ( pChild && pChild != pAfter && pChild->field_0C == this )
	{
		if ( pAfter )
		{
			if ( pAfter->field_0C != this )
				return;
			if ( pAfter->field_04 == pChild )
				return;
		}
		else
		{
			pAfter = field_28;
			if ( pAfter == pChild )
				return;
		}

		if ( pChild == field_24 )
			field_24 = pChild->field_04;
		else
			pChild->field_08->field_04 = pChild->field_04;
		if ( pChild == field_28 )
			field_28 = pChild->field_08;
		else
			pChild->field_04->field_08 = pChild->field_08;

		pChild->field_08 = pAfter;
		pChild->field_04 = pAfter->field_04;
		pAfter->field_04 = pChild;
		if ( pAfter == field_28 )
			field_28 = pChild;
		else
			pChild->field_04->field_08 = pChild;

		if ( pChild->field_0C && !pChild->field_34.mIsEmpty() )
			pChild->field_0C->vfunction32( &pChild->field_34 );
	}
}

// Moves a child (the first argument) in front of another one, or to the front of the list when
// none is given.
// FUNCTION: STARFLEETOP 0x0067d870
void tObjBase::fn_0067d870( tVisObject *pForm, tVisObject *pChild )
{
	if ( pForm && pForm != pChild && pForm->field_0C == this )
	{
		if ( pChild )
		{
			if ( pChild->field_0C != this )
				return;
			if ( pForm->field_04 == pChild )
				return;
		}
		else
		{
			pChild = field_24;
			if ( pChild == pForm )
				return;
		}

		if ( pForm == field_24 )
			field_24 = pForm->field_04;
		else
			pForm->field_08->field_04 = pForm->field_04;
		if ( pForm == field_28 )
			field_28 = pForm->field_08;
		else
			pForm->field_04->field_08 = pForm->field_08;

		pForm->field_04 = pChild;
		pForm->field_08 = pChild->field_08;
		pChild->field_08 = pForm;
		if ( pChild == field_24 )
			field_24 = pForm;
		else
			pForm->field_08->field_04 = pForm;

		if ( pForm->field_0C && !pForm->field_34.mIsEmpty() )
			pForm->field_0C->vfunction32( &pForm->field_34 );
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

// FUNCTION: STARFLEETOP 0x0067d9b0
tStream& fn_0067d9b0( tStream& stream, fn_0067d9b0_Object& object )
{
	fn_0067d9b0_read( stream, object.field_00 );
	fn_0067d9b0_read( stream, object.field_02 );
	fn_0067d9b0_read( stream, object.field_04 );
	fn_0067d9b0_read( stream, object.field_06 );
	fn_0067d9b0_read( stream, object.field_08 );
	fn_0067d9b0_read( stream, object.field_0A );
	return stream;
}
