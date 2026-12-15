#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/nStoredProcedureArguments__tUpdatePreparedMissionRequest.h"
// The class is in nStoredProcedureArguments__tUpdatePreparedMissionRequest.h beside this unit;
// empty lines keep the line numbers.
using namespace nStoredProcedureArguments;




















// FUNCTION: STARFLEETOP 0x00551a84
void nStoredProcedureArguments::tUpdatePreparedMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 0;
	if( c != 0 )
	{
#line 102
		validate( 0 );
	}
	else
	{
		nDataStore::tStreamable* data = &fData;
		input >> *data;
	}
}
