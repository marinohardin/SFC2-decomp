#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055c909
void fn_0055c909() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0055c915
void nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse::StreamOut( nDataStore::tOutput& output ) const
{
	fn_0055ca3e( output, field_10 );
}

// FUNCTION: STARFLEETOP 0x0055c927
void nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse::StreamIn( nDataStore::tInput& input )
{
	fn_0055ca94( input, field_10 );
}

// The constructor's definition is what makes this unit emit the class's vtable and implicit
// destructor.
// FUNCTION: STARFLEETOP 0x00573443
nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse::tGetNewsResponse()
	: nSwitch::tResponse( 0 )
{
}

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x00573490 ??1tGetNewsResponse@tGetNewsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005734c5 ??_GtGetNewsResponse@tGetNewsRequest@nStoredProcedureArguments@@UAEPAXI@Z
