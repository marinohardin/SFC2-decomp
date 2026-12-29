// Unit:      unsorted/nAsyncTimeProcedures__tCauseTurnBreak_005C5870.cpp
// Functions: 0x005c5870 to 0x005c5870, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncTimeProcedures__tCauseTurnBreak.h"
#include "unsorted/nStoredProcedureArguments__tCauseTurnBreak.h"
#include "unsorted/fn_005c5e5a_owner.h"

// HYPOTHESIS: the callback for the request to break the turn: hands the relay the address and the
// flags the answer goes out with.
// MATCH-ONLY: the original calls request.vfunction9(), which returns the member at +0x14; the
// linker folded that body with tString::mStrLen (0x00716950), and the cast names it by its one
// symbol.
// FUNCTION: STARFLEETOP 0x005c5870
void nAsyncTimeProcedures::tCauseTurnBreak::fn_005c5870( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tCauseTurnBreak request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	( (fn_005c5e5a_target*)field_44 )->fn_005c70f2( (int)request.vfunction8().Get(), ( (const tString*)&request )->mStrLen() );
}
