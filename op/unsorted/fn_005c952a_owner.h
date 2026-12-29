//	fn_005c952a_owner.h: shared by unsorted/nAsyncChatProcedures__tInitialize_005C8431.cpp and unsorted/fn_005C9000.cpp.

#if !defined( fn_005c952a_owner_h )
#define fn_005c952a_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; a tOptex at +0x14c guards the address of the sub-object it returns.
class fn_005c952a_owner
{
public:
	char * fn_005c952a();

	char	pad00[0x8];
	char	m_8;
	char	pad9[0x14c - 0x9];
	tOptex	m_14c;
};

#endif
