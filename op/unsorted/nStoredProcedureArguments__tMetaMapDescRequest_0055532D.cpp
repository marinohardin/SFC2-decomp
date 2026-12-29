#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h"

// FUNCTION: STARFLEETOP 0x0055532d
void nStoredProcedureArguments::tMetaMapDescRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	field_18 = input.Get() != 0;
}
