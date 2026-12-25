// Unit:      unsorted/tRulerBreak.cpp
// Functions: 0x0068e200 to 0x0068e3d0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: tRulerBreak derives from tHTMLLine and adds nothing its destructor has to release.
// The class is in unsorted/tHTMLLine.h; empty lines keep the line numbers.
#include "unsorted/tHTMLLine.h"




// The class is in unsorted/tRulerBreak.h; empty lines keep the line numbers.
#include "unsorted/tRulerBreak.h"




// MATCH-ONLY: spells out the compiler-generated deleting destructor, which calls the tHTMLLine
// destructor directly.
// FUNCTION: STARFLEETOP 0x0068e3d0
tRulerBreak *tRulerBreak::fn_0068e3d0( unsigned char flags )
{
	this->tHTMLLine::~tHTMLLine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
