// Unit:      unsorted/fn_00564870.cpp
// Functions: 0x00564870 to 0x00564909, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"

// MATCH-ONLY: never called; a throw by value makes VC6 emit tID's implicit copy constructor
// (0x00564909) out of line, with its base's constructor expanded in it.
void fn_00564909_use( const nDatabase::tID& source )
{
	throw source;
}

// The implicit copy constructor.
// FUNCTION: STARFLEETOP 0x00564909 ??0tID@nDatabase@@QAE@ABV01@@Z
