// Unit:      unsorted/nAsyncDatabaseProcedure__tGetLoggedOnCharacters_00563180.cpp
// Functions: 0x00563180 to 0x00563180, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetLoggedOnCharacters.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: has the database fill the response's characters from
// the identifiers asked for, and sends the response.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's characters (+0x10, 0x0058c2e1)
// and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00563180
void tGetLoggedOnCharacters::fn_00563180( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( (int32)&request );
	fpAsyncDatabase->vfunction5( request.fn_0055e877(), (std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(), 1 );

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
