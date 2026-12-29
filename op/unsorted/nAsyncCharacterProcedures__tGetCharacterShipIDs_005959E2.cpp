// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterShipIDs_005959E2.cpp
// Functions: 0x005959e2 to 0x00595ab8, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tGetCharacterShipIDs.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest__tGetCharacterShipIDsResponse.h"
#include <vector>

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// MATCH-ONLY: the casts reach two folded getters under the names the symbol table has; see
// 0x005945ab.
// FUNCTION: STARFLEETOP 0x005959e2
void nAsyncCharacterProcedures::tGetCharacterShipIDs::fn_005959e2( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tGetCharacterShipIDsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x12 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x1f, &request );
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00595ab8
void nAsyncCharacterProcedures::tGetCharacterShipIDs::fn_00595ab8( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterShipIDsRequest::tGetCharacterShipIDsResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
