#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

namespace nDataStore
{
tOutput& operator<<( tOutput& output, const std::vector< tAICharacterParameters >& value );
tInput& operator>>( tInput& input, std::vector< tAICharacterParameters >& value );
}

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00551dd2
tCreateAICharactersRequest::tCreateAICharactersRequest()
{
}

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551e14 ??1tCreateAICharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00551ef4
void tCreateAICharactersRequest::fn_00551ef4( const tAICharacterParameters* first, const tAICharacterParameters* last )
{
	field_18.assign( first, last );
}

// FUNCTION: STARFLEETOP 0x00551f07
void tCreateAICharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}

// FUNCTION: STARFLEETOP 0x00551f26
void tCreateAICharactersRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18;
}
