//	nAsyncEconomyProcedures__tGetAuctionShips.h
//
//	Name from the exe's RTTI (.?AVtGetAuctionShips@nAsyncEconomyProcedures@@), vftable 0x007b3b48. The constructor is 0x005a67bd;
//	0x005a7f20 allocates 0x84 bytes for one.
//
#if !defined( nAsyncEconomyProcedures__tGetAuctionShips_h )
#define nAsyncEconomyProcedures__tGetAuctionShips_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"

namespace nAsyncEconomyProcedures { class tGetAuctionShips : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tGetAuctionShips( void* relay );
		virtual ~tGetAuctionShips();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 2 and 3.
		void fn_005a68dc( const nDataStore::tBuffer* buffer );
		void fn_005a69cb( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
		nStoredProcedureArguments::tGetAuctionShipsRequest field_48;
	};
}

typedef char nAsyncEconomyProcedures_tGetAuctionShips_size_is_0x84[ sizeof( nAsyncEconomyProcedures::tGetAuctionShips ) == 0x84 ? 1 : -1 ];

#endif
