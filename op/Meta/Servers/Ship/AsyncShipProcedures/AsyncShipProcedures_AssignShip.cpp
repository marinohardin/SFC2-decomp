// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_AssignShip.cpp
// Functions: 0x00586b66 to 0x00586eae, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncShipProcedures__tAssignShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0058d541_owner.h"
#include "unsorted/fn_0058eeca_owner.h"
#include "unsorted/fn_0058fef2_owner.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tClientCharacter.h"	// tObject_00543551, whose name 0x0054a61d has
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShipRelayS.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/fn_0041a7d6_use_facet.h"	// MATCH-ONLY: the library's use_facet is called, never emitted here
// Defined in unsorted/fn_0053F000.cpp.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );

// MATCH-ONLY: declared only, so that they are called out of line (0x0053d691 and 0x0053f4ea).
template<> std::vector<nDatabase::tID>::~vector();
template<> std::vector<tServCharacter>::~vector();

using nException::tBaseException;

// The callback for the answer to the request 0x00587100 sends: when the ship was created, asks the
// character relay for the character it goes to, to be updated; otherwise the procedure ends.
// HYPOTHESIS: slot 2 (vfunction3) ends the procedure.
// MATCH-ONLY: validate() written out, and the casts reach the folded getters (0x0055d2b3, 0x0055e877,
// 0x006fd600, 0x00719490) and 0x005d2f20 under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x00586b66
void nAsyncShipProcedures::tAssignShip::fn_00586b66( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsResponse response;
	input >> response;

	fn_00719050();

	if( !( (const nDatabase::tID&)( (tSpecEntry&)response ).fn_0055d2b3() == (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() ) )
	{
		nException::tValidationFailed failed( "response.GetCharacterID() == fRequestAssignShip.GetCharacterID()", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Ship\\AsyncShipProcedures\\AsyncShipProcedures_AssignShip.cpp", 133 );
		failed.ReportException();
	}

	if( ( (tBaseException&)response ).tBaseException::GetFile() == 0 )
	{
		nLog::debug << "Alex:  ship assigned to character:" << (int32u)( (tBaseException&)( (tSpecEntry&)response ).fn_0055d2b3() ).tBaseException::GetFile() << nLog::report;

		nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 11 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877(), false );
		field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 9, &request );
	}
	else
	{
		{
			nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Ship\\AsyncShipProcedures\\AsyncShipProcedures_AssignShip.cpp", 158 );
			failed.ReportException();
		}
		vfunction3();
	}
}

// The callback for the answer to the request above: changes a number of the character by the
// relay's setting, not below zero, and writes the character back.
// HYPOTHESIS: the number 0x0054a61d reads and 0x005439f3 sets, and the setting 0x0058ff0f reads,
// are not identified; slot 2 (vfunction3) ends the procedure.
// MATCH-ONLY: validate() written out, and the casts reach the folded getters (0x0055e877, 0x0058c2e1,
// 0x00719490) and 0x005d2f20 under the names the symbol table has; fn_005430ad_owner and
// tObject_00543551 are the character's record under other names.
// FUNCTION: STARFLEETOP 0x00586d0d
void nAsyncShipProcedures::tAssignShip::fn_00586d0d( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	input >> response;

	fn_00719050();

	std::vector< tServCharacter >& characters = *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
	if( characters.size() != 1 )
	{
		vfunction3();
		return;
	}

	tServCharacter& character = characters[0];
	if( !( character.GetID() == (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() ) )
	{
		nException::tValidationFailed failed( "character.GetID() == fRequestAssignShip.GetCharacterID()", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Ship\\AsyncShipProcedures\\AsyncShipProcedures_AssignShip.cpp", 187 );
		failed.ReportException();
	}

	int oldValue = ( (tObject_00543551&)character ).fn_0054a61d();
	int value = oldValue + ( (fn_0058fef2_owner&)( (tShipRelayS*)field_84 )->fn_0058dbc3() ).fn_0058ff0f();
	( (fn_005430ad_owner&)character ).fn_005439f3( value < 0 ? 0 : value );

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 12 ) );
	request.fn_00553ba5( characters );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 10, &request );
}

// The callback for the answer to the character written back: gives out the news of the new ship, tells
// the listeners that the character changed, and answers the request.
// MATCH-ONLY: validate() written out, and the casts reach the folded getters (0x0055d2b3, 0x0055e877,
// 0x006fd600) and the relay's 0x0058eeca under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x00586eae
void nAsyncShipProcedures::tAssignShip::fn_00586eae( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	input >> response;

	fn_00719050();

	if( ( (tBaseException&)response ).tBaseException::GetFile() == 0 )
	{
		std::vector< tServCharacter >& characters = (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3();
		if( !( characters.size() == 1 ) )
		{
			nException::tValidationFailed failed( "characters.size() == 1", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Ship\\AsyncShipProcedures\\AsyncShipProcedures_AssignShip.cpp", 234 );
			failed.ReportException();
		}

		tServCharacter& character = characters[0];
		if( !( character.GetID() == (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() ) )
		{
			nException::tValidationFailed failed( "character.GetID() == fRequestAssignShip.GetCharacterID()", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Ship\\AsyncShipProcedures\\AsyncShipProcedures_AssignShip.cpp", 237 );
			failed.ReportException();
		}

		nLog::debug << "Alex: Character " << (int32u)( (tBaseException&)character.GetID() ).tBaseException::GetFile() << " updated with new prestige after receiving ship:" << nLog::report;

		fn_005a616c_class().fn_005a61c0( ( (fn_0058d541_owner*)( (fn_0058eeca_owner*)field_84 )->fn_0058eeca() )->fn_0058d41e(), 2, 3, 3, 0 );

		tNotifierAgent notifier;
		notifier.fn_005cbc48( (int32u)( (tBaseException&)character.GetID() ).tBaseException::GetFile() );
	}
	else
	{
		nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Ship\\AsyncShipProcedures\\AsyncShipProcedures_AssignShip.cpp", 249 );
		failed.ReportException();
	}

	nStoredProcedureArguments::tRequestAssignShip::tRequestAssignShipResponse answer;
	answer.fn_00716310( 0 );
	field_1c->fn_00714020( field_44.vfunction8().Get(), field_44.vfunction9(), &answer );
}
