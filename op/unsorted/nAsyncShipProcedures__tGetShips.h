//	nAsyncShipProcedures__tGetShips.h
//
//	Name from the exe's RTTI (.?AVtGetShips@nAsyncShipProcedures@@), vftable 0x007b31d8. The constructor is 0x0058784e;
//	0x0058ded7 allocates 0x6c bytes for one.
//
#if !defined( nAsyncShipProcedures__tGetShips_h )
#define nAsyncShipProcedures__tGetShips_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"

namespace nAsyncShipProcedures { class tGetShips : public nSwitch::tAsyncProcedure
	{
	public:
		tGetShips();
		virtual ~tGetShips();
		// HYPOTHESIS: the callbacks the constructor registers for messages 3 and 4.
		void fn_0058793a( const nDataStore::tBuffer* buffer );
		void fn_00587a13( const nDataStore::tBuffer* buffer );

	protected:
		nStoredProcedureArguments::tGetShipsRequest field_44;
	};
}

typedef char nAsyncShipProcedures_tGetShips_size_is_0x6c[ sizeof( nAsyncShipProcedures::tGetShips ) == 0x6c ? 1 : -1 ];

#endif
