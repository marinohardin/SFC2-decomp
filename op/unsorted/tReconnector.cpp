// Unit:      unsorted/tReconnector.cpp
// Functions: 0x00671900 to 0x006719e0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <map>
#include <set>

#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_004d1fcf_owner.h"
#include "unsorted/fn_00672780_tree.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/tReconnector.h"

// The class fn_00671900_tree is in unsorted/fn_00671900_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_00671900_tree.h"
















































// FUNCTION: STARFLEETOP 0x00671900
void tReconnector::fn_00671900( unsigned long a, long b )
{
	( (fn_00671900_tree *)&m2c )->insertValue( *(const fn_00671900_tree::value_type *)&a );
	if ( m28 )
		m28->fn_00671820( (tNotifiee *)a, *(tString *)b );
}

// HYPOTHESIS: the same set, on the tree of its destructor (unsorted/fn_004832b3_elem.h).
class fn_006719e0_tree : public std::set<fn_004832b3_elem>::_Imp
{
public:
	// MATCH-ONLY: the library's _Inc, with the _Min (0x00672510) the original calls.
	static __forceinline void	inc( _Nodeptr & _Ptr )
	{
		if ( !( (fn_004d1fcf_node *)_Right( _Ptr ) )->isnil )
			_Ptr = (_Nodeptr)fn_00672510( (char **)_Right( _Ptr ) );
		else
		{
			_Nodeptr _P;
			while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
				_Ptr = _P;
			if ( _Right( _Ptr ) != _P )
				_Ptr = _P;
		}
	}
	// MATCH-ONLY: the library's std::_Distance over the two iterators.
	static __forceinline void	distance( _Nodeptr _F, _Nodeptr _L, size_type & _N )
	{
		for ( ; _F != _L; inc( _F ) )
			++_N;
	}
	// MATCH-ONLY: the library's range erase, with the single-element erase the original shares
	// between its trees (0x004d1d6f).
	__forceinline void	eraseRange( fn_004d1fcf_node *first, fn_004d1fcf_node *last )
	{
		fn_004d1fcf_owner::iterator it;
		it.mPtr = first;
		if ( size() == 0 || (_Nodeptr)it.mPtr != _Lmost() || (_Nodeptr)last != _Head )
		{
			while ( it.mPtr != last )
				( (fn_004d1fcf_owner *)this )->fn_004d1d6f( it++ );
		}
		else
		{
			_Erase( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
		}
	}
	// MATCH-ONLY: the library's erase of a key; the bounds are 0x00672780 and 0x006727b0.
	__forceinline size_type	eraseKey( const unsigned long & key )
	{
		fn_004d1fcf_node *last = (fn_004d1fcf_node *)( (fn_00672780_tree *)this )->fn_006727b0( key );
		fn_004d1fcf_node *first = (fn_004d1fcf_node *)( (fn_00672780_tree *)this )->fn_00672780( key );
		size_type _N = 0;
		distance( (_Nodeptr)first, (_Nodeptr)last, _N );
		eraseRange( first, last );
		return _N;
	}
};

// FUNCTION: STARFLEETOP 0x006719e0
void tReconnector::fn_006719e0( unsigned long a )
{
	( (fn_006719e0_tree *)&m2c )->eraseKey( a );
}
