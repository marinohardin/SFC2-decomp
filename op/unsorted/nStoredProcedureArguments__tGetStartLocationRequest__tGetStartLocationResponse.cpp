// Unit:      unsorted/nStoredProcedureArguments__tGetStartLocationRequest__tGetStartLocationResponse.cpp

#include "unsorted/nStoredProcedureArguments__tGetStartLocationRequest.h"
// The classes are in unsorted/nStoredProcedureArguments__tGetStartLocationRequest.h; empty lines keep the line numbers.

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054bb4d
void fn_0054bb4d()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0054bb59
nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationResponse::tGetStartLocationResponse()
	: tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0054bb92 ??_GtGetStartLocationResponse@tGetStartLocationRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054bbae ??1tGetStartLocationResponse@tGetStartLocationRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054bbe3
nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationResponse::tGetStartLocationResponse( int32 param_1, const tHexPoint& param_2 )
	: tResponse( param_1 ), m_10( param_2 )
{
}
