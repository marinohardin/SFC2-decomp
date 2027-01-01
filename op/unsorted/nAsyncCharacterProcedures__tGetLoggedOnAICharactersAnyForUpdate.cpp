// Unit:      unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.cpp
// Functions: 0x00596524 to 0x00596524, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.h"
#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate.h"

typedef nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate tRequest_00596524;
// FUNCTION: STARFLEETOP 0x00596508
// FUNCTION: STARFLEETOP 0x00596524
nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate::~tGetLoggedOnAICharactersAnyForUpdate()
{
	// MATCH-ONLY: the header holds the request as bytes, so it is destroyed by hand.
	((tRequest_00596524 *)field_44)->tRequest_00596524::~tRequest_00596524();
}
