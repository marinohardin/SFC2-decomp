#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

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
