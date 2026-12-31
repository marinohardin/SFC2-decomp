// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest__tGetCharacterPrestigeResponse.cpp
// Functions: 0x005532d8 to 0x005532d8, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x005532cc
void fn_005532cc() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x005532d8
nStoredProcedureArguments::tGetCharacterPrestigeRequest::tGetCharacterPrestigeResponse::tGetCharacterPrestigeResponse()
	: tResponse( 0 )
{
}
