// Unit:      unsorted/fn_006DC000.cpp
// Functions: 0x006dc010 to 0x006dcfd0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006dc4c0_owner.h"


















#include <map>
#include <set>

#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbc40_Value.h"
#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006dbd80_Value.h"
#include "unsorted/fn_006dd800_Tree.h"
#include "unsorted/fn_006dd840_Tree.h"
#include "unsorted/fn_006dd900_Tree.h"
#include "unsorted/fn_006dd940_Tree.h"
#include "unsorted/tObject_006dbd80.h"

// HYPOTHESIS: the timer table's tree with the insert of the map around it; its _Insert is
// 0x006e4360.
class fn_006dc090_Tree : public fn_0060ac82_tree
{
public:
	_Pairib insert( const node::value& _V );
	_Pairib fn_006dc090( const node::value& _V );
};

inline fn_0060ac82_tree::_Pairib fn_006dc090_Tree::insert( const node::value& _V )
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	// MATCH-ONLY: the library returns _Insert's result here when _Multi is set; the original has one
	// block for that return and the last one, which VC6 gives with this flag.
	bool _Ins = true;
	iterator _P;
	if ( !m0c[0] )
	{
		_P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( _P == begin() )
			return ( _Pairib( FUN_006e4360( _X, _Y, _V ), true ) );
		else
			_P.FUN_006d40d0();
		_Ins = key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) );
	}
	if ( _Ins )
		return ( _Pairib( FUN_006e4360( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// HYPOTHESIS: the map's insert(const value_type&) (<map>), with the tree's (<xtree>) expanded.
// Not exact: the last key comparison goes through a bool here (setb, test), the original branches
// on it, and the _Insert at begin() takes its result's address in eax, the original in ecx. With the
// library's three returns both are right, but VC6 repeats the first block. A goto to one shared
// block drops the bool, but _V then loses its register to the key, which is read before the loop.
// FUNCTION: STARFLEETOP 0x006dc090
fn_0060ac82_tree::_Pairib fn_006dc090_Tree::fn_006dc090( const node::value& _V )
{
	_Pairib _Ans = insert( _V );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

#include "unsorted/fn_006dd420_tree.h"
extern template class std::_Tree< fn_006dbcb0_Value, fn_006dbcb0_Value, std::set< fn_006dbcb0_Value >::_Kfn, std::less< fn_006dbcb0_Value >, std::allocator< fn_006dbcb0_Value > >;	// MATCH-ONLY: emitted by unsorted/fn_006DD000.cpp

// HYPOTHESIS: the library's range erase of that tree, with the subtree erase (0x006dd800)
// inlined once.
// MATCH-ONLY: written as a member of a derived class, with that loop spelled out, because VC6
// emits no unused inline member.
class fn_006dc2f0_Tree : public fn_006dd420_tree
{
public:
	iterator fn_006dc2f0( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006dc2f0
fn_006dc2f0_Tree::iterator fn_006dc2f0_Tree::fn_006dc2f0( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd800_Tree *)this )->fn_006dd800( (fn_006dd800_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbcb0_Value *)&_Value( _X ) )->fn_006dbcb0();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// FUNCTION: STARFLEETOP 0x006dc4c0
void fn_006dc4c0_owner::fn_006dc4c0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dc4c0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dc4c0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dce00_node
{
	fn_006dce00_node* _Left;
	fn_006dce00_node* _Parent;
	fn_006dce00_node* _Right;
	char value[0x24];
	char _Color;
	char _Isnil;
};

class fn_006dce00_owner
{
public:
	void fn_006dce00();

	fn_006dce00_node* _Ptr;
};

// HYPOTHESIS: as 0x006dc2f0, for the tree 0x006d34a0 erases one element of; the subtree erase is
// 0x006dd840. A second copy of 0x006d3880.
class fn_006dc510_Tree : public fn_006d34a0_tree
{
public:
	iterator fn_006dc510( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006dc510
fn_006dc510_Tree::iterator fn_006dc510_Tree::fn_006dc510( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_006d34a0_Tree *)this )->fn_006d34a0( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd840_Tree *)this )->fn_006dd840( (fn_006dd840_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006d6200_Value *)&_Value( _X ) )->fn_006d6200();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// HYPOTHESIS: as 0x006dc2f0, for the tree 0x006d2e00 erases one element of; the subtree erase is
// 0x006dd900. A second copy of 0x006d31e0.
#include "unsorted/fn_006dc5d0_Tree.h"
// The class is in the header above; empty lines keep the line numbers.




// FUNCTION: STARFLEETOP 0x006dc5d0
fn_006dc5d0_Tree::iterator fn_006dc5d0_Tree::fn_006dc5d0( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			( (fn_006d2e00_Tree *)this )->fn_006d2e00( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd900_Tree *)this )->fn_006dd900( (fn_006dd900_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbc40_Value *)&_Value( _X ) )->fn_006dbc40();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// HYPOTHESIS: the tree 0x006dc870 erases one element of, as the one of 0x006dd420.
// MATCH-ONLY: its iterator's _Inc, by the copy the original calls.
typedef std::set<fn_006dbd80_Value>::_Imp fn_006dc870_tree;
template<> inline void fn_006dc870_tree::iterator::_Inc()
{
	( (fn_006dce00_owner *)this )->fn_006dce00();
}

// The library's single-element tree erase (<xtree>), for that tree.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// HYPOTHESIS: not exact in the rebalancing loop only, as 0x006d2e00: after the test of the right
// sibling's two children the original falls into the rotation (0x006dca41) and jumps to the
// recolouring it shares with the other side (0x006dcaec); VC6 places the whole rotation after the
// loop here. The same source is exact at 0x007064b0. The loop as a for that steps to the parent
// swaps eax and ecx in the whole function; the test before the inner rotation negated, with the
// rotation in its else, changes nothing.
// FUNCTION: STARFLEETOP 0x006dc870
template<> fn_006dc870_tree::iterator fn_006dc870_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	( (tObject_006dbd80 *)&_Value( _Y ) )->~tObject_006dbd80();
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// HYPOTHESIS: as 0x006dc2f0, for that tree; the subtree erase is 0x006dd940.
class fn_006dcc50_Tree : public fn_006dc870_tree
{
public:
	iterator fn_006dcc50( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006dcc50
fn_006dcc50_Tree::iterator fn_006dcc50_Tree::fn_006dcc50( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006dd940_Tree *)this )->fn_006dd940( (fn_006dd940_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbd80_Value *)&_Value( _X ) )->fn_006dbd80();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// FUNCTION: STARFLEETOP 0x006dce00
void fn_006dce00_owner::fn_006dce00()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dce00_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dce00_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dce50_node
{
	fn_006dce50_node* _Left;
	fn_006dce50_node* _Parent;
	fn_006dce50_node* _Right;
	char value[0x48];
	char _Color;
	char _Isnil;
};

class fn_006dce50_owner
{
public:
	void fn_006dce50();

	fn_006dce50_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006dce50
void fn_006dce50_owner::fn_006dce50()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dce50_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dce50_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: a tree iterator step (_Inc); the owner is unknown, the shape is the only evidence.
struct fn_006dced0_node
{
	fn_006dced0_node* _Left;
	fn_006dced0_node* _Parent;
	fn_006dced0_node* _Right;
	char value[0x28];
	char _Color;
	char _Isnil;
};

class fn_006dced0_owner
{
public:
	void fn_006dced0();

	fn_006dced0_node* _Ptr;
};

// FUNCTION: STARFLEETOP 0x006dced0
void fn_006dced0_owner::fn_006dced0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006dced0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006dced0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}
