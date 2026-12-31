// Unit:      unsorted/nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.cpp
// Functions: 0x0055536f to 0x005553b7, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// The class is in the header included above; empty lines keep the line numbers.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00555363 _$E17
fn_004bd431_Object g_00555363_object;





// FUNCTION: STARFLEETOP 0x0055536f
nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse::tKillCharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse fn_005553b7_Response;

#pragma inline_depth(0)
void fn_005553b7_use( fn_005553b7_Response* response )
{
	response->fn_005553b7_Response::~fn_005553b7_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0055539b ??_GtKillCharactersResponse@tKillCharactersRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x005553b7 ??1tKillCharactersResponse@tKillCharactersRequest@nStoredProcedureArguments@@UAE@XZ
