#define TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS	// MATCH-ONLY: see the response's header
#define PERFORMANCECOUNTER_NO_CONSTRUCTOR_BODY	// MATCH-ONLY: see Common/Timer/PerformanceCounter.h
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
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
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePreparedMissionRequest__tUpdatePreparedMissionResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"

using nException::tBaseException;

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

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

namespace nAsyncMissionProcedures
{

// FUNCTION: STARFLEETOP 0x0057df68
void nAsyncMissionProcedures::tMatchCharacter::vfunction5()
{
	fn_00404e8a( nLog::info, field_1ac ) << "Finished MM" << nLog::report;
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
