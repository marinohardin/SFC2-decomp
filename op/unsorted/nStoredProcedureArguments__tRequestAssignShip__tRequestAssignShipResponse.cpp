// Unit:      unsorted/nStoredProcedureArguments__tRequestAssignShip__tRequestAssignShipResponse.cpp
// Functions: 0x005a10fb to 0x005a10fb, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h"
#include "unsorted/nStoredProcedureArguments__tMoveToNearestBaseRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignShip.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for message 5; the symbol table names it after the response it reads.
// FUNCTION: STARFLEETOP 0x005a10fb
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a10fb( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tRequestAssignShip::tRequestAssignShipResponse response;
	input >> response;

	fn_00719050();
	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		fn_005a0383();
		if( !field_54 )
		{
			nStoredProcedureArguments::tMoveToNearestBaseRequest request( field_44 );
			field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 14, &request );
		}
	}
	else
	{
		nLog::error << "Failed to assign a new ship to character" << nLog::report;
		throw;
	}
}
