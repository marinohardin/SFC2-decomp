// Unit:      unsorted/nAsyncMapProcedures__tUpdatePoliticalTensionMatrix_005B4ED4.cpp
// Functions: 0x005b4ed4 to 0x005b4f99, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tUpdatePoliticalTensionMatrix.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_00572ac3_vector.h"

// The callback for the request: reads it and sends its matrix on to the address the procedure
// holds.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has. tAsyncProcedure::fn_00719490 (0x00719490) is
// tThreadPool::GetThreadCount there, and the request's matrix (its +0x18, 0x0055e877) is read by
// tGetCharactersRequest's getter.
// FUNCTION: STARFLEETOP 0x005b4ed4
void nAsyncMapProcedures::tUpdatePoliticalTensionMatrix::fn_005b4ed4( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;
	fn_00719050();

	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x16 ), (const tPoliticalTensionMatrix&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	field_1c->fn_00714020( (nSwitch::tAddress*)field_44.Get(), 0x2e, &request );
}

// The callback for the answer: hands the response's value to the map controller and sends the
// response on to the request's reply address.
// MATCH-ONLY: the response's getter (its +0x10, 0x0058c2e1) is folded with
// tGetClientCharacterResponse's, the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005b4f99
void nAsyncMapProcedures::tUpdatePoliticalTensionMatrix::fn_005b4f99( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	( (tMapCtlrS*)fpMapCtlrS )->fn_005b9f12( ( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
