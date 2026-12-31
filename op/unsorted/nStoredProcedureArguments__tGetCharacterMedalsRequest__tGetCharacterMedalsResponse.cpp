// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest__tGetCharacterMedalsResponse.cpp
// Functions: 0x00552d78 to 0x00552d78, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00552d6c
void fn_00552d6c() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00552d78
nStoredProcedureArguments::tGetCharacterMedalsRequest::tGetCharacterMedalsResponse::tGetCharacterMedalsResponse()
	: tResponse( 0 )
{
}
