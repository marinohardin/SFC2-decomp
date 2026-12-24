// Unit:      unsorted/tTableBox.cpp
// Functions: 0x00687670 to 0x00687670, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TVISOBJECT_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: this unit only calls the destructor
#include "unsorted/tTableBox.h"






// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00687670
tTableBox *tTableBox::scalar_deleting_destructor( unsigned char flags )
{
	fn_00687690();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
