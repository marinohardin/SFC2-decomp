//	nStoredProcedureArguments__tChooseMissionRequest__tChooseMissionResponse.cpp
//
//	The response to a choose mission request (original file unknown).
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in nDataStore__tBuffer_00428313.cpp (0x00428313)
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

using namespace nStoredProcedureArguments;

// The constructor's definition is what makes this unit emit the class's vtable and implicit
// destructor.
// HYPOTHESIS: tResponse's argument type is not known.
// FUNCTION: STARFLEETOP 0x0054fd38
tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( -1 ),
	  field_24( true )
{
}

// FUNCTION: STARFLEETOP 0x0054fd7c ??_GtChooseMissionResponse@tChooseMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054fd98 ??1tChooseMissionResponse@tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the parameters' names and meanings; the last is the request answered, as above.
// FUNCTION: STARFLEETOP 0x0054fdcd
tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( int32u param_1, nDatabase::tID id, bool flag, const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( param_1 ),
	  field_14( id ),
	  field_24( flag )
{
}

// HYPOTHESIS: the first call is the base's stream function, which the exe holds as
// tDateAndTime::StreamOut (identical code), as for the other responses.
// FUNCTION: STARFLEETOP 0x0054fe2e
void tChooseMissionRequest::tChooseMissionResponse::StreamOut( nDataStore::tOutput& output ) const
{
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	output << field_10 << field_14 << field_24;
}

namespace nStoredProcedureArguments
{
// FUNCTION: STARFLEETOP 0x0054fe6f
void tChooseMissionRequest::tChooseMissionResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );

	field_24 = ( input >> field_10 >> field_14 ).Get() != 0;
}
}
