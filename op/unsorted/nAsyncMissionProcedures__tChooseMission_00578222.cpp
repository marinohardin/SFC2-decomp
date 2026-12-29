// Unit:      unsorted/nAsyncMissionProcedures__tChooseMission_00578222.cpp
// Functions: 0x00578222 to 0x00578222, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS	// MATCH-ONLY: see the response's header
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_0057a5f6_list.h"

// Defined in unsorted/fn_00404000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// HYPOTHESIS: the callback for the hex terrain (the answer to the request 0x00577e43 sends): keeps
// the hex, the political tensions and the news of the response, then goes on to 0x005783e5.
// The casts name the callees as they are declared: 0x0054e4dc is the matrix's assignment, whose
// parameter is declared as a number, and 0x0057a5f6 is the assignment of the list of news.
// FUNCTION: STARFLEETOP 0x00578222
void nAsyncMissionProcedures::tChooseMission::fn_00578222( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00404e8a( nLog::info, field_1e4 ) << "Received terrain info" << nLog::report;

	field_270 = response.m_10;
	field_200.fn_0054e4dc( (unsigned long)&response.field_e0 );
	(fn_0057a5f6_list&)field_260 = (const fn_0057a5f6_list&)response.field_140;
	fn_005783e5();
}
