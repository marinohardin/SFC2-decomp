// Unit:      unsorted/fn_005AE5EC.cpp
// Functions: 0x005ae5ec to 0x005aeb4d, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005a9959_assign.h"
#include "unsorted/fn_005aeb4d_element.h"
#include "unsorted/fn_005b76c9_class.h"
#include "unsorted/fn_005bbcab_owner.h"
#include "unsorted/tCurrentTime.h"	// tCurrentTime, whose name 0x0055f269 has
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"
#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tSpecEntry.h"	// tSpecEntry, whose name 0x0055d2b3 has

// This destructor is out of line (0x0053f4ea).
template<> std::vector< tServCharacter >::~vector();
// Written out in unsorted/fn_00551F45.cpp (0x00551f45).
template<> std::vector< tServCharacter >& std::vector< tServCharacter >::operator=( const std::vector< tServCharacter >& _X );
// Written out in unsorted/fn_005AF000.cpp (0x005af1ce, 0x005af212).
template<> std::vector< fn_005bb6fc_element >::~vector();
template<> fn_005bb6fc_element* std::vector< fn_005bb6fc_element >::erase( fn_005bb6fc_element* _P );

// HYPOTHESIS: the predicate the points are sorted with; its name is not recovered.
bool fn_005ae9d0( const tHexPoint& a, const tHexPoint& b );

// Written out in unsorted/fn_005AF000.cpp (0x005afac3, 0x005afb2f).
namespace std
{
template<> void _Sort_0( tHexPoint* _F, tHexPoint* _L, bool (*_P)( const tHexPoint&, const tHexPoint& ), tHexPoint* );
template<> void _Random_shuffle( fn_005bb6fc_element* _F, fn_005bb6fc_element* _L, int* );
}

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

// The callback for message 18, the characters written back: tells the map controller where each one
// is and notifies of it, then keeps the characters and the controller's hexes, sorted, and starts on
// the battles.
// HYPOTHESIS: field_54 is the map controller, on which 0x005b89d8 is claimed as fn_005b76c9_class
// and 0x005bbcab, which returns its vector of hexes at +0x7e0, as fn_005bbcab_owner.
// MATCH-ONLY: the casts reach the response's characters (+0x20, 0x0055d2b3) and the character's hex
// (0x005434b1) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005ae831
void nAsyncMapProcedures::tMoveAIs::fn_005ae831( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	tNotifierAgent notifier;
	notifier.fn_005cbfb0();

	for( std::vector< tServCharacter >::iterator i = ( (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3() ).begin();
		i != ( (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3() ).end(); ++i )
	{
		( (fn_005b76c9_class*)field_54 )->fn_005b89d8( i->GetID(),
			( (fn_005430ad_owner&)*i ).fn_005434b1().fn_0055f269(),
			( (fn_005430ad_owner&)*i ).fn_005434b1().fn_005e8f21() );

		tNotifierAgent characterNotifier;
		characterNotifier.fn_005cbb5b( i->GetID() );
	}

	field_58 = (const std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3();
	field_84 = *(const std::vector< tHexPoint >*)( (fn_005bbcab_owner*)field_54 )->fn_005bbcab();
	std::sort( field_84.begin(), field_84.end(), fn_005ae9d0 );

	fn_005aedc3();
	fn_005aea1f();
}

// Orders two hexes by the first coordinate, then by the second.
// MATCH-ONLY: the nested conditionals put the blocks in the original's order.
// MATCH-ONLY: 0x0055f269 is tCurrentTime's accessor in the symbol table; the hex point shares it.
// FUNCTION: STARFLEETOP 0x005ae9d0
bool fn_005ae9d0( const tHexPoint& a, const tHexPoint& b )
{
	return ( (tCurrentTime&)a ).fn_0055f269() < ( (tCurrentTime&)b ).fn_0055f269()
		? true
		: ( ( (tCurrentTime&)a ).fn_0055f269() == ( (tCurrentTime&)b ).fn_0055f269() && a.fn_005e8f21() < b.fn_005e8f21() ? true : false );
}

// Takes one of the battles at random and sends the map relay the request to process it, whose
// answer is message 19; ends the procedure when there is none left or field_80 have been sent.
// MATCH-ONLY: the casts reach the element's copy constructor (0x005aeb4d) and the procedure's
// address (0x00719490) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005aea1f
void nAsyncMapProcedures::tMoveAIs::fn_005aea1f()
{
	std::random_shuffle( field_44.begin(), field_44.end() );

	if( field_80 != 0 && field_44.size() != 0 )
	{
		fn_005aeb4d_element battle( (const fn_005aeb4d_element&)field_44.front() );
		--field_80;
		field_44.erase( field_44.begin() );

		fn_00719360( 19 );
		nStoredProcedureArguments::tProcessBattleRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 19 ),
			battle.field_04, battle.field_00, battle.field_18[0], battle.field_18[1], true );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x17, &request );
	}
	else
	{
		vfunction3();
	}
}

// FUNCTION: STARFLEETOP 0x005aeb4d
fn_005aeb4d_element::fn_005aeb4d_element( const fn_005aeb4d_element& other )
	: field_00( other.field_00 ), field_04( other.field_04 )
{
	field_18[0] = other.field_18[0];
	field_18[1] = other.field_18[1];
}
