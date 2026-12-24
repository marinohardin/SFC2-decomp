//	unsorted/fn_005b776b_owner.h
//
//	The function of this class is in unsorted/fn_005B7000.cpp.

#if !defined( fn_005b776b_owner_h )
#define fn_005b776b_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005b776b_owner
{
public:
	int *fn_005b776b();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0xa4];
	int	m_d0;
};

#endif
