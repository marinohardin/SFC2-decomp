//	nStoredProcedureArguments__tEconomicStatusRequest.cpp
//
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054b556
tEconomicStatusRequest::tEconomicStatusRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054b584
tEconomicStatusRequest::tEconomicStatusRequest( long param_1, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_3 )
	: tRequestWithResponse( replyAddress, param_3 )
	, field_18( param_1 )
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

// FUNCTION: STARFLEETOP 0x0054ee75
void tEconomicStatusRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << static_cast<int32u>( field_18 );
}

}
