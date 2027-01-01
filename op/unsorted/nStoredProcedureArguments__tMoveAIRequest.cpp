//	nStoredProcedureArguments__tMoveAIRequest.cpp
//
#include "unsorted/nStoredProcedureArguments__tMoveAIRequest.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054e143
void fn_0054e143() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054e14f
nStoredProcedureArguments::tMoveAIRequest::tMoveAIRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054e17d
nStoredProcedureArguments::tMoveAIRequest::tMoveAIRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0054e161
// FUNCTION: STARFLEETOP 0x0054e1d1
nStoredProcedureArguments::tMoveAIRequest::~tMoveAIRequest()
{
}
