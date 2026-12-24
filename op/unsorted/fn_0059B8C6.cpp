// Unit:      unsorted/fn_0059B8C6.cpp
// Functions: 0x0059b8c6 to 0x0059b90e, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005c427c_Owner.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x0059b8c6
void fn_005c427c_Owner::fn_0059b8c6()
{
	tOptex::tGuard guard( &m04 );

	FUN_005c427c();
	fn_0059b90e();
	guard.Leave();
}
