// Unit:      unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest.cpp
// Functions: 0x0054e3a7 to 0x0054e447, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tUpdatePoliticalTensionMatrix.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054e3a7
tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixRequest()
{
}

// HYPOTHESIS: the original's destructor is likely implicit and stores no vftable before the
// member destructors; this explicit empty one adds that store.
// FUNCTION: STARFLEETOP 0x0054e3de
// FUNCTION: STARFLEETOP 0x0054e3fa
tUpdatePoliticalTensionMatrixRequest::~tUpdatePoliticalTensionMatrixRequest()
{
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054e447
tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tPoliticalTensionMatrix matrix )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
	field_18 = matrix;
}

};
