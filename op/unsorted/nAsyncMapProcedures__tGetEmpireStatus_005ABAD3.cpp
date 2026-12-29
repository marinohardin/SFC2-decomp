// Unit:      unsorted/nAsyncMapProcedures__tGetEmpireStatus_005ABAD3.cpp
// Functions: 0x005abad3 to 0x005abad3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0040a6c3_owner.h"
#include "unsorted/nAsyncMapProcedures__tGetEmpireStatus.h"
#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// The getter of the dword at +0x18, claimed as a free function in unsorted/fn_005C7EAC.cpp.
long __fastcall fn_005c7fb3( char* param_1 );

// The callback for message 26: answers with the status of the empire the request names.
// HYPOTHESIS: fControl is the map controller.
// MATCH-ONLY: the casts reach folded members under the names the symbol table has: the request's
// empire (+0x18, 0x005c7fb3) and the setter of the response's status (+0x10, 0x0040a6c3).
// FUNCTION: STARFLEETOP 0x005abad3
void nAsyncMapProcedures::tGetEmpireStatus::fn_005abad3( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestEmpireStatus request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	long empire = fn_005c7fb3( (char*)&request );
	nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse response;
	if( ( (tMapCtlrS*)fControl )->fn_005b775f( empire ) )
	{
		( (fn_0040a6c3_owner&)response ).fn_0040a6c3( 0 );
	}
	else
	{
		( (fn_0040a6c3_owner&)response ).fn_0040a6c3( 1 );
	}
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
