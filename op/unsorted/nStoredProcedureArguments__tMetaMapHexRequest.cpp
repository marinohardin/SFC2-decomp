// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexRequest.cpp
// Functions: 0x0054cf43 to 0x0054d061, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tAddress.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054cf43
tMetaMapHexRequest::tMetaMapHexRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054cf7a ??_GtMetaMapHexRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor; the constructor above makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054cf96 ??1tMetaMapHexRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054cfcb
tMetaMapHexRequest::tMetaMapHexRequest( tSmartPtr<nSwitch::tAddress> replyAddress, long param_2, tHexPoint param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), m_18( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0054d042
void tMetaMapHexRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> m_18;
}

// FUNCTION: STARFLEETOP 0x0054d061
void tMetaMapHexRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << m_18;
}
