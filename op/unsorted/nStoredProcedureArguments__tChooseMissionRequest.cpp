// Unit:      unsorted/nStoredProcedureArguments__tChooseMissionRequest.cpp
// Functions: 0x0054fea7 to 0x0054ffa3, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "unsorted/tStoresState.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nDataStore
{
// The vector operator emitted at 0x005500fa (unsorted/fn_00550000.cpp).
tOutput& operator<<( tOutput& output, const std::vector<tStoresState::tFighterInfo>& value );
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054fea7
tChooseMissionRequest::tChooseMissionRequest()
	: fValue( 45000 ), fFlag( false )
{
	fObjectVersion = 2;
}

// FUNCTION: STARFLEETOP 0x0054fef7 ??1tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054ff2c
tChooseMissionRequest::tChooseMissionRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2, const std::vector<tMissionSelection>& selections, int32u value, bool flag )
	: tRequestWithResponse( address, param_2 ), fSelections( selections ), fValue( value ), fFlag( flag )
{
	fObjectVersion = 2;
}

// FUNCTION: STARFLEETOP 0x0054ffa3
void tChooseMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// MATCH-ONLY: the original calls the identical code of another vector's operator, so the
	// selections are viewed as that type.
	output << *(const std::vector<tStoresState::tFighterInfo>*)&fSelections << fValue << fFlag;
}

}
