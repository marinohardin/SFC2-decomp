// Unit:      unsorted/nStoredProcedureArguments__tGetPreparedMissionRequest.cpp
// Functions: 0x00550bea to 0x00550cfc, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/GetPreparedMissionRequest.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00550bea
tGetPreparedMissionRequest::tGetPreparedMissionRequest()
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550c25 ??_GtGetPreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vtable.
// FUNCTION: STARFLEETOP 0x00550c41 ??1tGetPreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00550c76
tGetPreparedMissionRequest::tGetPreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID id, bool flag )
	: tRequestWithResponse( replyAddress, param_2 ), fKey( id ), fFlag( flag )
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x00550cfc
void tGetPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fKey << fFlag;
}
