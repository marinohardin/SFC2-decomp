//	fn_005a9959_assign.h: the assignment of a vector of hex points.
// Evidence:  0x005a9959, the library's vector assignment for tHexPoint.

#if !defined( fn_005a9959_assign_h )
#define fn_005a9959_assign_h

#include <algorithm>
#include <vector>
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the out-of-line element copy construction 0x0042c9c5 (the library's _Construct).
void fn_0042c9c5( tHexPoint* dst, const tHexPoint& src );

// MATCH-ONLY: the library's _Ucopy for 0x005a9959, which calls the copy construction by the name it
// is claimed under.
inline tHexPoint* fn_005a9959_copy( const tHexPoint* first, const tHexPoint* last, tHexPoint* dst )
{
	for( ; first != last; ++dst, ++first )
		fn_0042c9c5( dst, *first );
	return dst;
}

// MATCH-ONLY: the library's vector assignment for hex points, written out as an inline
// specialization so that every unit that emits it compiles the same copy.
// FUNCTION: STARFLEETOP 0x005a9959
template<>
inline std::vector< tHexPoint >& std::vector< tHexPoint >::operator=( const std::vector< tHexPoint >& _X )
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
		fn_005a9959_copy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = fn_005a9959_copy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

#endif
