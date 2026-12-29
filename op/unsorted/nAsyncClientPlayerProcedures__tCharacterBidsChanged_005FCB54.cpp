// Unit:      unsorted/nAsyncClientPlayerProcedures__tCharacterBidsChanged_005FCB54.cpp
// Functions: 0x005fcb54 to 0x005fcb54, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterBidsChanged.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"

namespace nAsyncClientPlayerProcedures
{

// MATCH-ONLY: the response's result getter is folded with nException::tBaseException::GetFile
// (0x006fd600); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x005fcb54
void tCharacterBidsChanged::fn_005fcb54( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	if( (int32)( (nException::tBaseException&)response ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
	{
		return;
	}
	nLog::error << "Did not get character open bids" << nLog::report;
	throw;
}

}
