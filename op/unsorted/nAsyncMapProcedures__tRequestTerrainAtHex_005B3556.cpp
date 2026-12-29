// Unit:      unsorted/nAsyncMapProcedures__tRequestTerrainAtHex_005B3556.cpp
// Functions: 0x005b3556 to 0x005b3556, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS	// MATCH-ONLY: see the response's header
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tRequestTerrainAtHex.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"
#include "unsorted/fn_0057a5f6_list.h"
#include "unsorted/fn_005b77ce_owner.h"
#include "unsorted/tHexPoint.h"
#include "Meta/Servers/Map/MapCtlrS.h"

// HYPOTHESIS: the callback for the terrain request: answers with the hex, the tension matrix and
// the hex's list.
// MATCH-ONLY: the casts name the matrix's and the list's assignments (0x0054e4dc, 0x0057a5f6) and
// the controller's hex getter (0x005b77ce) as they are declared.
// FUNCTION: STARFLEETOP 0x005b3556
void nAsyncMapProcedures::tRequestTerrainAtHex::fn_005b3556( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexTerrainRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse response;
	tMetaMapHex hex = ( (fn_005b77ce_owner*)fMapCtlr )->fn_005b77ce( request.field_18, request.field_1c );
	response.m_10 = hex;
	response.field_e0.fn_0054e4dc( (unsigned long)&(const tPoliticalTensionMatrix&)( (tMapCtlrS*)fMapCtlr )->fn_005b9ec0() );
	(fn_0057a5f6_list&)response.field_140 = (const fn_0057a5f6_list&)( (tMapCtlrS*)fMapCtlr )->fn_005b9779( tHexPoint( request.field_18, request.field_1c ) );

	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
