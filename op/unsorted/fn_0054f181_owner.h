//	fn_0054f181_owner.h: shared by unsorted/fn_0054F000.cpp, which claims its function, and
//	unsorted/nAsyncShipProcedures__tInitialize_00588205.cpp.

#if !defined( fn_0054f181_owner_h )
#define fn_0054f181_owner_h

#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it holds a tCurrentTime at +0x10 and returns it by value.
class fn_0054f181_owner
{
public:
	tCurrentTime fn_0054f181() const;

	char	pad00[0x10];
	tCurrentTime	m_10;
};

#endif
