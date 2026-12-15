#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x00550f1e
nStoredProcedureArguments::tMissionMatchEvent::tMissionMatchEvent()
{
}

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00550f73 ??1tMissionMatchEvent@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00551bd6
void nStoredProcedureArguments::tMissionMatchEvent::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << (int32u)field_1c;
}
