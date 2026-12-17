// Unit:      unsorted/tMetaClientSupplyDockPanel.cpp
// Functions: 0x005f4f4f to 0x005f5848, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}


struct fn_0060810e_entry;

// HYPOTHESIS: the global optex of unsorted/fn_005F49D4.cpp guards the table below and its byte
// size; the original's names are not known.
extern tOptex g_00c39900;
extern fn_0060810e_entry g_00878978;
extern int g_00878b10;

// FUNCTION: STARFLEETOP 0x005f52fb
fn_0060810e_entry* fn_005f52fb()
{
	tOptex::tGuard guard( &g_00c39900 );

	return &g_00878978;
}

// FUNCTION: STARFLEETOP 0x005f5316
int fn_005f5316()
{
	tOptex::tGuard guard( &g_00c39900 );

	return g_00878b10;
}
