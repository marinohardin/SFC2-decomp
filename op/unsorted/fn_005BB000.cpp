// Unit:      unsorted/fn_005BB000.cpp
// Functions: 0x005bb183 to 0x005bbfda, 26 in op/UNITS.tsv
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

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005bbcab_owner
{
public:
	// HYPOTHESIS: 0x005bb7d9 is taken to be this class's: it locks the same optex at +0x18.
	int fn_005bb7d9( unsigned long mask );
	int *fn_005bbcab();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x7b4];
	int	m_7e0;
};

// FUNCTION: STARFLEETOP 0x005bb7d9
int fn_005bbcab_owner::fn_005bb7d9( unsigned long mask )
{
	m_18.Enter();

	// Counts the shifts it takes to move every set bit out of the mask.
	int count = 0;
	for( ; mask != 0; mask <<= 1 )
	{
		count++;
	}

	m_18.Leave();

	return count;
}

// FUNCTION: STARFLEETOP 0x005bbcab
int *fn_005bbcab_owner::fn_005bbcab()
{
	tOptex::tGuard guard( &m_18 );

	return &m_7e0;
}
