// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_RequestMapSize.cpp
// Functions: 0x005b3369 to 0x005b3369, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/nAsyncMapProcedures__tRequestMapSize.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapSizeRequest.h"
#include "unsorted/nSwitch__tAddress.h"



































// The blank lines keep the check below on the original's line, 64.

// Answers a request for the size of the map.
// MATCH-ONLY: the check is validate() written out, because its text names the member (fpMapCtlrS)
// that the shared header still calls field_44.
// MATCH-ONLY: the casts name the controller's functions by the classes they are claimed on, and the
// request's vfunction9 (+0x14), which is folded with tString::mStrLen (0x00716950).
// HYPOTHESIS: 0x005b789c and 0x005b78b9 return the map's width and height, as in 0x005b2e77.
// FUNCTION: STARFLEETOP 0x005b3369
void nAsyncMapProcedures::tRequestMapSize::fn_005b3369( const nDataStore::tBuffer* pBuffer )
{
	if( !( ( (tMapCtlrS*)field_44 )->IsInitFinished() ) )
	{
		nException::tValidationFailed failed( "fpMapCtlrS->IsInitFinished()", __FILE__, __LINE__ );
		failed.ReportException();
	}

	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tMetaMapSizeRequest request;
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tMetaMapSizeRequest::tResponse response;
	response.field_0c = ( (fn_005b789c_owner*)field_44 )->fn_005b789c();
	response.field_10 = ( (fn_005b78b9_owner*)field_44 )->fn_005b78b9();

	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}
