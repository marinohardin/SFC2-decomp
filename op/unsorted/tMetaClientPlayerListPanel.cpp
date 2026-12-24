// Unit:      unsorted/tMetaClientPlayerListPanel.cpp
// Functions: 0x006024be to 0x00602bc7, 14 in op/UNITS.tsv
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

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
extern tOptex g_00c3a138;
extern fn_0060810e_entry g_0087ae10;

// FUNCTION: STARFLEETOP 0x00602749
fn_0060810e_entry* fn_00602749()
{
	tOptex::tGuard guard( &g_00c3a138 );

	return &g_0087ae10;
}
