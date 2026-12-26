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

// HYPOTHESIS: unclaimed callee; the parameter and return widths are those its caller uses.
unsigned char fn_0068f980( unsigned short c );

// FUNCTION: STARFLEETOP 0x0068fbf0
void tHtmlParser::fn_0068fbf0()
{
	f_40 = 0;
	f_38 = 0;
	f_10 = "";
	f_0c = 0;
	f_6c = 0;
	f_92 = 0;
	f_c4 = 0;
	f_c6 = 0;
	f_c8 = 0;
	f_3c = 1;
	f_cc = 0;
	f_d0 = 0;
	f_d4 = 0;
}

// FUNCTION: STARFLEETOP 0x0068fc80
void tHtmlParser::fn_0068fc80( unsigned char c )
{
	c = fn_0068f980( c );
	((fn_0068fc50_Bits *)&f_80)->f_b0 = c;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x0068fcc0
void tHtmlParser::fn_0068fcc0( int value )
{
	f_84 = value;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x0068fce0
void tHtmlParser::fn_0068fce0()
{
	f_c4 = 0;
	f_c6 = 0;
	f_c8 = 0;
	f_92 = 0;
}
