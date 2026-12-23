// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.cpp
// Functions: 0x0054d08f to 0x0054d225, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054d106
tMetaMapHexUpdateRequest::tMetaMapHexUpdateRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}
