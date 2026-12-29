// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharacterMedals_005614E5.cpp
// Functions: 0x005614e5 to 0x005614e5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterMedals.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

using namespace nAsyncDatabaseProcedure;

// HYPOTHESIS: the callback for the request: reads the one character asked for and answers with
// its value, or with the status 2 when the database does not give exactly one.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877),
// the response's value (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x005614e5
void tGetCharacterMedals::fn_005614e5( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterMedalsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetCharacterMedalsRequest::tGetCharacterMedalsResponse response;
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> characterIDs;
	characterIDs.push_back( (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 1 );
	if( characters.size() != 1 )
	{
		response.fn_00716310( 2 );
	}
	else
	{
		response.fn_00716310( 0 );
		*(int32*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() = ( (fn_005430ad_owner*)&characters[0] )->fn_0054312b();
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}
