//	nStoredProcedureArguments__tRegisterForTurnBreakRequest__tRegisterForTurnBreakResponse.cpp
//
//	Original file unknown; functions of tRegisterForTurnBreakResponse.

#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054f0b9
tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse::tRegisterForTurnBreakResponse()
	: nSwitch::tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0054f0f2 ??_GtRegisterForTurnBreakResponse@tRegisterForTurnBreakRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054f10e ??1tRegisterForTurnBreakResponse@tRegisterForTurnBreakRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054f143
tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse::tRegisterForTurnBreakResponse( const tCurrentTime& time )
	: nSwitch::tResponse( 0 )
	, field_10( time )
{
}

};
