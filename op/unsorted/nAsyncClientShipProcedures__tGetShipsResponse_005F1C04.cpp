// Unit:      unsorted/nAsyncClientShipProcedures__tGetShipsResponse_005F1C04.cpp
// Functions: 0x005f1c04 to 0x005f1c04, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncClientShipProcedures__tGetShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tMetaClientShipPanelCreator.h"	// tMetaClientShipPanel

// The callback for the answer to the request for the ships on auction: hands them to the ship panel.
// MATCH-ONLY: the linker folded the response's getter of the ships (+0x10, 0x0058c2e1) with others
// of the same code; the cast reaches it under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005f1c04
void nAsyncClientShipProcedures::tGetShipsResponse::fn_005f1c04( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kGetShipsResponse" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse response;
	input >> response;

	( (tMetaClientShipPanel*)field_44 )->fn_005f3a83( (const fn_00556ab0_Member*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
}
