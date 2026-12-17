// Unit:      unsorted/fn_00577000.cpp
// Functions: 0x00577111 to 0x00577111, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Database/FileDatabaseMgr.h"

// HYPOTHESIS: the library allocator's construct() instantiation for tDatabaseInfo.
// FUNCTION: STARFLEETOP 0x00577111
void fn_00577111(nDatabase::tFileDatabaseMgr::tDatabaseInfo* _P, const nDatabase::tFileDatabaseMgr::tDatabaseInfo& _V)
{
	new ((void*)_P) nDatabase::tFileDatabaseMgr::tDatabaseInfo(_V);
}

// The implicit destructor, emitted with the copy constructor above.
// FUNCTION: STARFLEETOP 0x00576372 ??1tDatabaseInfo@tFileDatabaseMgr@nDatabase@@UAE@XZ
