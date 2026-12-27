// Unit:      unsorted/fn_0068F000.cpp
// Functions: 0x0068f050 to 0x0068f990, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "unsorted/tDrawHTML.h"
#include "unsorted/tHtmlParser.h"
#include "unsorted/fn_0068e4e0.h"

// MATCH-ONLY: declared only, so that the library's _Construct (0x0068f390) stays a call.
namespace std { template<> void _Construct( fn_0068ef40_Element* _P, const fn_0068ef40_Element& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for the parsed page's links.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; _Destroy is written
// out, to call the element's destructor by the name it is claimed with (0x0068e4e0).
// FUNCTION: STARFLEETOP 0x0068f050
template<> void std::vector<fn_0068ef40_Element>::insert( iterator _P, size_type _M, const fn_0068ef40_Element &_X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		iterator _L = _Last;
		for( iterator _F = _First; _F != _L; ++_F )
			( (fn_0068e4e0 *)_F )->~fn_0068e4e0();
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

// MATCH-ONLY: never called; the specialization of 0x0068f050 is inline, and this makes VC6 emit it.
void fn_0068f050_use( std::vector<fn_0068ef40_Element> *v, const fn_0068ef40_Element &value )
{
	void (std::vector<fn_0068ef40_Element>::*insert)( fn_0068ef40_Element *, unsigned int, const fn_0068ef40_Element & ) = &std::vector<fn_0068ef40_Element>::insert;
	(v->*insert)( v->end(), 1, value );
}

// HYPOTHESIS: skips an attribute's value: the equals sign, the value, quoted or not, and the spaces
// around them.
// FUNCTION: STARFLEETOP 0x0068f480
void tHtmlParser::fn_0068f480()
{
	while ( *f_08 && *f_08 <= ' ' )
		f_08++;
	if ( *f_08 == '=' )
	{
		f_08++;
		while ( *f_08 && *f_08 <= ' ' )
			f_08++;
		if ( *f_08 == '"' )
		{
			f_08++;
			fn_0068f730();
			while ( *f_08 && *f_08 <= ' ' )
				f_08++;
		}
		else
		{
			while ( *f_08 && *f_08 > ' ' && *f_08 != '>' )
				f_08++;
		}
	}
}
