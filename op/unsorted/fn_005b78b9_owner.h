//	unsorted/fn_005b78b9_owner.h
//
//	The function of this class is in unsorted/fn_005B7000.cpp.

#if !defined( fn_005b78b9_owner_h )
#define fn_005b78b9_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005b78b9_owner
{
public:
	int fn_005b78b9();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x18];
	int	m_44;
};

#endif
