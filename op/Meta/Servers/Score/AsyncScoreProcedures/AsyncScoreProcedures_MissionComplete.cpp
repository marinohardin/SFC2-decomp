#include <sstream>
#include <string>
#include <time.h>
#include <vector>

#include "Common/Settings.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncScoreProcedures__tMissionComplete.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
#include "unsorted/nStoredProcedureArguments__tReadyToPlayRequest__tResponse.h"
#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"
#include "unsorted/nStoredProcedureArguments__tToggleTimeRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/fn_005a2b4a_owner.h"
#include "unsorted/fn_005A4173_Owner.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tSpecEntry.h"

namespace std {
// MATCH-ONLY: the definition is the one in unsorted/fn_0057A000.cpp (0x0057aa2e); declared here so
// this unit does not instantiate a second, different copy from the library header's template.
string operator+( const char* _L, const string& _R );
}

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// HYPOTHESIS: 0x00739f20 takes and returns a double (an exponential, from its use here).
double fn_00739f20(double x);

// HYPOTHESIS: 0x0059e496 turns a rank into the last part of a settings key (from the key it is
// appended to); its argument type is not known.
std::string __stdcall fn_0059e496(long rank);

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the mission's results: keeps them, sends the clock its request and asks for the
// characters of the teams that took part.
// MATCH-ONLY: the check is validate() written out, because its text names the response's members
// (fWasHost, fMissionCompleteResults, fTeamMissionCompleteResults), which the shared headers
// still call m_2c, m_30 and m_20.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490)
// and tID::GetObjectID with nException::tBaseException::GetFile (0x006fd600); the casts call them
// under those names.
// HYPOTHESIS: each team's result holds a tID at 0x10 (fPad_04[3]), as in 0x00551605.
// FUNCTION: STARFLEETOP 0x0059cb25
void nAsyncScoreProcedures::tMissionComplete::fn_0059cb25( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tReadyToPlayRequest::tResponse missionComplete;
	nDataStore::tInput input( pBuffer );
	input >> missionComplete;
	if( !missionComplete.m_2c && missionComplete.m_30.m_20.size() > 1 )
	{
#line 100
		nException::tValidationFailed failed( "! ( ( ! missionComplete.fWasHost ) && ( missionComplete.fMissionCompleteResults.fTeamMissionCompleteResults.size() > 1 ) )", __FILE__, __LINE__ );
#line 76
		failed.ReportException();
	}
	if( !missionComplete.m_2c && missionComplete.m_30.m_20.size() > 1 )
		missionComplete.fn_00551605();

	field_58 = missionComplete.m_30;
	field_88 = missionComplete.m_0c;
	field_98 = missionComplete.m_1c;
	field_a8 = missionComplete.m_2c;

	std::stringstream stream;
	fn_00404e8a( stream << "MC (" << (int32u)( (nException::tBaseException&)field_88 ).tBaseException::GetFile() << ":", field_98 )
		<< ( field_a8 ? ") hosted" : ") reports" ) << " battle at hex(" << field_58.m_0c.fn_0055f269() << "," << field_58.m_0c.fn_005e8f21() << ") ";
	field_44 = stream.str();
	fn_00404e8a( nLog::info, field_44 ) << "Processing..." << nLog::report;

	if( ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A41a9() )
	{
		nStoredProcedureArguments::tToggleTimeRequest request( true );
		field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetClockRelayAddress().Get(), 3, &request );
	}

	if( field_a8 )
	{
		field_228.fn_0054815d( 0 );
		field_228.fn_00548167( time( NULL ) );
		field_228.fn_00548171( field_88 );
		field_228.fn_00548192( field_58.m_20.size() );
		field_228.fn_005481ab( field_58 );
	}

	fn_00719050();
	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), false );
	for( std::vector< tObject_0053d20b >::iterator i = field_58.m_20.begin(); i != field_58.m_20.end(); ++i )
		const_cast< std::vector< nDatabase::tID >& >( request.fn_0055e877() ).push_back( *reinterpret_cast< const nDatabase::tID* >( &i->fPad_04[3] ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}

#include "Source/entity/entity_physical.h"	// tPhysicalEntity, whose name 0x00413c68 has
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00585e3e_owner.h"
#include "unsorted/fn_005a325d_owner.h"
#include "unsorted/fn_005a506d_owner.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/fn_005cefe0_owner.h"
#include "unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tClientCharacter.h"	// tObject_00543551, whose name 0x0054a61d and 0x0054a8c8 have
#include "unsorted/tIdiom.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// Defined in unsorted/fn_00551F45.cpp.
template<> std::vector< tServCharacter >& std::vector< tServCharacter >::operator=( const std::vector< tServCharacter >& _X );
// The mission relay's name, in unsorted/fn_0059C7C4.cpp.
extern std::string g_00c387f8;
// Defined below.
long __stdcall fn_0059e71f(long rank);
double __stdcall fn_0059e7f6(double x, double scale);

// The callback for the characters of the teams: gives each its prestige, rank and medals from its
// team's result, rates the characters against each other when field_a8 is set, and writes them back.
// HYPOTHESIS: the elements of the results' vector are tTeamMissionCompleteResults (the same size,
// and the identifier at +0x10); what its scalars mean is read from their use here.
// MATCH-ONLY: the casts call folded or shared functions under the names the symbol table has.
// MATCH-ONLY: 0x0059e71f and 0x0059e7f6 are members (the original loads ecx with this for each call),
// but they are claimed as free __stdcall functions; the unions call them as members under the names
// they are claimed by. Once they are claimed as members the unions go.
// FUNCTION: STARFLEETOP 0x0059cf14
void nAsyncScoreProcedures::tMissionComplete::fn_0059cf14( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	field_ac = (const std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	if( !( field_ac.size() > 0 ) )
#line 164
		throw nException::tBaseException( "Could not get character(s) for update (mission complete)", __FILE__, __LINE__ );
#line 154

	if( field_a8 )
	{
		fn_00404e8a( nLog::info, field_44 ) << "Updating character and AI teams" << nLog::report;
		fn_00404e8a( nLog::info, field_44 ) << "=========== TEAMS ===========" << nLog::report;
		for( tTeamMissionCompleteResults* team = (tTeamMissionCompleteResults*)field_58.m_20.begin(); team != (tTeamMissionCompleteResults*)field_58.m_20.end(); ++team )
			fn_00404e8a( nLog::info, field_44 ) << "Team Slot: " << (long)team->field_0xc << " ID: " << (int32u)( (nException::tBaseException&)team->field_0x10 ).tBaseException::GetFile() << nLog::report;
	}
	else
		fn_00404e8a( nLog::info, field_44 ) << "Updating character" << nLog::report;

	for( tTeamMissionCompleteResults* team = (tTeamMissionCompleteResults*)field_58.m_20.begin(); team != (tTeamMissionCompleteResults*)field_58.m_20.end(); ++team )
	{
		std::vector< tServCharacter >::iterator character;
		for( character = field_ac.begin(); character != field_ac.end(); ++character )
		{
			if( character->GetID() == team->field_0x10 )
				break;
		}
		if( character == field_ac.end() )
			continue;
		if( field_a8 && character->GetID() != field_88 && character->fn_0054340c() )
			continue;

		( (fn_005430ad_owner*)character )->fn_0054360a();
		( (fn_005430ad_owner*)character )->fn_00543bdd( false );

		if( team->field_0x4c != 0 )
		{
			if( team->field_0x4c == -1 )
			{
				( (fn_005430ad_owner*)character )->fn_00543b68( "" );
				( (fn_005430ad_owner*)character )->fn_00543b31( 0 );
			}
			else
			{
				( (fn_005430ad_owner*)character )->fn_00543b68( team->field_0x3c );
				( (fn_005430ad_owner*)character )->fn_00543b31( team->field_0x4c );
			}
		}

		int missionPrestige = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4173();
		int earned = team->field_0x34 + team->field_0x38 + missionPrestige;
		int oldPrestige = ( (tObject_00543551*)character )->fn_0054a8c8();
		int prestige = earned + oldPrestige;
		prestige = 0 > prestige ? 0 : prestige;
		( (fn_005430ad_owner*)character )->fn_005439e4( prestige );

		int oldTotal = ( (tObject_00543551*)character )->fn_0054a61d();
		int oldRank = fn_0059e793( oldTotal );
		int total = earned + oldTotal;
		total = 0 > total ? 0 : total;
		( (fn_005430ad_owner*)character )->fn_005439f3( total );

		int newRank = fn_0059e793( ( (tObject_00543551*)character )->fn_0054a61d() );
		if( newRank != oldRank )
		{
			( (fn_005430ad_owner*)character )->fn_00543720( newRank );
			std::string rankName = fn_0059e496( ( (tPhysicalEntity*)character )->tPhysicalEntity::vfunction34() );
			int bonus = 0;
			if( newRank > oldRank )
			{
				union { long ( __stdcall* claimed )( long ); long ( tMissionComplete::* member )( long ); } rankBonus = { ::fn_0059e71f };
				bonus = ( this->*rankBonus.member )( newRank );
				tIdiom news = ( (fn_005a506d_owner*)( (fn_005a325d_owner*)field_54 )->fn_005a325d() )->fn_005a4eac( ( (fn_005430ad_owner*)character )->fn_00543459(), rankName, bonus );
				fn_005a616c_class().fn_005a61c0( news, 0, 3, 3, 0 );
				fn_005cefe0_owner().fn_005cef7e( news.fn_005d392a( 0 ), character->GetID(), 1, 0 );
			}
			fn_0059efe8( character->GetID(), newRank );
			( (fn_005430ad_owner*)character )->fn_005439e4( prestige + bonus );
		}

		if( team->field_0x50 != 0 )
			fn_0059edcc( character->GetID(), team->field_0x50 );
		( (fn_005430ad_owner*)character )->fn_00543a11( fn_0059e81b( team->field_0x30 ) );

		long eventID = team->field_0x54;
		if( eventID != 0 )
		{
			nStoredProcedureArguments::tDisplayCampaignEvent event( eventID, ( (fn_005430ad_owner*)character )->fn_005434a3() );
			tSmartPtr< nSwitch::tAddress > address = field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c387f8, ( (fn_005430ad_owner*)character )->fn_005433a7() ) );
			field_1c->fn_00714020( address.Get(), 7, &event );
		}
	}

	if( field_a8 )
	{
		for( std::vector< tServCharacter >::iterator i = field_ac.begin(); i != field_ac.end(); ++i )
		{
			for( std::vector< tServCharacter >::iterator j = field_ac.begin(); j != field_ac.end(); ++j )
			{
				if( !( i->GetID() == j->GetID() ) )
				{
					int otherRating = ( (fn_005430ad_owner*)j )->fn_0054349c();
					int difference = otherRating - ( (fn_005430ad_owner*)i )->fn_0054349c();
					union { double ( __stdcall* claimed )( double, double ); double ( tMissionComplete::* member )( double, double ); } curve = { ::fn_0059e7f6 };
					double expected = ( this->*curve.member )( difference, ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4238() );
					double factor = ( (fn_00585e3e_owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_00585e3e();
					( (fn_005430ad_owner*)i )->fn_00543bab( (int)( ( ( (fn_005430ad_owner*)i )->fn_005434aa() - expected ) * factor ) );
				}
			}
		}
	}

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ) );
	fn_00719050();
	request.fn_00553ba5( field_ac );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 10, &request );
}

// The callback for the characters written back: drops those that pass the test 0x0054340c and are
// not field_88, hands the rest on and, when field_a8 is set, asks for the political tension matrix.
// MATCH-ONLY: the check is validate() written out, because its text names the member
// (fUpdateCharactersResponse), which the shared header still calls field_460.
// MATCH-ONLY: the exe folds the getter of the response's characters (+0x20) with
// tSpecEntry::fn_0055d2b3 (0x0055d2b3), and the vector's erase is claimed on fn_0054340c_owner, the
// same element under another name; the casts call them under those names.
// FUNCTION: STARFLEETOP 0x0059d5a8
void nAsyncScoreProcedures::tMissionComplete::fn_0059d5a8( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_460;
	if( field_460.GetResult() != nSwitch::tResponse::kSuccess )
	{
#line 370
		nException::tValidationFailed failed( "fUpdateCharactersResponse.GetResult() == nSwitch::tResponse::kSuccess", __FILE__, __LINE__ );
#line 281
		failed.ReportException();
	}
	if( field_460.GetResult() != nSwitch::tResponse::kSuccess )
	{
		vfunction3();
		return;
	}

	std::vector< tServCharacter >::iterator i = ( (std::vector< tServCharacter >&)( (tSpecEntry&)field_460 ).fn_0055d2b3() ).begin();
	while( i != ( (std::vector< tServCharacter >&)( (tSpecEntry&)field_460 ).fn_0055d2b3() ).end() )
	{
		if( i->fn_0054340c() && i->GetID() != field_88 )
			i = (tServCharacter*)( (std::vector< fn_0054340c_owner >&)( (tSpecEntry&)field_460 ).fn_0055d2b3() ).erase( (fn_0054340c_owner*)i );
		else
			++i;
	}
	fn_0059e8bf( (std::vector< tServCharacter >&)( (tSpecEntry&)field_460 ).fn_0055d2b3() );

	if( field_a8 )
	{
		fn_00719050();
		nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ) );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x13, &request );
	}
	else
	{
		vfunction3();
		fn_0059ec64();
	}
}

// The callback for the political tension matrix: hands it to field_cc and asks for the map hex the
// mission was on.
// MATCH-ONLY: the exe folds the getter of the response's matrix (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x0059d737
void nAsyncScoreProcedures::tMissionComplete::fn_0059d737( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
	field_cc.fn_0054e4dc( (unsigned long)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	fn_00719050();
	nStoredProcedureArguments::tMetaMapHexRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), field_58.m_0c );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xa, &request );
}

// The callback for the map hex: keeps it, also in the battle's record when field_a8 is set, and
// sends the map the request to process the battle.
// FUNCTION: STARFLEETOP 0x0059d857
void nAsyncScoreProcedures::tMissionComplete::fn_0059d857( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
	field_130 = response.m_10;
	if( field_a8 )
		field_228.fn_0054819c( field_130 );
	int32 value = fn_0059dac4();
	fn_00719050();
	nStoredProcedureArguments::tProcessBattleRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), field_58.m_0c, value, field_204, field_208, false );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x17, &request );
}

// FUNCTION: STARFLEETOP 0x0059d9a9
void nAsyncScoreProcedures::tMissionComplete::fn_0059d9a9( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequestResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;
#line 468
	validate( response.GetResult() == nSwitch::tResponse::kSuccess );
#line 354
	vfunction3();
	fn_0059ec64();
	if( field_a8 )
	{
		nStoredProcedureArguments::tStoreBattleResultRequest request( field_228 );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x41, &request );
	}
}

#include "unsorted/fn_0053baaf.h"

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// Defined in unsorted/fn_005D913F.cpp.
void fn_005d987d( tMetaMapHex* param_1, int param_2, float* param_3, int* param_4 );

// Decides the battle for the hex: which race attacked it, which defended it and how each did.
// HYPOTHESIS: the result is 0 for a draw, 1 when the attackers win and 4 when the defenders do;
// field_200 is the hex's race, field_204 and field_20c the highest attacker's race and result,
// field_208 and field_210 the highest defender's (from the messages it logs). Race 0x17 is the
// neutral one and -1 none.
// MATCH-ONLY: the hex's values are read as integers, though tMetaMapHex.h's map holds floats.
// FUNCTION: STARFLEETOP 0x0059dac4
int32 nAsyncScoreProcedures::tMissionComplete::fn_0059dac4()
{
	float defenderTension = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A41c4();
	( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A41e6();

	field_204 = -1;
	field_208 = -1;
	field_20c = -1.0f;
	field_210 = -1.0f;

	tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tension;
	std::vector< tServCharacter >::iterator i;
	{
		int race = 0x17;
		float highScore = 0.0f;
		bool human = false;
		for( i = field_ac.begin(); i != field_ac.end(); ++i )
		{
			fn_00404e8a( nLog::info << "Hex Race Battle. Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
				<< ", is a human=" << i->fn_0054340c()
				<< ", and race=" << ( (fn_005430ad_owner*)i )->fn_005434a3()
				<< ", had a result=" << ( (fn_005430ad_owner*)i )->fn_005434aa()
				<< ", the current high score is=" << highScore << nLog::report;
			if( ( (fn_005430ad_owner*)i )->fn_005434aa() > highScore )
			{
				highScore = ( (fn_005430ad_owner*)i )->fn_005434aa();
				race = ( (fn_005430ad_owner*)i )->fn_005434a3();
				if( i->fn_0054340c() == true )
					human = true;
			}
			else if( ( (fn_005430ad_owner*)i )->fn_005434aa() == highScore && i->fn_0054340c() == true && !human )
			{
				highScore = ( (fn_005430ad_owner*)i )->fn_005434aa();
				race = ( (fn_005430ad_owner*)i )->fn_005434a3();
				human = true;
			}
		}
		fn_005d987d( &field_130, race, (float*)&field_200, NULL );
	}

	int hexEmpire = *(const int*)&field_130.fn_0053a2fc().find( 0 )->second;
	int hexCartel = *(const int*)&field_130.fn_0053a2fc().find( 1 )->second;
	nLog::info << "Hex Race Battle. fHexRace= " << (int)field_200 << ", and hexEmpire=" << hexEmpire
		<< ", and hexCartel=" << hexCartel << nLog::report;

	int32 result;
	if( field_200 == 0x17 )
	{
		bool draw = false;
		field_208 = 0x17;
		for( i = field_ac.begin(); i != field_ac.end(); ++i )
		{
			fn_00404e8a( nLog::info << "Neutral Hex Race Battle.  Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
				<< ", Race:=" << ( (fn_005430ad_owner*)i )->fn_005434a3()
				<< " Had Result:= " << ( (fn_005430ad_owner*)i )->fn_005434aa() << nLog::report;
			if( ( (fn_005430ad_owner*)i )->fn_005434aa() > field_20c )
			{
				i->fn_0054340c();
				if( ( (fn_005430ad_owner*)i )->fn_005434aa() > 0.2f )
				{
					fn_00404e8a( nLog::info << "Neutral Hex Race Battle.  Hightest Race Is now: ", ( (fn_005430ad_owner*)i )->fn_00543459() )
						<< " Which had result:= " << ( (fn_005430ad_owner*)i )->fn_005434aa() << nLog::report;
					field_20c = ( (fn_005430ad_owner*)i )->fn_005434aa();
					field_204 = ( (fn_005430ad_owner*)i )->fn_005434a3();
					draw = false;
				}
				if( field_20c <= 0.2f )
					draw = true;
			}
			else
			{
				field_cc.fn_0053b478( field_204, ( (fn_005430ad_owner*)i )->fn_005434a3(), tension );
				float relativeTension = tension.field_0x14;
				if( ( (fn_005430ad_owner*)i )->fn_005434aa() == field_20c
					&& ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A41e6() < relativeTension )
				{
					draw = true;
					nLog::info << "We just scored this mission a draw!  relativeTension:=" << relativeTension << nLog::report;
				}
			}
		}
		if( draw )
			result = 0;
		else
			result = 1;
	}
	else
	{
		for( i = field_ac.begin(); i != field_ac.end(); ++i )
		{
			field_cc.fn_0053b478( field_200, ( (fn_005430ad_owner*)i )->fn_005434a3(), tension );
			float relativeTension = tension.field_0x14;
			fn_00404e8a( nLog::info << "NOT-Neutral Hex Race Battle. Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
				<< ", Race:=" << ( (fn_005430ad_owner*)i )->fn_005434a3()
				<< "Had Result:= " << ( (fn_005430ad_owner*)i )->fn_005434aa() << nLog::report;

			if( ( (fn_005430ad_owner*)i )->fn_005434a3() == 0x11
				|| ( ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A41e6() < relativeTension
					&& hexEmpire != ( (fn_005430ad_owner*)i )->fn_005434a3()
					&& hexCartel != ( (fn_005430ad_owner*)i )->fn_005434a3() ) )
			{
				fn_00404e8a( nLog::info << "NOT-Neutral Hex Race Battle. Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
					<< ", has been pegged as a hex attacker." << nLog::report;
				( (fn_005430ad_owner*)i )->fn_005434a3();
				( (fn_005430ad_owner*)i )->fn_005434aa();
				if( ( (fn_005430ad_owner*)i )->fn_005434aa() > field_20c )
				{
					fn_00404e8a( nLog::info << "NOT-Neutral Hex Race Battle. Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
						<< ", is the HIGHEST hex Attacker." << nLog::report;
					field_20c = ( (fn_005430ad_owner*)i )->fn_005434aa();
					field_204 = ( (fn_005430ad_owner*)i )->fn_005434a3();
				}
			}

			if( ( (fn_005430ad_owner*)i )->fn_005434a3() != 0x11
				&& ( relativeTension <= defenderTension
					|| hexEmpire == ( (fn_005430ad_owner*)i )->fn_005434a3()
					|| hexCartel == ( (fn_005430ad_owner*)i )->fn_005434a3() ) )
			{
				fn_00404e8a( nLog::info << "NOT-Neutral Hex Race Battle. Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
					<< ", has been pegged as a hex defender." << nLog::report;
				if( ( (fn_005430ad_owner*)i )->fn_005434aa() > field_210 )
				{
					fn_00404e8a( nLog::info << "NOT-Neutral Hex Race Battle. Player:", ( (fn_005430ad_owner*)i )->fn_00543459() )
						<< ", is the HIGHEST hex defender." << nLog::report;
					field_210 = ( (fn_005430ad_owner*)i )->fn_005434aa();
					field_208 = ( (fn_005430ad_owner*)i )->fn_005434a3();
				}
			}
		}

		if( field_204 == -1 )
		{
			nLog::info << "NOT-Neutral Hex Race Battle. (fHighestAttackerLevel ==  kNoRaceType) Hex defenders win." << nLog::report;
			bool found = false;
			for( std::vector< tServCharacter >::iterator j = field_ac.begin(); j != field_ac.end(); ++j )
			{
				if( ( (fn_005430ad_owner*)j )->fn_005434a3() != field_208
					&& ( hexEmpire == ( (fn_005430ad_owner*)j )->fn_005434a3()
						|| hexCartel == ( (fn_005430ad_owner*)j )->fn_005434a3() ) )
				{
					field_204 = ( (fn_005430ad_owner*)j )->fn_005434a3();
					field_20c = ( (fn_005430ad_owner*)j )->fn_005434aa();
					found = true;
				}
			}
			if( !found )
			{
				switch( field_208 )
				{
				case 0:
					field_204 = 1;
					break;
				case 1:
					field_204 = 0;
					break;
				case 2:
					field_204 = 5;
					break;
				case 3:
					field_204 = 7;
					break;
				case 4:
					field_204 = 1;
					break;
				case 5:
					field_204 = 2;
					break;
				case 6:
					field_204 = 5;
					break;
				case 7:
					field_204 = 3;
					break;
				case 8:
					field_204 = 9;
					break;
				case 9:
					field_204 = 0xc;
					break;
				case 10:
					field_204 = 0xe;
					break;
				case 11:
					field_204 = 0xf;
					break;
				case 12:
					field_204 = 0xb;
					break;
				case 13:
					field_204 = 0xe;
					break;
				case 14:
					field_204 = 0xd;
					break;
				case 15:
					field_204 = 9;
					break;
				default:
					field_204 = 0x10;
					break;
				}
			}
			if( field_210 > 0.0f )
			{
				field_20c = 0.0f;
				result = 4;
			}
			else
			{
				field_20c = 1.0f;
				result = 1;
			}
		}
		else if( field_208 == -1 )
		{
			nLog::info << "NOT-Neutral Hex Race Battle. (fHighestDefenderRace == kNoRaceType)  Hex Attackers win." << nLog::report;
			if( field_20c > 0.0f )
			{
				field_210 = 0.0f;
				field_208 = field_200;
				result = 1;
			}
			else
			{
				field_210 = 1.0f;
				field_208 = field_200;
				result = 4;
			}
		}
		else if( field_20c > field_210
			&& ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4287() < field_20c )
		{
			nLog::info << "NOT-Neutral Hex Race Battle. Hex Attackers win." << nLog::report;
			result = 1;
		}
		else if( field_210 > field_20c )
		{
			nLog::info << "NOT-Neutral Hex Race Battle. Hex defenders win." << nLog::report;
			result = 4;
		}
		else
		{
			nLog::info << "NOT-Neutral Hex Race Battle. Hex battle was a DRAW." << nLog::report;
			result = 0;
		}
	}
	return result;
}

// The name of a rank, from the server's settings.
// HYPOTHESIS: scored short of exact because the analysis ends the function at 0x0059e678, which is
// the switch's default case, followed by the common return and the jump table (to 0x0059e71f).
// HYPOTHESIS: a member, since it reads field_54 and field_44 through this; 0x0059e71f, which calls
// it through the free declaration above, passes its own this on and is then a member too.
// FUNCTION: STARFLEETOP 0x0059e496
std::string nAsyncScoreProcedures::tMissionComplete::fn_0059e496( long rank )
{
	std::string name;
	switch( rank )
	{
	case 0:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A42a6();
		break;
	case 1:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4309();
		break;
	case 2:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A436c();
		break;
	case 3:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A43d5();
		break;
	case 4:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A443e();
		break;
	case 5:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A44a7();
		break;
	case 6:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4510();
		break;
	case 7:
		name = ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4579();
		break;
	default:
		fn_00404e8a( nLog::error, field_44 ) << "Could not find the rank name for rank #: " << rank << nLog::report;
		name = "Mystery Rank";
	}
	return name;
}

// FUNCTION: STARFLEETOP 0x0059e71f
long __stdcall fn_0059e71f(long rank)
{
    long value;
    std::string key = "Score/RankBonusPrestige/" + fn_0059e496(rank);
    fn_005d481f()->GetValue(key, &value);
    return value;
}

// HYPOTHESIS: the getters 0x005a4208 and 0x005a4220 return vectors; only the first's size and
// element size (0x10) are used, so its element type is a guess.
// FUNCTION: STARFLEETOP 0x0059e793
int nAsyncScoreProcedures::tMissionComplete::fn_0059e793( unsigned int value )
{
	int result = -1;
	unsigned int count = ( (std::vector<std::string>*)( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4208() )->size();
	for( unsigned int i = 0; i < count; i++ )
	{
		if( value >= (*(std::vector<unsigned int>*)( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4220())[i] )
			result++;
	}
	if( result > 7 )
		result = 7;
	return result;
}

// HYPOTHESIS: parameter names and meaning; the shape is a logistic curve of x / scale.
// FUNCTION: STARFLEETOP 0x0059e7f6
double __stdcall fn_0059e7f6(double x, double scale)
{
    return 1.0 / (fn_00739f20(-(x / scale)) + 1.0);
}

// The value the server's settings give for a victory level; 0.0 for an unknown one (-1).
// HYPOTHESIS: the getters 0x005a4257 and 0x005a426f return vectors; only the first's size and
// element size (0x10) are used, so its element type is a guess.
// MATCH-ONLY: the check is validate() written out, because its text names the settings' members.
// FUNCTION: STARFLEETOP 0x0059e81b
float nAsyncScoreProcedures::tMissionComplete::fn_0059e81b( int level )
{
	if( level == -1 )
	{
		fn_00404e8a( nLog::info, field_44 ) << "Received an unknown victory level. Using 0.0" << nLog::report;
		return 0.0f;
	}
	if( !( ( (std::vector<std::string>*)( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A4257() )->size() > level ) )
	{
#line 880
		nException::tValidationFailed failed( "fpDataValidatorS->GetSettings().GetVictoryLevelIndxs().size() > level", __FILE__, __LINE__ );
#line 721
		failed.ReportException();
	}
	return (*(std::vector<float>*)( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)field_54 )->fn_005a2b4a() )->fn_005A426f())[level];
}
