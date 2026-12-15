// Unit:      unsorted/fn_0058FEF2.cpp
// Functions: 0x0058fef2 to 0x0058ff0f, 2 in op/UNITS.tsv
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

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards two values read at +0x18 and +0x1c.
class fn_0058fef2_owner
{
public:
	int fn_0058fef2();
	int fn_0058ff0f();

	char	pad00[0x04];
	tOptex	m_04;
	int	m_18;
	int	m_1c;
};

// FUNCTION: STARFLEETOP 0x0058fef2
int fn_0058fef2_owner::fn_0058fef2()
{
	tOptex::tGuard guard( &m_04 );

	return m_18;
}

// FUNCTION: STARFLEETOP 0x0058ff0f
int fn_0058fef2_owner::fn_0058ff0f()
{
	tOptex::tGuard guard( &m_04 );

	return m_1c;
}
