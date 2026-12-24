//	nAsyncShipProcedures__tRepairShips.h
//
#if !defined( nAsyncShipProcedures__tRepairShips_h )
#define nAsyncShipProcedures__tRepairShips_h

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"

// Name from the exe's RTTI.
namespace nAsyncShipProcedures { class tRepairShips : public nSwitch::tAsyncProcedure
{

public:
	virtual ~tRepairShips();

	// HYPOTHESIS: the callback for the answer: sends it on to whoever sent the request at +0x4c.
	void fn_00588be3( const nDataStore::tBuffer* pBuffer );

protected:
	// HYPOTHESIS: the member types follow the destructor, as in tUpdateStores.
	int32 field_44;
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tRepairShipsRequest field_4c;
};

}

#endif
