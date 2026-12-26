// Unit:      unsorted/fn_005CE7F5.cpp
// Functions: 0x005ce7f5 to 0x005ce91d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaMessage.h"
#include "unsorted/c_00546027.h"
#include "unsorted/tRelayMessageRequest.h"
#include "unsorted/nAsyncMessengerProcedures__tRelayMessage.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

using nException::tBaseException;

// The callback for message 2: keeps the relayed message and goes on with its ID, if it has one.
// MATCH-ONLY: the two accessors are shared code (the address of a member at +0x0c and at +0x1c),
// each called by the one name its address has.
// FUNCTION: STARFLEETOP 0x005ce7f5
void nAsyncMessengerProcedures::tRelayMessage::fn_005ce7f5( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRelayMessageRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();
	field_44 = *(const tMetaMessage*)((c_00427db2*)&request)->fn_0055e60f();
	bool noID;
	{
		nDatabase::tID none( 0 );
		noID = ((const nStoredProcedureArguments::tSellShipRequest*)&field_44)->fn_0055e613() == none;
	}
	if( noID )
	{
		fn_00719360( 5 );
		fn_005cedec();
	}
	else
		fn_005ced4e( ((const nStoredProcedureArguments::tSellShipRequest*)&field_44)->fn_0055e613() );
}

// FUNCTION: STARFLEETOP 0x005ce8ca
tMetaMessage& tMetaMessage::operator=( const tMetaMessage& other )
{
	*(nDataStore::tStreamable*)this = other;
	field_0c = other.field_0c;
	field_1c = other.field_1c;
	field_2c = other.field_2c;
	field_30 = other.field_30;
	field_34 = other.field_34;
	return *this;
}

// HYPOTHESIS: the callback for message 3, the characters' answer: goes on with the name of the
// character the message is for. When there is none it asks once for the ship with that ID.
// MATCH-ONLY: the linker folded four getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's result (0x006fd600), its
// characters (0x0058c2e1), the message's ID (0x0055e613) and the procedure's address (0x00719490).
// FUNCTION: STARFLEETOP 0x005ce91d
void nAsyncMessengerProcedures::tRelayMessage::fn_005ce91d( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();
	if( ( (tBaseException&)response ).tBaseException::GetFile() == 0
		&& ( *(std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() ).size() != 0 )
	{
		// HYPOTHESIS: fn_005430ad_owner is the name unsorted/fn_00543000.cpp gives the character.
		fn_005430ad_owner& character = (fn_005430ad_owner&)( *(std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )[0];
		if( field_7c == 0 && character.GetID() != ( (const nStoredProcedureArguments::tSellShipRequest*)&field_44 )->fn_0055e613() )
		{
			nLog::error << "Tried to get a character from the dB but got the wrong one" << nLog::report;
			throw;
		}
		fn_005cee85( character.fn_005433a7() );
	}
	else if( field_7c == 1 )
	{
		nLog::error << "Tried to send a messenger message, but could not find recipient" << nLog::report;
	}
	else
	{
		fn_00719360( 4 );
		field_7c = 1;
		nStoredProcedureArguments::tGetShipsRequest request( ( (const nStoredProcedureArguments::tSellShipRequest*)&field_44 )->fn_0055e613(), (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ) );
		field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e().Get(), 5, &request );
	}
}
