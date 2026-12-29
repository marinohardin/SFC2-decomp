// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterPrestige_00594E0C.cpp
// Functions: 0x00594e0c to 0x00594ee2, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPrestige.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: the casts reach two folded getters under the names the symbol table has; see
// 0x005945ab.
// FUNCTION: STARFLEETOP 0x00594e0c
void nAsyncCharacterProcedures::tGetCharacterPrestige::fn_00594e0c( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tGetCharacterPrestigeRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x13 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x20, &request );
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00594ee2
void nAsyncCharacterProcedures::tGetCharacterPrestige::fn_00594ee2( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterPrestigeRequest::tGetCharacterPrestigeResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
