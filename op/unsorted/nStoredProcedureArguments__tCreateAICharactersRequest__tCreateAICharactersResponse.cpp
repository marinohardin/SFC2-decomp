#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00551d27
tCreateAICharactersRequest::tCreateAICharactersResponse::tCreateAICharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x00551da4
void tCreateAICharactersRequest::tCreateAICharactersResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	// MATCH-ONLY: the cast; the member is declared with a stand-in element type (see the header).
	input >> (std::vector< fn_0054340c_owner >&)m_10;
}

// FUNCTION: STARFLEETOP 0x00552cab
void tCreateAICharactersRequest::tCreateAICharactersResponse::StreamOut( nDataStore::tOutput& output ) const
{
	tResponse::StreamOut( output );
	// MATCH-ONLY: the cast; the member is declared with a stand-in element type (see the header).
	output << (const std::vector< fn_0054340c_owner >&)m_10;
}
