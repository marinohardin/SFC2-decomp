// Unit:      unsorted/nAsyncClientPlayerProcedures__tInitialize_005FDFE8.cpp
// Functions: 0x005fdfe8 to 0x005fdfe8, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncClientPlayerProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/fn_0054f181_owner.h"
#include "unsorted/tPlayerInfoPanel.h"
#include "Common/DataStore/DataStoreInput.h"

// The callback for message 1, the answer to the turn break registration: the panel takes the
// current time.
// HYPOTHESIS: the relay is the panel (0x005ff6e1 builds the procedure with it), and 0x005fed42
// takes the clock's time, though it is declared with another class's pointer.
// MATCH-ONLY: the casts reach the response's getter of its time (0x0054f181) and 0x005fed42 under
// the names those addresses have.
// FUNCTION: STARFLEETOP 0x005fdfe8
void nAsyncClientPlayerProcedures::tInitialize::fn_005fdfe8( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse response;
	input >> response;

	fn_00719050();

	( (tPlayerInfoPanel*)fpMyRelay )->fn_005fed42( (c_004280f1*)&( (const fn_0054f181_owner&)response ).fn_0054f181() );
}
