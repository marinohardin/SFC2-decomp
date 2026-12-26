// Unit:      unsorted/tDrawHTML.cpp
// Functions: 0x0068ef20 to 0x0068ef40, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// The class is in unsorted/tDrawHTML.h; empty lines keep the line numbers.
#include "unsorted/tDrawHTML.h"






// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068ef20
tDrawHTML *tDrawHTML::fn_0068ef20( unsigned char flags )
{
	this->tDrawHTML::~tDrawHTML();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0068ef40
tDrawHTML::~tDrawHTML()
{
	fn_0068d800();
}
