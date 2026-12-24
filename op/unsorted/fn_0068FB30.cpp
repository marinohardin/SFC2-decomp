// Unit:      unsorted/fn_0068FB30.cpp
// Functions: 0x0068fb30 to 0x0068fda0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tHtmlParser.h"

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x0068fb30 ??1tHtmlParser@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_0068fb30( tHtmlParser *p )
{
	p->tHtmlParser::~tHtmlParser();
}
