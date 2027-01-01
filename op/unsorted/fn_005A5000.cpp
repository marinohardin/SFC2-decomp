// Unit:      unsorted/fn_005A5000.cpp
// Functions: 0x005a506d to 0x005a5292, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/fn_005a506d_owner.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

extern "C" int atexit(void (*func)(void));

// The news text in English (index 0) and German (index 1); the original gives both the English one.
// FUNCTION: STARFLEETOP 0x005a506d
tIdiom fn_005a506d_owner::fn_005a506d( std::string name, tHexPoint location )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream, name ) << " has been placed a base at sector (" << location.fn_0055f269() << "," << location.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream, name ) << " has been placed a base at sector (" << location.fn_0055f269() << "," << location.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005a527a
void fn_005a527a()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005a5286
void fn_005a5286()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005a5292
void fn_005a5292()
{
	atexit(fn_004bd431);
}
