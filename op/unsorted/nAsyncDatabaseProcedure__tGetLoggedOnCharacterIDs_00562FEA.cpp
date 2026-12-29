// Unit:      unsorted/nAsyncDatabaseProcedure__tGetLoggedOnCharacterIDs_00562FEA.cpp
// Functions: 0x00562fea to 0x00562fea, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetLoggedOnCharacterIDs.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetLoggedOnCharacterIDsRequest.h"

// Defined in unsorted/fn_00554EF9.cpp (0x00554ef9).
unsigned char __fastcall fn_00554ef9( const unsigned char* request );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: has the database fill the response's identifiers,
// with the request's flag, and sends the response.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's identifiers (+0x10, 0x0058c2e1)
// and the request's vfunction9 (+0x14, 0x00716950). The getter of the request's flag (+0x18) is
// called by the name 0x00554ef9 is claimed under; the cast of its type makes the result the bool
// the database takes.
// FUNCTION: STARFLEETOP 0x00562fea
void tGetLoggedOnCharacterIDs::fn_00562fea( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest request;
	input >> request;

	fn_00719050();
	nStoredProcedureArguments::tGetLoggedOnCharacterIDsRequest::tGetLoggedOnCharacterIDsRequestResponse response;
	fpAsyncDatabase->vfunction6( (std::vector<nDatabase::tID>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(),
		( (bool (__fastcall*)( const unsigned char* ))fn_00554ef9 )( (const unsigned char*)&request ) );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
