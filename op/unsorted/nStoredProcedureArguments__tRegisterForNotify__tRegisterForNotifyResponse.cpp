// Unit:      unsorted/nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse.cpp
// Functions: 0x0055f292 to 0x0055f31c, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tRegisterForNotify.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tRegisterForNotify::tRegisterForNotifyResponse : public nSwitch::tResponse
	{
	public:
		tRegisterForNotifyResponse();
		tRegisterForNotifyResponse( const tNotify& notify );
		tNotify field_10;
	};
}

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
