// Unit:      unsorted/fn_005AE5EC.cpp
// Functions: 0x005ae5ec to 0x005aeb4d, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005aeb4d_element.h"

// FUNCTION: STARFLEETOP 0x005aeb4d
fn_005aeb4d_element::fn_005aeb4d_element( const fn_005aeb4d_element& other )
	: field_00( other.field_00 ), field_04( other.field_04 )
{
	field_18[0] = other.field_18[0];
	field_18[1] = other.field_18[1];
}
