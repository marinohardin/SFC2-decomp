// Unit:      unsorted/fn_00564870.cpp
// Functions: 0x00564870 to 0x00564909, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tSetMustPlay.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tSetMustPlayRequest.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: hands the request's identifier and flag to the
// database; no response is sent.
// FUNCTION: STARFLEETOP 0x00564870
void tSetMustPlay::fn_00564870( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tSetMustPlayRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fpAsyncDatabase->vfunction65( request.field_0c, request.field_1c );

	fn_00719050();
}

}

// MATCH-ONLY: never called; a throw by value makes VC6 emit tID's implicit copy constructor
// (0x00564909) out of line, with its base's constructor expanded in it.
void fn_00564909_use( const nDatabase::tID& source )
{
	throw source;
}

// The implicit copy constructor.
// FUNCTION: STARFLEETOP 0x00564909 ??0tID@nDatabase@@QAE@ABV01@@Z
