// Unit:      unsorted/nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.cpp

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// tBuffer::Read is in unsorted/nDataStore__tBuffer_00428313.cpp
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.h"

using namespace nStoredProcedureArguments;

typedef tGetFleetDataRequest::tGetFleetDataResponse fn_00554684_Response;

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x005547f6).
template<> std::vector< fn_00554684_Response::tFleetIconInfo >::~vector();

// MATCH-ONLY: declared only; the operator is a specialization in unsorted/fn_005547F6.cpp (0x00554884).
namespace nDataStore
{
template<> tOutput& operator<<( tOutput& output, const std::vector< fn_00554684_Response::tFleetIconInfo >& value );
template<> tInput& operator>>( tInput& input, std::vector< fn_00554684_Response::tFleetIconInfo >& value );
};

// FUNCTION: STARFLEETOP 0x0055463f
tGetFleetDataRequest::tGetFleetDataResponse::tGetFleetDataResponse()
	: tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00554668 ??_GtGetFleetDataResponse@tGetFleetDataRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00554684 ??1tGetFleetDataResponse@tGetFleetDataRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005546b9
void tGetFleetDataRequest::tGetFleetDataResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut, as in 0x00557a4e.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << field_10;
}

// FUNCTION: STARFLEETOP 0x005546d8
void tGetFleetDataRequest::tGetFleetDataResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> field_10;
}
