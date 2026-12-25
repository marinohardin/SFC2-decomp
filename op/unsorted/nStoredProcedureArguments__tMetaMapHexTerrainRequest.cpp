// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest.cpp
// Functions: 0x0054d9f9 to 0x0054dae7, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy (0x00428313)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0054d9f9
void nStoredProcedureArguments::tMetaMapHexTerrainRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> *(int32u*)&field_1c >> *(int32u*)&field_18 >> field_20;
}

// FUNCTION: STARFLEETOP 0x0054da2d
void nStoredProcedureArguments::tMetaMapHexTerrainRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << (int32u)field_1c << (int32u)field_18 << field_20;
}

// FUNCTION: STARFLEETOP 0x0054da5f
nStoredProcedureArguments::tMetaMapHexTerrainRequest::tMetaMapHexTerrainRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054da96 ??_GtMetaMapHexTerrainRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor; the constructor above makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054dab2 ??1tMetaMapHexTerrainRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054dae7
nStoredProcedureArguments::tMetaMapHexTerrainRequest::tMetaMapHexTerrainRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, long param_3, long param_4, nDatabase::tID param_5 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	field_18( param_3 ),
	field_1c( param_4 ),
	field_20( param_5 )
{
}
