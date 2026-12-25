// Unit:      unsorted/fn_00561735.cpp
// Functions: 0x00561735 to 0x005618de, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterOpenBidShipIDs.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005618de_vector.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the one character asked for and answers with
// the identifiers of the ships it has open bids on, or with the status 2 when the database does
// not give exactly one.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877),
// the response's identifiers (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// The vector's assign and single-element insert are called by the names 0x0053f46d and 0x005618de
// are claimed under.
// FUNCTION: STARFLEETOP 0x00561735
void tGetCharacterOpenBidShipIDs::fn_00561735( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse response;
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> characterIDs;
	const nDatabase::tID& characterID = (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
	( (fn_005618de_vector&)characterIDs ).fn_005618de( (fn_005618de_elem*)characterIDs.end(), (const fn_005618de_elem&)characterID );
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 1 );
	if( characters.size() != 1 )
	{
		response.fn_00716310( 2 );
	}
	else
	{
		response.fn_00716310( 0 );
		( (fn_0042b0fd_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f46d(
			( (fn_005430ad_owner*)&characters[0] )->fn_005430f3()->begin(), ( (fn_005430ad_owner*)&characters[0] )->fn_005430f3()->end() );
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}

// FUNCTION: STARFLEETOP 0x005618de
fn_005618de_elem *fn_005618de_vector::fn_005618de( fn_005618de_elem *aWhere, const fn_005618de_elem &aValue )
{
	unsigned int offset = aWhere - begin();
	fn_0042b50c( aWhere, 1, aValue );
	return begin() + offset;
}
