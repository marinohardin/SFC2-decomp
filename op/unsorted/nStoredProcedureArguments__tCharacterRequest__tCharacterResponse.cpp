// Unit:      unsorted/nStoredProcedureArguments__tCharacterRequest__tCharacterResponse.cpp
// Functions: 0x005556cc to 0x00555724, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005556c0 _$E22
fn_004bd431_Object g_005556c0_object;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x005556cc
tCharacterRequest::tCharacterResponse::tCharacterResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tCharacterRequest::tCharacterResponse fn_00555724_Response;

#pragma inline_depth(0)
void fn_00555724_use( fn_00555724_Response* response )
{
	response->fn_00555724_Response::~fn_00555724_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00555708 ??_GtCharacterResponse@tCharacterRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00555724 ??1tCharacterResponse@tCharacterRequest@nStoredProcedureArguments@@UAE@XZ
