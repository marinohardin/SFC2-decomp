// Unit:      unsorted/nAsyncDatabaseProcedure__tUpdatePoliticalTensionMatrix_00567049.cpp
// Functions: 0x00567049 to 0x00567049, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tUpdatePoliticalTensionMatrix.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tUpdatePoliticalTensionMatrixRequest__tUpdatePoliticalTensionMatrixResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// The vector's destructor is out of line (0x005658b1, in unsorted/fn_005658B1.cpp).
template<> std::vector<tPoliticalTensionMatrix>::~vector();

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: writes the request's matrix back, reads the matrices
// again and answers with the first; the status is 1 when that one is empty.
// MATCH-ONLY: vfunction9 is called by tString::mStrLen, whose body the linker shares with it
// (0x00716950).
// FUNCTION: STARFLEETOP 0x00567049
void tUpdatePoliticalTensionMatrix::fn_00567049( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest request;
	nStoredProcedureArguments::tUpdatePoliticalTensionMatrixRequest::tUpdatePoliticalTensionMatrixResponse response;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fpAsyncDatabase->vfunction45( &request.field_18 );
	std::vector<tPoliticalTensionMatrix> matrices;
	fpAsyncDatabase->vfunction19( &matrices );

	fn_00719050();
	if( matrices[0].field_0x48.size() > 0 )
		response.fn_00716310( 0 );
	else
		response.fn_00716310( 1 );
	response.m_10 = matrices[0];
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
