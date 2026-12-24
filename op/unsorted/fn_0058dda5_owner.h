#ifndef fn_0058dda5_owner_h
#define fn_0058dda5_owner_h

#include "Common/Thread/Optex.h"

// The procedures the methods build; the classes are declared in the headers and the unit
// unsorted/fn_0058DDA5.cpp uses.
namespace nAsyncShipProcedures { class tTurnBreak; }
namespace nAsyncShipProcedures { class tAsyncShipProcedure_tInitialize; }
namespace nAsyncShipProcedures { class tCreateShips; }
namespace nAsyncShipProcedures { class tAsyncShipProcedure_tGetShips; }
namespace nAsyncShipProcedures { class tAsyncShipProcedure_tTradeInShip; }
namespace nAsyncShipProcedures { class tGetSupplyDockInfo; }

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under that lock; its name is not recovered.
class fn_0058dda5_owner {
public:
	void fn_0058dda5( nAsyncShipProcedures::tTurnBreak** out );
	void fn_0058de0c( nAsyncShipProcedures::tAsyncShipProcedure_tInitialize** out );
	void fn_0058de70( nAsyncShipProcedures::tCreateShips** out );
	void fn_0058ded7( nAsyncShipProcedures::tAsyncShipProcedure_tGetShips** out );
	void fn_0058df36( nAsyncShipProcedures::tAsyncShipProcedure_tTradeInShip** out );
	void fn_0058df9d( nAsyncShipProcedures::tGetSupplyDockInfo** out );
	unsigned char fn_0058dda5_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
