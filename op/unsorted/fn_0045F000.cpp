// Unit:      unsorted/fn_0045F000.cpp
// Functions: 0x0045f264 to 0x0045fecc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#include "unsorted/tVisObject.h"

// Hands the object's rectangle to its parent when it has one and the rectangle is not empty.
// HYPOTHESIS: a member of tVisObject. The address sits in tVarButtonGroup's vftable, but
// tListBox_Base, tScrollBar and tMetaMapControl call it directly on themselves, so it belongs
// to a base they share.
// FUNCTION: STARFLEETOP 0x0045f4c2
void tVisObject::fn_0045f4c2()
{
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
}
