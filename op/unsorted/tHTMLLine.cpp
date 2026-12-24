// Unit:      unsorted/tHTMLLine.cpp
// Functions: 0x0068eeb0 to 0x0068eef0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tHTMLLine.h"

// MATCH-ONLY: inline in this unit only, so that the call below expands it as the original's
// deleting destructor does; tRulerBreak's destructor calls it out of line.
inline tHTMLLine::~tHTMLLine()
{
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x0068eef0
tHTMLLine *tHTMLLine::fn_0068eef0( unsigned char flags )
{
	this->tHTMLLine::~tHTMLLine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
