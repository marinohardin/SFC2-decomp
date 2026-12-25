//	unsorted/fn_0058fb4d_owner.h
//
//	The function of this class is in unsorted/fn_0058F952.cpp.

#if !defined( fn_0058fb4d_owner_h )
#define fn_0058fb4d_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards the access below.
class fn_0058fb4d_owner
{
public:
	float fn_0058fb4d();

	char	pad00[0x4];
	tOptex	m_4;
	char	pad18[0x8];
	float	m_20;
};

#endif
