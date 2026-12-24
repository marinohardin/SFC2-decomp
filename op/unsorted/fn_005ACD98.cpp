// Unit:      unsorted/fn_005ACD98.cpp
// Functions: 0x005acd98 to 0x005acf64, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c476f_Holder.h"
#include "unsorted/fn_005e5bd7_class.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// HYPOTHESIS: the classes of the two members are not recovered. +0x44 is cast to the owner of the
// getter 0x005b776b, and the relay at +0x48 to the client map relay's class for slot 8, which
// returns the relay's name there.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005acd98
void nAsyncMapProcedures::tInitialize::fn_005acd98( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), ( (fn_005e5bd7_class*)fpMyRelay )->vfunction8(), ( (fn_005c476f_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c476f() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}
