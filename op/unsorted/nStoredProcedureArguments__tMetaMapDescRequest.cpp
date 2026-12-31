#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054cbb1
void fn_0054cbb1() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054cbbd
nStoredProcedureArguments::tMetaMapDescRequest::tMetaMapDescRequest()
{
	field_18 = false;
}

// FUNCTION: STARFLEETOP 0x0054cbd3 ??_GtMetaMapDescRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054cbef
nStoredProcedureArguments::tMetaMapDescRequest::tMetaMapDescRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool flag )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( flag )
{
}
