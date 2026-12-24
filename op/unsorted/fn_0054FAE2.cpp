// Unit:      unsorted/fn_0054FAE2.cpp
// Functions: 0x0054fae2 to 0x0054fb4d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tServCharacter.h"

// The element's copy into place is called out of line.
namespace std { template<> void _Construct( tServCharacter* _P, const tServCharacter& _V ); }

// MATCH-ONLY: the library's copy constructor of this vector, written out so that it has a
// definition to carry its address.
// FUNCTION: STARFLEETOP 0x0054fb4d
template<>
std::vector< tServCharacter >::vector( const std::vector< tServCharacter >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
#pragma inline_depth(0)
void fn_0054fb4d_use( const std::vector< tServCharacter >& v )
{
	std::vector< tServCharacter > copy( v );
}
#pragma inline_depth()
