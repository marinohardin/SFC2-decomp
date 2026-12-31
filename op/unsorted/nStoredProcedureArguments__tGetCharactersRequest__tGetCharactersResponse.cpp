// Unit:      unsorted/nStoredProcedureArguments__tGetCharactersRequest__tGetCharactersResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

using namespace nStoredProcedureArguments;

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x005536ce
void fn_005536ce() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x005536da
tGetCharactersRequest::tGetCharactersResponse::tGetCharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x00553706 ??_GtGetCharactersResponse@tGetCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00553722 ??1tGetCharactersResponse@tGetCharactersRequest@nStoredProcedureArguments@@UAE@XZ
