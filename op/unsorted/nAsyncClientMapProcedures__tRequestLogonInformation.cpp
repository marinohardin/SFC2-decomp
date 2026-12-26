#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"
#include "unsorted/tMessageDialog.h"

// FUNCTION: STARFLEETOP 0x005e0faa
// FUNCTION: STARFLEETOP 0x005e0fc6
nAsyncClientMapProcedures::tRequestLogonInformation::~tRequestLogonInformation()
{
	delete field_48;
	field_48 = 0;
}
