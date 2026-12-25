// Unit:      unsorted/nStoredProcedureArguments__tReportNewsRequest__tReportNewsRequestResponse.cpp
// Functions: 0x0055cd05 to 0x0055cd8f, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"

// FUNCTION: STARFLEETOP 0x0055cd05
nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequestResponse::tReportNewsRequestResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequestResponse fn_0055cd5a_Response;

#pragma inline_depth(0)
void fn_0055cd5a_use( fn_0055cd5a_Response* response )
{
	response->fn_0055cd5a_Response::~fn_0055cd5a_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0055cd3e ??_GtReportNewsRequestResponse@tReportNewsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0055cd5a ??1tReportNewsRequestResponse@tReportNewsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055cd8f
nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequestResponse::tReportNewsRequestResponse( const tNewsStory& story )
	: tResponse( 0 ), field_10( story )
{
}
