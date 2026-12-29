// Unit:      unsorted/nAsyncDatabaseProcedure__tGetAllMetaMapHexes_00564F23.cpp
// Functions: 0x00564f23 to 0x00564f23, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0054af61_owner.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetAllMetaMapHexes.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaMapHex.h"

// MATCH-ONLY: the vector's destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest__tResponse_00565053.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: answers with every hex the database returns.
// MATCH-ONLY: the vector's push_back is called by the name 0x0054af61 is claimed under, and
// vfunction9 by tString::mStrLen, whose body the linker shares with it (0x00716950).
// FUNCTION: STARFLEETOP 0x00564f23
void tGetAllMetaMapHexes::fn_00564f23( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tAllMetaMapHexesRequest request;
	nStoredProcedureArguments::tAllMetaMapHexesRequest::tResponse response;
	nDataStore::tInput input( pBuffer );
	input >> request;

	std::vector<tMetaMapHex> hexes;
	fpAsyncDatabase->vfunction17( &hexes );

	int32 count = hexes.size();
	if( count > 0 )
	{
		for( std::vector<tMetaMapHex>::iterator it = hexes.begin(); it != hexes.end(); ++it )
			( (fn_0054af61_owner&)response.m_0c ).fn_0054af61( (int)it );
	}

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
