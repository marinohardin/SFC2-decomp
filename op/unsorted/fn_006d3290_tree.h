//	fn_006d3290_tree.h: the map whose inserts (0x006d2920, 0x006d3290) and _Insert (0x006d3e00)
//	stand in unsorted/fn_006D2000.cpp and unsorted/fn_006D3000.cpp.
// Evidence:  0x006d2920 and 0x006d3290 call 0x006d3e00 on the same tree

#ifndef fn_006d3290_tree_h
#define fn_006d3290_tree_h 1

#include "unsorted/fn_0060ac82_tree.h"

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

	// The tree's insert as 0x006d2920 has it expanded, defined in unsorted/fn_006D2000.cpp.
	_Pairib insert(const value_type& _V);
	// HYPOTHESIS: the insert(const value_type&) of the map around this tree.
	_Pairib fn_006d2920(const value_type& _V);
	// HYPOTHESIS: insert(const value_type&).
	_Pairib fn_006d3290(const value_type& _V);
	// HYPOTHESIS: _Insert(x, y, value).
	iterator fn_006d3e00(node *_X, node *_Y, const value_type& _V);

	iterator end() { return (iterator(_Head)); }
	node *_Lbound(const unsigned long& _Kv) const
	{
		node *_X = _Root();
		node *_Y = _Head;
		while (_X != _Nil)
			if (key_compare(_Key(_X), _Kv))
				_X = _Right(_X);
			else
				_Y = _X, _X = _Left(_X);
		return (_Y);
	}
	iterator lower_bound(const unsigned long& _Kv) { return (iterator(_Lbound(_Kv))); }
	// HYPOTHESIS: find(key).
	iterator fn_006d3a60(const unsigned long& _Kv);
};

// HYPOTHESIS: the library's _Construct(pointer, value).
void fn_006de0c0(fn_006d3290_tree::value_type *_P, const fn_006d3290_tree::value_type& _V);

#endif	// fn_006d3290_tree_h
