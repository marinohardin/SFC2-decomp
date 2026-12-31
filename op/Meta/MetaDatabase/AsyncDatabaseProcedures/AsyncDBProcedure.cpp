// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.cpp
// Functions: 0x00574499 to 0x00574499, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

using namespace nAsyncDatabaseProcedure;

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0057448d _$E17
fn_004bd431_Object g_0057448d_object;

// FUNCTION: STARFLEETOP 0x00574499
tAsyncDatabaseProcedure::tAsyncDatabaseProcedure( tAsyncDatabase* pAsyncDatabase )
	: fpAsyncDatabase( pAsyncDatabase )
{
#line 25
	validate( fpAsyncDatabase );
}
