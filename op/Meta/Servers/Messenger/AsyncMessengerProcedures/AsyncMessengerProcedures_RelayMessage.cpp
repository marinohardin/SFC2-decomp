// Unit:      Meta/Servers/Messenger/AsyncMessengerProcedures/AsyncMessengerProcedures_RelayMessage.cpp
// Functions: 0x005ceaf3 to 0x005ceaf3, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/nAsyncMessengerProcedures__tRelayMessage.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/fn_0041a7d6_use_facet.h"	// MATCH-ONLY: the library's use_facet is called, never emitted here
// MATCH-ONLY: declared only, so that it is called out of line (0x0048333e).
template<> std::vector<tShip>::~vector();

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for message 4, the ships' answer: the message's ID was a ship's, so goes on with the
// ship's ID at 0x0055658b; the answer comes back as message 3.
// MATCH-ONLY: the casts reach folded getters under the names they are claimed with: the response's
// ships (0x0058c2e1), the message's ID (0x0055e613) and an ID's number (0x006fd600). The validate
// is written out because of them; the original's assertion records it on line 139.
// FUNCTION: STARFLEETOP 0x005ceaf3
void nAsyncMessengerProcedures::tRelayMessage::fn_005ceaf3( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();
	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		if( !( ( *(std::vector<tShip>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() ).size() > 0 ) )
		{
			nException::tValidationFailed failed( "response.GetShips().size() > 0", __FILE__, 139 );
			failed.ReportException();
		}

		std::vector<tShip>::iterator ship = ( *(std::vector<tShip>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() ).begin();
		if( ship->GetID() != ( (const nStoredProcedureArguments::tSellShipRequest*)&field_44 )->fn_0055e613() )
		{
			nLog::error << "Tried to get a ship from the dB but got the wrong one" << nLog::report;
			throw;
		}
		fn_00719360( 3 );
		fn_005ced4e( ship->fn_0055658b() );
	}
	else
	{
		nLog::info << "Unable to send messenger message to ID: " << (int32u)( (nException::tBaseException&)( (const nStoredProcedureArguments::tSellShipRequest*)&field_44 )->fn_0055e613() ).tBaseException::GetFile() << nLog::report;
	}
}
