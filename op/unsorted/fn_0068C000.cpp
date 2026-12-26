// Unit:      unsorted/fn_0068C000.cpp
// Functions: 0x0068c8e0 to 0x0068c9d0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisObject.h"	// tPoint
#include "unsorted/tTextSegment.h"
#include "unsorted/tTextLine.h"	// fn_0068bb30_State
#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#include "Tiger/tUniFont.h"

// FUNCTION: STARFLEETOP 0x0068c8e0
short tHTMLSegment::fn_0068c8e0( tPoint point, unsigned short base, short *offset )
{
	if ( point.x >= (unsigned short)*offset && point.x <= (unsigned short)*offset + field_32
		&& point.y >= base - field_36 && field_04 != 0 )
		return field_04;
	*offset += field_32;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0068c940
void tTextSegment::fn_0068c940( const fn_0068bb30_State *state )
{
	tString::iterator it;	// as in the original, nothing uses it
	tUniFont font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	font.mSetFontID( state->field_00 & 0xffffff );
	field_32 = font.mGetTextWidth( field_44.mWideStr() );
}
