// Unit:      unsorted/nAsyncMapProcedures__tAssignCombatDamagePrestige_005A905F.cpp
// Functions: 0x005a905f to 0x005a93df, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005b69e9_element.h"
#include "unsorted/fn_005b77ce_owner.h"
#include "unsorted/nAsyncMapProcedures__tAssignCombatDamagePrestige.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tCurrentTime.h"	// tCurrentTime, whose name 0x0055f269 has
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tServCharacter.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The callback for message 23, the character: for each value of its hex's map that equals the
// character's own (0x005434a3), when 0x0053a33c or 0x0053a35c of the hex is not zero, the character
// gets the combat bonus; it is then written back.
// HYPOTHESIS: field_44 is the map controller, whose grid getter is 0x005b77ce; the map's values are
// integers, which the accessor 0x0053a2fc exposes as floats (as in Meta/Servers/Map/MapCtlrS.cpp).
// MATCH-ONLY: the casts reach folded and placeholder members under the names the symbol table has:
// the response's characters (+0x10, 0x0058c2e1), the hex point's first coordinate (0x0055f269) and
// comparison (0x005b69e9), the iterator's increment (0x0052e144), the character's prestige
// (0x0054a8c8) and the procedure's address (0x00719490).
// FUNCTION: STARFLEETOP 0x005a905f
void nAsyncMapProcedures::tAssignCombatDamagePrestige::fn_005a905f( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	std::vector<tServCharacter>& characters = (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	if( characters.size() == 0 )
	{
		nLog::error << "Tried to get a character for update, but got none back" << nLog::report;
		throw;
	}
	if( characters.size() > 1 )
	{
		nLog::error << "Tried to get one character for update, but got back many" << nLog::report;
		throw;
	}

	tServCharacter& character = characters[0];
	if( character.GetID() != field_48 )
	{
		nLog::error << "Tried to get a particular character for update, but got back the wrong one" << nLog::report;
		throw;
	}
	if( ( (fn_005b69e9_element&)( (fn_005430ad_owner&)character ).fn_005434b1() ).fn_005b69e9( (int)&tHexPoint( -1, -1 ) ) )
	{
		nLog::error << "Character has an invalid (-1,-1) location" << nLog::report;
		throw;
	}

	tMetaMapHex hex = ( (fn_005b77ce_owner*)field_44 )->fn_005b77ce(
		( (tCurrentTime&)( (fn_005430ad_owner&)character ).fn_005434b1() ).fn_0055f269(),
		( (fn_005430ad_owner&)character ).fn_005434b1().fn_005e8f21() );
	for( std::map< int32, float >::iterator it = hex.fn_0053a2fc().begin(); it != hex.fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
	{
		if( *(const int32*)&( *it ).second == ( (fn_005430ad_owner&)character ).fn_005434a3() && ( hex.fn_0053a33c() || hex.fn_0053a35c() ) )
		{
			if( ( (fn_005430ad_owner&)character ).fn_00543132() )
			{
				long bonus;
				fn_005d481f()->GetValue( "Score/Misc/CombatDamageBonus", &bonus );
				( (fn_005430ad_owner&)character ).fn_005439e4( ( (tObject_00543551&)character ).fn_0054a8c8() + bonus );
				( (fn_005430ad_owner&)character ).fn_00543bc3( false );
			}
			else
			{
				nLog::info << "PERFORMANCE WARNING: combat prestige reward asked for, but was not needed" << nLog::report;
			}
		}
	}

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x18 ), character );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 0xa, &request );
}

// The callback for message 24, the answer to the write: notifies of the character that changed.
// MATCH-ONLY: the response's result getter is folded with nException::tBaseException::GetFile
// (0x006fd600); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x005a93df
void nAsyncMapProcedures::tAssignCombatDamagePrestige::fn_005a93df( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	if( (int32)( (nException::tBaseException&)response ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
	{
		tNotifierAgent notifier;
		notifier.fn_005cbc48( field_48 );
	}
	else
	{
		nLog::error << "Tried to update a character, but failed" << nLog::report;
		throw;
	}
}
