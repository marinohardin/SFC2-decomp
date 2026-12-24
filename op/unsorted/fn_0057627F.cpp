// Unit:      unsorted/fn_0057627F.cpp
// Functions: 0x0057627f to 0x00576372, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/FileDatabaseMgr.h"

// MATCH-ONLY: never called; a throw by value makes VC6 emit tDatabaseInfo's implicit
// destructor (0x00576372) out of line.
void fn_00576372_use( const nDatabase::tFileDatabaseMgr::tDatabaseInfo& info )
{
	throw info;
}

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00576372 ??1tDatabaseInfo@tFileDatabaseMgr@nDatabase@@UAE@XZ
