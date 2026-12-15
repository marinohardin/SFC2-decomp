#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

// FUNCTION: STARFLEETOP 0x0054cccb
nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStore()
{
}

// The implicit destructor: the original's stores no vtable, so the class declares none. The
// constructor's definition above makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054cd1e ??1tMetaMapDescStore@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054f76c
void nStoredProcedureArguments::tMetaMapDescStore::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}

// FUNCTION: STARFLEETOP 0x0054f794
void nStoredProcedureArguments::tMetaMapDescStore::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18;
}
