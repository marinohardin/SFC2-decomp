// Unit:      unsorted/nAsyncShipProcedures__tGetSupplyDockInfo_00588050.cpp
// Functions: 0x00588050 to 0x00588050, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShip.h"	// the supply dock's implicit members copy and destroy a vector of it
#include "unsorted/nAsyncShipProcedures__tGetSupplyDockInfo.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00485d7f_tree.h"	// the destructors of the supply dock's maps (0x00485d47, 0x004859bc)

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
