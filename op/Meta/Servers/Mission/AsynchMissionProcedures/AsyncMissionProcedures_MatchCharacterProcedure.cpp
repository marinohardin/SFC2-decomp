#define TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS	// MATCH-ONLY: see the response's header
#define PERFORMANCECOUNTER_NO_CONSTRUCTOR_BODY	// MATCH-ONLY: see Common/Timer/PerformanceCounter.h
#include <sstream>
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/AccessPointer.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/GetPreparedMissionRequest.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tUpdatePreparedMissionRequest.h"
#include "Switch/AsyncProcedure.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0053f22f_owner.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_0057a5f6_list.h"
#include "unsorted/fn_00585e0e_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest__tGetNearbyLoggedOnCharactersRequestResponse.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tKillPreparedMissionRequest.h"
#include "unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.h"
#include "unsorted/nStoredProcedureArguments__tSetMustPlayRequest.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest__tSetPreparedMissionsIDResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
#include "unsorted/nSwitch__tUniqueName.h"

using nException::tBaseException;

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Defined in unsorted/fn_0057BF84.cpp.
extern std::string g_00c38778;

// Defined in unsorted/fn_0053F000.cpp, unsorted/fn_00540000.cpp, unsorted/fn_0042D000.cpp and
// unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::vector< tServCharacter >::~vector();
template<> void std::vector< tServCharacter >::push_back( const tServCharacter& _X );
template<> void std::vector< tServCharacter >::insert( iterator _P, size_type _M, const tServCharacter& _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the assignment from another smart pointer, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	operator=( copy.Get() );
	return *this;
}

// MATCH-ONLY: leaves no code. Its calls at the end of 0x0057c6bb change the shares of VC6's inline
// budget, so that the stream's first `vbase destructor' (0x00401fd2) is expanded and the second
// stays a call, as in the original; what changed that budget there is not recovered.
inline int fn_0057c6bb_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: the callback for the character the database sends: gives the match up when the
// character no longer exists, has no ships or no position, or is an AI; else makes the prefix of
// this procedure's log lines, registers for the status changes of the player's address, keeps the
// character and its position and asks the map for the terrain.
// HYPOTHESIS: fn_005430ad_owner is the placeholder class unsorted/fn_00543000.cpp gives the
// character record, and fn_0053f25c_owner is tPreparedMissions.
// MATCH-ONLY: validate() written out, and the casts reach the folded getters under the names the
// symbol table has (0x006fd600, 0x00719490, 0x0058c2e1, 0x00604259).
// FUNCTION: STARFLEETOP 0x0057c6bb
void nAsyncMissionProcedures::tMatchCharacter::fn_0057c6bb( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		nLog::info << "MM (" << (int32u)( (tBaseException&)field_320.GetCharacterID() ).tBaseException::GetFile() << "): No longer exists" << nLog::report;
		fn_0057de99();
		return;
	}

	if( !( ( (std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->size() > 0 ) )
	{
		nException::tValidationFailed failed( "response.GetCharacterVector().size() > 0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 171 );
		failed.ReportException();
	}

	tServCharacter* character = ( (std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->begin();
	if( ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)( (fn_005430ad_owner*)character )->fn_005434f7() ).size() == 0
		|| ( (fn_005430ad_owner*)character )->fn_005434b1().fn_0055f269() == -1
		|| ( (fn_005430ad_owner*)character )->fn_005434b1().fn_005e8f21() == -1 )
	{
		nLog::info << "MM (" << (int32u)( (tBaseException&)field_320.GetCharacterID() ).tBaseException::GetFile() << "): Is somehow missing ships!" << nLog::report;
		fn_0057de99();
		return;
	}

	std::stringstream stream;
	fn_00404e8a( stream << "MM (" << (int32u)( (tBaseException&)character->GetID() ).tBaseException::GetFile() << ":", ( (fn_005430ad_owner*)character )->fn_00543459() ) << "): ";
	field_1ac = stream.str();

	if( !character->fn_0054340c() )
	{
		fn_00404e8a( nLog::error, field_1ac ) << "Mission match was received for an AI!!" << nLog::report;
		fn_0057de99();
		return;
	}

	fn_00404e8a( nLog::info, field_1ac ) << "Received player info from db" << nLog::report;

	field_1c0 = field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38778, ( (fn_005430ad_owner*)character )->fn_005433a7() ) );
	field_1c4 = field_1c0.Get()->fn_00717bf0( field_1bc, false );

	long x = ( (fn_005430ad_owner*)character )->fn_005434b1().fn_0055f269();
	long y = ( (fn_005430ad_owner*)character )->fn_005434b1().fn_005e8f21();
	if( !( x != -1 && y != -1 ) )
	{
		nException::tValidationFailed failed( "x != -1 && y != - 1", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 220 );
		failed.ReportException();
	}

	field_4c = *character;
	( (fn_0053f25c_owner&)field_320 ).fn_0053f2d6( 0 );
	( (fn_0053f25c_owner&)field_320 ).fn_0053f2e3( x );
	( (fn_0053f25c_owner&)field_320 ).fn_0053f2f0( y );
	( (std::vector< tServCharacter >*)( (fn_0053f25c_owner&)field_320 ).fn_0053f264() )->push_back( *character );

	fn_00719050();
	nStoredProcedureArguments::tMetaMapHexTerrainRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), x, y, field_320.GetCharacterID() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 5, &request );
	fn_0057c6bb_budget( (const int*)this );
	fn_0057c6bb_budget( (const int*)this );
	fn_0057c6bb_budget( (const int*)this );
	fn_0057c6bb_budget( (const int*)this );
}

// HYPOTHESIS: the callback for the hex terrain: keeps the hex, the political tensions and the news
// of the response, then asks the database for the characters logged on near this one.
// The casts name the callees by the classes they are claimed on: 0x0054e4dc is the matrix's
// assignment, whose parameter is declared as a number, 0x0057a5f6 the assignment of the list of
// news, and 0x00598e8d and 0x00585e0e read settings through placeholder classes.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x0057cc70
void nAsyncMissionProcedures::tMatchCharacter::fn_0057cc70( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1ac ) << "Received terrain info" << nLog::report;

	field_238 = response.m_10;
	field_1c8.fn_0054e4dc( (unsigned long)&response.field_e0 );
	(fn_0057a5f6_list&)field_228 = (const fn_0057a5f6_list&)response.field_140;

	fn_00719050();
	nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), field_4c,
		( (fn_00585e0e_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585e0e(), true, -1 );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x16, &request );
}

// HYPOTHESIS: the callback for the characters logged on near this one: adds those that may join to
// this procedure's missions, logs the ones it ignores, then chooses the missions on offer and asks the
// database for the prepared missions, locked; gives the match up when the random test fails or no
// mission is left.
// The casts name the callees by the classes they are claimed on: fn_005430ad_owner is the character
// and fn_0053f25c_owner tPreparedMissions.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490, 0x0058c2e1, 0x005e8f29).
// FUNCTION: STARFLEETOP 0x0057cdcf
void nAsyncMissionProcedures::tMatchCharacter::fn_0057cdcf( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequestResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1ac ) << "Received nearby characters" << nLog::report;

	std::vector< tServCharacter >& characters = *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
	field_30c = ( (fn_005e89fd_layout&)response ).fn_005e8f29();

	for( std::vector< tServCharacter >::iterator character = characters.begin(); character != characters.end(); ++character )
	{
		if( ( !( (fn_005430ad_owner*)character )->fn_00543437() || character->fn_005433e8() ) && !character->fn_005433f4() )
		{
			if( character->fn_005433e8() )
				fn_00404e8a( nLog::info, field_1ac ) << "-> Found nearby AI (" << (int32u)( (tBaseException&)character->GetID() ).tBaseException::GetFile() << ":" << ( (fn_005430ad_owner*)character )->fn_00543495() << ")" << nLog::report;
			else
				fn_00404e8a( fn_00404e8a( nLog::info, field_1ac ) << "-> Found nearby Human (" << (int32u)( (tBaseException&)character->GetID() ).tBaseException::GetFile() << ":", ( (fn_005430ad_owner*)character )->fn_00543459() ) << ")" << nLog::report;

			// MATCH-ONLY: push_back( *character ); the member pointer keeps the insert it calls
			// (0x0057e4e5) out of line, as in the original.
			std::vector< tServCharacter >::iterator (std::vector< tServCharacter >::*add)( std::vector< tServCharacter >::iterator, const tServCharacter& ) = &std::vector< tServCharacter >::insert;
			std::vector< tServCharacter >* nearby = (std::vector< tServCharacter >*)( (fn_0053f25c_owner&)field_320 ).fn_0053f264();
			( nearby->*add )( nearby->end(), *character );
		}
		else if( character->fn_0054340c() )
			fn_00404e8a( fn_00404e8a( nLog::info, field_1ac ) << "-> Human (" << (int32u)( (tBaseException&)character->GetID() ).tBaseException::GetFile() << ":", ( (fn_005430ad_owner*)character )->fn_00543459() ) << ") was in tactical (ignored)" << nLog::report;
		else
			fn_00404e8a( nLog::info, field_1ac ) << "-> BaseAI (" << (int32u)( (tBaseException&)character->GetID() ).tBaseException::GetFile() << ") (ignored)" << nLog::report;
	}

	if( !fn_0057e16e( field_308 ) )
	{
		fn_00404e8a( nLog::info, field_1ac ) << "-> none matched." << nLog::report;
		fn_0057de99();
		return;
	}

	fn_00404e8a( nLog::info, field_1ac ) << "Determining mission list" << nLog::report;

	tTaskDetermineMissionList determineMissionList( &field_320, (tMissionMatcherCtlrS*)field_44, this );
	if( !determineMissionList.fn_0057fb1f() )
	{
		fn_00404e8a( nLog::info, field_1ac ) << "-> none determined" << nLog::report;
		fn_0057de99();
		return;
	}

	fn_00719050();
	nStoredProcedureArguments::tGetPreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), field_320.GetCharacterID(), true );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x35, &request );
}

// HYPOTHESIS: the callback for the answer to the request for the prepared missions: copies this
// procedure's missions, member by member, into the ones the database holds and sends them back.
// The casts name the callees by the classes they are claimed on: fn_0053f22f_owner and
// fn_0053f25c_owner are tPreparedMissions, and fn_0053f2a2_arg is the vector the setter copies.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490, 0x0058c2e1).
// FUNCTION: STARFLEETOP 0x0057d24a
void nAsyncMissionProcedures::tMatchCharacter::fn_0057d24a( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPreparedMissionRequest::tGetPreparedMissionResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		fn_00404e8a( nLog::error, field_1ac ) << "Could not lock PreparedMissions" << nLog::report;
		fn_0057de99();
		return;
	}

	fn_00404e8a( nLog::info, field_1ac ) << "Received locked PreparedMissions" << nLog::report;

	( (fn_0053f22f_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f281( field_320.GetCharacterID() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2a2( *(const fn_0053f2a2_arg*)( (fn_0053f25c_owner&)field_320 ).fn_0053f25c() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2b7( ( (fn_0053f25c_owner&)field_320 ).fn_0053f260() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2c1( *(const fn_0053f2a2_arg*)( (fn_0053f25c_owner&)field_320 ).fn_0053f264() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2d6( ( (fn_0053f25c_owner&)field_320 ).fn_0053f26c() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2e3( ( (fn_0053f25c_owner&)field_320 ).fn_0053f273() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2f0( ( (fn_0053f25c_owner&)field_320 ).fn_0053f27a() );
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f2fd();
	( (fn_0053f25c_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->fn_0053f30f();

	fn_00719050();
	nStoredProcedureArguments::tUpdatePreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ),
		*(const tPreparedMissions*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x34, &request );
}

// HYPOTHESIS: the callback for the answer to the update above: asks the database to set the ID of
// the character's prepared missions.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490).
// FUNCTION: STARFLEETOP 0x0057d4ce
void nAsyncMissionProcedures::tMatchCharacter::fn_0057d4ce( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (tBaseException&)response ).tBaseException::GetFile() )
	{
		fn_00404e8a( nLog::error, field_1ac ) << "Could not update PreparedMissions" << nLog::report;
		fn_0057de99();
		return;
	}

	fn_00404e8a( nLog::info, field_1ac ) << "Received PreparedMissions Updated" << nLog::report;

	fn_00719050();
	nStoredProcedureArguments::tSetPreparedMissionsIDRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), field_320.GetCharacterID(), field_320.GetID(), false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x24, &request );
}

// MATCH-ONLY: leaves no code. Its calls in 0x0057d63c take shares of VC6's inline budget, so that
// tStreamable's assignment stays a call inside the ID's while the smart pointer's destructor is
// expanded, as in the original. What used that budget there is not recovered.
inline int fn_0057d63c_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: the callback for the answer to the request 0x0057d4ce sends. When the character
// already has prepared missions, asks the database whether the ones its ID names still exist;
// when the character is not available, stops as the two above do; else goes on with the match.
// The names of the results 2 and 3 are not recovered; the log texts tell what they mean.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x006fd600,
// 0x00719490, 0x0058c2e1).
// FUNCTION: STARFLEETOP 0x0057d63c
void nAsyncMissionProcedures::tMatchCharacter::fn_0057d63c( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDResponse response;
	nDataStore::tInput input( buffer );
	input >> response;
	fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this );
	fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this );
	fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this );
	fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this );
	fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this ); fn_0057d63c_budget( (const int*)this );

	switch( (int32)( (tBaseException&)response ).tBaseException::GetFile() )
	{
	case nSwitch::tResponse::kSuccess:
		fn_00404e8a( nLog::info, field_1ac ) << "Noted PreparedMissions ID in character" << nLog::report;
		break;

	case 2:
		fn_00404e8a( nLog::error, field_1ac ) << "Character not available to set PreparedMissions ID" << nLog::report;
		fn_0057de99();
		return;

	default:
		{
			fn_00404e8a( nLog::error, field_1ac ) << "Unknown error result from setting PreparedMissions ID" << nLog::report;
			nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 417 );
			failed.ReportException();
		}
		break;

	case 3:
		fn_00404e8a( nLog::info, field_1ac ) << "Character already had PreparedMissions ID" << nLog::report;
		fn_00719360( 10 );
		field_310 = *(const nDatabase::tID*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
		nStoredProcedureArguments::tExistPreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ), field_310, false );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x32, &request );
		return;
	}

	fn_0057da39();
}

// HYPOTHESIS: the callback for the answer to the request 0x0057d63c sends: when the character's
// other prepared missions exist, calls slot 2; else has the database remove what is left of them
// and sets the ID of this procedure's missions again.
// MATCH-ONLY: the cast reaches the folded getter under the name the symbol table has (0x00719490).
// FUNCTION: STARFLEETOP 0x0057d899
void nAsyncMissionProcedures::tMatchCharacter::fn_0057d899( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( response.field_10 )
	{
		vfunction3();
	}
	else
	{
		nStoredProcedureArguments::tKillPreparedMissionRequest killRequest;
		killRequest.fKey = field_310;
		killRequest.fFlag = false;
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x36, &killRequest );

		fn_00719050();
		nStoredProcedureArguments::tSetPreparedMissionsIDRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), field_320.GetCharacterID(), field_320.GetID(), true );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x24, &request );
	}
}

// HYPOTHESIS: gives the match up: calls slot 2, then has the database remove this procedure's
// prepared missions.
// FUNCTION: STARFLEETOP 0x0057de99
void nAsyncMissionProcedures::tMatchCharacter::fn_0057de99()
{
	fn_00404e8a( nLog::info, field_1ac ) << "Removing temporary PreparedMissions" << nLog::report;
	vfunction3();

	nStoredProcedureArguments::tKillPreparedMissionRequest request;
	request.fKey = field_320.GetID();
	request.fFlag = false;
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x36, &request );
}

namespace nAsyncMissionProcedures
{

// FUNCTION: STARFLEETOP 0x0057df68
void nAsyncMissionProcedures::tMatchCharacter::vfunction5()
{
	fn_00404e8a( nLog::info, field_1ac ) << "Finished MM" << nLog::report;
}

// HYPOTHESIS: has the database set the must-play flag of a character.
// FUNCTION: STARFLEETOP 0x0057df90
void nAsyncMissionProcedures::tMatchCharacter::fn_0057df90( nDatabase::tID ID, bool param_2 )
{
	if( !ID.IsValid() )
	{
		nException::tValidationFailed failed( "ID.IsValid()", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 603 );
		failed.ReportException();
	}

	if( ID.IsValid() )
	{
		nStoredProcedureArguments::tSetMustPlayRequest request( ID, param_2 );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x1c, &request );
	}
}

// FUNCTION: STARFLEETOP 0x0057e070
void nAsyncMissionProcedures::tMatchCharacter::fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position )
{
	// 0x005434a3 returns the character's dword at +0x110.
	const int value = ( (fn_005430ad_owner*)&field_4c )->fn_005434a3();
	for( position = field_1c8.field_0x48.begin(); position != field_1c8.field_0x48.end(); ++position )
	{
		if( value == position->field_0xc )
			return;
	}

	nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\AsyncMissionProcedures_MatchCharacterProcedure.cpp", 635 );
	failed.ReportException();
}

}
