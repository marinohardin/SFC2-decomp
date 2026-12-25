// Unit:      unsorted/tStaticText.cpp
// Functions: 0x0068a840 to 0x0068ae20, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tStaticText.h"







// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068a900
tStaticText *tStaticText::scalar_deleting_destructor( unsigned char flags )
{
	this->tStaticText::~tStaticText();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
