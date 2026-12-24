// Unit:      unsorted/fn_0058793A.cpp
// Functions: 0x0058793a to 0x00587a13, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tGetShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"

// FUNCTION: STARFLEETOP 0x00587a13
void nAsyncShipProcedures::tGetShips::fn_00587a13( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = &field_44;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
