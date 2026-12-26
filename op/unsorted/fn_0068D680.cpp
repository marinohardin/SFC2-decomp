// Unit:      unsorted/fn_0068D680.cpp
// Functions: 0x0068d680 to 0x0068db60, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDrawHTML.h"

// FUNCTION: STARFLEETOP 0x0068d680
tDrawHTML::tDrawHTML() : field_98( 0, 0 )
{
	field_2c = 0;
	field_14.mSet( 0, 0, 250, 100 );
	// HYPOTHESIS: the low byte is the font's size.
	field_8c.field_00 &= ~0xff;
	field_8c.field_00 |= 9;
	field_a4 = 0x80000000;
	field_9c = 0x800000ff;
	field_a8 = 0;
}
