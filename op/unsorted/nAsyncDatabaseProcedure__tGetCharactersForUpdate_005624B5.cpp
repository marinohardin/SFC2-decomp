// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharactersForUpdate_005624B5.cpp
// Functions: 0x005624b5 to 0x005624b5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetCharactersForUpdate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

// Defined in unsorted/fn_00540000.cpp (0x005406d7).
template<> void std::vector<tServCharacter>::push_back( const tServCharacter& _X );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the characters asked for and answers with all
// of them. The original calls the request's and the response's getter once more each and does not
// use the result.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's characters (+0x10, 0x0058c2e1)
// and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x005624b5
void tGetCharactersForUpdate::fn_005624b5( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	request.fn_0055e877();
	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction3( request.fn_0055e877(), &characters, 0 );

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( (int32)&request );
	response.fn_00716310( 0 );
	for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
		( (std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( *it );
	( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
