// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00552ea0
void fn_00552ea0() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00552eac
nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse::tGetCharacterOpenBidShipIDsResponse()
	: tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00552ed5 ??_GtGetCharacterOpenBidShipIDsResponse@tGetCharacterOpenBidShipIDsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00552ef1 ??1tGetCharacterOpenBidShipIDsResponse@tGetCharacterOpenBidShipIDsRequest@nStoredProcedureArguments@@UAE@XZ
