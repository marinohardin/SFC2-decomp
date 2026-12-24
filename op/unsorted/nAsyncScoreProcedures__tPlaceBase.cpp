#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"

#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
// The request at +0x70 was declared here as tRequestPlaceBase, but that class is a tStreamable
// of 0x30 bytes (unsorted/nStoredProcedureArguments__tRequestPlaceBase.h). The destructor
// 0x0059f93f destroys a tHexPoint at +0x88 and then a tRequestWithResponse at +0x70, the
// layout of tMetaMapHexRequest (0x2c bytes, a tHexPoint at +0x18).
// HYPOTHESIS: the class of the member; only that layout is known.
// Empty lines keep the line numbers.












#include "unsorted/nAsyncScoreProcedures__tPlaceBase.h"


















using namespace nAsyncScoreProcedures;

// FUNCTION: STARFLEETOP 0x0059f923
// FUNCTION: STARFLEETOP 0x0059f93f
nAsyncScoreProcedures::tPlaceBase::~tPlaceBase()
{
}
