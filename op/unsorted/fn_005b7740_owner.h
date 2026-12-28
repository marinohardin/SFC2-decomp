//	unsorted/fn_005b7740_owner.h
//
//	The function of this class is in unsorted/fn_005B7000.cpp.

#if !defined( fn_005b7740_owner_h )
#define fn_005b7740_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the bool at +0x2c.
class fn_005b7740_owner
{
public:
	bool fn_005b7740();

	char	pad00[0x18];
	tOptex	m_18;
	bool	m_2c;
};

#endif
