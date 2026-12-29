#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/tPreparedMissions.h"

// HYPOTHESIS: the input twin of fn_0053d6fe, declared as tKillCharactersRequest declares it.
nDataStore::tInput& fn_0053d754( nDataStore::tInput& input, fn_0042b0fd_owner& value );

// FUNCTION: STARFLEETOP 0x0055921a
void nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	// HYPOTHESIS: field_10 has the layout of fn_0042b0fd_owner, the type 0x0053d6fe takes.
	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_10 );
}

// FUNCTION: STARFLEETOP 0x00559239
void nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	fn_0053d754( input, (fn_0042b0fd_owner&)field_10 );
}
