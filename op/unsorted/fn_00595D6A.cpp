// Unit:      unsorted/fn_00595D6A.cpp
// Functions: 0x00595d6a to 0x00595feb, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// HYPOTHESIS: an asynchronous procedure with a request at +0x50; its class is unknown.
class fn_00595d6a_object : public nSwitch::tAsyncProcedure
{
public:
	void fn_00595d6a( const nDataStore::tBuffer* pBuffer );

	int8u field_44[0x50 - 0x44];
	nStoredProcedureArguments::tGetCharactersRequest field_50;
};

// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount; the cast reaches the body under that name.
// FUNCTION: STARFLEETOP 0x00595d6a
void fn_00595d6a_object::fn_00595d6a( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_50;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), field_50.fn_0055e877(), field_50.fn_0055e896() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x14, &request );
}
