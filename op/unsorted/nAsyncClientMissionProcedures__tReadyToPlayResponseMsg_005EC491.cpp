// Unit:      unsorted/nAsyncClientMissionProcedures__tReadyToPlayResponseMsg_005EC491.cpp
// Functions: 0x005ec491 to 0x005ec491, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005d8e6f_owner.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/nAsyncClientMissionProcedures__tReadyToPlayResponseMsg.h"
#include "unsorted/tMissionRelayC.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

namespace nAsyncClientMissionProcedures
{

// Reads the request to play, gives the relay the address to answer and the request's number, and
// hands the request to the mission.
// MATCH-ONLY: the casts name two folded getters by their one symbol: the smart pointer's
// (0x005d8e6f) and that of the request's fA (0x00716950).
// FUNCTION: STARFLEETOP 0x005ec491
void tReadyToPlayResponseMsg::fn_005ec491( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kReceiveReadyToPlay" << nLog::report;

	nStoredProcedureArguments::tReadyToPlayRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	( (tMissionRelayC*)field_44 )->fn_005f02a8( *(const nSwitch::tAddress*)( (fn_005d8e6f_owner&)request.vfunction8() ).fn_005d8e6f() );
	( (tMissionRelayC*)field_44 )->fn_005f0306( ( (tString&)request ).mStrLen() );
	( (fn_005ee1f6_owner*)field_48 )->fn_005eeb64( request );
}

}
