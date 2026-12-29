// Unit:      unsorted/nAsyncCharacterProcedures__tLogOffCharacter_00597125.cpp
// Functions: 0x00597125 to 0x0059737f, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tLogOffCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00555ba7_owner.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"	// tCharacterRequest
#include "unsorted/nStoredProcedureArguments__tClearMissionEvent.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCharacterCtlrS.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tDynamicMemoryFreeListViaHandles.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

// The callback for the client's request: asks the database for the character it names.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names the symbol table has. tAsyncProcedure::fn_00719490 (0x00719490) is
// tThreadPool::GetThreadCount there, the request's character (its +0x18, 0x0055e877) is read by
// tGetCharactersRequest's getter and its string at +0x110 by fn_00555ba7_owner's.
// HYPOTHESIS: the character is a tClientCharacter, whose getters are claimed on fn_0042a480_object.
// FUNCTION: STARFLEETOP 0x00597125
void nAsyncCharacterProcedures::tLogOffCharacter::fn_00597125( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tCharacterRequest clientRequest;
	input >> clientRequest;
	fn_00719050();

	nStoredProcedureArguments::tCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)clientRequest ).fn_0055e877() ).FUN_0042a99a(),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)clientRequest ).fn_0055e877() ).FUN_0042aa0b(),
		*(const std::string*)( (fn_00555ba7_owner&)clientRequest ).fn_00555ba7(),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)clientRequest ).fn_0055e877() ).FUN_0042aa2b(),
		false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x10, &request );
}

// The callback for the database's answer: asks for the characters with that character's identifier.
// FUNCTION: STARFLEETOP 0x00597259
void nAsyncCharacterProcedures::tLogOffCharacter::fn_00597259( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tCharacterRequest::tCharacterResponse response( 0 );
	input >> response;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ),
		( (fn_0042a480_object*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->FUN_0042a9ba(), false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
}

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
