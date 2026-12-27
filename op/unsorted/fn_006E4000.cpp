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

// MATCH-ONLY: the original calls the library's _Buynode at 0x00613bc0, one body for every tree of
// 8-byte values. It is called by the name of the char-to-long map's tree, which the address has;
// the member is protected, hence the class.
template<> std::map<char, long>::_Imp::_Nodeptr std::map<char, long>::_Imp::_Buynode(_Nodeptr _Parg, char _Carg);
struct fn_00613bc0_tree : public std::map<char, long>::_Imp
{
	fn_0060ac82_tree::node *buynode(fn_0060ac82_tree::node *_Parg, char _Carg)
		{ return ((fn_0060ac82_tree::node *)_Buynode((_Nodeptr)_Parg, _Carg)); }
};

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

// HYPOTHESIS: the library's insert(const value_type&) (<xtree>) of the timer table, with the
// first _Insert expanded and the last kept out of line.
// Not exact: the original's two later returns of _Insert share one whole call, VC6 here repeats
// its first pushes; and the last two returns store the pair's bool before its iterator, here after.
// Tried: a pair that takes its iterator by value and stores its bool first gives the store order of
// all three returns, but VC6 then repeats the whole block. A goto to one shared block, a joined test
// or the last comparison repeated in each branch gives ebx to the key, which is read before the
// loop; with that read made volatile the block is right, but its registers and the loop's order are not.
// FUNCTION: STARFLEETOP 0x006e4150
fn_0060ac82_tree::_Pairib fn_0060ac82_tree::FUN_006e4150(const node::value& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
	{
		_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X);
	}
	if (m0c[0])
	{
		// MATCH-ONLY: _Insert(_X, _Y, _V) written out; the original expanded this call alone.
		node *_Z = ((fn_00613bc0_tree *)this)->buynode(_Y, _Red);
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
						FUN_00556fd0(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					FUN_00558526(_Parent(_Parent(_X)));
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
						FUN_00558526(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					FUN_00556fd0(_Parent(_Parent(_X)));
				}
			}
		_Color(_Root()) = _Black;
		return (_Pairib(iterator(_Z), true));
	}
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(FUN_006e4360(_X, _Y, _V), true));
	else
		_P.FUN_006d40d0();
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(FUN_006e4360(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the library's _Insert (<xtree>) of the timer table, with both rotations expanded.
// Not exact: the node size is pushed before this goes to esi, here after; allocator::_Charalloc or a static _Buynode: same.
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

inline fn_005d9441_tree::node *fn_005d9441_tree::_Buynode(node *_Parg, char _Carg)
{
	node *_S = (node *)operator new(1 * sizeof (node));
	_Parent(_S) = _Parg;
	_Color(_S) = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

inline void fn_005d9441_tree::_Lrotate(node *_X)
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

inline void fn_005d9441_tree::_Rrotate(node *_X)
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

// HYPOTHESIS: the library's _Insert (<xtree>) of the second tree, with both rotations expanded.
// Not exact, as 0x006e4360: the node size is pushed before this goes to esi, here after. The same with
// allocator::allocate or the parent stored as the node is allocated; an empty lock object is lower.
// FUNCTION: STARFLEETOP 0x006e45b0
fn_005d9441_tree::iterator fn_005d9441_tree::FUN_006e45b0(node *_X, node *_Y, const value_type& _V)
{
	node *_Z = _Buynode(_Y, _Red);
	_Left(_Z) = _Nil, _Right(_Z) = _Nil;
	FUN_006e4860(&_Value(_Z), _V);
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

// HYPOTHESIS: the library's _Init (<xtree>) of the second tree; no caller is known, the node
// layout is the evidence.
// HYPOTHESIS: not exact: the original pushes the first node's size before this goes to esi, here
// after, as 0x006e4360. The allocation written out in place of _Buynode: the same.
// FUNCTION: STARFLEETOP 0x006e4800
void fn_005d9441_tree::fn_006e4800()
{
	_Nil = _Buynode(0, _Black);
	_Nil->_Isnil = 1;
	_Left(_Nil) = 0, _Right(_Nil) = 0;
	_Head = _Buynode(_Nil, _Red);
	_Left(_Head) = _Head, _Right(_Head) = _Head;
	_Size = 0;
}

// FUNCTION: STARFLEETOP 0x006e4860
void FUN_006e4860(fn_005d9441_tree::value_type *_P, const fn_005d9441_tree::value_type& _V)
{
	new ((void *)_P) fn_005d9441_tree::value_type(_V);
}

// HYPOTHESIS: the class is unknown; only the offsets and sizes written are known.
class fn_006e48d0_object
{
public:
	void fn_006e48d0();

	char field_00[0x8c];
	char field_8c;
	char pad8d[0x0b];
	long field_98;
	char pad9c[0x40];
	short field_dc;
	char padde[0x02];
	long field_e0;
	char pade4[0x04];
	char field_e8;
};

// FUNCTION: STARFLEETOP 0x006e48d0
void fn_006e48d0_object::fn_006e48d0()
{
	field_8c = 2;
	field_dc = 0;
	field_e0 = 0;
	field_e8 = 1;
	field_98 = -1;
}

#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005d90f6_section.h"
#include "unsorted/fn_005d9200_object.h"

// HYPOTHESIS: the value a node of the first tree points to, as 0x005d9200 deletes it: a counted
// pointer.
class fn_006e4af0_value
{
public:
	~fn_006e4af0_value()
	{
		if ( field_00 )
			field_00->fn_0046de63();
	}

	fn_0046de63_Object *field_00;
};

// HYPOTHESIS: the first tree of fn_005d9200_object.
// MATCH-ONLY: with its destructor (0x005d9281) inline, which the original expanded here.
struct fn_006e4af0_tree
{
	~fn_006e4af0_tree()
	{
		( (fn_005d9281_tree *)this )->fn_005d9329( ( (fn_005d9281_tree *)this )->begin(), ( (fn_005d9281_tree *)this )->end() );
		operator delete( head );
		head = 0, size = 0;
		operator delete( nil );
		nil = 0;
	}
	fn_0052e144_Iterator begin() { return fn_0052e144_Iterator( head->left ); }
	fn_0052e144_Iterator end() { return fn_0052e144_Iterator( head ); }

	char field_00[ 0x04 ];
	fn_0052e144_Node *head;
	fn_0052e144_Node *nil;
	char field_0c[ 0x04 ];
	long size;
};

// HYPOTHESIS: fn_005d9200_object.
// MATCH-ONLY: with its destructor (0x005d9200) inline, which the original expanded here.
class fn_006e4af0_trees
{
public:
	~fn_006e4af0_trees()
	{
		for ( fn_0052e144_Iterator it = field_00.begin(); it.ptr != field_00.end().ptr; it.fn_0052e144() )
			delete (fn_006e4af0_value *)it.ptr->value.m_04;
	}

	fn_006e4af0_tree field_00;
	fn_005d92b9_object field_14;
};

// HYPOTHESIS: a critical section and the trees it guards, as WONAPI::AsyncOpWithTracker holds them;
// the original name is not known.
class fn_006e4af0_object
{
public:
	~fn_006e4af0_object();

	fn_005d90f6_section field_00;
	fn_006e4af0_trees field_18;
};

// FUNCTION: STARFLEETOP 0x006e4af0
fn_006e4af0_object::~fn_006e4af0_object()
{
}

#include <string>
#include "unsorted/fn_006e8520_owner.h"
#include "unsorted/fn_006dc5c0_tree.h"

// HYPOTHESIS: a library tree of values that start with a std::string; its erase is 0x006e8090 and
// its _Erase 0x006e8490.
struct fn_006e4ef0_tree
{
	struct node
	{
		node *left;
		node *parent;
		node *right;
	};
	class iterator : public fn_006e8520_owner
	{
	public:
		iterator( node *n ) { _Ptr = (fn_006e8520_node *)n; }
		iterator &operator++() { fn_006e8520(); return *this; }
		iterator operator++( int ) { iterator tmp = *this; ++*this; return tmp; }
		bool operator==( const iterator &other ) const { return _Ptr == other._Ptr; }
		bool operator!=( const iterator &other ) const { return !( *this == other ); }
	};

	std::allocator<node> mAllocator;
	node *mHead;
	node *mNil;
	bool mMulti;
	int mSize;

	iterator fn_006e8090( iterator where );
	void fn_006e8490( node *root );

	// MATCH-ONLY: the library's accessors, _Erase, range erase and ~_Tree, as in 0x0072d270.
	static node *&_Left( node *n ) { return n->left; }
	static node *&_Parent( node *n ) { return n->parent; }
	static node *&_Right( node *n ) { return n->right; }
	node *&_Root() { return _Parent( mHead ); }
	node *&_Lmost() { return _Left( mHead ); }
	node *&_Rmost() { return _Right( mHead ); }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( mHead ); }
	int size() const { return mSize; }
	void _Freenode( node *n ) { mAllocator.deallocate( n, 1 ); }
	void eraseNodes( node *root )
	{
		for( node *y = root; y != mNil; root = y )
		{
			fn_006e8490( _Right( y ) );
			y = _Left( y );
			std::_Destroy( (std::string *)( root + 1 ) );
			_Freenode( root );
		}
	}
	fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
	{
		if( size() == 0 || first != begin() || last != end() )
		{
			while( first != last )
				fn_006e8090( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = mNil;
			mSize = 0;
			_Lmost() = mHead;
			_Rmost() = mHead;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	void destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( mHead );
		mHead = 0;
		mSize = 0;
		_Freenode( mNil );
		mNil = 0;
	}

	void fn_006e4ef0();
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006e4ef0
void fn_006e4ef0_tree::fn_006e4ef0()
{
	destroy();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
// FUNCTION: STARFLEETOP 0x006e4fe0
int fn_006e4fe0(int a1)
{
	return a1;
}
