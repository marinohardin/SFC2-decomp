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

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00559ae6 _$E19
fn_004bd431_Object g_00559ae6_object;









// FUNCTION: STARFLEETOP 0x00559af2
nStoredProcedureArguments::tRequestAssignShip::tRequestAssignShip()
{
}

// FUNCTION: STARFLEETOP 0x00559b45
nStoredProcedureArguments::tRequestAssignShip::tRequestAssignShip( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, int32u param_4, int32u param_5, int32u param_6, bool param_7 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_6 ), field_2c( param_4 ), field_30( param_5 ), field_34( param_7 )
{
}

// FUNCTION: STARFLEETOP 0x00559b29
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
