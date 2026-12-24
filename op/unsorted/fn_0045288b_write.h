//	fn_0045288b_write.h: the stream writer of a vector of transporter hold items.
// Evidence:  0x0045288b, which tStoresState::StreamOut (0x00451fce) calls.

#if !defined( fn_0045288b_write_h )
#define fn_0045288b_write_h

#include <vector>
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tTransporterHoldItem.h"

// MATCH-ONLY: written as a specialization in a header so that every unit that emits it has the
// same copy; fn_0045288b_use in unsorted/fn_0045275F.cpp makes that unit emit it.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0045288b
template<> inline
tOutput& operator<<( tOutput& output, const std::vector< tTransporterHoldItem >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tTransporterHoldItem >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

}

#endif
