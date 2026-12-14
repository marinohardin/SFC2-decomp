#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMissionProfile.h"
#include <vector>
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
// The class is in ReadyToPlayRequest.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x005517de
void nStoredProcedureArguments::tReadyToPlayRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 1;
	switch( c )
	{
	case 0:
		input >> fA;
		break;
	case 1:
		input >> fA >> fB;
		break;
	default:
#line 145
		validate( 0 );
	}
}
