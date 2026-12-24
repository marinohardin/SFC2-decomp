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

// HYPOTHESIS: the callback for the characters' answer: hands them to the controller and sends
// an event that clears the first one's mission.
// HYPOTHESIS: not exact only by a name: every byte agrees, but the vector's begin, called out of
// line, is folded in the exe with other one-load getters (0x00407d08), and the symbol evidence
// does not list it there.
// FUNCTION: STARFLEETOP 0x0059737f
void nAsyncCharacterProcedures::tLogOffCharacter::fn_0059737f( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	if( response.fn_0058c2e1().size() != 0 )
	{
		field_48->fn_0059942a( response.fn_0058c2e1() );

		nStoredProcedureArguments::tClearMissionEvent event( response.fn_0058c2e1().begin()->GetID() );
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 5, &event );
	}
}
