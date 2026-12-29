// Unit:      unsorted/nAsyncDatabaseProcedure__tKillShips_005681CA.cpp
// Functions: 0x005681ca to 0x005681ca, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_KillShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005593e7_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: keeps it and asks for the character the ships belong
// to; 0x005682b2 takes the answer.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount and the request's getter of the ID at +0x18 with 0x005593e7; the
// casts reach the bodies under the names those addresses have.
// FUNCTION: STARFLEETOP 0x005681ca
void tKillShips::fn_005681ca( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> fRequest;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xc ), ( (fn_005593e7_owner&)fRequest ).fn_005593e7(), false );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}

}
