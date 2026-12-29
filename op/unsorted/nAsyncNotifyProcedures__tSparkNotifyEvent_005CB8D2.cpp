// Unit:      unsorted/nAsyncNotifyProcedures__tSparkNotifyEvent_005CB8D2.cpp
// Functions: 0x005cb8d2 to 0x005cb8d2, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nAsyncNotifyProcedures__tSparkNotifyEvent.h"
#include "unsorted/nStoredProcedureArguments__tNotifyEvent.h"
#include "unsorted/fn_0055f26d_owner.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tNotifyCtrlS.h"

// HYPOTHESIS: field_44 is the tNotifyCtrlS that the relay's constructor (0x005ce1c5) stores at +0xd0.
// MATCH-ONLY: the event's three getters are folded with other classes' (+0x0c, +0x10, +0x14); the
// calls are written with the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005cb8d2
void nAsyncNotifyProcedures::tSparkNotifyEvent::fn_005cb8d2( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tNotifyEvent event;
	input >> event;

	fn_00719050();

	( (tNotifyCtrlS*)field_44 )->fn_005ccaf2( ( (tCurrentTime&)event ).fn_0055f269(),
		( (fn_0055f26d_owner&)event ).fn_0055f26d(), ( (fn_005e89fd_layout&)event ).fn_005e8f25() );
}
