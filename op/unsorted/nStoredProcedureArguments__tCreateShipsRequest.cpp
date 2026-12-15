#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00557bac
void tCreateShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_00557c15( output << field_18, field_2c ) << field_1c;
}

};
