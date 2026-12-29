// Unit:      unsorted/nAsyncDatabaseProcedure__tStoreBattleResult_00574398.cpp
// Functions: 0x00574398 to 0x00574398, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tStoreBattleResult.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: hands the battle it carries to the database.
// MATCH-ONLY: the linker folded the request's getter of its battle (+0x10) with
// tGetClientCharacterResponse's (0x0058c2e1); the cast reaches it under the name the symbol
// table has.
// FUNCTION: STARFLEETOP 0x00574398
void tStoreBattleResult::fn_00574398( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tStoreBattleResultRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	fpAsyncDatabase->vfunction39( (tBattles*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)request ).fn_0058c2e1() );
}

}
