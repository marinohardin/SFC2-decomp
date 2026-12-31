// Unit:      unsorted/fn_0070E000.cpp
// Functions: 0x0070e110 to 0x0070e230, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_005b6086_istream.h"

// MATCH-ONLY: taking the address makes this unit emit the library's get (0x0070e110), which stands
// in the header above.
typedef std::istream::int_type ( std::istream::*fn_0070e110_member )();

fn_0070e110_member fn_emit_0070e110()
{
	return &std::istream::get;
}
