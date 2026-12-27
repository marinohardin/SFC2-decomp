//	fn_00671900_tree.h: the insertion into a set of pointers that tReconnector (0x00671900) and
//	tNotifier (0x00671300) expand.
// Evidence:  use (the two functions; original file unknown)

#ifndef fn_00671900_tree_h
#define fn_00671900_tree_h 1

#include <map>

#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"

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

#endif	// fn_00671900_tree_h
