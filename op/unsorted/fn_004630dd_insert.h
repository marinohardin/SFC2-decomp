//	fn_004630dd_insert.h: the vector insert 0x004630dd of tShipStrength.
// Evidence:  claimed in unsorted/fn_00463000.cpp

#ifndef fn_004630dd_insert_h
#define fn_004630dd_insert_h 1

#include <new>
#include <vector>
#include "unsorted/tShipStrength.h"

void fn_004632f5( tShipStrength* first, tShipStrength* last, const tShipStrength& value );
tShipStrength* fn_00463320( tShipStrength* first, tShipStrength* last, tShipStrength* dest );

// MATCH-ONLY: written as the unit that claims it writes it, so that the copy the including unit
// compiles equals the original's rather than the library's.
template<> inline void std::vector< tShipStrength >::insert( iterator _P, size_type _M, const tShipStrength& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fn_004632f5( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_00463320( _P, _Last - _M, _Last );
		fn_004632f5( _P, _P + _M, _X );
		_Last += _M;
	}
}

#endif	// fn_004630dd_insert_h
