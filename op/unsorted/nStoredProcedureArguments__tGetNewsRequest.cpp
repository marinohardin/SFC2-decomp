//	nStoredProcedureArguments__tGetNewsRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tGetNewsRequest.cpp
// Functions: 0x0055c939 to 0x0055ca03, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0055c939
nStoredProcedureArguments::tGetNewsRequest::tGetNewsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055c98c
nStoredProcedureArguments::tGetNewsRequest::tGetNewsRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}

// FUNCTION: STARFLEETOP 0x0055c970
// FUNCTION: STARFLEETOP 0x0055ca03
nStoredProcedureArguments::tGetNewsRequest::~tGetNewsRequest()
{
}
