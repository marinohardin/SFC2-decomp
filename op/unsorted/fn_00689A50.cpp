// Unit:      unsorted/fn_00689A50.cpp
// Functions: 0x00689a50 to 0x00689f30, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tStream.h"
#include "unsorted/tAsset.h"
#include "unsorted/tTypefaceName.h"

class fn_0068a340_Value;
void fn_0068a340( fn_0068a340_Value *p, const fn_0068a340_Value &v );

// MATCH-ONLY: the library's _Construct and _Destroy for the entry, sent to the names the evidence
// gives their out-of-line copies: 0x0068a340 (claimed in unsorted/fn_0068A000.cpp with a class of
// its own that has the entry's layout) and 0x006210f0, one body for every class whose only member
// to destroy is a tString at +4, known as tTypefaceName's destructor.
namespace std
{
template<> inline void _Construct( c_00689740_Entry *_P, const c_00689740_Entry& _V )
{
	fn_0068a340( (fn_0068a340_Value *)_P, (const fn_0068a340_Value &)_V );
}

template<> inline void _Destroy( c_00689740_Entry *_P )
{
	((tTypefaceName *)_P)->~tTypefaceName();
}
}

// FUNCTION: STARFLEETOP 0x00689f00
tStream& tStream::fn_00689f00( short& v )
{
	fn_slot2( &v, 2 );
	if ( fSwap )
	{
		unsigned short &u = (unsigned short &)v;
		u = (unsigned short)( ( u >> 8 ) | ( u << 8 ) );
	}
	return *this;
}

// The library's vector::insert( iterator, size_type, const T& ) for tTableAsset's entries.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00689f30
template<> void std::vector<c_00689740_Entry>::insert( c_00689740_Entry* _P, unsigned int _M, const c_00689740_Entry& _X )
{
	if ( _End - _Last < _M )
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
	else if ( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if ( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x00689f30 is inline, and this makes VC6 emit it.
void fn_00689f30_use( std::vector<c_00689740_Entry>* v, const c_00689740_Entry& value )
{
	void (std::vector<c_00689740_Entry>::*insert)( c_00689740_Entry*, unsigned int, const c_00689740_Entry& ) = &std::vector<c_00689740_Entry>::insert;
	(v->*insert)( v->end(), 1, value );
}
