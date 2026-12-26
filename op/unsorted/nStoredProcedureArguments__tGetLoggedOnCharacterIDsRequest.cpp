// Unit:      unsorted/nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest.cpp
// Functions: 0x00554e62 to 0x00554eee, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x00554e62
nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x00554ed8
nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequest()
{
	field_18 = false;
}

// FUNCTION: STARFLEETOP 0x00554ebc
// FUNCTION: STARFLEETOP 0x00554eee
nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::~tGetLoggedOnCharacterIDsRequest()
{
}
