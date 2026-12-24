// Unit:      unsorted/fn_006E4000.cpp
// Functions: 0x006e4150 to 0x006e4ff0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include "unsorted/fn_0060ac82_tree.h"

// MATCH-ONLY: the original calls the library's _Construct of this pair out of line; the
// specialization is declared so that VC6 does not expand the template here.
namespace std {
template<> void _Construct(pair<const long, long> *_P, const pair<const long, long>& _V);
}

inline fn_0060ac82_tree::node *fn_0060ac82_tree::_Buynode(node *_Parg, char _Carg)
{
	node *_S = (node *)operator new(1 * sizeof (node));
	_Parent(_S) = _Parg;
	_Color(_S) = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

inline void fn_0060ac82_tree::_Lrotate(node *_X)
{
	node *_Y = _Right(_X);
	_Right(_X) = _Left(_Y);
	if (_Left(_Y) != _Nil)
		_Parent(_Left(_Y)) = _X;
	_Parent(_Y) = _Parent(_X);
	if (_X == _Root())
		_Root() = _Y;
	else if (_X == _Left(_Parent(_X)))
		_Left(_Parent(_X)) = _Y;
	else
		_Right(_Parent(_X)) = _Y;
	_Left(_Y) = _X;
	_Parent(_X) = _Y;
}

inline void fn_0060ac82_tree::_Rrotate(node *_X)
{
	node *_Y = _Left(_X);
	_Left(_X) = _Right(_Y);
	if (_Right(_Y) != _Nil)
		_Parent(_Right(_Y)) = _X;
	_Parent(_Y) = _Parent(_X);
	if (_X == _Root())
		_Root() = _Y;
	else if (_X == _Right(_Parent(_X)))
		_Right(_Parent(_X)) = _Y;
	else
		_Left(_Parent(_X)) = _Y;
	_Right(_Y) = _X;
	_Parent(_X) = _Y;
}

// HYPOTHESIS: the library's _Insert (<xtree>) of the timer table, with both rotations expanded.
// Not exact: the original pushes the node size before it copies this to esi, VC6 here after.
// FUNCTION: STARFLEETOP 0x006e4360
fn_0060ac82_tree::iterator fn_0060ac82_tree::FUN_006e4360(node *_X, node *_Y, const node::value& _V)
{
	node *_Z = _Buynode(_Y, _Red);
	_Left(_Z) = _Nil, _Right(_Z) = _Nil;
	std::_Construct((std::pair<const long, long> *)&_Value(_Z), (const std::pair<const long, long>&)_V);
	++_Size;
	if (_Y == _Head || _X != _Nil || key_compare(_Kfn()(_V), _Key(_Y)))
	{
		_Left(_Y) = _Z;
		if (_Y == _Head)
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if (_Y == _Lmost())
			_Lmost() = _Z;
	}
	else
	{
		_Right(_Y) = _Z;
		if (_Y == _Rmost())
			_Rmost() = _Z;
	}
	for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red; )
		if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
		{
			_Y = _Right(_Parent(_Parent(_X)));
			if (_Color(_Y) == _Red)
			{
				_Color(_Parent(_X)) = _Black;
				_Color(_Y) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_X = _Parent(_Parent(_X));
			}
			else
			{
				if (_X == _Right(_Parent(_X)))
				{
					_X = _Parent(_X);
					_Lrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_Rrotate(_Parent(_Parent(_X)));
			}
		}
		else
		{
			_Y = _Left(_Parent(_Parent(_X)));
			if (_Color(_Y) == _Red)
			{
				_Color(_Parent(_X)) = _Black;
				_Color(_Y) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_X = _Parent(_Parent(_X));
			}
			else
			{
				if (_X == _Left(_Parent(_X)))
				{
					_X = _Parent(_X);
					_Rrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_Lrotate(_Parent(_Parent(_X)));
			}
		}
	_Color(_Root()) = _Black;
	return (iterator(_Z));
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
// FUNCTION: STARFLEETOP 0x006e4fe0
int fn_006e4fe0(int a1)
{
	return a1;
}
