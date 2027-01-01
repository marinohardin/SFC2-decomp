// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00553534
void fn_00553534() { atexit( fn_004bd431 ); }









// FUNCTION: STARFLEETOP 0x00553540
nStoredProcedureArguments::tGetCharacterShipIDsRequest::tGetCharacterShipIDsResponse::tGetCharacterShipIDsResponse()
	: tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00553569 ??_GtGetCharacterShipIDsResponse@tGetCharacterShipIDsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00553585 ??1tGetCharacterShipIDsResponse@tGetCharacterShipIDsRequest@nStoredProcedureArguments@@UAE@XZ
