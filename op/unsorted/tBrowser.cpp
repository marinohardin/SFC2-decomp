// Unit:      unsorted/tBrowser.cpp
// Functions: 0x0068af90 to 0x0068b320, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tBrowser.h"

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068b030
tBrowser *tBrowser::scalar_deleting_destructor( unsigned char flags )
{
	this->tBrowser::~tBrowser();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
