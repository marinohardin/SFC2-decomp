#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tAddress.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054ccbf
void fn_0054ccbf() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054cccb
nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStore()
{
}

// FUNCTION: STARFLEETOP 0x0054cd02 ??_GtMetaMapDescStore@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none. The
// constructor's definition above makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054cd1e ??1tMetaMapDescStore@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054cd53
nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tMetaMapDesc& desc )
	: tRequestWithResponse( replyAddress, param_2 ),
	  field_18( desc )
{
}

// FUNCTION: STARFLEETOP 0x0054f76c
void nStoredProcedureArguments::tMetaMapDescStore::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}

// FUNCTION: STARFLEETOP 0x0054f794
void nStoredProcedureArguments::tMetaMapDescStore::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18;
}
