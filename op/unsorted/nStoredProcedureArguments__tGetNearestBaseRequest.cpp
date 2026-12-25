#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tAddress.h"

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

// FUNCTION: STARFLEETOP 0x0054b766 ??_GtGetNearestBaseRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none
// (0x005ac128 also destroys the request inline). The constructor's definition above makes
// this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054b782 ??1tGetNearestBaseRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054b7b7
tGetNearestBaseRequest::tGetNearestBaseRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, long param_3, tHexPoint hex )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_1c( hex )
{
}

}
