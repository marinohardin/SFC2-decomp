//	nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest.cpp
//
#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x00552f26
nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsRequest()
{
}

// FUNCTION: STARFLEETOP 0x00552f5d ??_GtGetCharacterOpenBidShipIDsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00552f79 ??1tGetCharacterOpenBidShipIDsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00552fae
nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
