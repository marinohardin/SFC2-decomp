// Unit:      unsorted/fn_005AE5EC.cpp
// Functions: 0x005ae5ec to 0x005aeb4d, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005aeb4d_element.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"
#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tServCharacter.h"

// This destructor is out of line (0x0053f4ea).
template<> std::vector< tServCharacter >::~vector();

// The callback for message 16, the request to move the AIs: keeps it and asks the character relay
// for the AI characters that are logged on, whose answer is message 17.
// MATCH-ONLY: the cast reaches the procedure's address (0x00719490) by the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005ae5ec
void nAsyncMapProcedures::tMoveAIs::fn_005ae5ec( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_68;

	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 17 ) );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 0xc, &request );
}

// The callback for message 17, the AI characters: moves each to the hex the map controller gives
// for it and writes them back, whose answer is message 18.
// HYPOTHESIS: field_54 is the map controller, which 0x005bb2f7 is taken to be a member of.
// MATCH-ONLY: the casts reach the response's characters (+0x10, 0x0058c2e1) and the procedure's
// address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ae6ac
void nAsyncMapProcedures::tMoveAIs::fn_005ae6ac( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate::tGetAllLoggedOnAICharactersForUpdateResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	for( std::vector< tServCharacter >::iterator i = ( (std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).begin();
		i != ( (std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).end(); ++i )
	{
		fn_005430ad_owner& character = (fn_005430ad_owner&)*i;
		tHexPoint location = character.fn_005434b1();
		tHexPoint destination = ( (tMapCtlrS*)field_54 )->fn_005bb2f7( character.fn_005434a3(), location );
		character.fn_00543a20( destination );
	}

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 18 ) );
	fn_00719050();
	request.fn_00553ba5( (const std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 0xa, &request );
}

// FUNCTION: STARFLEETOP 0x005aeb4d
fn_005aeb4d_element::fn_005aeb4d_element( const fn_005aeb4d_element& other )
	: field_00( other.field_00 ), field_04( other.field_04 )
{
	field_18[0] = other.field_18[0];
	field_18[1] = other.field_18[1];
}
