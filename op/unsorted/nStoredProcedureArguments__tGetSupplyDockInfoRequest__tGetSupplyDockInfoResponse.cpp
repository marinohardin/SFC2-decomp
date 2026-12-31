// Unit:      unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest__tGetSupplyDockInfoResponse.cpp
// Functions: 0x00558c9d to 0x00558cf2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.h; empty lines keep the line numbers.
#include "unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.h"
#include "unsorted/tShip.h"	// the supply dock's implicit destructor destroys a vector of it
#include "unsorted/fn_00485d7f_tree.h"	// the destructors of the supply dock's maps (0x00485d47, 0x004859bc)

#include <stdlib.h>
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00558c91
void fn_00558c91() { atexit( fn_004bd431 ); }






// FUNCTION: STARFLEETOP 0x00558c9d
nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse::tGetSupplyDockInfoResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse fn_00558cf2_Response;

#pragma inline_depth(0)
void fn_00558cf2_use( fn_00558cf2_Response* response )
{
	response->fn_00558cf2_Response::~fn_00558cf2_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00558cd6 ??_GtGetSupplyDockInfoResponse@tGetSupplyDockInfoRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00558cf2 ??1tGetSupplyDockInfoResponse@tGetSupplyDockInfoRequest@nStoredProcedureArguments@@UAE@XZ
