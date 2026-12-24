// Unit:      unsorted/fn_00551F45.cpp
// Functions: 0x00551f45 to 0x00551f45, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tServCharacter.h"

// MATCH-ONLY: the library's vector assignment for characters, written out as the instance's
// explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00551f45
template<>
std::vector< tServCharacter >& std::vector< tServCharacter >::operator=( const std::vector< tServCharacter >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_00551f45_use( std::vector< tServCharacter >& a, const std::vector< tServCharacter >& b )
{
	a = b;
}
