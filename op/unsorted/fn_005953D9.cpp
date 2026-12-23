#include "unsorted/nAsyncCharacterProcedures__tGetCharacters.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount, the name the SDK library gives that address; the cast reaches
// the body under it.
// FUNCTION: STARFLEETOP 0x005953d9
void nAsyncCharacterProcedures::tGetCharacters::fn_005953d9( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_4c;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 8 ), field_4c.fn_0055e877(), field_4c.fn_0055e896() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
}

// HYPOTHESIS: the callback for the characters' answer: reads the response and sends it on to
// the request's reply address.
// FUNCTION: STARFLEETOP 0x005954b7
void nAsyncCharacterProcedures::tGetCharacters::fn_005954b7( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = &field_4c;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
