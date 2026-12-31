// Unit:      unsorted/nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.cpp
// Functions: 0x0055ea2c to 0x0055eabe, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.h"
#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// MATCH-ONLY: never called; the unwind code of the local makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse fn_0055ea2c_Response;

void fn_0055ea2c_call();
void fn_0055ea2c_use( const fn_0055eb81_Member& value )
{
	fn_0055ea2c_Response response( value );
	fn_0055ea2c_call();
}

// FUNCTION: STARFLEETOP 0x0055ea10 ??_GtGetNotifiesResponse@tGetNotifies@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x0055ea2c ??1tGetNotifiesResponse@tGetNotifies@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055ea61
nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse::tGetNotifiesResponse( const fn_0055eb81_Member& value )
	: tResponse( 0 ), field_10( value )
{
}

// HYPOTHESIS: the stream operators of the member at +0x10; its element type is not recovered.
nDataStore::tOutput& dc_WriteNotifies( nDataStore::tOutput& output, const fn_0055eb81_Member& member );
nDataStore::tInput& dc_ReadNotifies( nDataStore::tInput& input, fn_0055eb81_Member& member );

// FUNCTION: STARFLEETOP 0x0055ea9f
void nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	dc_WriteNotifies( output, field_10 );
}

// FUNCTION: STARFLEETOP 0x0055eabe
void nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	dc_ReadNotifies( input, field_10 );
}
