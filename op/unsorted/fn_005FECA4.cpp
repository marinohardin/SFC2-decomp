// Unit:      unsorted/fn_005FECA4.cpp
// Functions: 0x005feca4 to 0x005fef88, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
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
extern tOptex g_00c39d68;
extern fn_0060810e_entry g_0087a270;

// FUNCTION: STARFLEETOP 0x005feca4
fn_0060810e_entry* fn_005feca4()
{
	tOptex::tGuard guard( &g_00c39d68 );

	return &g_0087a270;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087a2c0;

// FUNCTION: STARFLEETOP 0x005fecbf
int fn_005fecbf()
{
	tOptex::tGuard guard( &g_00c39d68 );

	return g_0087a2c0;
}
