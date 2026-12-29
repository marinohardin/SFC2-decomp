// Unit:      unsorted/nAsyncNewsProcedures__tRequestNews_005A58D7.cpp
// Functions: 0x005a58d7 to 0x005a59a1, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncNewsProcedures__tRequestNews.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has (tThreadPool::GetThreadCount for the
// procedure's address, tGetCharactersRequest's getter for the request's identifier).
// FUNCTION: STARFLEETOP 0x005a58d7
void nAsyncNewsProcedures::tRequestNews::fn_005a58d7( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tGetNewsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ), (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x3e, &request );
}

// HYPOTHESIS: reads the database's response and passes it on to the address the request gives.
// FUNCTION: STARFLEETOP 0x005a59a1
void nAsyncNewsProcedures::tRequestNews::fn_005a59a1( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse response;
	input >> response;

	fn_00719050();
	field_1c->fn_00714020( field_48.vfunction8().Get(), field_48.vfunction9(), &response );
}
