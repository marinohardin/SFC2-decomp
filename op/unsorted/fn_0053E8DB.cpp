// Unit:      unsorted/fn_0053E8DB.cpp
// Functions: 0x0053e8db to 0x0053ea04, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in nDataStore__tBuffer_00428313.cpp (0x00428313)
#include "unsorted/tShip.h"
#include <vector>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// HYPOTHESIS: the elements are tShip (0x434 bytes, a tStreamable at 8). The symbol takes an
// input stream and a void pointer, but the body writes the vector to an output stream.
// FUNCTION: STARFLEETOP 0x0053e8db
nDataStore::tInput& fn_0053e8db( nDataStore::tInput& input, void* object )
{
	nDataStore::tOutput& output = *(nDataStore::tOutput*)&input;
	const std::vector< tShip >& value = *(const std::vector< tShip >*)object;

	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tShip >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return input;
}

// MATCH-ONLY: the original calls _Construct for a ship (0x00427c1d) out of line.
namespace std { template<> void _Construct( tShip* _P, const tShip& _V ); }

#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_0048350d_Elem.h"

// Defined at their addresses, below and in unsorted/fn_00483000.cpp.
template<> void std::vector< tShip >::reserve( size_type _N );
template<> std::vector< fn_0048350d_Elem >::iterator std::vector< fn_0048350d_Elem >::erase( iterator first, iterator last );

// The SDK's template stream operator for a vector (DataStoreInput.h), for ships.
// MATCH-ONLY: the casts name the erase (0x004833a9) and the push_back (0x00483376) as they are
// claimed.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x0053e950
tInput& operator>>( tInput& input, std::vector< tShip >& value )
{
	((std::vector< fn_0048350d_Elem >*)&value)->clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tShip type;
		input >> type;
		((fn_00483376_owner*)&value)->fn_00483376( (int)&type );
	}

	return input;
}

};

// The library's vector::reserve for ships.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053ea04
template<> void std::vector< tShip >::reserve( size_type _N )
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
void fn_0053ea04_use( std::vector< tShip >& v, unsigned int n )
{
	v.reserve( n );
}
