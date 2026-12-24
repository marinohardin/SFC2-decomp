#if !defined( fn_0058eab0_owner_h )
#define fn_0058eab0_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_0058eab0_owner
{
public:
	int fn_0058eab0();
	void fn_0058ea89( int value );

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x4c];
	int	m_118;
};

#endif
