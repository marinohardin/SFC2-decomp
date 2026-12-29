// Unit:      unsorted/nAsyncShipProcedures__tAssignShip_005869AA.cpp
// Functions: 0x005869aa to 0x00586ab4, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncShipProcedures__tAssignShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00527afe_Holder.h"
#include "unsorted/fn_0058fb4d_owner.h"
#include "unsorted/fn_0058fef2_owner.h"
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShipRelayS.h"

// HYPOTHESIS: the callback for the request: when the request's flag and the relay's setting ask for
// it, asks the map relay for the economic status first; otherwise asks for the ship at once. The
// object at the relay's +0x160 is reached as the placeholder classes its getters are claimed on.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x00513fd4,
// 0x00527afe, 0x00719490).
// FUNCTION: STARFLEETOP 0x005869aa
void nAsyncShipProcedures::tAssignShip::fn_005869aa( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_44;

	fn_00719050();

	field_80 = ( (fn_0058fef2_owner&)( (tShipRelayS*)field_84 )->fn_0058dbc3() ).fn_0058fef2();
	if( !( (tAIWeaponOfficer&)field_44 ).fn_00513fd4() )
	{
		field_80 = 0;
	}

	if( field_80 == 1 )
	{
		nStoredProcedureArguments::tEconomicStatusRequest request( (long)( (fn_00527afe_Holder&)field_44 ).fn_00527afe(), (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ) );
		field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetMapRelayAddress().Get(), 0x11, &request );
	}
	else
	{
		fn_00587100();
	}
}

// HYPOTHESIS: the callback for the economic status: works out the factor from the status and the
// relay's setting, then asks for the ship.
// MATCH-ONLY: the cast reaches the folded getter 0x0058c2e1 under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x00586ab4
void nAsyncShipProcedures::tAssignShip::fn_00586ab4( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tEconomicStatusRequest::tEconomicStatusResponse response;
	input >> response;

	float factor = ( (tEmpireEconomicStatus&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).fn_005b681f();
	factor = 2.0 - factor;
	field_7c = factor + ( 1.0 - factor ) * ( (fn_0058fb4d_owner&)( (tShipRelayS*)field_84 )->fn_0058dbc3() ).fn_0058fb4d();

	fn_00587100();
}
