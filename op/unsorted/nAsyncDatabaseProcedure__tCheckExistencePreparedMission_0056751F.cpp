// Unit:      unsorted/nAsyncDatabaseProcedure__tCheckExistencePreparedMission_0056751F.cpp
// Functions: 0x0056751f to 0x0056751f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_CheckExistencePreparedMission.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tExistPreparedMissionRequest__tExistPreparedMissionResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: answers whether the prepared missions exist.
// MATCH-ONLY: vfunction9 is called by tString::mStrLen, whose body the linker shares with it
// (0x00716950).
// FUNCTION: STARFLEETOP 0x0056751f
void tCheckExistencePreparedMission::fn_0056751f( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tExistPreparedMissionRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tExistPreparedMissionRequest::tExistPreparedMissionResponse response( 0 );
	response.field_10 = fpAsyncDatabase->vfunction64( request.fKey, request.fFlag );
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
