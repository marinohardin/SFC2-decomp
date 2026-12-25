#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x005516ca
nStoredProcedureArguments::tReadyToPlayRequest::tReadyToPlayRequest()
{
	fObjectVersion = 1;
}

// FUNCTION: STARFLEETOP 0x005516f4 ??_GtReadyToPlayRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00551710 ??1tReadyToPlayRequest@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the parameter names; param_2 is passed on to the base as it is.
// FUNCTION: STARFLEETOP 0x00551745
nStoredProcedureArguments::tReadyToPlayRequest::tReadyToPlayRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32u a, const std::vector< nDatabase::tID >& b ) :
	tRequestWithResponse( replyAddress, param_2 ),
	fA( a ),
	fB( b )
{
	fObjectVersion = 1;
}
