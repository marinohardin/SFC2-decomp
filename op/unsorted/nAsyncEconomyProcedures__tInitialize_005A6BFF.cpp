// Unit:      unsorted/nAsyncEconomyProcedures__tInitialize_005A6BFF.cpp
// Functions: 0x005a6bff to 0x005a6dd4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncEconomyProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_005a2b4a_owner.h"
#include "unsorted/fn_0058fef2_owner.h"
#include "unsorted/fn_005e5bd7_class.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/fn_0058642c_owner.h"
#include "unsorted/fn_0054f181_owner.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

// HYPOTHESIS: the relay's class is not recovered. It is cast to the owner of the getter
// 0x005a2b4a, and to the map relay's class for slot 8, which returns the relay's name there.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005a6bff
void nAsyncEconomyProcedures::tInitialize::fn_005a6bff( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), ( (fn_005e5bd7_class*)field_44 )->vfunction8(), ( (fn_0058fef2_owner*)( (fn_005a2b4a_owner*)field_44 )->fn_005a2b4a() )->fn_0058fef2() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}

// The callback for message 1, the answer to the turn break registration: the relay takes the
// current turn, then the campaign info is asked for.
// MATCH-ONLY: the casts reach the response's getter of its clock (0x0054f181) and the folded getter
// 0x00719490 under the names those addresses have.
// FUNCTION: STARFLEETOP 0x005a6cb8
void nAsyncEconomyProcedures::tInitialize::fn_005a6cb8( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	( (tEconomyRelayS*)field_44 )->fn_005a2b23( ( (const fn_0054f181_owner&)response ).fn_0054f181().fn_0055f269() );

	nStoredProcedureArguments::tCampaignInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x40, &request );
}

// The callback for message 2, the answer to the campaign info request.
// HYPOTHESIS: the relay is cast to the owner of the setter 0x005866b3, and to the map relay's
// class for slot 7, whose returned address is dropped.
// FUNCTION: STARFLEETOP 0x005a6dd4
void nAsyncEconomyProcedures::tInitialize::fn_005a6dd4( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse response;
	input >> response;

	fn_00719050();

	( (fn_0058642c_owner*)field_44 )->fn_005866b3( (void*)response.m_10.m_bc );
	( (fn_005e5bd7_class*)field_44 )->vfunction7();
}
