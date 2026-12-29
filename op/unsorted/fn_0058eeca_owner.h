//	fn_0058eeca_owner.h: shared by unsorted/fn_0058E2B1.cpp, which claims its function, and
//	unsorted/nAsyncShipProcedures__tTurnBreak_005896A0.cpp.

#if !defined( fn_0058eeca_owner_h )
#define fn_0058eeca_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_0058eeca_owner
{
public:
	int *fn_0058eeca();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x90];
	int	m_15c;
};

#endif
