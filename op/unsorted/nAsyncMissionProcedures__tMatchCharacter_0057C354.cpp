// Unit:      unsorted/nAsyncMissionProcedures__tMatchCharacter_0057C354.cpp
// Functions: 0x0057c354 to 0x0057c4ec, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/AddPreparedMissionRequest.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0053f22f_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: never called; VC6 emits the library string's _Tidy here, so that it is known not to
// throw when this unit's copy of num_put's do_put( bool ) (0x0041a8b2) is compiled.
void fn_0057c354_tidy_use( std::string* text )
{
	text->~basic_string();
}

using nException::tBaseException;

// Defined in unsorted/fn_0053F000.cpp and unsorted/fn_0053D691.cpp.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::vector< nDatabase::tID >::~vector();

// HYPOTHESIS: the callback for the match event: keeps the event's value, gives the prepared
// missions the character's ID and asks the database to add them.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: tID::GetObjectID is tBaseException::GetFile
// (0x006fd600), tAsyncProcedure::fn_00719490 is tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x0057c354
void nAsyncMissionProcedures::tMatchCharacter::fn_0057c354( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMissionMatchEvent event;
	nDataStore::tInput input( buffer );
	input >> event;

	nDatabase::tID characterID = event.field_0c;
	field_308 = event.field_1c;
	( (fn_0053f22f_owner&)field_320 ).fn_0053f281( characterID );
	nLog::info << "MM (" << (int32u)( (tBaseException&)characterID ).tBaseException::GetFile() << "): Received MissionMatch" << nLog::report;

	fn_00719050();
	nStoredProcedureArguments::tAddPreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), field_320, true );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x33, &request );
}

// HYPOTHESIS: the callback for the answer to the request above: ends the procedure when the
// response's result is not zero (the character already has missions); otherwise keeps the missions
// that were stored and asks the database for their character.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490, 0x0058c2e1, 0x0055e877).
// FUNCTION: STARFLEETOP 0x0057c4ec
void nAsyncMissionProcedures::tMatchCharacter::fn_0057c4ec( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tAddPreparedMissionRequest::tAddPreparedMissionResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		nLog::info << "MM (" << (int32u)( (tBaseException&)field_320.GetCharacterID() ).tBaseException::GetFile() << "): already has missions." << nLog::report;
		vfunction3();
		return;
	}

	field_320.fn_0053edc7( *(const tPreparedMissions*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );

	fn_00719050();
	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ), false );
	( (std::vector< nDatabase::tID >&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).push_back( field_320.GetCharacterID() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
}
