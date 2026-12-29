// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharacterShipIDs_005626F1.cpp
// Functions: 0x005626f1 to 0x005626f1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterShipIDs.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005419ed_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005618de_vector.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the one character asked for and answers with
// the identifiers of its ships, or with the status 2 when the database does not give exactly one.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877),
// the response's identifiers (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// The vector's single-element insert, the access pointer's operator* and the ship entry's
// identifier are called by the names 0x005618de, 0x00604259 and 0x005419ed are claimed under.
// FUNCTION: STARFLEETOP 0x005626f1
void tGetCharacterShipIDs::fn_005626f1( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterShipIDsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetCharacterShipIDsRequest::tGetCharacterShipIDsResponse response;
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
		fn_0042c709_ptr shipCaches = ( (fn_005430ad_owner*)&characters[0] )->fn_005434f7();
		for( std::vector< fn_005419e4_entry >::const_iterator it = ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).begin();
			it != ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).end(); ++it )
			( (std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( ( (const fn_005419ed_owner*)it )->fn_005419ed() );
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
