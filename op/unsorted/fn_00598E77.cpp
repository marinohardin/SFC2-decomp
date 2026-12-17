// Unit:      unsorted/fn_00598E77.cpp
// Functions: 0x00598e77 to 0x00598f0a, 5 in op/UNITS.tsv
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

// HYPOTHESIS: the owner is unknown; the optex at +0x08 guards the access below.
class fn_00598e8d_owner
{
public:
	int *fn_00598e8d();

	char	pad00[0x8];
	tOptex	m_8;
	int	m_1c;
};

// FUNCTION: STARFLEETOP 0x00598e8d
int *fn_00598e8d_owner::fn_00598e8d()
{
	tOptex::tGuard guard( &m_8 );

	return &m_1c;
}
