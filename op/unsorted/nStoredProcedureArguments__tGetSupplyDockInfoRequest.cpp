//	nStoredProcedureArguments__tGetSupplyDockInfoRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetSupplyDockInfoRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.cpp
// Functions: 0x00558dfd to 0x00558ec7, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.h; empty lines keep the line numbers.
#include "unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.h"






















// FUNCTION: STARFLEETOP 0x00558dfd
nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoRequest()
{
}

// FUNCTION: STARFLEETOP 0x00558e50
nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}

// FUNCTION: STARFLEETOP 0x00558e34
// FUNCTION: STARFLEETOP 0x00558ec7
nStoredProcedureArguments::tGetSupplyDockInfoRequest::~tGetSupplyDockInfoRequest()
{
}
