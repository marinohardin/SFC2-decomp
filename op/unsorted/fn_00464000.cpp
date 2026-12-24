// Unit:      unsorted/fn_00464000.cpp
// Functions: 0x004645c0 to 0x0046483a, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004645c6_owner.h"

// HYPOTHESIS: the type of this global is unknown.
extern char g_0090d558;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_0090d558.
// FUNCTION: STARFLEETOP 0x004645c0
char *fn_004645c0()
{
	return &g_0090d558;
}

// FUNCTION: STARFLEETOP 0x004645c6
int fn_004645c6_owner::fn_004645c6(int a1)
{
	return fn_004645d7(m_8, 1, a1);
}

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004645d7
template<> void std::vector< fn_00464ae0_record >::insert( iterator _P, size_type _M, const fn_00464ae0_record& _X )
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

// The library's _Sort_0 (<algorithm>, the body of std::sort), instantiated for this record.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x0046483a
template<> void _Sort_0( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L);
	else
	{
		_Sort(_F, _L, (fn_00464ae0_record*)0);
		_Insertion_sort(_F, _F + _SORT_MAX);
		for (_F += _SORT_MAX; _F != _L; ++_F)
			_Unguarded_insert(_F, fn_00464ae0_record(*_F));
	}
}
}
