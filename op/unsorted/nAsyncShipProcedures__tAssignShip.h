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
		// Asks for the ship to be created; the callbacks for messages 8 and 9 end in it.
		void fn_00587100();

	protected:
		nStoredProcedureArguments::tRequestAssignShip field_44;
		// HYPOTHESIS: neither is set by the constructor. The callback for message 8 (0x005869aa)
		// sets the value at +0x80; when it is 1, 0x00587100 multiplies two values of the request
		// by the factor at +0x7c, which the callback for message 9 (0x00586ab4) sets.
		float field_7c;
		int32 field_80;
		int32 field_84;
	};
}

typedef char nAsyncShipProcedures_tAssignShip_size_is_0x88[ sizeof( nAsyncShipProcedures::tAssignShip ) == 0x88 ? 1 : -1 ];

#endif
