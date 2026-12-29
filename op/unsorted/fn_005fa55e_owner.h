//	fn_005fa55e_owner.h: the owner of 0x005fa55e, shared by unsorted/fn_005FA000.cpp and
//	unsorted/nAsyncChatPanelProcedures__tInitialize_005F7113.cpp.

#if !defined( fn_005fa55e_owner_h )
#define fn_005fa55e_owner_h 1

#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_0055d86e_elem.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x16c guards the vector at +0x58.
class fn_005fa55e_owner
{
public:
	void fn_005fa55e( const std::vector< fn_0055d86e_elem >& value );

	char	pad00[0x58];
	std::vector< fn_0055d86e_elem >	m_58;
	char	pad68[0x104];
	tOptex	m_16c;
};

#endif
