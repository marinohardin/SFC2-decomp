// Unit:      unsorted/nAsyncDatabaseProcedure__tKillPreparedMission_005679AE.cpp
// Functions: 0x005679ae to 0x005679ae, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_KillPreparedMission.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_007168e0_access.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest__tKillPreparedMissionResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: removes the prepared missions and, when the request
// wants an answer, sends the status 0.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's flag (+0x0c, 0x007168e0) and its
// vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x005679ae
void tKillPreparedMission::fn_005679ae( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tKillPreparedMissionRequest request;
	input >> request;

	fn_00719050();
	fpAsyncDatabase->vfunction56( request.fKey, request.fFlag );
	if( ( (fn_007168e0_access&)request ).fn_007168e0() )
	{
		nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionResponse response( 0 );
		response.fn_00716310( 0 );
		field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
	}
}

}
