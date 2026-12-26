// Unit:      unsorted/fn_0068C000.cpp
// Functions: 0x0068c8e0 to 0x0068c9d0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisObject.h"	// tPoint
#include "unsorted/tHTMLSegment.h"

// FUNCTION: STARFLEETOP 0x0068c8e0
short tHTMLSegment::fn_0068c8e0( tPoint point, unsigned short base, short *offset )
{
	if ( point.x >= (unsigned short)*offset && point.x <= (unsigned short)*offset + field_32
		&& point.y >= base - field_36 && field_04 != 0 )
		return field_04;
	*offset += field_32;
	return 0;
}
