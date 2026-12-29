// Unit:      unsorted/nAsyncScoreProcedures__tInitialize_0059C6B4.cpp
// Functions: 0x0059c6b4 to 0x0059c76d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncScoreProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_005a2b4a_owner.h"
#include "unsorted/fn_005A4173_Owner.h"
#include "unsorted/fn_005e5bd7_class.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// HYPOTHESIS: the relay's class is not recovered. It is cast to the owner of the getter
// 0x005a2b4a, and to the map relay's class for slot 8, which returns the relay's name there.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x0059c6b4
void nAsyncScoreProcedures::tInitialize::fn_0059c6b4( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), ( (fn_005e5bd7_class*)fRelay )->vfunction8(), ( (fn_005A4173_Owner*)( (fn_005a2b4a_owner*)fRelay )->fn_005a2b4a() )->fn_005A418e() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}

// HYPOTHESIS: the relay is cast to the class whose slot 7 returns an address by value; the
// address is not used.
// FUNCTION: STARFLEETOP 0x0059c76d
void nAsyncScoreProcedures::tInitialize::fn_0059c76d( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	( (fn_005e5bd7_class*)fRelay )->vfunction7();
}
