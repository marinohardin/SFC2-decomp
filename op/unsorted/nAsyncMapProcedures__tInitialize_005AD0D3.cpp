// Unit:      unsorted/nAsyncMapProcedures__tInitialize_005AD0D3.cpp
// Functions: 0x005ad0d3 to 0x005ad2cd, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054af61_owner.h"
#include "unsorted/fn_0054b3b5_Vec.h"
#include "unsorted/fn_005b77ce_owner.h"
#include "unsorted/nAsyncMapProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore__tMetaMapDescStoreResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tMetaMapHex.h"

// MATCH-ONLY: the vector's destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest__tResponse_00565053.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.h"

// The analysis lists a function at 0x005ad1c8; it is the tail, after the catch handlers, of
// 0x005acf64 in unsorted/nAsyncMapProcedures__tInitialize_005ACD98.cpp, so it stays unclaimed.

// The callback for message 4, the stored description: sends every hex of the map to be stored.
// HYPOTHESIS: field_44 is cast to the owner of 0x005b77ce, which returns the hex at a column and row.
// MATCH-ONLY: the casts reach the response's description (+0x10) through the folded getter
// 0x0058c2e1, the folded getter 0x00719490 and the vector's push_back (0x0054af61) by the names the
// symbol table has.
// FUNCTION: STARFLEETOP 0x005ad2cd
void nAsyncMapProcedures::tInitialize::fn_005ad2cd( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStoreResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	int width = (int)( (const tMetaMapDesc&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).m_48;
	int height = ( (const tMetaMapDesc&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).m_4c;
	if( width != 0 && height != 0 )
	{
		nStoredProcedureArguments::tAllMetaMapHexesStore request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ) );
		for( int y = 0; y < height; y++ )
		{
			for( int x = 0; x < width; x++ )
			{
				tMetaMapHex hex = ( (fn_005b77ce_owner*)field_44 )->fn_005b77ce( x, y );
				( (fn_0054af61_owner&)request.m_18 ).fn_0054af61( (int)&hex );
			}
		}
		field_1c->fn_00714020( field_4c.Get(), 0x29, &request );
	}
	else
	{
		nLog::error << "Map server received a map stored response with a map size of zero" << nLog::report;
		throw;
	}
}
