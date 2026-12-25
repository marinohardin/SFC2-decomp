//	fn_005a7e55_owner.h
//
//	The class of 0x005a7e55, 0x005a7eb9, 0x005a7f20 and 0x005a7f87 (unsorted/fn_005A7E55.cpp).
//	tEconomyRelayS::fn_slot4 (0x005a7d79) binds the four to its own this, so it is that relay under
//	a placeholder name.

#if !defined( fn_005a7e55_owner_h )
#define fn_005a7e55_owner_h

#include "Common/Thread/Optex.h"

namespace nAsyncEconomyProcedures { class tInitialize; }
namespace nAsyncEconomyProcedures { class tAsyncEconomyProcedure_tTurnBreak; }
namespace nAsyncEconomyProcedures { class tGetAuctionShips; }
namespace nAsyncEconomyProcedures { class tBidRequest; }

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under that lock; its name is not recovered.
class fn_005a7e55_owner {
public:
	void fn_005a7e55( nAsyncEconomyProcedures::tInitialize** out );
	void fn_005a7eb9( nAsyncEconomyProcedures::tAsyncEconomyProcedure_tTurnBreak** out );
	void fn_005a7f20( nAsyncEconomyProcedures::tGetAuctionShips** out );
	void fn_005a7f87( nAsyncEconomyProcedures::tBidRequest** out );
	unsigned char fn_005a7e55_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
