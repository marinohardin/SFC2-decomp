// Unit:      unsorted/fn_005A4EAC.cpp
// Functions: 0x005a4eac to 0x005a4eac, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tIdiom.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The news text of a promotion in English (index 0) and German (index 1); the original gives both
// the English one. No class is known for it; nothing in the body reads ecx, so __stdcall stands in.
// HYPOTHESIS: one difference remains. The original expands the stream's `vbase destructor'
// (~basic_stringstream, then ~basic_ios) where VC6 calls it here (0x00401fd2).
// FUNCTION: STARFLEETOP 0x005a4eac
tIdiom __stdcall fn_005a4eac( std::string name, std::string rank, long prestige )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( fn_00404e8a( stream, name ) << " has been promoted to ", rank ) << " and has earned " << prestige << " bonus prestige points.";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( fn_00404e8a( stream, name ) << " has been promoted to ", rank ) << " and has earned " << prestige << " bonus prestige points.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}
