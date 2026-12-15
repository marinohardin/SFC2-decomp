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

namespace nAsyncShipProcedures { class tCreateShips : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tCreateShips( void* relay );
		virtual ~tCreateShips();

		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		unsigned char field_44[ 0x88 - sizeof( nSwitch::tAsyncProcedure ) ];
	};
}

// 0x88 bytes: the ship relay's operator new (0x0058de70).
typedef char nAsyncShipProcedures_tCreateShips_size_is_0x88[ sizeof( nAsyncShipProcedures::tCreateShips ) == 0x88 ? 1 : -1 ];

#endif
