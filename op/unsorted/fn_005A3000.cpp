// Unit:      unsorted/fn_005A3000.cpp
// Functions: 0x005a3003 to 0x005a325d, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_005a325d_owner
{
public:
	int *fn_005a325d();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x8];
	int	m_d4;
};

// FUNCTION: STARFLEETOP 0x005a325d
int *fn_005a325d_owner::fn_005a325d()
{
	tOptex::tGuard guard( &m_b8 );

	return &m_d4;
}
