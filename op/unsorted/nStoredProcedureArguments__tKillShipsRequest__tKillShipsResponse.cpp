// Unit:      unsorted/nStoredProcedureArguments__tKillShipsRequest__tKillShipsResponse.cpp
// Functions: 0x0055919d to 0x005591e5, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tKillShipsRequest.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

using namespace nStoredProcedureArguments;

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00559191 _$E17
fn_004bd431_Object g_00559191_object;

// MATCH-ONLY: the cast; the original hands the argument's word to tResponse's constructor.
// FUNCTION: STARFLEETOP 0x0055919d
tKillShipsRequest::tKillShipsResponse::tKillShipsResponse( const tKillShipsRequest* pRequest )
	: tResponse( (int32)pRequest )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tKillShipsRequest::tKillShipsResponse fn_005591e5_Response;

#pragma inline_depth(0)
void fn_005591e5_use( fn_005591e5_Response* response )
{
	response->fn_005591e5_Response::~fn_005591e5_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x005591c9 ??_GtKillShipsResponse@tKillShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x005591e5 ??1tKillShipsResponse@tKillShipsRequest@nStoredProcedureArguments@@UAE@XZ
