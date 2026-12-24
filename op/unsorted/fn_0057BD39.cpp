// Unit:      unsorted/fn_0057BD39.cpp
// Functions: 0x0057bd39 to 0x0057be8d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_00582ccb_owner.h"
#include "unsorted/nAsyncMissionProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/tMissionMatcherCtlrS.h"
#include "unsorted/tMissionMatcherRelayS.h"

// HYPOTHESIS: the callback for the campaign info: a member of the procedure, not the response's
// constructor the analysis names. It hands the info to the controller and starts the relay.
// MATCH-ONLY: 0x00582ccb is claimed on fn_00582ccb_owner, which has the controller's layout.
// FUNCTION: STARFLEETOP 0x0057be8d
void nAsyncMissionProcedures::tInitialize::fn_0057be8d( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	reinterpret_cast< fn_00582ccb_owner* >( field_44 )->fn_00582ccb( response.m_10 );

	fn_00719050();

	field_44->fn_00582be3( field_50, field_48 );
	field_48->fn_005862e3();
}
