// Unit:      unsorted/nAsyncDatabaseProcedure__tStoreAllMetaMapHexes_005669E7.cpp
// Functions: 0x005669e7 to 0x005669e7, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tStoreAllMetaMapHexes.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaMapHex.h"

// MATCH-ONLY: the vector's destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest__tResponse_00565053.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: stores every hex the request carries.
// MATCH-ONLY: vfunction9 is called by tString::mStrLen, whose body the linker shares with it
// (0x00716950).
// FUNCTION: STARFLEETOP 0x005669e7
void tStoreAllMetaMapHexes::fn_005669e7( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tAllMetaMapHexesStore request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	for( std::vector<tMetaMapHex>::iterator it = request.m_18.begin(); it != request.m_18.end(); ++it )
		fpAsyncDatabase->vfunction32( it );

	nStoredProcedureArguments::tAllMetaMapHexesStore::tAllMetaMapHexesStoreResponse response;
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
