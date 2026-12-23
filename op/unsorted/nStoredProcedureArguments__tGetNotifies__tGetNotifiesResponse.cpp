// Unit:      unsorted/nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.cpp
// Functions: 0x0055ea2c to 0x0055eabe, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.h"

// MATCH-ONLY: never called; the copy installs the vtable, which makes VC6 emit the implicit
// destructor with the member's destructor inlined.
typedef nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse fn_0055ea2c_Response;

fn_0055ea2c_Response* fn_0055ea2c_use( const fn_0055ea2c_Response& response )
{
	return new fn_0055ea2c_Response( response );
}

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0055ea2c ??1tGetNotifiesResponse@tGetNotifies@nStoredProcedureArguments@@UAE@XZ
