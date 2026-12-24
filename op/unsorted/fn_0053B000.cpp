// Unit:      unsorted/fn_0053B000.cpp
// Functions: 0x0053b2bc to 0x0053bf12, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053bc45_owner
{
public:
	int fn_0053bc45(int a1);
	int fn_0053bcbe(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0053bc45
int fn_0053bc45_owner::fn_0053bc45(int a1)
{
	return fn_0053bcbe(m_8, 1, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053bc56_owner
{
public:
	int fn_0053bc56(int a1);
	int fn_0053bf12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0053bc56
int fn_0053bc56_owner::fn_0053bc56(int a1)
{
	return fn_0053bf12(m_8, 1, a1);
}

#include <vector>

// HYPOTHESIS: the out-of-line element copy construction 0x0053c357 (the library's _Construct); the
// element type its other caller uses is declared in unsorted/fn_00572000.cpp.
struct fn_00572ac3_elem;
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src );

#include "unsorted/fn_0045beac_object.h"







// HYPOTHESIS: the element of the vector above: 0x20 bytes with a virtual destructor first in its
// vtable, as the insert below strides and destroys; its real type is not known.
struct fn_0053bf12_elem
{
	virtual ~fn_0053bf12_elem();
	// MATCH-ONLY: the original assigns the element through 0x0045beac, which the casts name.
	fn_0053bf12_elem& operator=( const fn_0053bf12_elem& other )
	{
		*(fn_0045beac_object*)this = *(const fn_0045beac_object*)&other;
		return *this;
	}

	char	pad04[0x1c];
};

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053bc67
template<>
std::vector< fn_0053bf12_elem >::iterator std::vector< fn_0053bf12_elem >::erase( iterator first, iterator last )
{
	fn_0053bf12_elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0053bc67_use( std::vector< fn_0053bf12_elem >& v )
{
	fn_0053bf12_elem* (std::vector< fn_0053bf12_elem >::*range_erase)( fn_0053bf12_elem*, fn_0053bf12_elem* ) = &std::vector< fn_0053bf12_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x0053c357 as this element's _Construct.
template<> inline void _Construct( fn_0053bf12_elem* _P, const fn_0053bf12_elem& _V )
{
	fn_0053c357( (fn_00572ac3_elem*)_P, *(const fn_00572ac3_elem*)&_V );
}
};

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053bf12
template<> void std::vector< fn_0053bf12_elem >::insert( iterator _P, size_type _M, const fn_0053bf12_elem& _X )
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

// MATCH-ONLY: never called; it makes the compiler emit the insert above out of line.
void fn_0053bf12_use( std::vector< fn_0053bf12_elem >* elements, const fn_0053bf12_elem& value )
{
	elements->insert( elements->end(), 1, value );
}
