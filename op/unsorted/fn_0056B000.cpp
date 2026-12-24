// Unit:      unsorted/fn_0056B000.cpp
// Functions: 0x0056b097 to 0x0056bda8, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0056babd_owner
{
public:
	int fn_0056babd(int a1);
	int fn_0056bb31(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0056babd
int fn_0056babd_owner::fn_0056babd(int a1)
{
	return fn_0056bb31(m_8, 1, a1);
}

#include <new>
#include <vector>

#include "unsorted/tAuctionItem.h"

void fn_0056bda8(tAuctionItem* _P, const tAuctionItem& _V);

// MATCH-ONLY: never called; makes VC6 emit the item's implicit assignment (0x005560f7) before
// this unit defines std::string::npos, whose value a later copy would fold.
void fn_005560f7_use( tAuctionItem* to, const tAuctionItem* from )
{
	*to = *from;
}

// MATCH-ONLY: the original's construct() for this element is fn_0056bda8; the library's _Construct
// forwards to it.
namespace std { template<> inline void _Construct( tAuctionItem* _P, const tAuctionItem& _V ) { fn_0056bda8( _P, _V ); } }

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fd7e.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0056bace
template<>
std::vector< tAuctionItem >::iterator std::vector< tAuctionItem >::erase( iterator first, iterator last )
{
	tAuctionItem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0056bace_use( std::vector< tAuctionItem >& v )
{
	tAuctionItem* (std::vector< tAuctionItem >::*range_erase)( tAuctionItem*, tAuctionItem* ) = &std::vector< tAuctionItem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The library's vector::insert( iterator, size_type, const T& ) for tAuctionItem.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0056bb31
template<> void std::vector< tAuctionItem >::insert( iterator _P, size_type _M, const tAuctionItem& _X )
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

// MATCH-ONLY: never called; the specialization of 0x0056bb31 is inline, and this makes VC6 emit it.
void fn_0056bb31_use( std::vector< tAuctionItem >* v, const tAuctionItem& value )
{
	void (std::vector< tAuctionItem >::*insert)( tAuctionItem*, unsigned int, const tAuctionItem& ) = &std::vector< tAuctionItem >::insert;
	(v->*insert)( v->end(), 1, value );
}

// HYPOTHESIS: the library allocator's construct() instantiation for tAuctionItem.
// FUNCTION: STARFLEETOP 0x0056bda8
void fn_0056bda8(tAuctionItem* _P, const tAuctionItem& _V)
{
	new ((void*)_P) tAuctionItem(_V);
}
