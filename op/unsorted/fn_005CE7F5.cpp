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
