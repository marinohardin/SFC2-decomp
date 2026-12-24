// Unit:      unsorted/fn_0059687F.cpp
// Functions: 0x0059687f to 0x00596c25, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/fn_0058fef2_owner.h"
#include "unsorted/fn_005e5bd7_class.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// HYPOTHESIS: the classes of the two members are not recovered. +0x48 is cast to the owner of the
// getter 0x00598e8d, and +0x44 to the map relay's class for slot 8, which returns the relay's name
// there.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x0059687f
void nAsyncCharacterProcedures::tInitialize::fn_0059687f( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), ( (fn_005e5bd7_class*)field_44 )->vfunction8(), ( (fn_0058fef2_owner*)( (fn_00598e8d_owner*)field_48 )->fn_00598e8d() )->fn_0058fef2() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}
