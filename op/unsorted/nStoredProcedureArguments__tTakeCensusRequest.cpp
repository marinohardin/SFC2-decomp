#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0054eec4
// FUNCTION: STARFLEETOP 0x0054ef44
nStoredProcedureArguments::tTakeCensusRequest::~tTakeCensusRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054ef4f
void nStoredProcedureArguments::tTakeCensusRequest::StreamOut(nDataStore::tOutput& output) const
{
	tRequestWithResponse::StreamOut(output);
	output << (int16u)field_18 << (int16u)field_1a;
}
