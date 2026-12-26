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




class tCoopThread;

// FUNCTION: STARFLEETOP 0x0068e200
void tRulerBreak::vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width )
{
	field_08 = field_0c * width / 100;
	// MATCH-ONLY: the cast names the vector's folded members (0x00675000, 0x0068eda0) by the element
	// type the symbol table knows them under.
	( (std::vector<tCoopThread*> *)lines )->push_back( (tCoopThread *)this );
}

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
