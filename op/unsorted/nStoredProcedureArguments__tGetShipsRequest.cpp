#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x00558a7c
nStoredProcedureArguments::tGetShipsRequest::tGetShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x00558abe
nStoredProcedureArguments::tGetShipsRequest::tGetShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x00558c03
nStoredProcedureArguments::tGetShipsRequest::~tGetShipsRequest()
{
}
