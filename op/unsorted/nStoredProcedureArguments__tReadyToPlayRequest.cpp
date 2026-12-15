#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"

// FUNCTION: STARFLEETOP 0x005516ca
nStoredProcedureArguments::tReadyToPlayRequest::tReadyToPlayRequest()
{
	fObjectVersion = 1;
}

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551710 ??1tReadyToPlayRequest@nStoredProcedureArguments@@UAE@XZ
