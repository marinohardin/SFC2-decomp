// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterPosition_00594B3B.cpp
// Functions: 0x00594b3b to 0x00594c11, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPosition.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.h"

// MATCH-ONLY: the casts reach two folded getters under the names the symbol table has; see
// 0x005945ab.
// FUNCTION: STARFLEETOP 0x00594b3b
void nAsyncCharacterProcedures::tGetCharacterPosition::fn_00594b3b( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tGetCharacterPositionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x11 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x1e, &request );
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00594c11
void nAsyncCharacterProcedures::tGetCharacterPosition::fn_00594c11( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
