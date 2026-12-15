#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054b6de
void tGetNearestBaseRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_1c;
}

}
