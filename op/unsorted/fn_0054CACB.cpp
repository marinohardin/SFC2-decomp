// Unit:      unsorted/fn_0054CACB.cpp
// Functions: 0x0054cacb to 0x0054cb8b, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>
#include "unsorted/fn_0054cb8b_owner.h"










// FUNCTION: STARFLEETOP 0x0054cb8b
int fn_0054cb8b_owner::fn_0054cb8b(int a1)
{
	return fn_0054c6bb(m_8, 1, a1);
}

#include "unsorted/fn_0054cacb_elem.h"










// The game's out-of-line copy of the library's vector::reserve (<vector>) for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054cacb
template<> void std::vector< fn_0054cacb_elem >::reserve( size_type _N )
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

// MATCH-ONLY: makes the unit emit the specialization above; the caller of the original is not recovered.
void fn_0054cacb_user( std::vector< fn_0054cacb_elem >& v, unsigned int n )
{
	v.reserve( n );
}
