// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.cpp
// Functions: 0x0054e29f to 0x0054e2b1, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nSwitch__tAddress.h"

using namespace nStoredProcedureArguments;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054e29f
tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixRequest()
{
}

}

// FUNCTION: STARFLEETOP 0x0054e2b1
tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 ) : nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
}
