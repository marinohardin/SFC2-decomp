// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharacterMedals_005945AB.cpp
// Functions: 0x005945ab to 0x00594681, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tGetCharacterMedals.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has. tAsyncProcedure::fn_00719490 (0x00719490) is
// tThreadPool::GetThreadCount there, and the request's identifier (its +0x18, 0x0055e877) is
// read by tGetCharactersRequest's getter.
// FUNCTION: STARFLEETOP 0x005945ab
void nAsyncCharacterProcedures::tGetCharacterMedals::fn_005945ab( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tGetCharacterMedalsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x16 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x23, &request );
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00594681
void nAsyncCharacterProcedures::tGetCharacterMedals::fn_00594681( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterMedalsRequest::tGetCharacterMedalsResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
