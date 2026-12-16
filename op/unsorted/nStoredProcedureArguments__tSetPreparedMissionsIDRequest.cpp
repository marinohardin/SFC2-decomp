#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"

using namespace nSwitch;

// FUNCTION: STARFLEETOP 0x00555dc8
nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDRequest()
{
}

// FUNCTION: STARFLEETOP 0x00555e27 ??1tSetPreparedMissionsIDRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00555f4b
void nStoredProcedureArguments::tSetPreparedMissionsIDRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	m_38 = ( input >> m_18 >> m_28 ).Get() != 0;
}
