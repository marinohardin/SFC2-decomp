// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_ChooseMissionProcedure.cpp
// Functions: 0x005783e5 to 0x0057a42f, 27 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#define PERFORMANCECOUNTER_NO_CONSTRUCTOR_BODY	// MATCH-ONLY: see Common/Timer/PerformanceCounter.h
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/MemberCallback.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_0053ec2d_Object.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/fn_00550344_owner.h"
#include "unsorted/fn_005505f1_Record.h"
#include "unsorted/fn_0055139d_owner.h"
#include "unsorted/fn_0057a69e_vector.h"
#include "unsorted/fn_0057a96e_owner.h"
#include "unsorted/fn_0057abc5_range.h"
#include "unsorted/fn_0057e0d4_relay.h"
#include "unsorted/fn_00581aaf_object.h"
#include "unsorted/fn_00585718_owner.h"
#include "unsorted/fn_00585c60_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "unsorted/nStoredProcedureArguments__tClearMissionEvent.h"
#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"
#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"
#include "unsorted/nStoredProcedureArguments__tSetMustPlayRequest.h"
#include "unsorted/nStoredProcedureArguments__tToggleTimeRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/nSwitch__tAddress__tStatusChangeInfo.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tTaskAssignTeams.h"
#include "unsorted/tgPrefsPart.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Defined in unsorted/fn_0057720D.cpp.
extern std::string g_00c38768;

// Defined in unsorted/fn_0053F000.cpp.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );

// MATCH-ONLY: declared only, so that they are called out of line (0x00552153, 0x005521be,
// 0x0054fb4d and 0x0053f4ea).
template<> std::vector<tAICharacterParameters>::vector( const std::vector<tAICharacterParameters>& );
template<> std::vector<tAICharacterParameters>::~vector();
template<> std::vector<tServCharacter>::vector( const std::vector<tServCharacter>& );
template<> std::vector<tServCharacter>::~vector();
// The same for 0x0048333e and 0x0053d691.
template<> std::vector<tShip>::~vector();
template<> std::vector<nDatabase::tID>::~vector();

namespace std {
// MATCH-ONLY: the definition is the one in unsorted/fn_0057A000.cpp (0x0057aa2e); declared here so
// this unit does not instantiate a second copy from the library header's template.
string operator+( const char* _L, const string& _R );
}

using nException::tBaseException;

// Assigns the mission's teams, then sends each other human of the teams the mission to accept, and
// starts the timer that waits for their answers; without other humans the procedure goes on at once.
// HYPOTHESIS: the meaning of 0x00585718's value (1 sends the mission's own string after "R-", in
// place of the team's) and of 0x00585c60's (the time the humans have, in milliseconds).
// MATCH-ONLY: validate() written out, and the casts reach the folded getters (0x006fd600,
// 0x00719490, 0x0055e60f), the vectors' erase (0x0042b0fd) and push_back (0x00550344) and the
// selection's assignment (0x005505f1) under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005783e5
void nAsyncMissionProcedures::tChooseMission::fn_005783e5()
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Assigning teams" << nLog::report;

	tTaskAssignTeams assignTeams( (int32)&field_580, (int32)field_44, (int32)this, (int32)&field_4f8 );
	assignTeams.fn_0057ea5b();
	( (fn_0042b0fd_owner&)field_528 ).clear();

	if( ( (fn_0053f25c_owner&)field_580 ).fn_0053f26c() <= 1 )
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "No other humans, so will skip sending mission lists" << nLog::report;
		fn_00578cc7();
	}
	else
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "Sending mission lists to other humans" << nLog::report;

		fn_00719360( 7 );
		field_568 = ( (fn_0053f25c_owner&)field_580 ).fn_0053f26c() - 1;
		int32 missionsSent = 0;
		int32 timeout = ( (fn_00585c60_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585c60();
		for( std::vector< tTeamInfo >::iterator team = field_340.field_0c.field_10.begin(); team != field_340.field_0c.field_10.end(); ++team )
		{
			nDatabase::tID id = team->field_60.field_0x1c;
			if( id.IsValid() && id != field_580.GetCharacterID() )
			{
				tServCharacter* character = fn_0057a3c5( id );
				if( !character )
				{
					nException::tValidationFailed failed( "iChar", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 370 );
					failed.ReportException();
				}
				else if( character->fn_0054340c() )
				{
					field_538.push_back( id );
					tSmartPtr<nSwitch::tAddress> address = field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38768, ( (fn_005430ad_owner*)character )->fn_005433a7() ) );

					std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection > selections;
					nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection selection;
					if( ( (fn_00585718_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585718() == 1 )
						( (fn_005505f1_Record&)selection ).fn_005505f1( (const fn_005505f1_Record*)&nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection( "R-" +field_340.field_0c.field_20, true ) );
					else
						( (fn_005505f1_Record&)selection ).fn_005505f1( (const fn_005505f1_Record*)&nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection( team->field_50, true ) );

					fn_00404e8a( fn_00404e8a( nLog::info, field_1e4 ) << "-> Sending to human " << (int32u)( (tBaseException&)id ).tBaseException::GetFile()
						<< " mission ", *(const std::string*)( (c_00427db2&)selection ).fn_0055e60f() ) << nLog::report;
					( (fn_00550344_owner&)selections ).fn_00550344( (int)&selection );

					nStoredProcedureArguments::tChooseMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), selections, timeout, true );
					field_1c->fn_00714020( address.Get(), 4, &request );
					++missionsSent;
				}
			}
		}

		if( missionsSent != field_568 )
		{
			nException::tValidationFailed failed( "missionsSent == fNumOtherHumanTeams", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 406 );
			failed.ReportException();
		}

		field_570->StartTimer( timeout, 0, field_574, 0 );
	}
}

// HYPOTHESIS: the callback of the timer at +0x570: the wait for the other humans is over. Those of
// the mission's teams that have not accepted (their IDs are not in the vector at +0x528) are
// reported and handed to 0x00579fcd, and the procedure goes on.
// MATCH-ONLY: the linker folded tID::GetObjectID with tBaseException::GetFile (0x006fd600); the
// cast reaches it under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005788c0
void nAsyncMissionProcedures::tChooseMission::fn_005788c0( unsigned long param_1 )
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Timed out waiting on humans accepting mission" << nLog::report;
	field_570->StopTimer();

	if( field_568 != 0 )
	{
		for( std::vector< tTeamInfo >::iterator i = field_340.field_0c.field_10.begin(); i != field_340.field_0c.field_10.end(); ++i )
		{
			nDatabase::tID id = i->field_60.field_0x1c;
			if( !id.IsValid() || id == field_580.GetCharacterID() )
				continue;

			bool found = false;
			for( std::vector< nDatabase::tID >::iterator j = field_528.begin(); j != field_528.end(); ++j )
			{
				if( *j == id )
				{
					found = true;
					break;
				}
			}

			tServCharacter* character = fn_0057a3c5( id );
			if( character && !found && character->fn_0054340c() )
			{
				fn_00404e8a( nLog::info, field_1e4 ) << "Human " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << " refused to reply" << nLog::report;
				fn_00579fcd( id );
			}
		}
	}

	fn_00578cc7();
}

// MATCH-ONLY: the call of 0x00579fcd in 0x00578aaf, whose copy of the ID the original expands with
// a call to tStreamable's copy constructor (0x00578cac): the forwarding calls take the compiler past
// its eight levels of inline expansion there, as in MetaClientShipPanel.cpp. What used up the
// original's inlining is not recovered.
class fn_00578aaf_caller : public nAsyncMissionProcedures::tChooseMission
{
public:
	__forceinline void fn_call1( const nDatabase::tID& id )	{ fn_call2( id ); }

protected:
	__forceinline void fn_call2( const nDatabase::tID& id )	{ fn_call3( id ); }
	__forceinline void fn_call3( const nDatabase::tID& id )	{ fn_call4( id ); }
	__forceinline void fn_call4( const nDatabase::tID& id )	{ fn_call5( id ); }
	__forceinline void fn_call5( const nDatabase::tID& id )	{ fn_call6( id ); }
	__forceinline void fn_call6( const nDatabase::tID& id )	{ fn_call7( id ); }
	__forceinline void fn_call7( const nDatabase::tID& id )	{ fn_00579fcd( id ); }
};

// HYPOTHESIS: the callback for a human's answer to the missions sent: one that accepts joins the
// vector at +0x528, one that does not is taken out of the mission; after the last answer the
// procedure goes on.
// MATCH-ONLY: the linker folded tID::GetObjectID with tBaseException::GetFile (0x006fd600); the
// casts reach it under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x00578aaf
void nAsyncMissionProcedures::tChooseMission::fn_00578aaf( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tChooseMissionRequest::tChooseMissionResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	nDatabase::tID id = response.field_14;
	fn_00404e8a( nLog::info, field_1e4 ) << "Received response from human " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << nLog::report;

	--field_568;
	if( !response.field_24 )
	{
		if( response.field_10 == -2 )
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "Human " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << " was being drafted by someone else" << nLog::report;
			fn_0057a08b( id );
		}
		else
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "Human " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << " chose to forfeit the challenge" << nLog::report;
			( (fn_00578aaf_caller*)this )->fn_call1( id );
		}
	}
	else
	{
		fn_0057a1c7( id, 0 );
		field_528.push_back( id );
	}

	if( field_568 == 0 )
	{
		field_570->StopTimer();
		fn_00578cc7();
	}
}

// The compiler's implicit copy constructor of tStreamable, called by the copy of the ID above.
// FUNCTION: STARFLEETOP 0x00578cac ??0tStreamable@nDataStore@@QAE@ABV01@@Z

// Assigns the mission's teams, once; when that leaves places for AI characters it asks the
// database to create them, otherwise it prepares the mission at once.
// HYPOTHESIS: the meaning of field_618 (the step has been taken).
// MATCH-ONLY: the casts reach the folded getter (0x00719490) and 0x00581aaf under the names the
// symbol table has; both tasks take their pointers as numbers.
// FUNCTION: STARFLEETOP 0x00578cc7
void nAsyncMissionProcedures::tChooseMission::fn_00578cc7()
{
	if( !field_618 )
	{
		field_618 = true;

		tTaskAssignTeams assignTeams( (int32)&field_580, (int32)field_44, (int32)this, (int32)&field_4f8 );
		if( assignTeams.fn_0057f4e3() )
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "Creating AIs for mission" << nLog::report;

			fn_00719360( 8 );
			nStoredProcedureArguments::tCreateAICharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ), field_4f8 );
			field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 4, &request );
		}
		else
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "No AIs need to be created for mission" << nLog::report;

			tTaskPrepareMatchedMission prepareMission( (int32)field_44, (int32)&field_580, (int32)&field_508, (int32)this );
			( (fn_00581aaf_object&)prepareMission ).fn_00581aaf();
			fn_00578f73();
		}
	}
}

// HYPOTHESIS: the callback for the answer to the request above: puts the created characters before
// the nearby ones, prepares the mission with them and asks for the ships.
// MATCH-ONLY: the casts reach the folded getter (0x0058c2e1), 0x0053f264 and 0x00581aaf under the
// names the symbol table has; fn_0054340c_owner is the vector's element under another name.
// FUNCTION: STARFLEETOP 0x00578e53
void nAsyncMissionProcedures::tChooseMission::fn_00578e53( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tCreateAICharactersRequest::tCreateAICharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1e4 ) << "Received created AIs" << nLog::report;

	( (fn_0053f25c_owner&)field_580 ).fn_0053f264()->insert(( (fn_0053f25c_owner&)field_580 ).fn_0053f264()->begin(),
		( (std::vector< fn_0054340c_owner >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->begin(),
		( (std::vector< fn_0054340c_owner >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->end() );

	tTaskPrepareMatchedMission prepareMission( (int32)field_44, (int32)&field_580, (int32)&field_508, (int32)this );
	prepareMission.fn_00581ac0( *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	( (fn_00581aaf_object&)prepareMission ).fn_00581aaf();
	fn_00578f73();
}

// Asks the database for the ships whose IDs are in the vector at +0x508.
// MATCH-ONLY: the casts reach the folded getter (0x00719490) and 0x005d2bdc under the names the
// symbol table has.
// FUNCTION: STARFLEETOP 0x00578f73
void nAsyncMissionProcedures::tChooseMission::fn_00578f73()
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Requesting freshest ships" << nLog::report;

	fn_00719360( 9 );
	nStoredProcedureArguments::tGetShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), field_508 );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2bdc().Get(), 3, &request );
}

// HYPOTHESIS: the callback for the answer to the request above: gives each ship to the team of the
// mission whose ID is the ship's (0x0055658b), then asks for the characters.
// MATCH-ONLY: the casts reach the folded getters (0x0058c2e1, 0x006fd600) and the ship vector's
// push_back (0x00483376) under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x00579034
void nAsyncMissionProcedures::tChooseMission::fn_00579034( const nDataStore::tBuffer* buffer )
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Received ships" << nLog::report;

	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	for( std::vector< tShip >::iterator ship = ( (std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->begin();
		ship != ( (std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->end(); ++ship )
	{
		for( std::vector< tPlayingTeamInfo >::iterator team = field_3b4.field_9c.begin(); team != field_3b4.field_9c.end(); ++team )
		{
			if( ship->fn_0055658b() == team->field_0x2c )
			{
				fn_00404e8a( nLog::info, field_1e4 ) << "RCVD Char " << (int32u)( (tBaseException&)team->field_0x2c ).tBaseException::GetFile()
					<< " ship " << (int32u)( (tBaseException&)ship->GetID() ).tBaseException::GetFile() << nLog::report;
				( (fn_00483376_owner*)&team->field_0x3c )->fn_00483376( (int)&*ship );
				break;
			}
		}
	}

	fn_005791af();
}

// Asks the database for the characters of the mission's teams.
// MATCH-ONLY: the casts reach the folded getter (0x00719490) and 0x005d2f20 under the names the
// symbol table has.
// FUNCTION: STARFLEETOP 0x005791af
void nAsyncMissionProcedures::tChooseMission::fn_005791af()
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Requesting characters for update" << nLog::report;

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ), false );
	for( std::vector< tPlayingTeamInfo >::iterator team = field_3b4.field_9c.begin(); team != field_3b4.field_9c.end(); ++team )
		const_cast< std::vector< nDatabase::tID >& >( request.fn_0055e877() ).push_back( team->field_0x2c );
	fn_00719360( 10 );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 9, &request );
}

// HYPOTHESIS: the callback for the answer to the request above: marks each character of the mission,
// the one the prepared missions belong to apart from the others, and writes them all back.
// MATCH-ONLY: validate() written out, since the casts reach the folded getters (0x006fd600,
// 0x0058c2e1, 0x00719490) and 0x0053f260 under the names the symbol table has; fn_005430ad_owner is
// the character's record under another name.
// FUNCTION: STARFLEETOP 0x005792ad
void nAsyncMissionProcedures::tChooseMission::fn_005792ad( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1e4 ) << "Received characters for update" << nLog::report;

	if( ( (tBaseException&)response ).tBaseException::GetFile() != 0 )
	{
		nException::tValidationFailed failed( "response.GetResult() == nSwitch::tResponse::kSuccess", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 659 );
		failed.ReportException();
	}

	bool found = false;
	std::vector< tServCharacter > characters( *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	for( std::vector< tServCharacter >::iterator character = characters.begin(); character != characters.end(); ++character )
	{
		if( character->GetID() == field_580.GetCharacterID() )
		{
			found = true;
			if( ( (fn_0053f25c_owner&)field_580 ).fn_0053f260() )
				( (fn_005430ad_owner*)character )->fn_005430b9( true );
			( (fn_005430ad_owner*)character )->fn_00543634();
		}
		else
			( (fn_005430ad_owner*)character )->fn_0054361f();
		( (fn_005430ad_owner*)character )->fn_00543bba();
	}

	if( !found )
	{
		nException::tValidationFailed failed( "found", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 687 );
		failed.ReportException();
	}

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 11 ) );
	request.fn_00553ba5( characters );
	fn_00719360( 11 );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 10, &request );
}

// HYPOTHESIS: the callback for the answer to the request above: sends the matched mission to each
// human of the mission's teams, message 2 to the host (the one the prepared missions belong to) and
// 3 to the others, and starts the timer that waits for their answers. The meaning of 0x00585c7b's
// value (the time they have, in milliseconds) is a guess.
// MATCH-ONLY: validate() written out, and the casts reach the folded getters (0x006fd600,
// 0x00719490) and the vector's erase (0x0042b0fd) under the names the symbol table has;
// fn_005430ad_owner is the character's record under another name.
// FUNCTION: STARFLEETOP 0x005794ec
void nAsyncMissionProcedures::tChooseMission::fn_005794ec( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1e4 ) << "Updated characters, now sending matched missions down" << nLog::report;

	if( ( (tBaseException&)response ).tBaseException::GetFile() != 0 )
	{
		nException::tValidationFailed failed( "response.GetResult() == nSwitch::tResponse::kSuccess", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 709 );
		failed.ReportException();
	}

	field_518.clear();
	( (fn_0042b0fd_owner&)field_548 ).clear();
	( (fn_0042b0fd_owner&)field_558 ).clear();
	field_56c = 0;
	fn_00719050();

	int32 timeout = ( (fn_00585c60_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585c7b() + 2000;
	for( std::vector< tPlayingTeamInfo >::iterator team = field_3b4.field_9c.begin(); team != field_3b4.field_9c.end(); ++team )
	{
		tServCharacter* character = fn_0057a3c5( team->field_0x2c );
		if( !character )
		{
			nException::tValidationFailed failed( "iChar", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 733 );
			failed.ReportException();
		}
		else if( character->fn_0054340c() )
		{
			tSmartPtr<nSwitch::tAddress> address = field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38768, ( (fn_005430ad_owner*)character )->fn_005433a7() ) );
			nStoredProcedureArguments::tPushMatchedMission request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 12 ), field_3b4, timeout );
			if( team->field_0x2c == field_580.GetCharacterID() )
			{
				fn_00404e8a( nLog::info, field_1e4 ) << "Informing host " << (int32u)( (tBaseException&)team->field_0x2c ).tBaseException::GetFile() << nLog::report;
				field_1c->fn_00714020( address.Get(), 2, &request );
			}
			else
			{
				fn_00404e8a( nLog::info, field_1e4 ) << "Informing human " << (int32u)( (tBaseException&)team->field_0x2c ).tBaseException::GetFile() << nLog::report;
				field_1c->fn_00714020( address.Get(), 3, &request );
			}
		}
	}

	field_578->StartTimer( ( (fn_00585c60_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585c7b(), 0, field_57c, 0 );
}

// HYPOTHESIS: the callback of the timer at +0x578: the wait for the play responses is over. When
// answers are missing, the IDs of the mission's teams that are not among those received (+0x548) go
// into the vector at +0x558; the battle starts if at least one team did answer, otherwise the
// procedure goes to slot 2 of its vftable.
// MATCH-ONLY: the linker folded tID::GetObjectID with tBaseException::GetFile (0x006fd600); the
// casts reach it and 0x0053f26c under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x0057987e
void nAsyncMissionProcedures::tChooseMission::fn_0057987e( unsigned long param_1 )
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Timed out waiting on play responses" << nLog::report;
	bool found = false;
	field_578->StopTimer();

	if( field_56c < ( (fn_0053f25c_owner&)field_580 ).fn_0053f26c() )
	{
		for( std::vector< tPlayingTeamInfo >::iterator team = field_3b4.field_9c.begin(); team != field_3b4.field_9c.end(); ++team )
		{
			std::vector< nDatabase::tID >::iterator i;
			for( i = field_548.begin(); i != field_548.end(); ++i )
			{
				if( ( (tBaseException&)*i ).tBaseException::GetFile() == ( (tBaseException&)team->field_0x2c ).tBaseException::GetFile() )
					break;
			}

			if( i == field_548.end() )
				field_558.push_back( team->field_0x2c );
			else
				found = true;
		}

		if( !found )
		{
			vfunction3();
			return;
		}
	}

	fn_00579add();
}

// HYPOTHESIS: the element of the vector at +0x518, an address and the number of the message sent
// to it; the vector's functions know it as fn_0057a66b_value.
class fn_00579960_value
{
public:
	fn_00579960_value( const nSwitch::tAddress& address, int32 message ) : field_0( address ), field_48( message ) {}

	nSwitch::tAddress field_0;
	int32 field_48;
};

// HYPOTHESIS: the callback for the answer to the matched mission: keeps the address, the message
// number and the ID it holds, and starts the battle once every human has answered.
// MATCH-ONLY: the casts reach the response's folded getters (0x0055139d, 0x005e8f21, 0x005e8f25,
// 0x006fd600) and the vector's push_back (0x0057a69e) under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x00579960
void nAsyncMissionProcedures::tChooseMission::fn_00579960( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tPushMatchedMission::tResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1e4 ) << "Received play response from human "
		<< (int32u)( (tBaseException&)( (fn_0055139d_owner&)response ).fn_0055139d() ).tBaseException::GetFile() << nLog::report;

	++field_56c;
	fn_00579960_value value( *(nSwitch::tAddress*)( (tHexPoint&)response ).fn_005e8f21(), ( (fn_005e89fd_layout&)response ).fn_005e8f25() );
	( (fn_0057a69e_vector&)field_518 ).fn_0057a69e( (const fn_0057a66b_value&)value );
	field_548.push_back( ( (fn_0055139d_owner&)response ).fn_0055139d() );

	if( field_56c == ( (fn_0053f25c_owner&)field_580 ).fn_0053f26c() )
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "All humans have replied ready!" << nLog::report;
		field_578->StopTimer();
		fn_00579add();
	}
}

// Starts the battle, once: sends the final message to every address that answered, with the IDs of
// the teams that did not.
// HYPOTHESIS: the meaning of field_619 (the step has been taken) and field_61a (it is complete).
// MATCH-ONLY: the casts reach the folded getters (0x00719490, 0x00598e8d) and the relay's address
// under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x00579add
void nAsyncMissionProcedures::tChooseMission::fn_00579add()
{
	if( !field_619 )
	{
		field_619 = true;

		fn_00404e8a( nLog::info, field_1e4 ) << "Starting battle at hex(" << field_270.fn_00539f04() << "," << field_270.fn_00539f50() << ")" << nLog::report;
		fn_0057a1c7( field_580.GetCharacterID(), 0 );
		vfunction3();

		if( ( (fn_00585c60_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585cb1() )
		{
			nStoredProcedureArguments::tToggleTimeRequest request( false );
			field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetClockRelayAddress().Get(), 3, &request );
		}

		nStoredProcedureArguments::tReadyToPlayRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 13 ), 0, field_558 );
		for( fn_00579960_value* i = (fn_00579960_value*)field_518.begin(); i != (fn_00579960_value*)field_518.end(); ++i )
		{
			fn_00404e8a( nLog::info, field_1e4 ) << "Sending FINAL go play message" << nLog::report;
			field_1c->fn_00714020( &i->field_0, i->field_48, &request );
			Sleep( 4000 );
		}
		field_61a = true;
	}
}

// The SDK's template destructor, which Common/Callback.h leaves to the units that need it.
template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// Defined in unsorted/fn_0057A000.cpp (0x0057aab3 and 0x0057aad9).
template< typename tParam, typename tClass >
tMemberCallback< tClass, tParam > CreateCallback( tClass* object, void (tClass::*func)( tParam result ) );
template< typename tnRange, typename tnFunction >
void fn_0057aad9( const tnRange& range, const tnFunction& function );

// HYPOTHESIS: a range made from the whole vector: a pair of its ends.
// MATCH-ONLY: the other two structs are the same range where the compiler left the pair's
// constructor out of line (0x0057abc5); the step between them takes the ends by value, which gives
// the original's order of loads and stores.
struct fn_00579ca9_range : public std::pair< const nDatabase::tID*, const nDatabase::tID* >
{
	fn_00579ca9_range( const std::vector< nDatabase::tID >& ids )
		: std::pair< const nDatabase::tID*, const nDatabase::tID* >( ids.begin(), ids.end() )
	{}
};

struct fn_00579ca9_called_ends : public fn_0057abc5_range
{
	fn_00579ca9_called_ends( const nDatabase::tID* first, const nDatabase::tID* last )
		: fn_0057abc5_range( first, last )
	{}
};

struct fn_00579ca9_called_range : public fn_00579ca9_called_ends
{
	fn_00579ca9_called_range( const std::vector< nDatabase::tID >& ids )
		: fn_00579ca9_called_ends( ids.begin(), ids.end() )
	{}
};

typedef void (fn_0057a96e_owner::*fn_00579ca9_function)( const nDatabase::tID& id );

// MATCH-ONLY: the callback 0x0057aab3 returns, under a name of its own: VC6 emits its destructor
// here for the unwinding, and under tMemberCallback's name it would stand beside the one
// unsorted/fn_0057A000.cpp defines for 0x0057aba9 (the original has one body, 0x0057aad2, for both).
struct fn_00579ca9_callback : public tCallback< const nDatabase::tID& >
{
	virtual ~fn_00579ca9_callback() {}
	virtual void Callback( const nDatabase::tID& id );
	virtual void operator()( const nDatabase::tID& id );

	fn_0057a96e_owner*	field_04;
	fn_00579ca9_function	field_08;
};
typedef tMemberCallback< fn_0057a96e_owner, const nDatabase::tID& > fn_00579ca9_member_callback;
typedef fn_00579ca9_member_callback (*fn_0057aab3_function)( fn_0057a96e_owner*, fn_00579ca9_function );
typedef fn_00579ca9_callback (*fn_00579ca9_create)( fn_0057a96e_owner*, fn_00579ca9_function );
#define CREATE_CALLBACK( object, func ) \
	(const fn_00579ca9_member_callback&)( (fn_00579ca9_create)(fn_0057aab3_function)CreateCallback )( (fn_0057a96e_owner*)object, (fn_00579ca9_function)func )

// Sends the event that clears the mission of the ID at +0x1d4 and, when the battle has not started,
// clears the mission lists of other characters (0x00579ed9): those at +0x538 before the teams are
// assigned, those at +0x548 and +0x558 after.
// HYPOTHESIS: vfunction5 by its place in the vftable.
// MATCH-ONLY: the casts reach 0x0057aab3, 0x0057aad9 and 0x0057abc5 under the names the symbol table
// has: fn_0057a96e_owner is this class, fn_0057abc5_range the pair.
// FUNCTION: STARFLEETOP 0x00579ca9
void nAsyncMissionProcedures::tChooseMission::vfunction5()
{
	if( field_1d4.IsValid() )
	{
		nStoredProcedureArguments::tClearMissionEvent event;
		event.field_0c = field_1d4;
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 5, &event );
	}

	if( !field_61a )
	{
		if( !field_618 )
		{
			fn_0057aad9( (const std::pair< const nDatabase::tID*, const nDatabase::tID* >&)fn_00579ca9_range( field_538 ), CREATE_CALLBACK( this, &nAsyncMissionProcedures::tChooseMission::fn_00579ed9 ) );
		}
		else
		{
			fn_0057aad9( (const std::pair< const nDatabase::tID*, const nDatabase::tID* >&)fn_00579ca9_range( field_548 ), CREATE_CALLBACK( this, &nAsyncMissionProcedures::tChooseMission::fn_00579ed9 ) );
			fn_0057aad9( (const std::pair< const nDatabase::tID*, const nDatabase::tID* >&)fn_00579ca9_called_range( field_558 ), CREATE_CALLBACK( this, &nAsyncMissionProcedures::tChooseMission::fn_00579ed9 ) );
		}
	}

	fn_00404e8a( nLog::info, field_1e4 ) << "Finished CM" << nLog::report;
}

// HYPOTHESIS: the callback for the address's status changes: when the value at +4 is 1, it
// logs and tells the relay.
// FUNCTION: STARFLEETOP 0x00579e4c
void nAsyncMissionProcedures::tChooseMission::fn_00579e4c( nSwitch::tAddress::tStatusChangeInfo info )
{
	if( info.field_0 && info.field_0.Get()->fn_00717a90() )
	{
		switch( info.field_4 )
		{
		case 1:
			fn_00404e8a( nLog::info, field_1e4 ) << "Has disconnected -> Ending..." << nLog::report;
			( (fn_0057e0d4_relay*)field_48 )->fn_slot12( field_40 );
			break;
		}
	}
}

// Clears the mission list of the character with this ID: sends it message 5, which has no content.
// MATCH-ONLY: the casts reach the folded getter (0x006fd600) and 0x005433a7 under the names the
// symbol table has.
// FUNCTION: STARFLEETOP 0x00579ed9
void nAsyncMissionProcedures::tChooseMission::fn_00579ed9( const nDatabase::tID& id )
{
	fn_00404e8a( nLog::info, field_1e4 ) << "Clearing mission list for " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << nLog::report;

	tServCharacter* character = fn_0057a3c5( id );
	if( character )
	{
		tSmartPtr<nSwitch::tAddress> address = field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38768, ( (fn_005430ad_owner*)character )->fn_005433a7() ) );
		field_1c->fn_00714000( address.Get(), 5, NULL );
	}
}

// HYPOTHESIS: takes the character with this ID out of the mission: one human fewer to wait for.
// MATCH-ONLY: the casts reach 0x0053f26c and 0x0053f2d6 under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x00579fcd
void nAsyncMissionProcedures::tChooseMission::fn_00579fcd( nDatabase::tID id )
{
	fn_00579ed9( id );
	fn_0057a1c7( id, 0 );
	( (fn_0053f25c_owner&)field_580 ).fn_0053f2d6( ( (fn_0053f25c_owner&)field_580 ).fn_0053f26c() - 1 );
	fn_0057a2d6( id );
	fn_0057a0fd( id );
}

// HYPOTHESIS: one human fewer to wait for, then 0x0057a0fd on the ID.
// MATCH-ONLY: the casts reach 0x0053f26c and 0x0053f2d6 under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x0057a08b
void nAsyncMissionProcedures::tChooseMission::fn_0057a08b( nDatabase::tID id )
{
	( (fn_0053f25c_owner&)field_580 ).fn_0053f2d6( ( (fn_0053f25c_owner&)field_580 ).fn_0053f26c() - 1 );
	fn_0057a0fd( id );
}

// HYPOTHESIS: takes the character with this ID out of its team, unless the prepared missions belong
// to it: clears the ID in the team's slot and puts the slot among the open ones (+0x4e8).
// MATCH-ONLY: the casts reach the function that clears the ID (0x006fa450, folded with
// tgPrefsPart::mActivate) and the vector's push_back (0x00488e86) under the names the symbol table
// has.
// FUNCTION: STARFLEETOP 0x0057a0fd
void nAsyncMissionProcedures::tChooseMission::fn_0057a0fd( nDatabase::tID id )
{
	if( id == field_580.GetCharacterID() )
		return;

	for( std::vector< tTeamInfo >::iterator team = field_340.field_0c.field_10.begin(); team != field_340.field_0c.field_10.end(); ++team )
	{
		if( id == team->field_60.field_0x1c )
		{
			( (tgPrefsPart&)team->field_60.field_0x1c ).tgPrefsPart::mActivate();
			fn_0053ec2d_Object openSlot( team->field_60.field_0xc, true );
			( (fn_00488e86_owner&)field_4e8 ).fn_00488e86( (int)&openSlot );
			break;
		}
	}
}

// HYPOTHESIS: has the database set the must-play flag of a character.
// MATCH-ONLY: the cast reaches 0x005d2d7e under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x0057a1c7
void nAsyncMissionProcedures::tChooseMission::fn_0057a1c7( nDatabase::tID id, bool param_2 )
{
	if( id.IsValid() )
	{
		nStoredProcedureArguments::tSetMustPlayRequest request( id, param_2 );
		field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e().Get(), 0x1c, &request );
	}
}

// FUNCTION: STARFLEETOP 0x0057a272
void nAsyncMissionProcedures::tChooseMission::fn_0057a272( std::vector<tPoliticalTensionMatrix::tPoliticalTensionVector>::iterator& position )
{
	// 0x005434a3 returns the character's dword at +0x110.
	const int value = ( (fn_005430ad_owner*)&field_74 )->fn_005434a3();
	for( position = field_200.field_0x48.begin(); position != field_200.field_0x48.end(); ++position )
	{
		if( value == position->field_0xc )
			return;
	}

	nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 1063 );
	failed.ReportException();
}

// Reports that the character with this ID forfeits the mission.
// HYPOTHESIS: the two numbers of the prepared missions are the coordinates of the hex.
// MATCH-ONLY: the casts reach the folded getter (0x006fd600), 0x0053f273 and 0x0053f27a under the
// names the symbol table has.
// FUNCTION: STARFLEETOP 0x0057a2d6
void nAsyncMissionProcedures::tChooseMission::fn_0057a2d6( nDatabase::tID id )
{
	if( id.IsValid() )
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "Forfeit character " << (int32u)( (tBaseException&)id ).tBaseException::GetFile() << nLog::report;

		nStoredProcedureArguments::tForfeitEvent event( id, ( (fn_0053f25c_owner&)field_580 ).fn_0053f273(), ( (fn_0053f25c_owner&)field_580 ).fn_0053f27a() );
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 4, &event );
	}
}

// The character of the prepared missions with this ID, or NULL.
// MATCH-ONLY: the casts reach 0x0053f264 under the name the symbol table has; fn_0054340c_owner is
// the character's record under another name, and slot 12 of its vftable gives the ID.
// FUNCTION: STARFLEETOP 0x0057a3c5
tServCharacter* nAsyncMissionProcedures::tChooseMission::fn_0057a3c5( nDatabase::tID id )
{
	for( std::vector< fn_0054340c_owner >::iterator character = ( (fn_0053f25c_owner&)field_580 ).fn_0053f264()->begin();
		character != ( (fn_0053f25c_owner&)field_580 ).fn_0053f264()->end(); ++character )
	{
		if( character->vfunction12() == id )
			return (tServCharacter*)character;
	}

	return NULL;
}

// FUNCTION: STARFLEETOP 0x0057a42f
std::vector<tPoliticalTensionMatrix::tPoliticalTensionVector>::iterator nAsyncMissionProcedures::tChooseMission::fn_0057a42f( int value )
{
	for( std::vector<tPoliticalTensionMatrix::tPoliticalTensionVector>::iterator position = field_200.field_0x48.begin(); position != field_200.field_0x48.end(); ++position )
	{
		if( position->field_0xc == value )
			return position;
	}

	nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_ChooseMissionProcedure.cpp", 1124 );
	failed.ReportException();
	return NULL;
}
