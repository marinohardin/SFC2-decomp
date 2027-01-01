//	fn_00671900_tree.h: the insertion into a set of pointers that tReconnector (0x00671900) and
//	tNotifier (0x00671300) expand.
// Evidence:  use (the two functions; original file unknown)

#ifndef fn_00671900_tree_h
#define fn_00671900_tree_h 1

#include <map>
#include <set>
#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_006dc5c0_tree.h"
class tNotifiee;
// The iterator's _Dec (0x006d4070), which the original shares between its trees.
// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> void fn_006dc680_tree::iterator::_Dec();

// The tree of the set of notifiees: tNotifier (0x00671300) and tReconnector (0x00671900) both hand its
// _Insert (0x00671ee0) a tNotifiee pointer, and a node there is 0x14 bytes, with a value of 4.
typedef std::set<tNotifiee *>::_Imp fn_00671ee0_tree;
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
			_Ans = key_compare(_V, _Key(_X));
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
		if (key_compare(_Key(_P._Mynode()), _V))
			return (_Pairib(_Insert(_X, _Y, _V), true));
		fn_006724f0_pair _R(*(fn_006dc5c0_tree::iterator *)&_P, false);
		return (*(const _Pairib *)&_R);
	}
};

#endif	// fn_00671900_tree_h
