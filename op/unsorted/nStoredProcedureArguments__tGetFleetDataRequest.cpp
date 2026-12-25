//	nStoredProcedureArguments__tGetFleetDataRequest.cpp
//
// Unit:      unsorted/nStoredProcedureArguments__tGetFleetDataRequest.cpp
// Functions: 0x005546f7 to 0x0055477f, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest.h"
#include "unsorted/nSwitch__tAddress.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x005546f7
tGetFleetDataRequest::tGetFleetDataRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055472e ??_GtGetFleetDataRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055474a ??1tGetFleetDataRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055477f
tGetFleetDataRequest::tGetFleetDataRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
