// Unit:      unsorted/fn_00511000.cpp

#include <vector>
#include "unsorted/fn_00510f11_record.h"

// HYPOTHESIS: the library's vector range erase for the voice queue's records (+0xc of the queue).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00511007
template<> std::vector<fn_00510f11_record>::iterator std::vector<fn_00510f11_record>::erase( iterator first, iterator last )
{
	iterator s = std::copy( last, end(), first );
	_Destroy( s, end() );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00511007_use( std::vector<fn_00510f11_record>& v )
{
	fn_00510f11_record* (std::vector<fn_00510f11_record>::*range_erase)( fn_00510f11_record*, fn_00510f11_record* ) = &std::vector<fn_00510f11_record>::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// HYPOTHESIS: the library's vector::insert( iterator, size_type, const T& ) for the same records.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00511048
template<> void std::vector<fn_00510f11_record>::insert( iterator _P, size_type _M, const fn_00510f11_record& _X )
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
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above (0x00511048).
void fn_00511048_use( std::vector<fn_00510f11_record>& v )
{
	v.insert( v.begin(), 1, fn_00510f11_record() );
}
