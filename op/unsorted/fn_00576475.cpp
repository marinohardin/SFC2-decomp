// Unit:      unsorted/fn_00576475.cpp
// Functions: 0x00576475 to 0x00576475, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "unsorted/tSFCFileDatabaseMgr.h"

// HYPOTHESIS: the std::auto_ptr at 0x00c38748 that owns the manager.
extern std::auto_ptr<tSFCFileDatabaseMgr> g_00c38748;

// FUNCTION: STARFLEETOP 0x00576475
tSFCFileDatabaseMgr *fn_00576475()
{
	if ( g_00c38748.get() == 0 )
		g_00c38748 = std::auto_ptr<tSFCFileDatabaseMgr>( new tSFCFileDatabaseMgr );
	return g_00c38748.get();
}
