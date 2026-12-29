// Unit:      unsorted/nAsyncDatabaseProcedure__tTradeInShip_00569573.cpp
// Functions: 0x00569573 to 0x00569573, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_TradeInShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005eae6a_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: keeps it and asks for the character who trades the
// ship in; 0x0056964b takes the answer.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount and the request's getter of the ID at +0x2c with 0x005eae6a; the
// casts reach the bodies under the names those addresses have.
// FUNCTION: STARFLEETOP 0x00569573
void tTradeInShip::fn_00569573( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> fRequest;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xd ), *(const nDatabase::tID*)( (fn_005eae6a_owner&)fRequest ).fn_005eae6a(), false );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}

}
