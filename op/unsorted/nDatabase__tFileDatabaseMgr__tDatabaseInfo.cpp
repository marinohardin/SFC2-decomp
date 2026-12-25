// Unit:      unsorted/nDatabase__tFileDatabaseMgr__tDatabaseInfo.cpp
// Functions: 0x0057713e to 0x005771c7, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/FileDatabaseMgr.h"

// MATCH-ONLY: never called; a throw by value makes VC6 emit tDatabaseInfo's implicit copy
// constructor (0x0057713e) out of line.
void fn_0057713e_use( const nDatabase::tFileDatabaseMgr::tDatabaseInfo& info )
{
	throw info;
}

// The copy constructor is implicit and has no source line of its own.
// FUNCTION: STARFLEETOP 0x0057713e ??0tDatabaseInfo@tFileDatabaseMgr@nDatabase@@QAE@ABV012@@Z

// FUNCTION: STARFLEETOP 0x005771c7 ??_GtDatabaseInfo@tFileDatabaseMgr@nDatabase@@UAEPAXI@Z
