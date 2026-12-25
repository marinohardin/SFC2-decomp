//	fn_005a325d_owner.h
//
//	The function of this class is in unsorted/fn_005A3000.cpp.
//
#if !defined( fn_005a325d_owner_h )
#define fn_005a325d_owner_h

#include "Common/Thread/Optex.h"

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

#endif
