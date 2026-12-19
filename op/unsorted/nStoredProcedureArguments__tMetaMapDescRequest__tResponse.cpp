#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest__tResponse.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// Unit:      unsorted/nStoredProcedureArguments__tMetaMapDescRequest__tResponse.cpp
// Functions: 0x0054cc49 to 0x0054cc64, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x0054cc49
void nStoredProcedureArguments::tMetaMapDescRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c;
}

// FUNCTION: STARFLEETOP 0x0054cc64
void nStoredProcedureArguments::tMetaMapDescRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_0c;
}

