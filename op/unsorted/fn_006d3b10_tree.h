//	fn_006d3b10_tree.h: the set whose insert (0x006d2bf0) and _Insert (0x006d3b10) stand in
//	unsorted/fn_006D2000.cpp and unsorted/fn_006D3000.cpp.
// Evidence:  0x006d2bf0 calls 0x006d3b10 on the same tree

#ifndef fn_006d3b10_tree_h
#define fn_006d3b10_tree_h 1

#include <functional>
#include <memory>
#include <utility>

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
		bool operator==(const iterator& _X) const { return (_Ptr == _X._Ptr); }
		node *_Mynode() const { return (_Ptr); }
		node *_Ptr;
	};

	typedef std::pair<iterator, bool> _Pairib;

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
	node *_Buynode(node *_Parg, char _Carg);
	void _Lrotate(node *_X);
	void _Rrotate(node *_X);

	// HYPOTHESIS: insert(const value_type&).
	_Pairib fn_006d2bf0(const value_type& _V);
	// HYPOTHESIS: _Insert(x, y, value).
	iterator fn_006d3b10(node *_X, node *_Y, const value_type& _V);
};

// HYPOTHESIS: the library's _Construct(pointer, value).
void fn_006d4130(fn_006d3b10_tree::value_type *_P, const fn_006d3b10_tree::value_type& _V);

#endif	// fn_006d3b10_tree_h
