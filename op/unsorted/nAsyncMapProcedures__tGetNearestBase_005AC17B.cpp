// Unit:      unsorted/nAsyncMapProcedures__tGetNearestBase_005AC17B.cpp
// Functions: 0x005ac17b to 0x005ac17b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tGetNearestBase.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tGetNearestBaseResponse.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0054b6cf has

// The callback for message 0x19: answers with the point of the base nearest to the request's.
// HYPOTHESIS: field_44 is the map controller; it moves the request's own point to the base's.
// MATCH-ONLY: the cast reaches the setter of the response's point (+0x10, 0x0054b6cf) under the
// name the symbol table has, which takes the point's address as a number.
// FUNCTION: STARFLEETOP 0x005ac17b
void nAsyncMapProcedures::tGetNearestBase::fn_005ac17b( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse response( 0 );
	if( !( (tMapCtlrS*)field_44 )->fn_005b919c( field_48.field_18, field_48.field_1c ) )
	{
		response.fn_00716310( 1 );
	}
	else
	{
		response.fn_00716310( 0 );
		( (tMetaClientMapQueue&)response ).fn_0054b6cf( (long)&field_48.field_1c );
	}

	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
