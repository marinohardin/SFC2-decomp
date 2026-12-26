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

// The destructors are implicit; the constructor above makes this unit emit them with the vtable.
// FUNCTION: STARFLEETOP 0x0054e3de ??_GtUpdatePoliticalTensionMatrixRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054e3fa ??1tUpdatePoliticalTensionMatrixRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054e447
tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, tPoliticalTensionMatrix matrix )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
	field_18 = matrix;
}

};
