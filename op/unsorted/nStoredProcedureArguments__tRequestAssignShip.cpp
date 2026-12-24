//	nStoredProcedureArguments__tRequestAssignShip.cpp
//
//	Name from the exe's RTTI (.?AVtRequestAssignShip@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tRequestAssignShip.cpp
// Functions: 0x00559af2 to 0x00559c65, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_INT32U
#define DATASTORE_OUT_OF_LINE_GET
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tRequestAssignShip.h"
















// FUNCTION: STARFLEETOP 0x00559af2
nStoredProcedureArguments::tRequestAssignShip::tRequestAssignShip()
{
}

// FUNCTION: STARFLEETOP 0x00559bd4
nStoredProcedureArguments::tRequestAssignShip::~tRequestAssignShip()
{
}

// FUNCTION: STARFLEETOP 0x00559c0f
void nStoredProcedureArguments::tRequestAssignShip::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << field_28 << field_2c << field_30 << field_34;
}

// FUNCTION: STARFLEETOP 0x00559c65
void nStoredProcedureArguments::tRequestAssignShip::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	field_34 = ( input >> field_18 >> field_28 >> field_2c >> field_30 ).Get() != 0;
}
