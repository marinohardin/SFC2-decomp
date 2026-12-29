// Unit:      unsorted/nAsyncMapProcedures__tGetStartLocation_005AC952.cpp
// Functions: 0x005ac952 to 0x005ac952, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005b76c9_class.h"
#include "unsorted/nAsyncMapProcedures__tGetStartLocation.h"
#include "unsorted/nStoredProcedureArguments__tGetStartLocationRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// The getter of the request's member at +0x18, claimed in unsorted/fn_005C7EAC.cpp.
long __fastcall fn_005c7fb3( char* param_1 );

// The callback for message 9: answers with a start location for the number the request carries.
// HYPOTHESIS: fCtlr is the map controller, cast to the class 0x005b8bb0 is declared on. The original
// passes the request's address as the response's first argument, which is declared as a number.
// FUNCTION: STARFLEETOP 0x005ac952
void nAsyncMapProcedures::tGetStartLocation::fn_005ac952( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetStartLocationRequest request;
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tGetStartLocationRequest::tGetStartLocationResponse response( (int32)&request, ( (fn_005b76c9_class*)fCtlr )->fn_005b8bb0( fn_005c7fb3( (char*)&request ) ) );
	response.fn_00716310( 0 );

	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
