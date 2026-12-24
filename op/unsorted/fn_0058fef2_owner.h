//	unsorted/fn_0058fef2_owner.h
//
//	The functions of this class are in unsorted/fn_0058FEF2.cpp.

#if !defined( fn_0058fef2_owner_h )
#define fn_0058fef2_owner_h

#include "Common/Thread/Optex.h"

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

#endif
