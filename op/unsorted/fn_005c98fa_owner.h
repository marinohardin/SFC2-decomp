//	fn_005c98fa_owner.h: shared by unsorted/fn_005C9000.cpp and unsorted/fn_005CA000.cpp.

#if !defined( fn_005c98fa_owner_h )
#define fn_005c98fa_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; see the member's definition in unsorted/fn_005C9000.cpp.
class fn_005c98fa_owner
{
public:
	int *fn_005c98fa();

	char	pad00[0x14c];
	tOptex	m_14c;
	int	m_160;
};

#endif
