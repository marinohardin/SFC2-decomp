// Unit:      unsorted/nAsyncDatabaseProcedure__tStoreMetaMapDesc_00566B8F.cpp
// Functions: 0x00566b8f to 0x00566b8f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tStoreMetaMapDesc.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore__tMetaMapDescStoreResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaMapDesc.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: hands the map description to one of two functions
// of the database, by whether it already has a valid identifier, and answers with it.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's description (+0x18, 0x0055e877)
// and its vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00566b8f
void tStoreMetaMapDesc::fn_00566b8f( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tMetaMapDescStore request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	tMetaMapDesc desc( (const tMetaMapDesc&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	if( desc.GetID().IsValid() )
		fpAsyncDatabase->vfunction46( &desc );
	else
		fpAsyncDatabase->vfunction33( &desc );

	nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStoreResponse response( desc );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
