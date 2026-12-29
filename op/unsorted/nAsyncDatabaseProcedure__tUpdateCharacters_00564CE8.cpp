// Unit:      unsorted/nAsyncDatabaseProcedure__tUpdateCharacters_00564CE8.cpp
// Functions: 0x00564ce8 to 0x00564ce8, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tUpdateCharacters.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tSpecEntry.h"

// Defined in unsorted/fn_00540000.cpp (0x005406d7).
template<> void std::vector<tServCharacter>::push_back( const tServCharacter& _X );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: stores each update, reads the character back and
// answers with the characters and their identifiers.
// MATCH-ONLY: the linker folded four getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's updates (+0x18, 0x0055e877) and
// its vfunction9 (+0x14, 0x00716950), the response's identifiers (+0x10, 0x0058c2e1) and its
// characters (+0x20, 0x0055d2b3).
// FUNCTION: STARFLEETOP 0x00564ce8
void tUpdateCharacters::fn_00564ce8( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( (int32)&request );
	for( std::vector<nDatabase::tDatabaseObjectUpdate>::const_iterator it = ( (const std::vector<nDatabase::tDatabaseObjectUpdate>&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).begin();
		it != ( (const std::vector<nDatabase::tDatabaseObjectUpdate>&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).end(); ++it )
	{
		tServCharacter character;
		fpAsyncDatabase->vfunction41( *it );
		fpAsyncDatabase->vfunction14( it->GetUpdateID(), &character, 1 );
		( (std::vector<tServCharacter>&)( (tSpecEntry&)response ).fn_0055d2b3() ).push_back( character );
		( (std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( it->GetUpdateID() );
	}

	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
