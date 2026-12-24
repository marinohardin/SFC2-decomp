// Unit:      unsorted/fn_0053E8DB.cpp
// Functions: 0x0053e8db to 0x0053ea04, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShip.h"
#include <vector>

// MATCH-ONLY: the original calls _Construct for a ship (0x00427c1d) out of line.
namespace std { template<> void _Construct( tShip* _P, const tShip& _V ); }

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
