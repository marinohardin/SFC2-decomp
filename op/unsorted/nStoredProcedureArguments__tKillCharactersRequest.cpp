#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tPreparedMissions.h"

// FUNCTION: STARFLEETOP 0x005553ec
nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersRequest()
{
}

// FUNCTION: STARFLEETOP 0x00558c3e
void nStoredProcedureArguments::tKillCharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// HYPOTHESIS: field_18 has the layout of fn_0042b0fd_owner, the type 0x0053d6fe takes.
	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_18 );
}
