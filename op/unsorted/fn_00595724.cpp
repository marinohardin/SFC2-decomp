//	unsorted/fn_00595724.cpp
// Unit:      unsorted/fn_00595724.cpp
// Functions: 0x00595724 to 0x005957e5, 2 in op/UNITS.tsv

#include "unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"

// HYPOTHESIS: the callback belongs to tGetCharactersForUpdate: it follows that class's
// destructor, as 0x005954b7 follows tGetCharacters.
// FUNCTION: STARFLEETOP 0x005957e5
void nAsyncCharacterProcedures::tGetCharactersForUpdate::fn_005957e5( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = &field_50;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
