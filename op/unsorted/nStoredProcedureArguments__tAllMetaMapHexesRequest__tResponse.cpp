#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// The original's reader for this vector (0x0054add0) builds each element as tMetaMapHex( 0 )
// rather than by default construction, so it is a specialization of its own; only declared here.
namespace nDataStore
{
template<>
tInput& operator>>( tInput& input, std::vector< tMetaMapHex >& value );
template<>
tOutput& operator<<( tOutput& output, const std::vector< tMetaMapHex >& value );
};

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054acb4
void tAllMetaMapHexesRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c;
}

// FUNCTION: STARFLEETOP 0x0054acc6
void tAllMetaMapHexesRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_0c;
}

};
