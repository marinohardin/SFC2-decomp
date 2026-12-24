//	nAsyncShipProcedures__tAssignShip.h
//
//	Name from the exe's RTTI (.?AVtAssignShip@nAsyncShipProcedures@@), vftable 0x007b3170.
//
#if !defined( nAsyncShipProcedures__tAssignShip_h )
#define nAsyncShipProcedures__tAssignShip_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignShip.h"

// HYPOTHESIS: the request at +0x44 and the relay at +0x84 come from the constructor (0x00586842),
// the size from 0x0058e0cf, which allocates 0x88 bytes for one.
namespace nAsyncShipProcedures { class tAssignShip : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tAssignShip( void* relay );
		virtual ~tAssignShip();
		// The callbacks for the messages the constructor registers, 8 to 12.
		void fn_005869aa( const nDataStore::tBuffer* buffer );
		void fn_00586ab4( const nDataStore::tBuffer* buffer );
		void fn_00586b66( const nDataStore::tBuffer* buffer );
		void fn_00586d0d( const nDataStore::tBuffer* buffer );
		void fn_00586eae( const nDataStore::tBuffer* buffer );

	protected:
		nStoredProcedureArguments::tRequestAssignShip field_44;
		// HYPOTHESIS: not set by the constructor; they may be the request's own.
		char field_6c[0x18];
		int32 field_84;
	};
}

typedef char nAsyncShipProcedures_tAssignShip_size_is_0x88[ sizeof( nAsyncShipProcedures::tAssignShip ) == 0x88 ? 1 : -1 ];

#endif
