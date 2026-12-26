// Unit:      unsorted/tReconnector.cpp
// Functions: 0x00671900 to 0x006719e0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <set>

#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_004d1fcf_owner.h"
#include "unsorted/fn_00672780_tree.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/tReconnector.h"

// The iterator's _Dec (0x006d4070) and the pair of an iterator and a bool (0x006724f0), which the
// original shares between its trees.
// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> void fn_006dc680_tree::iterator::_Dec();
namespace std
{
	template<> struct pair<fn_006dc5c0_tree::iterator, bool>
	{
		pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2 );

		fn_006dc5c0_tree::iterator first;
		bool second;
	};
}
typedef std::pair<fn_006dc5c0_tree::iterator, bool> fn_006724f0_pair;

// HYPOTHESIS: the set at +0x2c, written on the tree whose _Insert (0x00671ee0) the original shares
// with it; only the key, a pointer or an unsigned long, is used here.
typedef std::map<const type_info *, nDataStore::tStreamable::tObjectIDInfo>::_Imp fn_00671ee0_tree;
template<> fn_00671ee0_tree::iterator fn_00671ee0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type & _V );

class fn_00671900_tree : public fn_00671ee0_tree
{
public:
	// MATCH-ONLY: the library's insert(_V), which the original expanded here.
	_Pairib	insertValue( const value_type & _V )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		bool _Ans = true;
		while (_X != _Nil)
			{_Y = _X;
			_Ans = key_compare(_V.first, _Key(_X));
			_X = _Ans ? _Left(_X) : _Right(_X); }
		if (_Multi)
			return (_Pairib(_Insert(_X, _Y, _V), true));
		iterator _P = iterator(_Y);
		if (!_Ans)
			;
		else if (_P == begin())
			return (_Pairib(_Insert(_X, _Y, _V), true));
		else
			( (fn_006dc680_tree::iterator *)&_P )->_Dec();
		if (key_compare(_Key(_P._Mynode()), _V.first))
			return (_Pairib(_Insert(_X, _Y, _V), true));
		fn_006724f0_pair _R(*(fn_006dc5c0_tree::iterator *)&_P, false);
		return (*(const _Pairib *)&_R);
	}
};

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
