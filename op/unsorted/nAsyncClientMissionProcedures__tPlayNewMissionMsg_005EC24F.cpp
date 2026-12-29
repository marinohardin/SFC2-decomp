// Unit:      unsorted/nAsyncClientMissionProcedures__tPlayNewMissionMsg_005EC24F.cpp
// Functions: 0x005ec24f to 0x005ec24f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/nAsyncClientMissionProcedures__tPlayNewMissionMsg.h"
#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"
#include "unsorted/tMissionRelayC.h"

namespace nAsyncClientMissionProcedures
{

// Reads the mission this client is to play, hands it to the mission and passes the answer on to
// the relay.
// FUNCTION: STARFLEETOP 0x005ec24f
void tPlayNewMissionMsg::fn_005ec24f( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kPlayNewMissionMsg" << nLog::report;

	nStoredProcedureArguments::tPushMatchedMission request;
	nDataStore::tInput input( buffer );
	input >> request;

	( (fn_005ee1f6_owner*)field_48 )->fn_005ef0df( request.field_14c );
	bool accepted = ( (fn_005ee1f6_owner*)field_48 )->fn_005ee1a9( &request );

	fn_00719050();

	( (tMissionRelayC*)field_44 )->fn_005f032d( request, accepted );
}

}
