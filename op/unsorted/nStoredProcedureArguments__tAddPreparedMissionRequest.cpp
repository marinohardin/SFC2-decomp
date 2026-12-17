#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/AddPreparedMissionRequest.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054f86a
tAddPreparedMissionRequest::tAddPreparedMissionRequest() :
	fFlag( false )
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x0054fa29
void tAddPreparedMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << fPreparedMissions << fFlag;
}
