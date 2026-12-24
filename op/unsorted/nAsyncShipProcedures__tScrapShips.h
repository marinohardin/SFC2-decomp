//	nAsyncShipProcedures__tScrapShips.h
//
#if !defined( nAsyncShipProcedures__tScrapShips_h )
#define nAsyncShipProcedures__tScrapShips_h

#include "Switch/AsyncProcedure.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"

// HYPOTHESIS: the member at +0x44 is the relay the constructor (0x00588d2b) is given. The
// member at +0x48 is the scrap ships request (the constructor calls 0x0055771c on it), whose
// implicit destructor inlines to the call of ~tRequestWithResponse.
namespace nAsyncShipProcedures { class tScrapShips : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tScrapShips( void* relay );
		virtual ~tScrapShips();
		// HYPOTHESIS: the callback for the message the constructor registers, 9.
		void fn_00588e23( const nDataStore::tBuffer* buffer );

	protected:
		int32 field_44;
		nStoredProcedureArguments::tScrapShipsRequest field_48;
	};
}

#endif
