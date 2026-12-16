// Unit:      unsorted/nAsyncMapProcedures__tTakeCensus.cpp
// Functions: 0x005b3825 to 0x005b3841, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"

// FUNCTION: STARFLEETOP 0x005b3825
// FUNCTION: STARFLEETOP 0x005b3841
nAsyncMapProcedures::tTakeCensus::~tTakeCensus()
{
}

// FUNCTION: STARFLEETOP 0x005b40e8
void nAsyncMapProcedures::tTakeCensus::vfunction5()
{
	nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequestResponse response;
	response.fn_00716310( 0 );

	// MATCH-ONLY: the original calls slot 5 through the vtable, not statically.
	nSwitch::tRequestWithResponse* request = &field_48;
	request->vfunction6( response );
}
