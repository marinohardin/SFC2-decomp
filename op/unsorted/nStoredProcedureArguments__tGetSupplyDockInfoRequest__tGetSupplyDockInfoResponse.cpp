// Unit:      unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest__tGetSupplyDockInfoResponse.cpp
// Functions: 0x00558c9d to 0x00558cf2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tSupplyDockInfo.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x10.
namespace nStoredProcedureArguments { class tGetSupplyDockInfoRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetSupplyDockInfoResponse : public nSwitch::tResponse
		{
		public:
			tGetSupplyDockInfoResponse();
			tSupplyDockInfo field_10;
		};
	};
}

// FUNCTION: STARFLEETOP 0x00558c9d
nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse::tGetSupplyDockInfoResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse fn_00558cf2_Response;

#pragma inline_depth(0)
void fn_00558cf2_use( fn_00558cf2_Response* response )
{
	response->fn_00558cf2_Response::~fn_00558cf2_Response();
}
#pragma inline_depth()

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00558cf2 ??1tGetSupplyDockInfoResponse@tGetSupplyDockInfoRequest@nStoredProcedureArguments@@UAE@XZ
