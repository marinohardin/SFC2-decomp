// Unit:      unsorted/nStoredProcedureArguments__tClearPreparedMissionsIDRequest__tClearPreparedMissionsIDResponse.cpp
// Functions: 0x00551c51 to 0x00551c51, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tClearPreparedMissionsIDRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00551c45
void fn_00551c45() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00551c51
nStoredProcedureArguments::tClearPreparedMissionsIDRequest::tClearPreparedMissionsIDResponse::tClearPreparedMissionsIDResponse()
	: tResponse( 0 )
{
}
