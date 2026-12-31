#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x0054eea6
void fn_0054eea6()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0054eeb2
nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054eee0
nStoredProcedureArguments::tTakeCensusRequest::tTakeCensusRequest(tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, int32 param_3, int32 param_4)
	: nSwitch::tRequestWithResponse(replyAddress, param_2)
{
	field_18 = (int16)param_3;
	field_1a = (int16)param_4;
}

// FUNCTION: STARFLEETOP 0x0054eec4
// FUNCTION: STARFLEETOP 0x0054ef44
nStoredProcedureArguments::tTakeCensusRequest::~tTakeCensusRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054ef4f
void nStoredProcedureArguments::tTakeCensusRequest::StreamOut(nDataStore::tOutput& output) const
{
	tRequestWithResponse::StreamOut(output);
	output << (int16u)field_18 << (int16u)field_1a;
}

namespace nDataStore
{

// MATCH-ONLY: the SDK's header declares this operator inline; it is defined here so that the
// original's out-of-line copy is emitted beside this caller.
// FUNCTION: STARFLEETOP 0x0054ef79
tOutput& tOutput::operator<<(int16u value)
{
	Write((const byte*)&value, sizeof(value));

	return *this;
}

}

// FUNCTION: STARFLEETOP 0x0054ef9a
void nStoredProcedureArguments::tTakeCensusRequest::StreamIn(nDataStore::tInput& input)
{
	tRequestWithResponse::vfunction3(input);
	input >> (int16u&)field_18 >> (int16u&)field_1a;
}
