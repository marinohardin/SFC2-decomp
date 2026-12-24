// Unit:      unsorted/fn_00589D9C.cpp
// Functions: 0x00589d9c to 0x00589f77, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tUpdateStores.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0048333e).
template<> std::vector<tShip>::~vector();

namespace nAsyncShipProcedures
{

// HYPOTHESIS: reads the database's response and passes it on to the address the request gives.
// FUNCTION: STARFLEETOP 0x00589f77
void tUpdateStores::fn_00589f77( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse response;
	input >> response;

	fn_00719050();
	field_1c->fn_00714020( field_4c.vfunction8().Get(), field_4c.vfunction9(), &response );
}

}
