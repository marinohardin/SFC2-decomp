#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tPreparedMissions.h"

// FUNCTION: STARFLEETOP 0x005553ec
nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersRequest()
{
}

// FUNCTION: STARFLEETOP 0x00555412 ??_GtKillCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0055542e ??1tKillCharactersRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00555463
nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x005554c9
nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3 )
	: tRequestWithResponse( replyAddress, param_2 )
{
	// HYPOTHESIS: 0x0042add2 is the vector's push_back, named on fn_0042b0fd_owner.
	((fn_0042b0fd_owner&)field_18).fn_0042add2( param_3 );
}

// FUNCTION: STARFLEETOP 0x00558c3e
void nStoredProcedureArguments::tKillCharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// HYPOTHESIS: field_18 has the layout of fn_0042b0fd_owner, the type 0x0053d6fe takes.
	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_18 );
}

// HYPOTHESIS: the input twin of fn_0053d6fe, taking the same owner type as field_18's layout.
nDataStore::tInput& fn_0053d754( nDataStore::tInput& input, fn_0042b0fd_owner& value );

// FUNCTION: STARFLEETOP 0x00558c5d
void nStoredProcedureArguments::tKillCharactersRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	fn_0053d754( input, (fn_0042b0fd_owner&)field_18 );
}
