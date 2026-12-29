// Unit:      unsorted/nAsyncChatProcedures__tCharacterLoggedOff_005C82AE.cpp
// Functions: 0x005c82ae to 0x005c82ae, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005c97df_owner.h"
#include "unsorted/nAsyncChatProcedures__tCharacterLoggedOff.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

// HYPOTHESIS: the callback for the answer with the character: clears the flag the chat relay
// keeps under the character's name.
// MATCH-ONLY: the casts name the response's getter by the one symbol 0x0058c2e1 has. 0x005c97df
// is claimed with an int parameter; what it gets here is the string's address.
// FUNCTION: STARFLEETOP 0x005c82ae
void nAsyncChatProcedures::tCharacterLoggedOff::fn_005c82ae( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	input >> response;

	fn_00719050();

	if( ( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).size() != 0 )
	{
		std::string name = ( (fn_005430ad_owner*)&( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() )[0] )->fn_00543459();
		( (fn_005c97df_owner*)field_44 )->fn_005c97df( (int)&name );
	}
}
