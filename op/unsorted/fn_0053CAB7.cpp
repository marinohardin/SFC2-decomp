// Unit:      unsorted/fn_0053CAB7.cpp
// Functions: 0x0053cab7 to 0x0053cba4, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in nDataStore__tBuffer_00428313.cpp
#include <vector>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_00483387_owner.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/fn_0053cab7_elem.h"

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053cab7
template<> tOutput& operator<<( tOutput& output, const std::vector< fn_0053cab7_elem >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< fn_0053cab7_elem >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

}

// HYPOTHESIS: stands for the vector's out-of-line members, whose class is not recovered.
class fn_0053cb10_owner
{
public:
	int fn_0048340c(int, int);
	void fn_0053cba4(int);
};

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053cb10
tInput& operator>>( tInput& input, std::vector< tPlayingTeamInfo >& value )
{
	((fn_0053cb10_owner*)&value)->fn_0048340c( (int)value.begin(), (int)value.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_0053cb10_owner*)&value)->fn_0053cba4( size );

	for( int i = 0; i < size; i++ )
	{
		tPlayingTeamInfo type;
		input >> type;
		((fn_00483387_owner*)&value)->fn_00483387( (int)&type );
	}

	return input;
}

}

// MATCH-ONLY: declared only, so that the library's _Construct stays a call (0x00427a8a).
namespace std { template<> void _Construct( tPlayingTeamInfo* _P, const tPlayingTeamInfo& _V ); }

// The library's vector::reserve for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053cba4
template<> void std::vector< tPlayingTeamInfo >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0053cba4_use( std::vector< tPlayingTeamInfo >& v, unsigned int n )
{
	v.reserve( n );
}
