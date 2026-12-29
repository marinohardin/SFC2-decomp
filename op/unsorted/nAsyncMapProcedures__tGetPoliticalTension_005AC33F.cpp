// Unit:      unsorted/nAsyncMapProcedures__tGetPoliticalTension_005AC33F.cpp
// Functions: 0x005ac33f to 0x005ac33f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTension.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tGetPoliticalTensionResponse.h"

// The vector's destructor is out of line (0x0045275f, in unsorted/fn_0045275F.cpp).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();

// The callback for message 0x12: answers with the tension between the two parties the request names.
// HYPOTHESIS: fCtlr is the map controller.
// FUNCTION: STARFLEETOP 0x005ac33f
void nAsyncMapProcedures::tGetPoliticalTension::fn_005ac33f( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse response( request, ( (tMapCtlrS*)fCtlr )->fn_005b9ec0() );
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
