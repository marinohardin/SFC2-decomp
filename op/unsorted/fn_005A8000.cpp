// Unit:      unsorted/fn_005A8000.cpp
// Functions: 0x005a8000 to 0x005a8285, 8 in op/UNITS.tsv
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

// FUNCTION: STARFLEETOP 0x005a8004
int32 tEconomyRelayS::fn_005a8004()
{
	tOptex::tGuard guard( &field_b8 );

	return field_d0;
}

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_005a8027_owner
{
public:
	int fn_005a8027();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x8];
	int	m_d4;
};

// FUNCTION: STARFLEETOP 0x005a8027
int fn_005a8027_owner::fn_005a8027()
{
	tOptex::tGuard guard( &m_b8 );

	return m_d4;
}
