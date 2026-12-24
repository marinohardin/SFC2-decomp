#ifndef fn_0058dda5_owner_h
#define fn_0058dda5_owner_h

#include "Common/Thread/Optex.h"

// The procedures the methods build; the classes are declared in the headers the unit
// unsorted/fn_0058DDA5.cpp includes.
namespace nAsyncShipProcedures { class tTurnBreak; }
namespace nAsyncShipProcedures { class tInitialize; }
namespace nAsyncShipProcedures { class tCreateShips; }
namespace nAsyncShipProcedures { class tGetShips; }
namespace nAsyncShipProcedures { class tTradeInShip; }
namespace nAsyncShipProcedures { class tGetSupplyDockInfo; }

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under that lock; its name is not recovered.
class fn_0058dda5_owner {
public:
	void fn_0058dda5( nAsyncShipProcedures::tTurnBreak** out );
	void fn_0058de0c( nAsyncShipProcedures::tInitialize** out );
	void fn_0058de70( nAsyncShipProcedures::tCreateShips** out );
	void fn_0058ded7( nAsyncShipProcedures::tGetShips** out );
	void fn_0058df36( nAsyncShipProcedures::tTradeInShip** out );
	void fn_0058df9d( nAsyncShipProcedures::tGetSupplyDockInfo** out );
	unsigned char fn_0058dda5_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
