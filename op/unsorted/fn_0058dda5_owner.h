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
	void dc_CreateTurnBreakProcedure( nAsyncShipProcedures::tTurnBreak** procedure );
	void dc_CreateInitializeProcedure( nAsyncShipProcedures::tInitialize** procedure );
	void dc_CreateCreateShipsProcedure( nAsyncShipProcedures::tCreateShips** procedure );
	void dc_CreateGetShipsProcedure( nAsyncShipProcedures::tGetShips** procedure );
	void dc_CreateTradeInShipProcedure( nAsyncShipProcedures::tTradeInShip** procedure );
	void dc_CreateGetSupplyDockInfoProcedure( nAsyncShipProcedures::tGetSupplyDockInfo** procedure );
	unsigned char fn_0058dda5_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
