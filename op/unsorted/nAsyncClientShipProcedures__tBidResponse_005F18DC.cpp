// Unit:      unsorted/nAsyncClientShipProcedures__tBidResponse_005F18DC.cpp
// Functions: 0x005f18dc to 0x005f18dc, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncClientShipProcedures__tBidResponse.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tListBox_Select.h"
#include "unsorted/tMetaClientShipPanelCreator.h"	// tMetaClientShipPanel

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the answer to a bid: hands the ship panel the item bid on and the answer's
// number at +0xcc.
// MATCH-ONLY: the linker folded the response's getters of the item (+0x10, 0x0058c2e1) and of the
// number (+0xcc, 0x004c7579) with others of the same code; the casts reach them under the names the
// symbol table has.
// FUNCTION: STARFLEETOP 0x005f18dc
void nAsyncClientShipProcedures::tBidResponse::fn_005f18dc( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kBidResponse" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tBidRequest::tBidResponse response;
	input >> response;

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		( (tMetaClientShipPanel*)field_44 )->fn_005f3afb( (const tAuctionItem*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(), ( (tListBox_Select&)response ).tListBox_Select::vfunction71() );
	}
}
