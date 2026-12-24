//	unsorted/fn_00598e8d_owner.h
//
//	The function of this class is in unsorted/fn_00598E77.cpp.

#if !defined( fn_00598e8d_owner_h )
#define fn_00598e8d_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x08 guards the access below.
class fn_00598e8d_owner
{
public:
	int *fn_00598e8d();
	// HYPOTHESIS: the argument is popped and never read; its type is not known.
	void fn_00598eaa( void* unused );

	char	pad00[0x8];
	tOptex	m_8;
	int	m_1c;
};

#endif
