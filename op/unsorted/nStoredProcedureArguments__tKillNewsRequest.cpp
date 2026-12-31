// Unit:      unsorted/nStoredProcedureArguments__tKillNewsRequest.cpp
// Functions: 0x0055cc14 to 0x0055cca9, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tKillNewsRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055cc08
void fn_0055cc08() { atexit( fn_004bd431 ); }






// FUNCTION: STARFLEETOP 0x0055cc14
nStoredProcedureArguments::tKillNewsRequest::tKillNewsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055cc69
nStoredProcedureArguments::tKillNewsRequest::tKillNewsRequest( const tNewsStory::tDetailTime& time )
	: field_0c( time )
{
}

// FUNCTION: STARFLEETOP 0x0055cc4d
// FUNCTION: STARFLEETOP 0x0055cca9
nStoredProcedureArguments::tKillNewsRequest::~tKillNewsRequest()
{
}
