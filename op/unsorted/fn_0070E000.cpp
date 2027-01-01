// Unit:      unsorted/fn_0070E000.cpp
// Functions: 0x0070e110 to 0x0070e230, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00404b5e_ctype.h"	// MATCH-ONLY: use_facet of ctype<char> is called, never emitted here
#include "unsorted/fn_005b6086_istream.h"

// MATCH-ONLY: taking the address makes this unit emit the library's get (0x0070e110), which stands
// in the header above.
typedef std::istream::int_type ( std::istream::*fn_0070e110_member )();

fn_0070e110_member fn_emit_0070e110()
{
	return &std::istream::get;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070e230
void fn_0070e230()
{
	atexit(fn_004bd431);
}
