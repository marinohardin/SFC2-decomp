//	nStoredProcedureArguments__tCloseBidsRequest.cpp
//
//	Unit of nStoredProcedureArguments::tCloseBidsRequest; the original file is not known.

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tCloseBidsRequest.h"

// FUNCTION: STARFLEETOP 0x00556710
nStoredProcedureArguments::tCloseBidsRequest::tCloseBidsRequest()
{
}

// FUNCTION: STARFLEETOP 0x00556722
nStoredProcedureArguments::tCloseBidsRequest::tCloseBidsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}
