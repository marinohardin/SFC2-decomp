// Unit:      unsorted/nAsyncDatabaseProcedure__tKillCharacters_00563A6F.cpp
// Functions: 0x00563a6f to 0x00563a6f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tKillCharacters.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/AccessPointer.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005419ed_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tShip.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// Written out in unsorted/fn_00483000.cpp (0x0048333e).
template<> std::vector<tShip>::~vector();

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the characters asked for, collects the
// identifiers of their ships, answers with the characters' identifiers and kills the characters,
// then the ships. The status is 1 when no character was asked for or the counts differ.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifiers (+0x18, 0x0055e877),
// the response's identifiers (+0x10, 0x0058c2e1) and the request's vfunction9 (+0x14, 0x00716950).
// The access pointer's operator* and the ship entry's identifier are called by the names
// 0x00604259 and 0x005419ed are claimed under.
// FUNCTION: STARFLEETOP 0x00563a6f
void tKillCharacters::fn_00563a6f( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tKillCharactersRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse response( (int32)&request );
	if( ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877().size() > 0 )
	{
		std::vector<tServCharacter> characters;
		fpAsyncDatabase->vfunction3( ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877(), &characters, 0 );
		for( std::vector<tServCharacter>::iterator character = characters.begin(); character != characters.end(); ++character )
		{
			fn_0042c709_ptr shipCaches = ( (fn_005430ad_owner*)character )->fn_005434f7();
			for( std::vector< fn_005419e4_entry >::const_iterator it = ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).begin();
				it != ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCaches ).end(); ++it )
				fIDs.push_back( ( (const fn_005419ed_owner*)it )->fn_005419ed() );
			( (std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( character->GetID() );
			fpAsyncDatabase->vfunction51( character );
		}
		if( ( (std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->size() == characters.size() )
			response.fn_00716310( 0 );
		else
			response.fn_00716310( 1 );
	}
	else
		response.fn_00716310( 1 );

	if( fIDs.size() > 0 )
	{
		std::vector<tShip> ships;
		fpAsyncDatabase->vfunction9( fIDs, &ships, 0 );
		for( std::vector<tShip>::iterator ship = ships.begin(); ship != ships.end(); ++ship )
			fpAsyncDatabase->vfunction52( ship );
	}

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
