#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_0042b0fd_owner.h"

// FUNCTION: STARFLEETOP 0x00558a7c
nStoredProcedureArguments::tGetShipsRequest::tGetShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x00558abe
nStoredProcedureArguments::tGetShipsRequest::tGetShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x00558b24
nStoredProcedureArguments::tGetShipsRequest::tGetShipsRequest( const nDatabase::tID& param_1, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
	// HYPOTHESIS: 0x0042add2 is the vector's push_back, named on fn_0042b0fd_owner.
	((fn_0042b0fd_owner&)field_18).fn_0042add2( param_1 );
}

// FUNCTION: STARFLEETOP 0x00558b9c
nStoredProcedureArguments::tGetShipsRequest::tGetShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::vector<nDatabase::tID>& param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x00558aa2
// FUNCTION: STARFLEETOP 0x00558c03
nStoredProcedureArguments::tGetShipsRequest::~tGetShipsRequest()
{
}
