// Unit:      unsorted/nAsyncDatabaseProcedure__tSetPreparedMissionsID_00564A0B.cpp
// Functions: 0x00564a0b to 0x00564a0b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_SetPreparedMissionsID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00555daf_owner.h"
#include "unsorted/fn_005596e9_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest__tSetPreparedMissionsIDResponse.h"
#include "unsorted/tServCharacter.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the one character asked for and gives it the
// request's prepared missions identifier. When the character already has a valid one and the
// request's flag is not set, the response carries that one and the status 3; the status is 2 when
// the database does not give exactly one character.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's character identifier (+0x18,
// 0x0055e877) and its vfunction9 (+0x14, 0x00716950). The getter of the request's second
// identifier (+0x28), the response's setter and the character's members are called by the names
// 0x005596e9, 0x00555daf, 0x0054351b and 0x00543ac3 are claimed under.
// FUNCTION: STARFLEETOP 0x00564a0b
void tSetPreparedMissionsID::fn_00564a0b( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tSetPreparedMissionsIDRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDResponse response;
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> characterIDs;
	characterIDs.push_back( (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 0 );
	if( characters.size() != 1 )
	{
		response.fn_00716310( 2 );
	}
	else
	{
		tServCharacter* character = characters.begin();
		if( ( (fn_005430ad_owner*)character )->fn_0054351b().IsValid() && !request.fn_00555f85() )
		{
			( (fn_00555daf_owner&)response ).fn_00555daf( (const fn_00555daf_arg&)( (fn_005430ad_owner*)character )->fn_0054351b() );
			fpAsyncDatabase->vfunction58( character );
			response.fn_00716310( 3 );
		}
		else
		{
			( (fn_005430ad_owner*)character )->fn_00543ac3( *(const nDatabase::tID*)( (fn_005596e9_owner&)request ).fn_005596e9() );
			( (fn_00555daf_owner&)response ).fn_00555daf( *(const fn_00555daf_arg*)( (fn_005596e9_owner&)request ).fn_005596e9() );
			fpAsyncDatabase->vfunction42( *character );
			response.fn_00716310( 0 );
		}
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
