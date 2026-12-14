//	nStoredProcedureArguments__tChooseMissionRequest__tMissionSelection.cpp
//
//	Unit:      0x0054fbd9 to 0x0054fd15 (original file unknown).
//
//	MATCH-ONLY: the original calls tOutput's string operator out of line (0x0042a116).
#define DATASTORE_OUT_OF_LINE_WRITE

#include "Common/DataStore/DataStoreOutput.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054fceb
void tChooseMissionRequest::tMissionSelection::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c;
}

}
