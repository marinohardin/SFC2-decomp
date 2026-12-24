// Unit:      unsorted/tHtmlParser.cpp
// Functions: 0x0068fb10 to 0x0068fb10, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tHtmlParser.h"

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068fb10
void *tHtmlParser::scalar_deleting_destructor( unsigned char flags )
{
	this->tHtmlParser::~tHtmlParser();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
