// Unit:      unsorted/nStoredProcedureArguments__tCloseBidsRequest__tCloseBidsResponse.cpp
// Functions: 0x005566fc to 0x005566fc, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tCloseBidsRequest__tCloseBidsResponse.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x005566f0
void fn_005566f0()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005566fc
nStoredProcedureArguments::tCloseBidsRequest::tCloseBidsResponse::tCloseBidsResponse()
	: tResponse( 0 )
{
}
