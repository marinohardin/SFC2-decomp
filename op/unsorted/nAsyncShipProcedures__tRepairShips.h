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
	// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
	tRepairShips( void* relay );
	virtual ~tRepairShips();
	// The callbacks the constructor registers for messages 6 to 9; the last sends the answer on to
	// whoever sent the request at +0x4c.
	void fn_00588772( const nDataStore::tBuffer* buffer );
	void fn_00588869( const nDataStore::tBuffer* buffer );
	void fn_00588a3a( const nDataStore::tBuffer* buffer );
	void fn_00588be3( const nDataStore::tBuffer* buffer );
	void fn_00588c8f();

protected:
	// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
	void* field_44;
	// The address tAddressMgr::fn_005d2d7e returns.
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tRepairShipsRequest field_4c;
};

}

#endif
