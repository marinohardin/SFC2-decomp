// Unit:      unsorted/nAsyncDatabaseProcedure__tGetLoggedOnAICharactersAnyForUpdate_00562DE4.cpp
// Functions: 0x00562de4 to 0x00562de4, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetLoggedOnAICharactersAnyForUpdate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

// Defined in unsorted/fn_00540000.cpp (0x005406d7).
template<> void std::vector<tServCharacter>::push_back( const tServCharacter& _X );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the characters the database picks and answers
// with all of them.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's characters (+0x10, 0x0058c2e1)
// and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00562de4
void tGetLoggedOnAICharactersAnyForUpdate::fn_00562de4( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction7( &characters );

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate::tGetAllLoggedOnAICharactersForUpdateResponse response( (int32)&request );
	response.fn_00716310( 0 );
	for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
		( (std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( *it );

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
