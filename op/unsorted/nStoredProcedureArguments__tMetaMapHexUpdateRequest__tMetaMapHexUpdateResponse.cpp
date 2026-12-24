// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest__tMetaMapHexUpdateResponse.cpp
// Functions: 0x00566f10 to 0x00566f4b, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00566f10
tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse::tMetaMapHexUpdateResponse()
	: nSwitch::tResponse( 0 ), m_10( false )
{
}

};

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse fn_00566f4b_Response;

#pragma inline_depth(0)
void fn_00566f4b_use( fn_00566f4b_Response* response )
{
	response->fn_00566f4b_Response::~fn_00566f4b_Response();
}
#pragma inline_depth()

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00566f4b ??1tMetaMapHexUpdateResponse@tMetaMapHexUpdateRequest@nStoredProcedureArguments@@UAE@XZ
