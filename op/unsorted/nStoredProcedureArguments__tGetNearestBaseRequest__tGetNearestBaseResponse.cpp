// Unit:      unsorted/nStoredProcedureArguments__tGetNearestBaseRequest__tGetNearestBaseResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"

#include "unsorted/tGetNearestBaseResponse.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0054b61b
void fn_0054b61b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0054b627
nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse::tGetNearestBaseResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x0054b663 ??_GtGetNearestBaseResponse@tGetNearestBaseRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054b67f ??1tGetNearestBaseResponse@tGetNearestBaseRequest@nStoredProcedureArguments@@UAE@XZ
