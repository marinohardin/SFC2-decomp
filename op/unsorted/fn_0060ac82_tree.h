//	fn_0060ac82_tree.h: the two trees of the timer table (the game's STL trees) and their entries.
// Evidence:  the functions of the 0x006e3000 page that use them (original classes unknown)

#if !defined( fn_0060ac82_tree_h )
#define fn_0060ac82_tree_h

#include <functional>
#include <map>
#include <utility>
#include "unsorted/tObject_006e3000_shared.h"

// HYPOTHESIS: the second tree of the timer table; FUN_006e36a0 only hands its
// iterator to erase(iterator) at 0x005d9441.
struct fn_005d9441_tree
{
	struct node;
	struct value_type;
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		value_type &operator*() const;
		// HYPOTHESIS: the shared out-of-line copy of _Dec.
		void FUN_006d40d0();
		void _Dec() { FUN_006d40d0(); }
		bool operator==(const iterator& _X) const { return (_Ptr == _X._Ptr); }
		node *_Mynode() const { return (_Ptr); }
		node *_Ptr;
	};

	typedef std::pair<iterator, bool> _Pairib;

	iterator FUN_005d9441(iterator _P);
	// HYPOTHESIS: insert(const value_type&).
	_Pairib FUN_006e3f40(const value_type& _V);
	// HYPOTHESIS: _Insert(x, y, value); the code is shared with other trees.
	iterator FUN_006e45b0(node *_X, node *_Y, const value_type& _V);
	// HYPOTHESIS: _Buynode(parent, colour); the code is shared with other trees.
	node *FUN_00613bc0(node *_Parg, char _Carg);
	// HYPOTHESIS: _Lrotate(node); the code is shared with other trees.
	void FUN_00556fd0(node *_X);
	// HYPOTHESIS: _Rrotate(node); the code is shared with other trees.
	void FUN_00558526(node *_X);
	// _Buynode and the two rotations again, as the unit that defines _Insert expands them.
	node *_Buynode(node *_Parg, char _Carg);
	void _Lrotate(node *_X);
	void _Rrotate(node *_X);
	// HYPOTHESIS: the STL's _Init().
	void fn_006e4800();

	// HYPOTHESIS: the key is the reference's pointer, compared unsigned.
	std::less<tObject_006e3000_shared*> key_compare;
	char m01[0x3];
	node *_Head;
	node *_Nil;
	char m0c[0x4];
	unsigned int _Size;

	enum _Redbl {_Red, _Black};
	iterator begin();
	static node *_Max(node *_P);
	static node *_Min(node *_P);
	static node *&_Left(node *_P);
	static node *&_Parent(node *_P);
	static node *&_Right(node *_P);
	static char &_Color(node *_P);
	static value_type &_Value(node *_P);
	static tObject_006e3000_shared* const &_Key(node *_P);
	struct _Kfn
	{
		tObject_006e3000_shared* const &operator()(const value_type& _X) const;
	};
	node *&_Root() const { return (_Parent(_Head)); }
	node *&_Lmost() const { return (_Left(_Head)); }
	node *&_Rmost() const { return (_Right(_Head)); }
};

// HYPOTHESIS: the entry FUN_006e36a0 frees after calling 0x006dbc40 on it; m04
// is its place in the second tree. It may be tObject_006e3000_entry.
class tObject_006dbc40
{
public:
	tObject_006dbc40(tObject_006e3000_shared* const& object, fn_005d9441_tree::iterator where);
	void FUN_006dbc40();

	tObject_006e3000_shared* m00;
	fn_005d9441_tree::iterator m04;
};

inline tObject_006dbc40::tObject_006dbc40(tObject_006e3000_shared* const& object, fn_005d9441_tree::iterator where)
	: m00(object ? object->fn_addref() : 0), m04(where)
{
}

// HYPOTHESIS: the reference the second tree holds as its key.
class tRef_006e38a0
{
public:
	tRef_006e38a0(tObject_006e3000_shared* object);
	tRef_006e38a0(const tRef_006e38a0& other);
	~tRef_006e38a0();

	tObject_006e3000_shared* mPtr;
};

inline tRef_006e38a0::tRef_006e38a0(tObject_006e3000_shared* object)
{
	mPtr = object ? object->fn_addref() : 0;
}

inline tRef_006e38a0::tRef_006e38a0(const tRef_006e38a0& other)
{
	mPtr = other.mPtr ? other.mPtr->fn_addref() : 0;
}

inline tRef_006e38a0::~tRef_006e38a0()
{
	if (mPtr != 0)
		mPtr->fn_release();
}

// The linker shares _Buynode (0x00613bc0), _Construct (0x00692790) and the iterator's _Dec
// (0x006d40d0) between the trees with 8-byte values. They are called by the names the symbol table
// has: map<char, long>'s for the two members, map<long, long>'s for _Construct.
typedef std::_Tree<char, std::pair<const char, long>, std::map<char, long>::_Kfn, std::less<char>, std::allocator<long> > tTree_00613bc0;
template<> tTree_00613bc0::_Nodeptr tTree_00613bc0::_Buynode(_Nodeptr _Parg, char _Carg);
template<> void tTree_00613bc0::iterator::_Dec();
namespace std { template<> void _Construct(std::pair<const long, long>* _P, const std::pair<const long, long>& _V); }

// MATCH-ONLY: reaches the library tree's protected _Buynode.
struct tTree_00613bc0_access : public tTree_00613bc0
{
	void *fn_00613bc0(void *_Parg, char _Carg) { return (_Buynode((_Nodeptr)_Parg, _Carg)); }
};

// HYPOTHESIS: a balanced tree of the game's STL, with a nil node per tree and
// the nil flag in each node, keyed by a 4-byte value.
struct fn_0060ac82_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		struct value
		{
			value(const unsigned long& _V1, tObject_006dbc40* const& _V2)
				: first(_V1), second(_V2) {}
			unsigned long first;
			tObject_006dbc40 *second;
		} _Value;
		char _Color;
		char _Isnil;
	};
	class iterator : public std::_Bidit<node::value, int>
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		node::value &operator*() const { return (_Ptr->_Value); }
		iterator &operator++()
			{if (!_Ptr->_Right->_Isnil)
				_Ptr = _Min(_Ptr->_Right);
			else
				{node *_P;
				while (_Ptr == (_P = _Ptr->_Parent)->_Right)
					_Ptr = _P;
				if (_Ptr->_Right != _P)
					_Ptr = _P; }
			return (*this); }
		iterator operator++(int) { iterator _Tmp = *this; ++*this; return (_Tmp); }
		iterator &operator--() { _Dec(); return (*this); }
		// MATCH-ONLY: the shared out-of-line copy of _Dec, by map<char, long>'s name.
		void FUN_006d40d0() { ((tTree_00613bc0::iterator *)this)->_Dec(); }
		void _Dec()
			{if (_Ptr->_Color == 0
				&& _Ptr->_Parent->_Parent == _Ptr)
				_Ptr = _Ptr->_Right;
			else if (!_Ptr->_Left->_Isnil)
				_Ptr = _Max(_Ptr->_Left);
			else
				{node *_P;
				while (_Ptr == (_P = _Ptr->_Parent)->_Left)
					_Ptr = _P;
				_Ptr = _P; }}
		bool operator==(const iterator& _X) const { return (_Ptr == _X._Ptr); }
		bool operator!=(const iterator& _X) const { return (!(*this == _X)); }
		node *_Mynode() const { return (_Ptr); }
		node *_Ptr;
	};

	typedef std::pair<iterator, bool> _Pairib;

	std::less<unsigned long> key_compare;
	char m01[0x3];
	node *_Head;
	node *_Nil;
	char m0c[0x4];
	unsigned int _Size;

	static node *_Max(node *_P) { while (!_P->_Right->_Isnil) _P = _P->_Right; return (_P); }
	static node *_Min(node *_P) { while (!_P->_Left->_Isnil) _P = _P->_Left; return (_P); }
	iterator begin() { return (iterator(_Head->_Left)); }
	iterator end() { return (iterator(_Head)); }
	static node *&_Left(node *_P) { return (_P->_Left); }
	static node *&_Parent(node *_P) { return (_P->_Parent); }
	static node *&_Right(node *_P) { return (_P->_Right); }
	struct _Kfn
	{
		const unsigned long &operator()(const node::value& _X) const { return (_X.first); }
	};
	static node::value &_Value(node *_P) { return (_P->_Value); }
	static const unsigned long &_Key(node *_P) { return (_Kfn()(_Value(_P))); }
	node *&_Root() const { return (_Parent(_Head)); }
	node *&_Rmost() const { return (_Right(_Head)); }
	unsigned int size() const { return (_Size); }
	_Pairib insert(const node::value& _V)
		{node *_X = _Root();
		node *_Y = _Head;
		bool _Ans = true;
		while (_X != _Nil)
			{_Y = _X;
			_Ans = key_compare(_Kfn()(_V), _Key(_X));
			_X = _Ans ? _Left(_X) : _Right(_X); }
		if (m0c[0])
			return (_Pairib(FUN_006e4360(_X, _Y, _V), true));
		iterator _P = iterator(_Y);
		if (!_Ans)
			;
		else if (_P == begin())
			return (_Pairib(FUN_006e4360(_X, _Y, _V), true));
		else
			--_P;
		bool _Ins = key_compare(_Key(_P._Mynode()), _Kfn()(_V));
		return (_Pairib(_Ins ? FUN_006e4360(_X, _Y, _V) : _P, _Ins)); }
	// HYPOTHESIS: insert(iterator, const value_type&).
	iterator FUN_006e39e0(iterator _P, const node::value& _V);
	// HYPOTHESIS: _Insert(x, y, value).
	iterator FUN_006e4360(node *_X, node *_Y, const node::value& _V);
	// HYPOTHESIS: erase(iterator).
	iterator FUN_0060ac82(iterator _P);
	// HYPOTHESIS: find(key).
	iterator FUN_006d3a60(const unsigned long& _Kv);
	// HYPOTHESIS: insert(iterator, const value_type&).
	iterator FUN_006e3cf0(iterator _P, const node::value& _X);
	// HYPOTHESIS: insert(const value_type&), out of line.
	_Pairib FUN_006e4150(const node::value& _V);
	// MATCH-ONLY: _Buynode(parent, colour), by map<char, long>'s name.
	node *FUN_00613bc0(node *_Parg, char _Carg)
		{return ((node *)((tTree_00613bc0_access *)this)->fn_00613bc0(_Parg, _Carg)); }
	// HYPOTHESIS: _Lrotate(node); the code is shared with other trees.
	void FUN_00556fd0(node *_X);
	// HYPOTHESIS: _Rrotate(node); the code is shared with other trees.
	void FUN_00558526(node *_X);
	// _Buynode and the two rotations again, as the unit that defines _Insert expands them.
	node *_Buynode(node *_Parg, char _Carg);
	void _Lrotate(node *_X);
	void _Rrotate(node *_X);
	enum _Redbl {_Red, _Black};
	node *&_Lmost() const { return (_Left(_Head)); }
	static char &_Color(node *_P) { return (_P->_Color); }
};

// MATCH-ONLY: the STL's _Construct(pointer, value), by map<long, long>'s name.
inline void FUN_00692790(fn_0060ac82_tree::node::value *_P, const fn_0060ac82_tree::node::value& _V)
{
	std::_Construct((std::pair<const long, long> *)_P, (const std::pair<const long, long>&)_V);
}

struct fn_005d9441_tree::value_type
{
	value_type(tObject_006e3000_shared* const& _V1, const fn_0060ac82_tree::iterator& _V2)
		: first(_V1), second(_V2) {}
	tRef_006e38a0 first;
	fn_0060ac82_tree::iterator second;
};

struct fn_005d9441_tree::node
{
	node *_Left;
	node *_Parent;
	node *_Right;
	typedef value_type value;
	value_type _Value;
	char _Color;
	char _Isnil;
};

inline fn_005d9441_tree::value_type &fn_005d9441_tree::iterator::operator*() const
{
	return (_Ptr->_Value);
}

inline fn_005d9441_tree::node *fn_005d9441_tree::_Max(node *_P) { while (!_P->_Right->_Isnil) _P = _P->_Right; return (_P); }
inline fn_005d9441_tree::node *fn_005d9441_tree::_Min(node *_P) { while (!_P->_Left->_Isnil) _P = _P->_Left; return (_P); }
inline fn_005d9441_tree::iterator fn_005d9441_tree::begin() { return (iterator(_Head->_Left)); }
inline fn_005d9441_tree::node *&fn_005d9441_tree::_Left(node *_P) { return (_P->_Left); }
inline fn_005d9441_tree::node *&fn_005d9441_tree::_Parent(node *_P) { return (_P->_Parent); }
inline fn_005d9441_tree::node *&fn_005d9441_tree::_Right(node *_P) { return (_P->_Right); }
inline char &fn_005d9441_tree::_Color(node *_P) { return (_P->_Color); }
inline fn_005d9441_tree::value_type &fn_005d9441_tree::_Value(node *_P) { return (_P->_Value); }
inline tObject_006e3000_shared* const &fn_005d9441_tree::_Kfn::operator()(const value_type& _X) const { return (_X.first.mPtr); }
inline tObject_006e3000_shared* const &fn_005d9441_tree::_Key(node *_P) { return (_Kfn()(_Value(_P))); }

// MATCH-ONLY: the shared _Buynode and _Dec, by map<char, long>'s names.
inline fn_005d9441_tree::node *fn_005d9441_tree::FUN_00613bc0(node *_Parg, char _Carg)
{
	return ((node *)((tTree_00613bc0_access *)this)->fn_00613bc0(_Parg, _Carg));
}
inline void fn_005d9441_tree::iterator::FUN_006d40d0() { ((tTree_00613bc0::iterator *)this)->_Dec(); }

// HYPOTHESIS: the STL's _Construct(pointer, value); the code is shared with
// other trees.
void FUN_006e4860(fn_005d9441_tree::value_type *_P, const fn_005d9441_tree::value_type& _V);

#endif // fn_0060ac82_tree_h
