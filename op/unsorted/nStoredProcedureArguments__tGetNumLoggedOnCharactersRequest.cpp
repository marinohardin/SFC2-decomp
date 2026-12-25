#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0055526b
nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32 param_3 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
	field_18 = param_3;
}

// FUNCTION: STARFLEETOP 0x005552e1
nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequest()
{
	field_18 = 0;
}

// MATCH-ONLY: the original's 11 bytes are a vtable store and the base destructor call, so the body is empty; verified exact.
// FUNCTION: STARFLEETOP 0x005552c5
// MATCH-ONLY: same destructor, body empty in the original.
// FUNCTION: STARFLEETOP 0x005552f7
nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::~tGetNumLoggedOnCharactersRequest()
{
}

// FUNCTION: STARFLEETOP 0x00555302
void nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}
