#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"
#include "unsorted/nSwitch__tAddress.h"

using namespace nSwitch;

// FUNCTION: STARFLEETOP 0x00555dc8
nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDRequest()
{
}

// FUNCTION: STARFLEETOP 0x00555e0b ??_GtSetPreparedMissionsIDRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00555e27 ??1tSetPreparedMissionsIDRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00555e6b
nStoredProcedureArguments::tSetPreparedMissionsIDRequest::tSetPreparedMissionsIDRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4, bool param_5 )
	: tRequestWithResponse( replyAddress, param_2 ),
	m_18( param_3 ),
	m_28( param_4 ),
	m_38( param_5 )
{
}

// FUNCTION: STARFLEETOP 0x00555f07
void nStoredProcedureArguments::tSetPreparedMissionsIDRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << m_18 << m_28 << m_38;
}

// FUNCTION: STARFLEETOP 0x00555f4b
void nStoredProcedureArguments::tSetPreparedMissionsIDRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	m_38 = ( input >> m_18 >> m_28 ).Get() != 0;
}
