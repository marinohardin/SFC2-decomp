//	fn_0058d541_owner.h: shared by unsorted/fn_0058D000.cpp, which claims its functions, and
//	unsorted/nAsyncShipProcedures__tTurnBreak_005896A0.cpp, which calls them.

#if !defined( fn_0058d541_owner_h )
#define fn_0058d541_owner_h

#include <string>

#include "unsorted/tIdiom.h"

// HYPOTHESIS: the class is unknown; the callers pass the object 0x0058eeca returns in ecx, and the
// bodies do not use it.
class fn_0058d541_owner
{
public:
	tIdiom fn_0058d541( std::string name );
	tIdiom fn_0058d68d( std::string name );
};

#endif
