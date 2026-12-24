// Unit:      unsorted/fn_00597000.cpp
// Functions: 0x00597125 to 0x0059737f, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tLogOffCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tClearMissionEvent.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tCharacterCtlrS.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tDynamicMemoryFreeListViaHandles.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#line 13

// HYPOTHESIS: the callback for the characters' answer: hands them to the controller and sends
// an event that clears the first one's mission.
// MATCH-ONLY: the vector's begin, called out of line, is folded in the exe with other one-load
// getters (0x00407d08); the cast reaches that body under the name the SDK evidence gives it.

// FUNCTION: STARFLEETOP 0x0059737f
void nAsyncCharacterProcedures::tLogOffCharacter::fn_0059737f( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	if( ( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).size() != 0 )
	{
		field_48->fn_0059942a( ( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ) );

		nStoredProcedureArguments::tClearMissionEvent event( ( (tServCharacter*)( (tDynamicMemoryFreeListViaHandles*)&( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ) )->tDynamicMemoryFreeListViaHandles::mGetFirstListMemberHandle() )->GetID() );
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 5, &event );
	}
}
