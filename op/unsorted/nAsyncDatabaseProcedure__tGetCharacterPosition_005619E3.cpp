// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharacterPosition_005619E3.cpp
// Functions: 0x005619e3 to 0x005619e3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterPosition.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/fn_005618de_vector.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tServCharacter.h"

// MATCH-ONLY: the destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest__tResponse_00565053.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the one character asked for, then the hex it
// is on, and answers with that hex and the character's second hex point (+0x14c). The status is
// 0, or 2 when there is no such character, 3 when there is no such hex, and 1 when the database
// gives more than one of either.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877)
// and its vfunction9 (+0x14, 0x00716950). The vector's single-element insert is called by the name
// 0x005618de is claimed under.
// FUNCTION: STARFLEETOP 0x005619e3
void tGetCharacterPosition::fn_005619e3( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterPositionRequest request;
	input >> request;

	fn_00719050();
	int32 status = 0;
	tServCharacter character( false );
	tMetaMapHex hex( false );
	{
		std::vector<tServCharacter> characters;
		std::vector<nDatabase::tID> characterIDs;
		const nDatabase::tID& characterID = (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
		( (fn_005618de_vector&)characterIDs ).fn_005618de( (fn_005618de_elem*)characterIDs.end(), (const fn_005618de_elem&)characterID );
		fpAsyncDatabase->vfunction3( characterIDs, &characters, 1 );
		if( characters.size() == 1 )
			character = characters[0];
		else if( characters.size() == 0 )
			status = 2;
		else
			status = 1;
	}
	if( status == 0 )
	{
		std::vector<tMetaMapHex> hexes;
		fpAsyncDatabase->vfunction13( ( (fn_005430ad_owner&)character ).fn_005434b1(), &hexes, 1 );
		if( hexes.size() == 1 )
			hex = hexes[0];
		else if( hexes.size() == 0 )
			status = 3;
		else
			status = 1;
	}

	nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse response( hex, *( (fn_005430ad_owner&)character ).fn_005434d6() );
	response.fn_00716310( status );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
