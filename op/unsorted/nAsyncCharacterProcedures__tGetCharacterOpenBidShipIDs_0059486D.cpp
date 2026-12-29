// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs_0059486D.cpp
// Functions: 0x0059486d to 0x00594943, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"
#include <vector>

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// MATCH-ONLY: the casts reach two folded getters under the names the symbol table has; see
// 0x005945ab.
// FUNCTION: STARFLEETOP 0x0059486d
void nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs::fn_0059486d( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x14 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x21, &request );
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00594943
void nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs::fn_00594943( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
