// Unit:      unsorted/tShipRelayS.cpp
// Functions: 0x0058da61 to 0x0058dbe6, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Name from the exe's RTTI (.?AVtShipRelayS@@).
// HYPOTHESIS: only the members 0x0058dbc3 touches are declared; the bases and virtuals are not
// recovered. The type of what lies at +0x160 is not known; int is a stand-in for it.
class tShipRelayS
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	int& fn_0058dbc3();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x160 - 0xb8 - sizeof(tOptex)];
	int		m_160;
};

// FUNCTION: STARFLEETOP 0x0058dbc3
int& tShipRelayS::fn_0058dbc3()
{
	tOptex::tGuard guard( &m_b8 );
	return m_160;
}
