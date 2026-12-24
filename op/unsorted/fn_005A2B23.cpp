// Unit:      unsorted/fn_005A2B23.cpp
// Functions: 0x005a2b23 to 0x005a2b6d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005a2b23
void tEconomyRelayS::fn_005a2b23( int32 param_1 )
{
	tOptex::tGuard guard( &field_b8 );
	field_d0 = param_1;
}

#include "unsorted/fn_005a2b4a_owner.h"
// The class is in the header above; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x005a2b4a
int *fn_005a2b4a_owner::fn_005a2b4a()
{
	tOptex::tGuard guard( &m_b8 );

	return &m_d8;
}
