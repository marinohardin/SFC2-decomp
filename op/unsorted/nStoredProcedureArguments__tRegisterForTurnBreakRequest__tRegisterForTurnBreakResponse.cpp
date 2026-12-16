//	nStoredProcedureArguments__tRegisterForTurnBreakRequest__tRegisterForTurnBreakResponse.cpp
//
//	Original file unknown; functions of tRegisterForTurnBreakResponse.

#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054f143
tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse::tRegisterForTurnBreakResponse( const tCurrentTime& time )
	: nSwitch::tResponse( 0 )
	, field_10( time )
{
}

};
