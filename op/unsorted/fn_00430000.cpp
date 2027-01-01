// Unit:      unsorted/fn_00430000.cpp
// Functions: 0x0043051b to 0x0043052c, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0043051b_owner.h"
// The class is in unsorted/fn_0043051b_owner.h; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x0043051b
int fn_0043051b_owner::fn_0043051b(int a1)
{
	return fn_0043052c(m_8, 1, a1);
}

// The library's vector::insert( iterator, size_type, const T& ) of the model's 0x24-byte entries,
// which the push_back at 0x0043051b calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0043052c
template<> void std::vector< tEntry_0042f918 >::insert( iterator _P, size_type _M, const tEntry_0042f918& _X )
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

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00430798
void fn_00430798()
{
	atexit( fn_004bd431 );
}
