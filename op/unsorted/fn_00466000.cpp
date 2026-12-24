// Unit:      unsorted/fn_00466000.cpp
// Functions: 0x00466393 to 0x004663aa, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

namespace tState_Namespace_GameBrowser { class tState_GameBrowser; }

extern tState_Namespace_GameBrowser::tState_GameBrowser g_0090d600;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_GameBrowser global.
// FUNCTION: STARFLEETOP 0x00466393
tState_Namespace_GameBrowser::tState_GameBrowser *fn_00466393()
{
	return &g_0090d600;
}

#include "unsorted/fn_00466399_owner.h"










// FUNCTION: STARFLEETOP 0x00466399
int fn_00466399_owner::fn_00466399(int a1)
{
	return fn_004663aa(m_8, 1, a1);
}

// The library's vector::insert( iterator, size_type, const T& ), which 0x00466399 calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004663aa
template<> void std::vector< std::pair<void *, int> >::insert( iterator _P, size_type _M, const std::pair<void *, int>& _X )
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
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}
