// Unit:      unsorted/fn_005A65D7.cpp
// Functions: 0x005a65d7 to 0x005a66e1, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncEconomyProcedures__tBidRequest.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x005a66e1
void nAsyncEconomyProcedures::tBidRequest::fn_005a66e1( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tBidRequest::tBidResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_50;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
