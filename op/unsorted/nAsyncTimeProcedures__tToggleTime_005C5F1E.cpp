// Unit:      unsorted/nAsyncTimeProcedures__tToggleTime_005C5F1E.cpp
// Functions: 0x005c5f1e to 0x005c5f1e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_005c5e5a_owner.h"
#include "unsorted/nAsyncTimeProcedures__tToggleTime.h"
#include "unsorted/nStoredProcedureArguments__tToggleTimeRequest.h"

// HYPOTHESIS: the callback for the request to stop or start the clock: hands the relay its flag.
// FUNCTION: STARFLEETOP 0x005c5f1e
void nAsyncTimeProcedures::tToggleTime::fn_005c5f1e( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tToggleTimeRequest request;
	input >> request;

	bool toggle = request.fn_0054f395();
	( (fn_005c5e5a_target*)field_44 )->fn_005c6ffb( toggle );

	fn_00719050();
}
