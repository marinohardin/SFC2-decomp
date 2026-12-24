//	unsorted/fn_005c6932_owner.h
//
//	The class whose methods build the clock's procedures. Its functions are in
//	unsorted/fn_005C68CE.cpp; tClockRelayS's slot 4 (0x005c675d) registers them.

#if !defined( fn_005c6932_owner_h )
#define fn_005c6932_owner_h

#include "Common/Thread/Optex.h"

// The objects the methods build; the classes are declared in unsorted/fn_005C68CE.cpp.
namespace nAsyncTimeProcedures { class tAsyncTimeProcedure_tInitialize; }
namespace nAsyncTimeProcedures { class tTurnBreak; }
namespace nAsyncTimeProcedures { class tAsyncTimeProcedure_tCauseTurnBreak; }
namespace nAsyncTimeProcedures { class tAsyncTimeProcedure_tRegisterForTurnBreak; }
namespace nAsyncTimeProcedures { class tAsyncTimeProcedure_tToggleTime; }
namespace nAsyncTimeProcedures { class tAsyncTimeProcedure_tRSVP; }

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under that lock; its name is not recovered.
class fn_005c6932_owner {
public:
	void fn_005c68ce( nAsyncTimeProcedures::tAsyncTimeProcedure_tInitialize** out );
	void fn_005c6996( nAsyncTimeProcedures::tTurnBreak** out );
	void fn_005c6932( nAsyncTimeProcedures::tAsyncTimeProcedure_tCauseTurnBreak** out );
	void fn_005c69fa( nAsyncTimeProcedures::tAsyncTimeProcedure_tRegisterForTurnBreak** out );
	void fn_005c6a5e( nAsyncTimeProcedures::tAsyncTimeProcedure_tToggleTime** out );
	void fn_005c6ac2( nAsyncTimeProcedures::tAsyncTimeProcedure_tRSVP** out );
	unsigned char fn_005c6932_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
