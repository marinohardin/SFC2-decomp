//	nStoredProcedureArguments__tEconomicStatusRequest.cpp
//
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "Common/DataStore/DataStoreInput.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054b556
tEconomicStatusRequest::tEconomicStatusRequest()
{
}

// The body is empty in the original too: 0x0054b5de only restores the vftable and goes on to
// the base destructor.
// FUNCTION: STARFLEETOP 0x0054b568
// FUNCTION: STARFLEETOP 0x0054b5de
tEconomicStatusRequest::~tEconomicStatusRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054b5e9
void tEconomicStatusRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18;
}

}
