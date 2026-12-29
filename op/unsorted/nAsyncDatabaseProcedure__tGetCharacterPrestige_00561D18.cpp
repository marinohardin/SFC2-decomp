// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharacterPrestige_00561D18.cpp
// Functions: 0x00561d18 to 0x00561e8d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterPrestige.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tServCharacter.h"

using namespace nAsyncDatabaseProcedure;

// HYPOTHESIS: the callback for the request: reads the one character asked for and answers with
// its value, or with the status 2 when the database does not give exactly one.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877),
// the response's value (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00561d18
void tGetCharacterPrestige::fn_00561d18( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterPrestigeRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetCharacterPrestigeRequest::tGetCharacterPrestigeResponse response;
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
		*(int32*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() = ( (tObject_00543551*)&characters[0] )->fn_0054a8c8();
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

#include "Common/MemberCallback.h"
#include "unsorted/tServerListAquisition.h"
#include "unsorted/tState_CampaignSelector.h"

// The SDK's template body, written out as this instance's explicit specialization so that the
// annotation names the one instance.
// FUNCTION: STARFLEETOP 0x00561e8d
template<>
void tMemberCallback< tState_Namespace_CampaignSelector::tState_CampaignSelector, const tServerListAquisition::tServerInfo& >::Callback( const tServerListAquisition::tServerInfo& result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}
