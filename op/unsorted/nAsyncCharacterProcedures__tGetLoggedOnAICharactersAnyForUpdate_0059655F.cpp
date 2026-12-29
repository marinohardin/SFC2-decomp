//	unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate_0059655F.cpp
// Unit:      unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate_0059655F.cpp
// Functions: 0x0059655f to 0x0059661f, 2 in op/UNITS.tsv

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"

#include "unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: GetThreadCount is folded with tAsyncProcedure::fn_00719490; the cast names it.
// FUNCTION: STARFLEETOP 0x0059655f
void nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate::fn_0059655f( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> *(nSwitch::tRequestWithResponse*)field_44;

	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xd ) );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x1b, &request );
}

// FUNCTION: STARFLEETOP 0x0059661f
void nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate::fn_0059661f( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate::tGetAllLoggedOnAICharactersForUpdateResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = (nSwitch::tRequestWithResponse*)field_44;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
