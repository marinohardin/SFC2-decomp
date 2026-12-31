#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00550f12
void fn_00550f12() { atexit( fn_004bd431 ); }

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
