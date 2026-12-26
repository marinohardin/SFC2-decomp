// Unit:      unsorted/nStoredProcedureArguments__tKillPreparedMissionRequest.cpp
// Functions: 0x00550dd3 to 0x00550e5f, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tKillPreparedMissionRequest.h"

// FUNCTION: STARFLEETOP 0x00550dd3
nStoredProcedureArguments::tKillPreparedMissionRequest::tKillPreparedMissionRequest()
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550e2a ??1tKillPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00550e5f
void nStoredProcedureArguments::tKillPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fFlag;
	output << fKey;
}
