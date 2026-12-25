// Unit:      unsorted/fn_00588000.cpp
// Functions: 0x00588050 to 0x00588050, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tGetSupplyDockInfo.h"
#include "Switch/Switch.h"

// HYPOTHESIS: ends the procedure (vftable slot 2) and answers the request with an empty response,
// through the request's vftable slots 7 and 8 (the reply address and the flags).
// FUNCTION: STARFLEETOP 0x00588050
void nAsyncShipProcedures::tGetSupplyDockInfo::fn_00588050()
{
	vfunction3();

	nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse response;
	nSwitch::tRequestWithResponse* request = &field_48;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
