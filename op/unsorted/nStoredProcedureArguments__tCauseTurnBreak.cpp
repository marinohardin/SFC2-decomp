// Unit:      unsorted/nStoredProcedureArguments__tCauseTurnBreak.cpp
// Functions: 0x0054f00b to 0x0054f08d, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tCauseTurnBreak.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0054f00b
nStoredProcedureArguments::tCauseTurnBreak::tCauseTurnBreak()
{
}

// FUNCTION: STARFLEETOP 0x0054f039
nStoredProcedureArguments::tCauseTurnBreak::tCauseTurnBreak( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 ) : nSwitch::tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0054f01d
// FUNCTION: STARFLEETOP 0x0054f08d
nStoredProcedureArguments::tCauseTurnBreak::~tCauseTurnBreak()
{
}
