// Unit:      unsorted/fn_00691000.cpp
// Functions: 0x006916f0 to 0x00691fd0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tHtmlParser.h"

// FUNCTION: STARFLEETOP 0x00691f80
void tHtmlParser::fn_00691f80( unsigned short c )
{
	if ( !f_38 )
		return;
	if ( c == '\r' || c == '\n' )
		c = ' ';
	if ( c > 0x1f && ( c != ' ' || f_92 != ' ' ) )
	{
		f_40->fn_0068e910( c );
		f_92 = c;
	}
}
