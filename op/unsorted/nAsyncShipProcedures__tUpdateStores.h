//	nAsyncShipProcedures__tUpdateStores.h
//
//	nAsyncShipProcedures::tUpdateStores, the ship server's procedure that buys stores.
//
#if !defined( nAsyncShipProcedures__tUpdateStores_h )
#define nAsyncShipProcedures__tUpdateStores_h

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/TransactionUpdateStoresRequest.h"

// Name from the exe's RTTI (.?AVtUpdateStores@nAsyncShipProcedures@@).
namespace nAsyncShipProcedures
{

class tUpdateStores : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tUpdateStores();

	// HYPOTHESIS: the callback for the database's answer; the class is taken from the request
	// at +0x4c and the response the function reads.
	void fn_00589f77( const nDataStore::tBuffer* pBuffer );
	// HYPOTHESIS: the callback for the ships of the request.
	void fn_00589d9c( const nDataStore::tBuffer* pBuffer );
	// HYPOTHESIS: 0x00589d9c calls it on itself when the database has none of the ships.
	void fn_0058a02f();

protected:
	// HYPOTHESIS: the member types are guesses from the destructor's shape.
	int32 field_44;
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tTransactionUpdateStoresRequest field_4c;
};

}

#endif
