// Unit:      unsorted/nAsyncMapProcedures__tMoveAIs.cpp
// Functions: 0x005ae56b to 0x005ae587, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"

// FUNCTION: STARFLEETOP 0x005ae56b
// FUNCTION: STARFLEETOP 0x005ae587
nAsyncMapProcedures::tMoveAIs::~tMoveAIs()
{
}

// FUNCTION: STARFLEETOP 0x005af179
void nAsyncMapProcedures::tMoveAIs::vfunction5()
{
	nStoredProcedureArguments::tMoveAIRequest::tMoveAIRequestResponse response;
	response.fn_00716310( 0 );

	// MATCH-ONLY: the original calls slot 5 through the vtable, not statically.
	nSwitch::tRequestWithResponse* request = &field_68;
	request->vfunction6( response );
}
