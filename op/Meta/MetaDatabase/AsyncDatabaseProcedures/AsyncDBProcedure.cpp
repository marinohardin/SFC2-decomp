// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.cpp
// Functions: 0x00574499 to 0x00574499, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

using namespace nAsyncDatabaseProcedure;

// FUNCTION: STARFLEETOP 0x00574499
tAsyncDatabaseProcedure::tAsyncDatabaseProcedure( tAsyncDatabase* pAsyncDatabase )
	: fpAsyncDatabase( pAsyncDatabase )
{
#line 25
	validate( fpAsyncDatabase );
}
