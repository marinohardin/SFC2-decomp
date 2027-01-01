// Unit:      unsorted/fn_005A4EAC.cpp
// Functions: 0x005a4eac to 0x005a4eac, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/fn_005a506d_owner.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a4ea0 _$E17
fn_004bd431_Object g_005a4ea0_object;

// MATCH-ONLY: leaves no code. Its calls below, after the block and never reached (as in
// unsorted/fn_00636000.cpp), change the shares of VC6's inline budget, so that the stream's `vbase destructor' (0x00401fd2) is expanded, as in the original;
// what changed that budget there is not recovered.
inline int fn_005a4eac_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// The news text of a promotion in English (index 0) and German (index 1); the original gives both
// the English one. Its caller 0x0059cf14 passes the object 0x005a325d returns, so it is a member.
// FUNCTION: STARFLEETOP 0x005a4eac
tIdiom fn_005a506d_owner::fn_005a4eac( std::string name, std::string rank, long prestige )
{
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
	fn_005a4eac_budget( (const int*)this );
	fn_005a4eac_budget( (const int*)this );
	fn_005a4eac_budget( (const int*)this );
	fn_005a4eac_budget( (const int*)this );
}
