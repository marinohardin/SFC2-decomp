// Unit:      unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.cpp
// Functions: 0x0054f19c to 0x0054f2ba, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0054f19c
tRegisterForTurnBreakRequest::tRegisterForTurnBreakRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054f1d3 ??_GtRegisterForTurnBreakRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054f1ef ??1tRegisterForTurnBreakRequest@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054f224
tRegisterForTurnBreakRequest::tRegisterForTurnBreakRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, const nSwitch::tUniqueName& name, int32 param_4 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( name ), field_48( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0054f291
void tRegisterForTurnBreakRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << field_48;
}

// FUNCTION: STARFLEETOP 0x0054f2ba
void tRegisterForTurnBreakRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_48;
}

}
