//	nStoredProcedureArguments__tRepairShipsRequest__tRepairShipsResponse.h
//
//	Name from the exe's RTTI. The constructor is 0x00559435.
//
#if !defined( nStoredProcedureArguments__tRepairShipsRequest__tRepairShipsResponse_h )
#define nStoredProcedureArguments__tRepairShipsRequest__tRepairShipsResponse_h

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments { class tRepairShipsRequest::tRepairShipsResponse : public nSwitch::tResponse
	{
	public:
		tRepairShipsResponse();
		// The destructor is the implicit one: 0x00588be3 calls the base's (0x00716270) directly.
	};

}

// 0x10, the room 0x00588be3 gives its local.
typedef char nStoredProcedureArguments_tRepairShipsResponse_size_is_0x10[ sizeof( nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse ) == 0x10 ? 1 : -1 ];

#endif
