//	unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate_00595724.cpp
// Unit:      unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate_00595724.cpp
// Functions: 0x00595724 to 0x005957e5, 2 in op/UNITS.tsv

#include "unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/fn_0053e0e7_assign.h"

// The callback for the client's request: asks the database for the characters it names.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount; the cast reaches the body under that name.
// HYPOTHESIS: the cast drops the getter's const; the original may have a second, non-const
// getter folded with it.
// FUNCTION: STARFLEETOP 0x00595724
void nAsyncCharacterProcedures::tGetCharactersForUpdate::fn_00595724( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_50;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ), false );
	(std::vector<nDatabase::tID>&)request.fn_0055e877() = field_50.fn_0055e877();
	field_1c->fn_00714020( field_4c.Get(), 0x17, &request );
}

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
