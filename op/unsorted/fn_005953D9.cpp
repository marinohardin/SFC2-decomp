#include "unsorted/nAsyncCharacterProcedures__tGetCharacters.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"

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
