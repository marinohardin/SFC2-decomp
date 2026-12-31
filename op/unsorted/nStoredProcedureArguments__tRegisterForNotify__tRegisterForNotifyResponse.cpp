// Unit:      unsorted/nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse.cpp
// Functions: 0x0055f292 to 0x0055f31c, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse.h"

// The class is in the header above; empty lines keep the line numbers.
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055f286
void fn_0055f286() { atexit( fn_004bd431 ); }


// FUNCTION: STARFLEETOP 0x0055f292
nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotifyResponse::tRegisterForNotifyResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotifyResponse fn_0055f2e7_Response;

#pragma inline_depth(0)
void fn_0055f2e7_use( fn_0055f2e7_Response* response )
{
	response->fn_0055f2e7_Response::~fn_0055f2e7_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0055f2cb ??_GtRegisterForNotifyResponse@tRegisterForNotify@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0055f2e7 ??1tRegisterForNotifyResponse@tRegisterForNotify@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055f31c
nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotifyResponse::tRegisterForNotifyResponse( const tNotify& notify )
	: tResponse( 0 ), field_10( notify )
{
}
