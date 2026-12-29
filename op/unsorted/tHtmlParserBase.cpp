// Unit:      unsorted/tHtmlParserBase.cpp
// Functions: 0x0068f9c0 to 0x0068faf0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tHtmlParser.h"

// FUNCTION: STARFLEETOP 0x0068f9c0
tHtmlParser::tHtmlParser() : f_80( 0x1010a ), f_88( 0 )
{
	dc_ResetParser();
	f_d8 = 0;
}

// FUNCTION: STARFLEETOP 0x0068fae0
void tHtmlParserBase::fn_0068fae0( unsigned short *text )
{
	f_04 = (char *)text;
	f_08 = text;
}

// FUNCTION: STARFLEETOP 0x0068faf0
void* tHtmlParserBase::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tHtmlParserBase::~tHtmlParserBase();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
