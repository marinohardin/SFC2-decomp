#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/TransactionUpdateStoresRequest.h"

// Name from the exe's RTTI (.?AVtUpdateStores@nAsyncShipProcedures@@).
namespace nAsyncShipProcedures
{

class tUpdateStores : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tUpdateStores();

protected:
	// HYPOTHESIS: the member types are guesses from the destructor's shape.
	int32 field_44;
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tTransactionUpdateStoresRequest field_4c;
};

}

using namespace nAsyncShipProcedures;

// MATCH-ONLY: the body is empty on purpose. The destructor's 81 bytes are the compiler's own
// member and base destruction (the request at +0x4c, the smart pointer at +0x48, then the base),
// and both addresses build exact from it.
// FUNCTION: STARFLEETOP 0x00589a27
// FUNCTION: STARFLEETOP 0x00589a43
tUpdateStores::~tUpdateStores()
{
	// MATCH-ONLY: nothing to write; the compiler's member and base destruction is the whole body.
}
