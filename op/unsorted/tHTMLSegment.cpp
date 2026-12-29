// Unit:      unsorted/tHTMLSegment.cpp
// Functions: 0x0068ede0 to 0x0068ee10, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// The class is in unsorted/tHTMLSegment.h; empty lines keep the line numbers.
#include "unsorted/tHTMLSegment.h"






// MATCH-ONLY: inline, as the units that expand it have it (unsorted/tHTMLSegment.h).
// FUNCTION: STARFLEETOP 0x0068ede0
inline tHTMLSegment::~tHTMLSegment()
{
}

// FUNCTION: STARFLEETOP 0x0068edf0
void tHTMLSegment::vfunction2( int a, short b )
{
	field_04 = b;
}

// FUNCTION: STARFLEETOP 0x0068ee00
tTextSegment *tHTMLSegment::vfunction5( int width, bool *broken )
{
	*broken = true;
	return (tTextSegment *)this;
}

#pragma inline_depth( 0 )	// MATCH-ONLY: the original calls the destructor
// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x0068ee10
tHTMLSegment *tHTMLSegment::fn_0068ee10( unsigned char flags )
{
	this->tHTMLSegment::~tHTMLSegment();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()
