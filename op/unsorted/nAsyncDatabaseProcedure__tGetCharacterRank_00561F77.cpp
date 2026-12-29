// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharacterRank_00561F77.cpp
// Functions: 0x00561f77 to 0x00561f77, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterRank.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Source/entity/entity_physical.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

using namespace nAsyncDatabaseProcedure;

// HYPOTHESIS: the callback for the request: reads the one character asked for and answers with
// its value, or with the status 2 when the database does not give exactly one.
// MATCH-ONLY: the linker folded four getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877),
// the response's value (+0x10, 0x0058c2e1), the request's vfunction9 (+0x14, 0x00716950) and the
// character's value (+0x10c, 0x00413c68, tPhysicalEntity::vfunction34 there).
// FUNCTION: STARFLEETOP 0x00561f77
void tGetCharacterRank::fn_00561f77( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterRankRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetCharacterRankRequest::tGetCharacterRankResponse response;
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
		*(int32*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() = ( (tPhysicalEntity*)&characters[0] )->tPhysicalEntity::vfunction34();
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}
