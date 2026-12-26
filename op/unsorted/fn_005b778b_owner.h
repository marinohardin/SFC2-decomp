//	unsorted/fn_005b778b_owner.h
//
//	The function of this class is in unsorted/fn_005B7000.cpp.

#if !defined( fn_005b778b_owner_h )
#define fn_005b778b_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005b778b_owner
{
public:
	void fn_005b778b();

	char	pad00[0x18];
	tOptex	m_18;
};

#endif
