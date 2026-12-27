// Unit:      unsorted/fn_006D3000.cpp
// Functions: 0x006d31e0 to 0x006d3e00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006dbc40_Value.h"





#include "unsorted/fn_006d3ad0_Tree.h"

















#include "unsorted/fn_006d6200_Value.h"

// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_006d3dc0_Node
{
    fn_006d3dc0_Node* left;
    fn_006d3dc0_Node* parent;
    fn_006d3dc0_Node* right;
    fn_006d6200_Value value;
};

class fn_006d3dc0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006d3dc0_Node* field_8;
    void fn_006d3dc0(fn_006d3dc0_Node* node);
};

#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_0060ac82_tree.h"

// HYPOTHESIS: the library's range erase of the tree 0x006d2e00 erases one element of, with the
// subtree erase (0x006d3ad0) inlined once.
// MATCH-ONLY: written as a member of a derived class, with that loop spelled out, because the
// original has a second copy (0x006dc5d0) and VC6 emits no unused inline member.
class fn_006d31e0_Tree : public fn_006d2e00_tree
{
public:
	iterator fn_006d31e0( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006d31e0
fn_006d31e0_Tree::iterator fn_006d31e0_Tree::fn_006d31e0( iterator _F, iterator _L )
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
			( (fn_006d3ad0_Tree *)this )->fn_006d3ad0( (fn_006d3ad0_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006dbc40_Value *)&_Value( _X ) )->fn_006dbc40();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

#include "unsorted/fn_006d3290_tree.h"
















































































// HYPOTHESIS: the library's insert(const value_type&) (<xtree>), with the first _Insert expanded.
// Not exact: the original's two later returns of _Insert share one whole block, VC6 here repeats it;
// and the last two returns store the pair's bool before its iterator, here after.
// The same with a copy constructor on the iterator or a constructor on the value type. One return of
// _Insert after joined tests changes the registers of the whole function; a local object with an
// empty destructor (a lock) brings an exception frame the original does not have.
// FUNCTION: STARFLEETOP 0x006d3290
fn_006d3290_tree::_Pairib fn_006d3290_tree::fn_006d3290(const value_type& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X); }
	if (_Multi)
		{// MATCH-ONLY: _Insert(_X, _Y, _V) written out; the original inlined
		// this call alone.
		node *_Z = _Buynode(_Y, _Red);
		_Left(_Z) = _Nil, _Right(_Z) = _Nil;
		fn_006de0c0(&_Value(_Z), _V);
		++_Size;
		if (_Y == _Head || _X != _Nil
			|| key_compare(_Kfn()(_V), _Key(_Y)))
			{_Left(_Y) = _Z;
			if (_Y == _Head)
				{_Root() = _Z;
				_Rmost() = _Z; }
			else if (_Y == _Lmost())
				_Lmost() = _Z; }
		else
			{_Right(_Y) = _Z;
			if (_Y == _Rmost())
				_Rmost() = _Z; }
		for (_X = _Z; _X != _Root()
			&& _Color(_Parent(_X)) == _Red; )
			if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
				{_Y = _Right(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
					{_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X)); }
				else
					{if (_X == _Right(_Parent(_X)))
						{_X = _Parent(_X);
						_Lrotate(_X); }
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_Rrotate(_Parent(_Parent(_X))); }}
			else
				{_Y = _Left(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
					{_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X)); }
				else
					{if (_X == _Left(_Parent(_X)))
						{_X = _Parent(_X);
						_Rrotate(_X); }
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_Lrotate(_Parent(_Parent(_X))); }}
		_Color(_Root()) = _Black;
		return (_Pairib(iterator(_Z), true)); }
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	else
		--_P;
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(fn_006d3e00(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the library's single-element tree erase (<xtree>); the original's key and compare are
// not shown by it.
// MATCH-ONLY: a member of a derived class so that only this unit emits a copy, as 0x006d2e00.
// HYPOTHESIS: not exact in the rebalancing loop only, as 0x006d2e00: after the test of the right
// sibling's two children the original falls into the rotation (0x006d3671) and jumps to the
// recolouring it shares with the other side (0x006d371c); VC6 places the whole rotation after the
// loop here. A goto from the first side into the second side's recolouring, after the test plain or
// negated, leaves that order as it is and changes the registers of the whole function.
// FUNCTION: STARFLEETOP 0x006d34a0
fn_006d34a0_Tree::iterator fn_006d34a0_Tree::fn_006d34a0( iterator _P )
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
	( (fn_006d6200_Value *)&_Value( _Y ) )->fn_006d6200();
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// HYPOTHESIS: as 0x006d31e0, for the tree 0x006d34a0 erases one element of; the subtree erase is
// 0x006d3dc0 and the second copy 0x006dc510.
class fn_006d3880_Tree : public fn_006d34a0_tree
{
public:
	iterator fn_006d3880( iterator _F, iterator _L );
};

// FUNCTION: STARFLEETOP 0x006d3880
fn_006d3880_Tree::iterator fn_006d3880_Tree::fn_006d3880( iterator _F, iterator _L )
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
			( (fn_006d3dc0_Tree *)this )->fn_006d3dc0( (fn_006d3dc0_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006d6200_Value *)&_Value( _X ) )->fn_006d6200();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

#include "unsorted/fn_00672780_tree.h"
#include "unsorted/fn_006d3930_object.h"
#include "unsorted/fn_006de350_type.h"

// The _Min (0x006d4050) the original shares between its trees, defined in unsorted/fn_006D4000.cpp.
char **fn_006d4050( char **node );

// HYPOTHESIS: the tree of 0x006d3930, the one 0x006d34a0 erases one element of; its key is the
// unsigned first member of the value.
class fn_006d3930_tree : public fn_006d34a0_tree
{
public:
	static unsigned long key( _Nodeptr _P ) { return *(unsigned long *)&_Value( _P ); }
	// MATCH-ONLY: the library's _Inc, with the _Min the original calls.
	static __forceinline void inc( _Nodeptr& _Ptr )
	{
		if ( !_Isnil( _Right( _Ptr ) ) )
			_Ptr = (_Nodeptr)fn_006d4050( (char **)_Right( _Ptr ) );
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
	static __forceinline void distance( _Nodeptr _F, _Nodeptr _L, size_type& _N )
	{
		for ( ; _F != _L; inc( _F ) )
			++_N;
	}
	__forceinline _Nodeptr lowerBound( const unsigned long& _Kv )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		while ( _X != _Nil )
			if ( key( _X ) < _Kv )
				_X = _Right( _X );
			else
				_Y = _X, _X = _Left( _X );
		return ( _Y );
	}
	// MATCH-ONLY: the library's range erase, with the single-element and the subtree erase the
	// original calls.
	__forceinline void eraseRange( iterator _F, iterator _L )
	{
		if ( size() == 0 || _F != begin() || _L != end() )
		{
			while ( _F != _L )
				( (fn_006d34a0_Tree *)this )->fn_006d34a0( _F++ );
		}
		else
		{
			_Nodeptr _X = _Root();
			for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
			{
				( (fn_006d3dc0_Tree *)this )->fn_006d3dc0( (fn_006d3dc0_Node *)_Right( _Y ) );
				_Y = _Left( _Y );
				( (fn_006de350_type *)&_Value( _X ) )->fn_006de350( 0 );
				_Freenode( _X );
			}
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
		}
	}
	// MATCH-ONLY: the library's erase of a key; the upper bound is 0x006727b0.
	__forceinline size_type eraseKey( const unsigned long& _Kv )
	{
		_Nodeptr _L = (_Nodeptr)( (fn_00672780_tree *)this )->fn_006727b0( _Kv );
		_Nodeptr _F = lowerBound( _Kv );
		size_type _N = 0;
		distance( _F, _L, _N );
		eraseRange( iterator( _F ), iterator( _L ) );
		return ( _N );
	}
};

// FUNCTION: STARFLEETOP 0x006d3930
unsigned int fn_006d3930_object::fn_006d3930( void **handle )
{
	return ( (fn_006d3930_tree *)this )->eraseKey( *(unsigned long *)handle );
}

// HYPOTHESIS: the tree's find(key), of the map keyed by an unsigned value.
// FUNCTION: STARFLEETOP 0x006d3a60
fn_006d3290_tree::iterator fn_006d3290_tree::fn_006d3a60(const unsigned long& _Kv)
{
	iterator _P = lower_bound(_Kv);
	return (_P == end() || key_compare(_Kv, _Key(_P._Mynode())) ? end() : _P);
}

// FUNCTION: STARFLEETOP 0x006d3ad0
void fn_006d3ad0_Tree::fn_006d3ad0(fn_006d3ad0_Node* node)
{
    for (fn_006d3ad0_Node* y = node; y != field_8; node = y) {
        fn_006d3ad0(y->right);
        y = y->left;
        node->value.fn_006dbc40();
        operator delete(node);
    }
}

#include "unsorted/fn_006d3b10_tree.h"
























































inline fn_006d3b10_tree::node *fn_006d3b10_tree::_Buynode(node *_Parg, char _Carg)
{
	node *_S = (node *)allocator._Charalloc(1 * sizeof (node));
	_Parent(_S) = _Parg;
	_Color(_S) = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

inline void fn_006d3b10_tree::_Lrotate(node *_X)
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

inline void fn_006d3b10_tree::_Rrotate(node *_X)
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

// HYPOTHESIS: the library's _Insert (<xtree>), with _Buynode and both rotations expanded.
// Not exact: the original pushes the node size before it copies this to esi, VC6 here after. The
// same with the node allocated by a plain operator new, with the allocation written out in the
// body, and as _Insert of std::set<unsigned long>.
// FUNCTION: STARFLEETOP 0x006d3b10
fn_006d3b10_tree::iterator fn_006d3b10_tree::fn_006d3b10(node *_X, node *_Y, const value_type& _V)
{
	node *_Z = _Buynode(_Y, _Red);
	_Left(_Z) = _Nil, _Right(_Z) = _Nil;
	fn_006d4130(&_Value(_Z), _V);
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

// FUNCTION: STARFLEETOP 0x006d3dc0
void fn_006d3dc0_Tree::fn_006d3dc0(fn_006d3dc0_Node* node)
{
    for (fn_006d3dc0_Node* y = node; y != field_8; node = y) {
        fn_006d3dc0(y->right);
        y = y->left;
        node->value.fn_006d6200();
        operator delete(node);
    }
}

// MATCH-ONLY: _Buynode and the two rotations of the tree of 0x006d3290 again, as 0x006d3e00
// expands them; 0x006d3290 calls the shared copies.
struct fn_006d3e00_access : public fn_006d3290_tree
{
	node *_Buynode(node *_Parg, char _Carg);
	void _Lrotate(node *_X);
	void _Rrotate(node *_X);
};

inline fn_006d3290_tree::node *fn_006d3e00_access::_Buynode(node *_Parg, char _Carg)
{
	node *_S = (node *)operator new(1 * sizeof (node));
	_Parent(_S) = _Parg;
	_Color(_S) = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

inline void fn_006d3e00_access::_Lrotate(node *_X)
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

inline void fn_006d3e00_access::_Rrotate(node *_X)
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

// HYPOTHESIS: the library's _Insert (<xtree>), with _Buynode and both rotations expanded.
// Not exact: as 0x006d3b10, the original pushes the node size before it copies this to esi, VC6
// here after. The same with new char[], this in a local, a static _Buynode, or _Buynode written out.
// FUNCTION: STARFLEETOP 0x006d3e00
fn_006d3290_tree::iterator fn_006d3290_tree::fn_006d3e00(node *_X, node *_Y, const value_type& _V)
{
	node *_Z = ((fn_006d3e00_access *)this)->_Buynode(_Y, _Red);
	_Left(_Z) = _Nil, _Right(_Z) = _Nil;
	fn_006de0c0(&_Value(_Z), _V);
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
					((fn_006d3e00_access *)this)->_Lrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				((fn_006d3e00_access *)this)->_Rrotate(_Parent(_Parent(_X)));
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
					((fn_006d3e00_access *)this)->_Rrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				((fn_006d3e00_access *)this)->_Lrotate(_Parent(_Parent(_X)));
			}
		}
	_Color(_Root()) = _Black;
	return (iterator(_Z));
}
