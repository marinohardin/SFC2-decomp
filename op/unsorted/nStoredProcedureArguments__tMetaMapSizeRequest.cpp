// Unit:      unsorted/nStoredProcedureArguments__tMetaMapSizeRequest.cpp
// Functions: 0x0054e0c8 to 0x0054e0da, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapSizeRequest.h"
#include "unsorted/nSwitch__tAddress.h"

using namespace nStoredProcedureArguments;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054e0c8
tMetaMapSizeRequest::tMetaMapSizeRequest()
{
}

}

// FUNCTION: STARFLEETOP 0x0054e0da
tMetaMapSizeRequest::tMetaMapSizeRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2 ) : nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
}
