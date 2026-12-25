// Unit:      unsorted/fn_00689000.cpp
// Functions: 0x00689030 to 0x00689590, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tControl.h"

// The class is in unsorted/tNavRect.h; empty lines keep the line numbers.
#include "unsorted/tNavRect.h"
#include "unsorted/tNavigatorBox.h"
#include "unsorted/tAsset.h"





// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00689040
tNavRect *tNavRect::fn_00689040( unsigned char flags )
{
	this->tNavRect::~tNavRect();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00689260
void tNavigatorBox::vfunction37( tAsset *asset )
{
	tNavigatorAsset *navigator = dynamic_cast< tNavigatorAsset * >( asset );
	tControl::vfunction37( asset );
	if ( navigator )
	{
		field_34.mSet( 0, 0, navigator->field_B0, navigator->field_B2 );
		m08 = navigator->field_B4;
		if ( navigator->field_DC )
		{
			int image = fn_0067cc50( navigator->field_DC );
			int height = field_34.mHeight();
			fn_006849d0( image );
			fn_0067cd70( 0, height - field_34.mHeight() );
		}
		if ( navigator->field_E0 )
		{
			field_24->fn_006849d0( fn_0067cc50( navigator->field_E0 ) );
			tVisObject *child = field_24;
			c_tObjBase_Field4C *shape = child->field_4C;
			child->field_34.mOffset( shape->field_04, shape->field_06 );
			shape->field_04 = shape->field_06 = 0;
		}
		if ( m08.mStrLen() )
			fn_00684920( m08 );
	}
}
