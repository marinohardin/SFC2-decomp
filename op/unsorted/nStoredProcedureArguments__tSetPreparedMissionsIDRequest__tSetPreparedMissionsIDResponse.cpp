// Unit:      unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest__tSetPreparedMissionsIDResponse.cpp
// Functions: 0x00555d25 to 0x00555d7a, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDResponse : public nSwitch::tResponse
	{
	public:
		tSetPreparedMissionsIDResponse();
		nDatabase::tID field_10;
	};
}

// FUNCTION: STARFLEETOP 0x00555d25
nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDResponse::tSetPreparedMissionsIDResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDResponse fn_00555d7a_Response;

#pragma inline_depth(0)
void fn_00555d7a_use( fn_00555d7a_Response* response )
{
	response->fn_00555d7a_Response::~fn_00555d7a_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00555d5e ??_GtSetPreparedMissionsIDResponse@tSetPreparedMissionsIDRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00555d7a ??1tSetPreparedMissionsIDResponse@tSetPreparedMissionsIDRequest@nStoredProcedureArguments@@UAE@XZ
