// Unit:      unsorted/nAsyncMapProcedures__tGetHex_005ABC68.cpp
// Functions: 0x005abc68 to 0x005abc68, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005b77ce_owner.h"
#include "unsorted/nAsyncMapProcedures__tGetHex.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// The callback for message 10: answers with the hex at the point the request names.
// HYPOTHESIS: field_44 is the map controller, whose grid getter is claimed on a class of its own
// (0x005b77ce); hence the cast.
// FUNCTION: STARFLEETOP 0x005abc68
void nAsyncMapProcedures::tGetHex::fn_005abc68( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	response.fn_00716310( 0 );
	response.m_10 = ( (fn_005b77ce_owner*)field_44 )->fn_005b77ce( request.m_18.fn_0055f269(), request.m_18.fn_005e8f21() );
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
