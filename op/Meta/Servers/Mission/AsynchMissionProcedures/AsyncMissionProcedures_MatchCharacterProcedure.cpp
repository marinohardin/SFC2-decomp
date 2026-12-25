#define TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS	// MATCH-ONLY: see the response's header
#define PERFORMANCECOUNTER_NO_CONSTRUCTOR_BODY	// MATCH-ONLY: see Common/Timer/PerformanceCounter.h
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/AsyncProcedure.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0057a5f6_list.h"
#include "unsorted/fn_00585e0e_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"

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
