#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"
#include "Common/DataStore/DataStoreInput.h"

// FUNCTION: STARFLEETOP 0x005509e2
void nStoredProcedureArguments::tForfeitEvent::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c;
}
