// Unit:      unsorted/nAsyncCharacterProcedures__tInitialize_0059687F.cpp
// Functions: 0x0059687f to 0x00596c25, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/fn_0058fef2_owner.h"
#include "unsorted/fn_005e5bd7_class.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0054a6b5_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.h"
#include "unsorted/tCharacterCtlrS.h"
#include "unsorted/tMetaClientMapPanel.h"

// HYPOTHESIS: the classes of the two members are not recovered. +0x48 is cast to the owner of the
// getter 0x00598e8d, and +0x44 to the map relay's class for slot 8, which returns the relay's name
// there.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x0059687f
void nAsyncCharacterProcedures::tInitialize::fn_0059687f( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), ( (fn_005e5bd7_class*)field_44 )->vfunction8(), ( (fn_0058fef2_owner*)( (fn_00598e8d_owner*)field_48 )->fn_00598e8d() )->fn_0058fef2() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}

// The callback for message 1: asks the database for the campaign's turn.
// FUNCTION: STARFLEETOP 0x00596938
void nAsyncCharacterProcedures::tInitialize::fn_00596938( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tTurnRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 3, &request );
}

// The callback for the database's answer: clears a count of the campaign info, gives the info to
// the controller and sends it back to the database.
// MATCH-ONLY: the response's getter is folded with others of the same code; the casts reach it
// under a name the symbol table has.
// HYPOTHESIS: +0x48 is the character controller, whose campaign info 0x00598ef8 sets.
// FUNCTION: STARFLEETOP 0x005969e7
void nAsyncCharacterProcedures::tInitialize::fn_005969e7( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response;
	input >> response;

	( (fn_0054a6b5_owner&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).fn_0054a6b5();
	( (tCharacterCtlrS*)field_48 )->fn_00598ef8( (const tCampaignInfo&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );

	nStoredProcedureArguments::tTurnRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), (const tCampaignInfo&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 4, &request );
}

// The callback for the answer to that: asks the database for all the characters.
// FUNCTION: STARFLEETOP 0x00596b24
void nAsyncCharacterProcedures::tInitialize::fn_00596b24( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response;
	input >> response;

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ), false );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x13, &request );
}

// The callback for the characters: gives the ones found, if any, to the controller.
// MATCH-ONLY: the casts reach the response's folded getter, as in 0x005969e7.
// FUNCTION: STARFLEETOP 0x00596c25
void nAsyncCharacterProcedures::tInitialize::fn_00596c25( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	input >> response;
	fn_00719050();

	if( ( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).size() > 0 )
		( (tCharacterCtlrS*)field_48 )->fn_00598f0a( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
}
