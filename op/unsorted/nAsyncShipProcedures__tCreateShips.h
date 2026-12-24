//	unsorted/nAsyncShipProcedures__tCreateShips.h
//
//	nAsyncShipProcedures::tCreateShips, a procedure of the ship server. Its constructor
//	(0x00587318) is in Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_CreateShipsProcedure.cpp;
//	the ship relay builds it in unsorted/fn_0058DDA5.cpp.
//
//	Name from the exe's RTTI (.?AVtCreateShips@nAsyncShipProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b31ac replaces only the destructor (slot 0,
//	0x005873f7); the destructor is 0x00587413.

#if !defined( nAsyncShipProcedures__tCreateShips_h )
#define nAsyncShipProcedures__tCreateShips_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/tAddressMgr.h"

namespace nAsyncShipProcedures { class tCreateShips : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tCreateShips( void* relay );
		virtual ~tCreateShips();
		// HYPOTHESIS: the callbacks the constructor registers for messages 2 and 3.
		void fn_00587464( const nDataStore::tBuffer* buffer );
		void fn_00587690( const nDataStore::tBuffer* buffer );

	protected:
		// The name is from the constructor's validate( fShipRelayS ); its type is not known.
		void* fShipRelayS;
		// HYPOTHESIS: the member types follow the destructor, as in tUpdateStores.
		tSmartPtr<tObject_005d3679> field_48;
		nStoredProcedureArguments::tCreateShipsRequest field_4c;
	};
}

// 0x88 bytes: the ship relay's operator new (0x0058de70).
typedef char nAsyncShipProcedures_tCreateShips_size_is_0x88[ sizeof( nAsyncShipProcedures::tCreateShips ) == 0x88 ? 1 : -1 ];

#endif
