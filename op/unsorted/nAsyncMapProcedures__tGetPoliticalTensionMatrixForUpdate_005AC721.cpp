// Unit:      unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate_005AC721.cpp
// Functions: 0x005ac721 to 0x005ac7bb, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate.h"
#include "unsorted/nSwitch__tAddress.h"

// The callback for message 20: keeps the request and asks for the matrix in its own name.
// HYPOTHESIS: field_44 holds the address the request goes to; the header's pointee is a placeholder.
// MATCH-ONLY: the cast reaches the procedure's address, a folded getter (0x00719490), under the
// name the symbol table has.
// FUNCTION: STARFLEETOP 0x005ac721
void nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate::fn_005ac721( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x15 ) );
	field_1c->fn_00714020( (nSwitch::tAddress*)field_44.Get(), 0x2d, &request );
}

// The callback for message 21, the answer: passes the matrix on to the first request's reply address.
// FUNCTION: STARFLEETOP 0x005ac7bb
void nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate::fn_005ac7bb( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
