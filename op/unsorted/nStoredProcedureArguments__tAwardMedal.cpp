// Unit:      unsorted/nStoredProcedureArguments__tAwardMedal.cpp
// Functions: 0x00551b05 to 0x00551b9b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tAwardMedal.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00551af9
void fn_00551af9() { atexit( fn_004bd431 ); }

















// FUNCTION: STARFLEETOP 0x00551b05
nStoredProcedureArguments::tAwardMedal::tAwardMedal()
{
}

// FUNCTION: STARFLEETOP 0x00551b5a
nStoredProcedureArguments::tAwardMedal::tAwardMedal( const nDatabase::tID& id, int32 param_2 )
	: field_0c( id ), field_1c( param_2 )
{
}

// FUNCTION: STARFLEETOP 0x00551b3e
// FUNCTION: STARFLEETOP 0x00551b9b
nStoredProcedureArguments::tAwardMedal::~tAwardMedal()
{
}
