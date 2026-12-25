// Unit:      unsorted/tNavigatorBox.cpp
// Functions: 0x006875a0 to 0x006875d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The class is in unsorted/tNavigatorBox.h; empty lines keep the line numbers.
#include "unsorted/tNavigatorBox.h"






// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006875b0
tNavigatorBox *tNavigatorBox::scalar_deleting_destructor( unsigned char flags )
{
	this->tNavigatorBox::~tNavigatorBox();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
