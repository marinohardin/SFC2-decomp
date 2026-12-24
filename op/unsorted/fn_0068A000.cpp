// Unit:      unsorted/fn_0068A000.cpp
// Functions: 0x0068a240 to 0x0068a7f0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tSlider.h"

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068a270
tSlider *tSlider::scalar_deleting_destructor( unsigned char flags )
{
	this->tSlider::~tSlider();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
