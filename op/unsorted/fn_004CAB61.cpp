// Unit:      unsorted/fn_004CAB61.cpp
// Functions: 0x004cab61 to 0x004cab61, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: the element is a plain 4-byte value; void * as in fn_005717f7_vector.h, the type of
// tSpriteCntl's three vectors.
// MATCH-ONLY: the library's vector assignment for this element type, written out as the
// instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x004cab61
template<> inline
std::vector< void * >& std::vector< void * >::operator=( const std::vector< void * >& _X )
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
void fn_004cab61_use( std::vector< void * >& a, const std::vector< void * >& b )
{
	a = b;
}
