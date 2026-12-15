#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h"

// FUNCTION: STARFLEETOP 0x0054cc7f
void nStoredProcedureArguments::tMetaMapDescRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}
