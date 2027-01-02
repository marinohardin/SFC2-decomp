// Unit:      unsorted/fn_00565D71.cpp
// Functions: 0x00565d71 to 0x00565d71, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncDatabaseProcedure__tMoveCompleted.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h"
#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

using namespace nAsyncDatabaseProcedure;

// FUNCTION: STARFLEETOP 0x00565d71
// HYPOTHESIS: move completion. The database's third slot checks out the character.
// When the destination is valid, update its position before notifying the relays.
void tMoveCompleted::fn_00565d71( const nDataStore::tBuffer* pBuffer )
{
	using namespace nStoredProcedureArguments;
	nDataStore::tInput input( pBuffer );
	tMetaMapMoveRequest request;
	input >> request;
	fn_00719050();

	int32 result = 0;
	bool locked = false;
	tServCharacter character;
	nDatabase::tID id;
	tHexPoint point;
	// MATCH-ONLY: the ID at +0x18 uses the same getter as the reply at 0x00566837.
	if( !( (const nDatabase::tID&)( (tGetCharactersRequest&)request ).fn_0055e877() ).IsValid() )
		result = 3;
	else
	{
		std::vector<nDatabase::tID> ids;
		std::vector<tServCharacter> characters;
		ids.push_back( (const nDatabase::tID&)( (tGetCharactersRequest&)request ).fn_0055e877() );
		fpAsyncDatabase->vfunction3( ids, &characters, 0 );
		if( characters.size() == 1 )
		{
			locked = true;
			character = characters[0];
		}
		else if( characters.size() == 0 )
			result = 3;
		else
			result = 1;
	}

	// The character's movement accessors are declared in fn_005430ad_owner.h.
	fn_005430ad_owner& moving = (fn_005430ad_owner&)character;
	if( result == 0 && moving.fn_005434d6()->fn_005b6a5c( 0, 0 ) )
	{
		id = character.GetID();
		point = *moving.fn_005434d6();
		moving.fn_00543a20( *moving.fn_005434d6() );
		moving.fn_00543aa4( 0 );
		moving.fn_00543ab1( tHexPoint() );
		fpAsyncDatabase->vfunction42( character );
		locked = false;

		tNotifierAgent agent;
		agent.fn_005cbfb0();
		agent.fn_005cbb5b( character.GetID() );
		if( moving.fn_00543132() )
		{
			tRequestAssignCombatDamagePrestige damage( character.GetID() );
			field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 22, &damage );
		}
		tMissionMatchEvent event( character.GetID(), 1 );
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 2, &event );
	}

	if( locked )
		fpAsyncDatabase->vfunction58( &character );
	tMetaMapMoveRequest::tMetaMapMoveResponse response( id, point, 0, "" );
	response.fn_00716310( result );
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
