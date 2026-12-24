// Unit:      unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.cpp
// Functions: 0x0054def0 to 0x0054e058, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy (0x00428313)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054def0
tMetaMapMoveRequest::tMetaMapMoveRequest()
{
}

// HYPOTHESIS: the body is empty; the original stores no vftable here, as only an implicit
// destructor does, and the header declares one.
// FUNCTION: STARFLEETOP 0x0054df33
// FUNCTION: STARFLEETOP 0x0054df4f
tMetaMapMoveRequest::~tMetaMapMoveRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054df93
tMetaMapMoveRequest::tMetaMapMoveRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const tHexPoint& param_4, int32 param_5 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_4 ), field_3c( param_5 )
{
}

// FUNCTION: STARFLEETOP 0x0054e023
void tMetaMapMoveRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << field_28 << (int32u)field_3c;
}

// FUNCTION: STARFLEETOP 0x0054e058
void tMetaMapMoveRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_28 >> *(int32u*)&field_3c;
}

}
