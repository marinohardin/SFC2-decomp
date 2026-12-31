// Unit:      unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.cpp
// Functions: 0x0054e8d5 to 0x0054e966, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054e8c9
void fn_0054e8c9() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054e8d5
nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::tRequestAssignCombatDamagePrestige()
	: field_0c( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0054e92c
nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::tRequestAssignCombatDamagePrestige( const nDatabase::tID& param_1 )
	: field_0c( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x0054e910
// FUNCTION: STARFLEETOP 0x0054e966
nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::~tRequestAssignCombatDamagePrestige()
{
}
