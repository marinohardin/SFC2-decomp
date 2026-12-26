#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Exceptions/Validate.h"

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"

// The classes are in ChooseMissionRequest.h; empty lines keep the line numbers. The elements
// stream through the vector operator>> emitted at 0x00550150.

// Defined in unsorted/fn_00550000.cpp.
namespace nDataStore { template<> tInput& operator>>( tInput& input, std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >& value ); }

using namespace nStoredProcedureArguments;













// FUNCTION: STARFLEETOP 0x0054ffe5
void tChooseMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 2;
	switch( c )
	{
	case 0:
		input >> fSelections;
		fValue = 45000;
		break;
	case 1:
		input >> fSelections >> fValue;
		break;
	case 2:
		fFlag = ( input >> fSelections >> fValue ).Get() != 0;
		break;
	default:
#line 195
		validate( 0 );
	}
}
