// Unit:      unsorted/nStoredProcedureArguments__tTurnRequest.cpp

#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0054f619
nStoredProcedureArguments::tTurnRequest::tTurnRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054f650 ??_GtTurnRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054f66c ??1tTurnRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054f6a1
nStoredProcedureArguments::tTurnRequest::tTurnRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0054f705
nStoredProcedureArguments::tTurnRequest::tTurnRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tCampaignInfo& info )
	: tRequestWithResponse( replyAddress, param_2 ),
	  field_18( info )
{
}
