// Unit:      unsorted/fn_00588A3A.cpp
// Functions: 0x00588a3a to 0x00588c8f, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tRepairShips.h"
#include "unsorted/nStoredProcedureArguments__tRepairShipsRequest__tRepairShipsResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00588be3
void nAsyncShipProcedures::tRepairShips::fn_00588be3( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_4c;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}

// HYPOTHESIS: a member of this class by the request at +0x4c, to whose sender it sends an empty
// response; what calls it is not known.
// FUNCTION: STARFLEETOP 0x00588c8f
void nAsyncShipProcedures::tRepairShips::fn_00588c8f()
{
	vfunction3();
	nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse response;

	nSwitch::tRequestWithResponse& request = field_4c;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
