// Unit:      unsorted/tParagraphBreak.cpp
// Functions: 0x0068dd10 to 0x0068dd20, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisObject.h"	// tPoint
#include "unsorted/tParagraphBreak.h"

class tCoopThread;

// FUNCTION: STARFLEETOP 0x0068dd10
void tParagraphBreak::vfunction5( tSurface *surface, tPoint *point, const tRect *area, bool whole )
{
	point->y += field_06;
}

// FUNCTION: STARFLEETOP 0x0068dd20
void tParagraphBreak::vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width )
{
	// MATCH-ONLY: the casts name the vector's folded members (0x00675000, 0x0068eda0) by the element
	// type the symbol table knows them under.
	( (std::vector<tCoopThread*> *)lines )->push_back( (tCoopThread *)this );
}
