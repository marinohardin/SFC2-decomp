// Unit:      unsorted/fn_0056517A.cpp
// Functions: 0x0056517a to 0x00565382, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/fn_0054cec5_owner.h"
#include "unsorted/fn_00565382_Vec.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetMetaMapDesc.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescRequest__tResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaMapHex.h"

// MATCH-ONLY: the two vectors' destructors are called by the names 0x0054b3b5 and 0x00565382
// are claimed under, as in unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest__tResponse_00565053.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

template<> inline std::vector< tMetaMapDesc >::~vector()
{
	( (fn_00565382_Vec*)this )->fn_00565382();
}

namespace nAsyncDatabaseProcedure
{

// Answers a request for the map's description. When the database returns none, every hex it
// returns goes to its vfunction54, and the description sent back is a default one.
// MATCH-ONLY: the assignment is called by the name 0x0054cec5 is claimed under, and vfunction9
// by tString::mStrLen, whose body the linker shares with it (0x00716950).
// FUNCTION: STARFLEETOP 0x0056517a
void tGetMetaMapDesc::fn_0056517a( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tMetaMapDescRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	std::vector<tMetaMapDesc> descs;
	fpAsyncDatabase->vfunction18( &descs, !request.field_18 );

	nStoredProcedureArguments::tMetaMapDescRequest::tResponse response;
	int32 count = descs.size();
	if( count > 0 )
	{
		( (fn_0054cec5_owner&)response.m_0c ).fn_0054cec5( (const fn_0054cec5_owner&)*descs.begin() );
	}
	else
	{
		std::vector<tMetaMapHex> hexes;
		fpAsyncDatabase->vfunction27( &hexes );

		count = hexes.size();
		for( int32 i = 0; i < count; i++ )
			fpAsyncDatabase->vfunction54( &hexes[i] );
	}

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}

// FUNCTION: STARFLEETOP 0x00565331 ??1tResponse@tMetaMapDescRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00565366 ??_GtResponse@tMetaMapDescRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00565382
void fn_00565382_Vec::fn_00565382()
{
	fn_00565382_Elem* last = m8;
	for (fn_00565382_Elem* it = m4; it != last; ++it)
		it->~fn_00565382_Elem();
	operator delete(m4);
	m4 = 0;
	m8 = 0;
	mc = 0;
}
