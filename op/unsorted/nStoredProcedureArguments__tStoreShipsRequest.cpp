#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tTeamMissionCompleteResults.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055a9f2
tStoreShipsRequest::tStoreShipsRequest()
{
}

// HYPOTHESIS: the original's destructor is implicit and stores no vftable before the member
// destructors; this explicit empty one adds that store.
// FUNCTION: STARFLEETOP 0x0055aa3e
// FUNCTION: STARFLEETOP 0x0055aa5a
tStoreShipsRequest::~tStoreShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055ab3a
void tStoreShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// HYPOTHESIS: 0x0053e8db is declared on the input stream; its real types are not known.
	*(nDataStore::tOutput*)&fn_0053e8db( *(nDataStore::tInput*)&output, (void*)&field_18 ) << field_28;
}

// FUNCTION: STARFLEETOP 0x0055ab65
void tStoreShipsRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	nDataStore::operator>>( input, field_18 ) >> field_28;
}

}
