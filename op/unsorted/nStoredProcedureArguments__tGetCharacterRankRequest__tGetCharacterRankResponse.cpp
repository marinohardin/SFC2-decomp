// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterRankRequest__tGetCharacterRankResponse.cpp
// Functions: 0x0055340c to 0x0055340c, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00553400
void fn_00553400() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0055340c
nStoredProcedureArguments::tGetCharacterRankRequest::tGetCharacterRankResponse::tGetCharacterRankResponse()
	: tResponse( 0 )
{
}
