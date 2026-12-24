// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexRequest__tMetaMapHexResponse.cpp
// Functions: 0x005655e3 to 0x0056561e, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x005655e3
tMetaMapHexRequest::tMetaMapHexResponse::tMetaMapHexResponse()
	: nSwitch::tResponse( 0 ), m_10( false )
{
}

};

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse fn_0056561e_Response;

#pragma inline_depth(0)
void fn_0056561e_use( fn_0056561e_Response* response )
{
	response->fn_0056561e_Response::~fn_0056561e_Response();
}
#pragma inline_depth()

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0056561e ??1tMetaMapHexResponse@tMetaMapHexRequest@nStoredProcedureArguments@@UAE@XZ
