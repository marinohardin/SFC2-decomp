#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tUpdatePreparedMissionRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0055198d
nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionRequest()
{
	fObjectVersion = 0;
}

// FUNCTION: STARFLEETOP 0x005519c8 ??_GtUpdatePreparedMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x005519e4 ??1tUpdatePreparedMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00551a19
nStoredProcedureArguments::tUpdatePreparedMissionRequest::tUpdatePreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tPreparedMissions& param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), fData( param_3 )
{
	fObjectVersion = 0;
}
