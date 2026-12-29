// Unit:      unsorted/nAsyncMissionProcedures__tInitialize_0057BD39.cpp
// Functions: 0x0057bd39 to 0x0057be8d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00582ccb_owner.h"
#include "unsorted/fn_00585c60_owner.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nAsyncMissionProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMissionMatcherCtlrS.h"
#include "unsorted/tMissionMatcherRelayS.h"

// HYPOTHESIS: the callback for the first message the constructor registers: registers the relay
// with the clock for the turn break and keeps the setting 0x00586083 reads when it is 0, 1 or 2.
// HYPOTHESIS: the relay's slot 8 returns the address of its tUniqueName at +0x7c.
// MATCH-ONLY: the casts reach 0x00598e8d, which the exe shares between the controllers, the
// settings' getters on their placeholder classes, and the folded 0x00719490.
// FUNCTION: STARFLEETOP 0x0057bd39
void nAsyncMissionProcedures::tInitialize::fn_0057bd39( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), *(const nSwitch::tUniqueName*)field_48->fn_slot8(), ( (fn_00585c60_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00585c96() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );

	switch( ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_00586083() )
	{
	case 2:
		field_50 = 2;
		break;
	case 1:
		field_50 = 1;
		break;
	case 0:
		field_50 = 0;
		break;
	}
}

// HYPOTHESIS: the callback for the second message: asks the clock relay's switch for the
// campaign info, with the address at +0x4c as the destination.
// MATCH-ONLY: the folded 0x00719490, as above.
// FUNCTION: STARFLEETOP 0x0057be22
void nAsyncMissionProcedures::tInitialize::fn_0057be22( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tCampaignInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
	field_1c->fn_00714020( (nSwitch::tAddress*)field_4c.Get(), 0x40, &request );
}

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
