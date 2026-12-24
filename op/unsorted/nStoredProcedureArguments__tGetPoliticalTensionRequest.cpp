// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.cpp
// Functions: 0x0054ba49 to 0x0054bb10, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.h"
#include "Common/DataStore/DataStoreInput.h"

// MATCH-ONLY: with inline expansion off, operator>>( float& ) is called, as the original calls it.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0054bb10
void nStoredProcedureArguments::tGetPoliticalTensionRequest::fn_0054bb10( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_1c;
}
#pragma inline_depth()
