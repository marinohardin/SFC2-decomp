// Unit:      unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.cpp
// Functions: 0x0054acd8 to 0x0054acea, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0054acea
nStoredProcedureArguments::tAllMetaMapHexesRequest::tAllMetaMapHexesRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 ) : nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
}
