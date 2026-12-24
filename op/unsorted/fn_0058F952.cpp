// Unit:      unsorted/fn_0058F952.cpp
// Functions: 0x0058f952 to 0x0058fb4d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005c427c_Owner.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards the access below.
class fn_0058fb4d_owner
{
public:
	float fn_0058fb4d();

	char	pad00[0x4];
	tOptex	m_4;
	char	pad18[0x8];
	float	m_20;
};

// FUNCTION: STARFLEETOP 0x0058f952
void fn_005c427c_Owner::fn_0058f952()
{
	tOptex::tGuard guard( &m04 );

	FUN_005c427c();
	fn_0058f99e();
}

// FUNCTION: STARFLEETOP 0x0058fb4d
float fn_0058fb4d_owner::fn_0058fb4d()
{
	tOptex::tGuard guard( &m_4 );

	return m_20;
}
