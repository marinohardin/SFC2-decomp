//	fn_0060a5d6_owner.h: the class of 0x0060a5d6, declared here for its callers.

#if !defined( fn_0060a5d6_owner_h )
#define fn_0060a5d6_owner_h

#include <vector>
#include "unsorted/tPlayerInfoPanel.h"

// HYPOTHESIS: the same owner as 0x0060a59e; the vector is searched for the player info panel.
class fn_0060a5d6_owner
{
public:
	tPlayerInfoPanel * dc_GetPlayerInfoPanel();

	char	pad00[0x1e0];
	std::vector< tMetaClientPanel * >	m_1e0;
};

#endif
