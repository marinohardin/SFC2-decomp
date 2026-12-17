// Unit:      unsorted/nStoredProcedureArguments__tGetClientCharacterRequest__tGetClientCharacterResponse.cpp
// Functions: 0x00553c24 to 0x00553cfb, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553cfb
void tGetClientCharacterRequest::tGetClientCharacterResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	fn_00554004( input, field_10 );
}

};
