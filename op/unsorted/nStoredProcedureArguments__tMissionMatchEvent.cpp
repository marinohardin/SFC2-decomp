#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// FUNCTION: STARFLEETOP 0x00550f1e
nStoredProcedureArguments::tMissionMatchEvent::tMissionMatchEvent()
{
}

// FUNCTION: STARFLEETOP 0x00550f57 ??_GtMissionMatchEvent@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00550f73 ??1tMissionMatchEvent@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00550fa8
nStoredProcedureArguments::tMissionMatchEvent::tMissionMatchEvent( nDatabase::tID id, long value )
	: field_0c( id ), field_1c( value )
{
}

// FUNCTION: STARFLEETOP 0x00551bd6
void nStoredProcedureArguments::tMissionMatchEvent::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << (int32u)field_1c;
}

// FUNCTION: STARFLEETOP 0x00551bf2
void nStoredProcedureArguments::tMissionMatchEvent::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c;
}
