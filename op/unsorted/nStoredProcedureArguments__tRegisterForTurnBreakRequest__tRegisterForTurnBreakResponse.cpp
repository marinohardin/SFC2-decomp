//	nStoredProcedureArguments__tRegisterForTurnBreakRequest__tRegisterForTurnBreakResponse.cpp
//
//	Original file unknown; functions of tRegisterForTurnBreakResponse.

#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x0054f0ad
void fn_0054f0ad()
{
	atexit( fn_004bd431 );
}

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
