// Unit:      unsorted/fn_005C2000.cpp
// Functions: 0x005c2394 to 0x005c23dc, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005c427c_Owner.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005c2394
void fn_005c427c_Owner::FUN_005c2394()
{
	tOptex::tGuard guard( &m04 );
	FUN_005c427c();
	FUN_005c23dc();
	guard.Leave();
}
