#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054b6de
void tGetNearestBaseRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_1c;
}

// FUNCTION: STARFLEETOP 0x0054b707
void tGetNearestBaseRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << (unsigned long)field_18 << field_1c;
}

// FUNCTION: STARFLEETOP 0x0054b72f
tGetNearestBaseRequest::tGetNearestBaseRequest()
{
}

// The implicit destructor: the original's stores no vtable, so the class declares none
// (0x005ac128 also destroys the request inline). The constructor's definition above makes
// this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054b782 ??1tGetNearestBaseRequest@nStoredProcedureArguments@@UAE@XZ

}
