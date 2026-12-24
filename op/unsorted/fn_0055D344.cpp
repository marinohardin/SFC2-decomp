#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_0055D344.cpp
// Functions: 0x0055d344 to 0x0055d86e, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tChatChannel.h"
#include <vector>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055d806_owner
{
public:
	int fn_0055d806(int a1);
	int fn_0055d86e(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< tChatChannel >::iterator std::vector< tChatChannel >::erase( iterator _F, iterator _L );
template<> void std::vector< tChatChannel >::reserve( size_type _N );

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055d575
template<> tInput& operator>>( tInput& input, std::vector< tChatChannel >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tChatChannel type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_0055d806_owner*)&value)->fn_0055d806( (int)&type );
	}

	return input;
}

};

// FUNCTION: STARFLEETOP 0x0055d806
int fn_0055d806_owner::fn_0055d806(int a1)
{
	return fn_0055d86e(m_8, 1, a1);
}
