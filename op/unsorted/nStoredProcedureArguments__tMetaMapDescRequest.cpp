#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0054cbbd
nStoredProcedureArguments::tMetaMapDescRequest::tMetaMapDescRequest()
{
	field_18 = false;
}

// FUNCTION: STARFLEETOP 0x0054cbd3 ??_GtMetaMapDescRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054cbef
nStoredProcedureArguments::tMetaMapDescRequest::tMetaMapDescRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool flag )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( flag )
{
}
