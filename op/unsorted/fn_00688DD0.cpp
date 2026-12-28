// Unit:      unsorted/fn_00688DD0.cpp
// Functions: 0x00688dd0 to 0x00688f90, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT46_TAKES_POINT 1	// MATCH-ONLY: see tControl.h
#include "unsorted/tNavRect.h"
#include "unsorted/tSurface.h"
#include "unsorted/tNavigatorBox.h"

// FUNCTION: STARFLEETOP 0x00688dd0
tRect tNavRect::fn_00688dd0()
{
	tRect rect = field_0C->field_34;
	rect.bottom -= field_34.mHeight();
	rect.right -= field_34.mWidth();
	return rect;
}

// Without a shape or a surface it draws the outline of its rectangle.
// FUNCTION: STARFLEETOP 0x00688e40
void tNavRect::vfunction8( const tRect *area )
{
	if ( field_4C && field_14 )
	{
		tObjBase::vfunction8( area );
		return;
	}
	tRect rect = field_34;
	rect.right--;
	rect.bottom--;
	field_14->fn_006757f0( 0x7c00, rect.left, rect.top, rect.right, rect.top, 1, area );
	field_14->fn_006757f0( 0x7c00, rect.left, rect.top, rect.left, rect.bottom, 1, area );
	field_14->fn_006757f0( 0x7c00, rect.left, rect.bottom, rect.right, rect.bottom, 1, area );
	field_14->fn_006757f0( 0x7c00, rect.right, rect.top, rect.right, rect.bottom, 1, area );
}

// A move of the frame scrolls the box's content to it.
// FUNCTION: STARFLEETOP 0x00688f10
void tNavRect::vfunction49( int which )
{
	if ( which == 1 )
		( (tNavigatorBox *)field_0C )->fn_006893c0();
}

// FUNCTION: STARFLEETOP 0x00688f30
void tNavigatorBox::vfunction1( long param_1 )
{
	if ( field_114 )
		return;
	switch ( param_1 )
	{
	case 3:
		fn_006890e0();
		break;
	case 2:
		if ( field_24 )
			field_24->vfunction18();
		break;
	case 1:
		if ( field_24 )
			field_24->fn_0067ce90();
		fn_006890e0();
		break;
	}
}

// Adds the frame that marks the visible part and gives it this box's rectangle.
// FUNCTION: STARFLEETOP 0x00688f90
void tNavigatorBox::fn_00688f90()
{
	vfunction5( new tNavRect );
	field_24->field_34 = field_34;
	field_114 = 0;
}
