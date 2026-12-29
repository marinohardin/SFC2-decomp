// Unit:      unsorted/nAsyncMapProcedures__tCharacterLoggedOn_005AA434.cpp
// Functions: 0x005aa434 to 0x005aa525, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005b76c9_class.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tServCharacter.h"

// The callback for message 8, the event: asks the character relay for the character it names.
// MATCH-ONLY: the casts reach folded getters under the names the symbol table has: the event's
// object identifier (+0x14, 0x005e8f25) and the procedure's address (0x00719490). The request's
// identifiers (0x0055e877) are declared const, and this function adds to them.
// FUNCTION: STARFLEETOP 0x005aa434
void nAsyncMapProcedures::tCharacterLoggedOn::fn_005aa434( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tNotifyEvent event;
	input >> event;

	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), false );
	( (std::vector<nDatabase::tID>&)request.fn_0055e877() ).push_back( nDatabase::tID( ( (fn_005e89fd_layout&)event ).fn_005e8f25() ) );
	field_1c->fn_00714020( field_48.Get(), 7, &request );
}

// The callback for message 9, the characters: hands the first to the map controller.
// HYPOTHESIS: the controller, kept at 0x44, is the class 0x005b8a41 is claimed on. The original asks
// for the characters once more than it uses them; what that first call was for is not recovered.
// MATCH-ONLY: the casts reach the response's characters (+0x10, 0x0058c2e1) under the name the
// symbol table has.
// FUNCTION: STARFLEETOP 0x005aa525
void nAsyncMapProcedures::tCharacterLoggedOn::fn_005aa525( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	input >> response;

	fn_00719050();

	( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	( *(fn_005b76c9_class**)pad44 )->fn_005b8a41( (fn_005430ad_owner&)( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).front(), false );
}
