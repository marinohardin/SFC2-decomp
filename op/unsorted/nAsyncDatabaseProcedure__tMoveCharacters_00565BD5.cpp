// Unit:      unsorted/nAsyncDatabaseProcedure__tMoveCharacters_00565BD5.cpp
// Functions: 0x00565bd5 to 0x00565bd5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tMoveCharacters.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tAddressMgr.h"
#include "Switch/Switch.h"

using namespace nAsyncDatabaseProcedure;
using namespace nStoredProcedureArguments;

// HYPOTHESIS: the character's three values the response carries are read by the accessors the
// analysis files under fn_005430ad_owner.
// FUNCTION: STARFLEETOP 0x00565bd5
void tMoveCharacters::fn_00565bd5( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();

	tSmartPtr<tObject_005d3679> mapRelay = tAddressMgr::Instance()->GetMapRelayAddress();
	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction4( &characters );

	for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
	{
		fn_005430ad_owner& character = (fn_005430ad_owner&)*it;
		tMetaMapMoveRequest::tMetaMapMoveResponse response( it->GetID(), *character.fn_005434d6(),
			character.fn_005434cf(), character.fn_005433a7() );
		response.fn_00716310( 2 );
		field_1c->fn_00714020( mapRelay, 7, &response );
	}
}
