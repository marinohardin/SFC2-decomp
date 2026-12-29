// Unit:      unsorted/nAsyncEconomyProcedures__tBidRequest_005A65D7.cpp
// Functions: 0x005a65d7 to 0x005a66e1, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncEconomyProcedures__tBidRequest.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"
#include "unsorted/fn_0055139d_owner.h"
#include "unsorted/fn_00556552_owner.h"
#include "unsorted/fn_00556583_owner.h"
#include "unsorted/tSpecEntry.h"

// MATCH-ONLY: calls the vector's destructor by the name its folded body is claimed under
// (0x00571a7a).
template<> inline std::vector< float >::~vector()
{
	( (fn_005717f7_vector*)this )->~fn_005717f7_vector();
}

// Sends the bid on with the relay's cost factor and the costs of the ship classes.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005a65d7
void nAsyncEconomyProcedures::tBidRequest::fn_005a65d7( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_50;
	fn_00719050();

	nStoredProcedureArguments::tBidRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ),
		( (fn_0055139d_owner*)&field_50 )->fn_0055139d(),
		( (fn_00556552_owner*)&field_50 )->fn_00556552(),
		( (tSpecEntry*)&field_50 )->fn_0055657f(),
		( (fn_00556583_owner*)&field_50 )->fn_00556583(),
		( (tEconomyRelayS*)field_44 )->fn_005a804a(),
		(const fn_005717f7_vector&)( (tEconomyRelayS*)field_44 )->fn_005a816f() );
	field_1c->fn_00714020( field_48.Get(), 0x38, &request );
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x005a66e1
void nAsyncEconomyProcedures::tBidRequest::fn_005a66e1( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tBidRequest::tBidResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_50;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
