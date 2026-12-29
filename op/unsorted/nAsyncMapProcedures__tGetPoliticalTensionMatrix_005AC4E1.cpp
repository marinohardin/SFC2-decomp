// Unit:      unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrix_005AC4E1.cpp
// Functions: 0x005ac4e1 to 0x005ac4e1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrix.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// The vector's destructor is out of line (0x0045275f, in unsorted/fn_0045275F.cpp).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();

// The callback for message 19: answers with the controller's whole tension matrix.
// HYPOTHESIS: field_44 is the map controller.
// FUNCTION: STARFLEETOP 0x005ac4e1
void nAsyncMapProcedures::tGetPoliticalTensionMatrix::fn_005ac4e1( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest request;
	nDataStore::tInput input( buffer );
	input >> request;

	nStoredProcedureArguments::tGetPoliticalTensionMatrixRequest::tGetPoliticalTensionMatrixResponse response;
	response.m_10 = ( (tMapCtlrS*)field_44 )->fn_005b9ec0();

	fn_00719050();

	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
