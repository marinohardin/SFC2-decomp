//	fn_0058ee60_owner.h: shared by unsorted/fn_0058E2B1.cpp, which claims its function, and
//	unsorted/nAsyncShipProcedures__tInitialize_00588205.cpp.

#if !defined( fn_0058ee60_owner_h )
#define fn_0058ee60_owner_h

#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_0058ee60_list.h"

class fn_0058cb98_elem;

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards a list at +0x14c whose pointers are handed to the argument, then emptied.
class fn_0058ee60_owner
{
public:
	void fn_0058ee60( std::vector< fn_0058cb98_elem * > * a1 );

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x14c - 0xcc];
	fn_0058ee60_list	m_14c;
};

#endif
