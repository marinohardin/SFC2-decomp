//	unsorted/fn_005a2b4a_owner.h
//
//	The function of this class is in unsorted/fn_005A2B23.cpp.

#if !defined( fn_005a2b4a_owner_h )
#define fn_005a2b4a_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_005a2b4a_owner
{
public:
	int *fn_005a2b4a();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0xc];
	int	m_d8;
};

#endif
