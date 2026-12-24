// Unit:      unsorted/fn_0053CD72.cpp
// Functions: 0x0053cd72 to 0x0053cf87, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053cf1f_owner
{
public:
	int fn_0053cf1f(int a1);
	int fn_0053cf87(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0053cf1f
int fn_0053cf1f_owner::fn_0053cf1f(int a1)
{
	return fn_0053cf87(m_8, 1, a1);
}

#include <vector>
#include "unsorted/tMissionCompleteResults.h"

// MATCH-ONLY: declared only, so that the library's _Construct stays a call.
namespace std { template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for the element of
// tMissionCompleteResults's vector.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053cf87
template<> void std::vector< tObject_0053d20b >::insert( iterator _P, size_type _M, const tObject_0053d20b& _X )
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

// MATCH-ONLY: never called; the specialization of 0x0053cf87 is inline, and this makes VC6 emit it.
void fn_0053cf87_use( std::vector< tObject_0053d20b >* v, const tObject_0053d20b& value )
{
	void (std::vector< tObject_0053d20b >::*insert)( tObject_0053d20b*, unsigned int, const tObject_0053d20b& ) = &std::vector< tObject_0053d20b >::insert;
	(v->*insert)( v->end(), 1, value );
}
