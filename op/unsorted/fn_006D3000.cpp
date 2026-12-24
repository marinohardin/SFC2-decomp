// Unit:      unsorted/fn_006D3000.cpp
// Functions: 0x006d31e0 to 0x006d3e00, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006dbc40_Value.h"





// HYPOTHESIS: a std::map tree's Erase(node): the nil node at +8 of the tree, the value at +0xc.
struct fn_006d3ad0_Node
{
    fn_006d3ad0_Node* left;
    fn_006d3ad0_Node* parent;
    fn_006d3ad0_Node* right;
    fn_006dbc40_Value value;
};

class fn_006d3ad0_Tree
{
public:
    int field_0;
    int field_4;
    fn_006d3ad0_Node* field_8;
    void fn_006d3ad0(fn_006d3ad0_Node* node);
};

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
			erase( _F++ );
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

// The two rotations the linker shares between the trees with 8-byte values, by map<char, long>'s
// names, as the names in fn_0060ac82_tree.h.
template<> void tTree_00613bc0::_Lrotate(_Nodeptr _X);
template<> void tTree_00613bc0::_Rrotate(_Nodeptr _X);

// MATCH-ONLY: reaches the library tree's protected rotations.
struct fn_006d3290_access : public tTree_00613bc0
{
	void fn_00613b70(void *_X) { _Lrotate((_Nodeptr)_X); }
	void fn_006d3d60(void *_X) { _Rrotate((_Nodeptr)_X); }
};

// HYPOTHESIS: a map of the game's STL keyed by an unsigned 4-byte value; the mapped type is not
// known (0x006de0c0 copies the pair).
struct fn_006d3290_tree
{
	struct value_type
	{
		unsigned long first;
		void *second;
	};
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		value_type _Value;
		char _Color;
		char _Isnil;
	};
	class iterator : public std::_Bidit<value_type, int>
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// MATCH-ONLY: the shared out-of-line copy of _Dec, by map<char, long>'s name.
		iterator &operator--() { ((tTree_00613bc0::iterator *)this)->_Dec(); return (*this); }
		bool operator==(const iterator& _X) const { return (_Ptr == _X._Ptr); }
		node *_Mynode() const { return (_Ptr); }
		node *_Ptr;
	};

	typedef std::pair<iterator, bool> _Pairib;
	enum _Redbl {_Red, _Black};

	std::less<unsigned long> key_compare;
	char m01[0x3];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	struct _Kfn
	{
		const unsigned long &operator()(const value_type& _X) const { return (_X.first); }
	};
	iterator begin() { return (iterator(_Head->_Left)); }
	static node *&_Left(node *_P) { return (_P->_Left); }
	static node *&_Parent(node *_P) { return (_P->_Parent); }
	static node *&_Right(node *_P) { return (_P->_Right); }
	static char &_Color(node *_P) { return (_P->_Color); }
	static value_type &_Value(node *_P) { return (_P->_Value); }
	static const unsigned long &_Key(node *_P) { return (_Kfn()(_Value(_P))); }
	node *&_Root() const { return (_Parent(_Head)); }
	node *&_Lmost() const { return (_Left(_Head)); }
	node *&_Rmost() const { return (_Right(_Head)); }
	// MATCH-ONLY: the library's shared members, by map<char, long>'s names.
	node *_Buynode(node *_Parg, char _Carg)
		{ return ((node *)((tTree_00613bc0_access *)this)->fn_00613bc0(_Parg, _Carg)); }
	void _Lrotate(node *_X) { ((fn_006d3290_access *)this)->fn_00613b70(_X); }
	void _Rrotate(node *_X) { ((fn_006d3290_access *)this)->fn_006d3d60(_X); }

	// HYPOTHESIS: insert(const value_type&).
	_Pairib fn_006d3290(const value_type& _V);
	// HYPOTHESIS: _Insert(x, y, value).
	iterator fn_006d3e00(node *_X, node *_Y, const value_type& _V);
};

// HYPOTHESIS: the library's _Construct(pointer, value).
void fn_006de0c0(fn_006d3290_tree::value_type *_P, const fn_006d3290_tree::value_type& _V);

// HYPOTHESIS: the library's insert(const value_type&) (<xtree>), with the first _Insert expanded.
// Not exact: the original's two later returns of _Insert share one whole block, VC6 here repeats it;
// and the last two returns store the pair's bool before its iterator, here after.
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
			erase( _F++ );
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

// HYPOTHESIS: a set of the game's STL keyed by an unsigned 4-byte value, with the value at +0xc of
// the node and the nil node at +8 of the tree; the element's class is not known (0x006d4130 copies
// it).
struct fn_006d3b10_tree
{
	typedef unsigned long value_type;
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		value_type _Value;
		char _Color;
		char _Isnil;
	};
	class iterator : public std::_Bidit<value_type, int>
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		node *_Ptr;
	};

	enum _Redbl {_Red, _Black};

	std::allocator<unsigned long> allocator;
	std::less<unsigned long> key_compare;
	char m02[0x2];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	struct _Kfn
	{
		const unsigned long &operator()(const value_type& _X) const { return (_X); }
	};
	static node *&_Left(node *_P) { return (_P->_Left); }
	static node *&_Parent(node *_P) { return (_P->_Parent); }
	static node *&_Right(node *_P) { return (_P->_Right); }
	static char &_Color(node *_P) { return (_P->_Color); }
	static value_type &_Value(node *_P) { return (_P->_Value); }
	static const unsigned long &_Key(node *_P) { return (_Kfn()(_Value(_P))); }
	node *&_Root() const { return (_Parent(_Head)); }
	node *&_Lmost() const { return (_Left(_Head)); }
	node *&_Rmost() const { return (_Right(_Head)); }
	node *_Buynode(node *_Parg, char _Carg);
	void _Lrotate(node *_X);
	void _Rrotate(node *_X);

	// HYPOTHESIS: _Insert(x, y, value).
	iterator fn_006d3b10(node *_X, node *_Y, const value_type& _V);
};

// HYPOTHESIS: the library's _Construct(pointer, value).
void fn_006d4130(fn_006d3b10_tree::value_type *_P, const fn_006d3b10_tree::value_type& _V);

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
// here after. The same with the node allocated by new char[], and with this held in a local.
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
