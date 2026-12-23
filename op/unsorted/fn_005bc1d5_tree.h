//	fn_005bc1d5_tree.h: a balanced tree of an ID and a value.
// Evidence:  shape (original name and file unknown)

#ifndef fn_005bc1d5_tree_h
#define fn_005bc1d5_tree_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: an id and hex position pair laid out like fn_005bc05c_record
// but with a compiler-generated destructor: the original inlines its
// destruction into 0x005bc091 while 0x005bc05c stays out of line.
struct fn_005bc091_value
{
	nDatabase::tID m00;
	tHexPoint m10;
};

// HYPOTHESIS: a database id followed by an id and hex position pair.
struct fn_005bc091_entry
{
	nDatabase::tID m00;
	fn_005bc091_value m10;

	~fn_005bc091_entry();
};

// HYPOTHESIS: another balanced tree laid out like fn_005bc161_tree, with
// its own iterator increment; this is its erase(first, last).
struct fn_005bc1d5_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		// HYPOTHESIS: 0x005bc645 destroys the value at +0x0c with 0x005bc091
		// and reads the colour at +0x48 and the nil flag at +0x49.
		fn_005bc091_entry _Value;
		char m40[0x8];
		char _Color;
		char _Isnil;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's increment.
		iterator &FUN_005bd22b();
		iterator operator++(int) { iterator _Tmp = *this; FUN_005bd22b(); return (_Tmp); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		bool operator!=(const iterator &_X) const { return (!(*this == _X)); }
		node *_Ptr;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	char m0c[0x4];
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator end() { return (iterator(_Head)); }
	unsigned int size() const { return (_Size); }
	node *&_Root() { return (_Head->_Parent); }
	node *&_Lmost() { return (_Head->_Left); }
	node *&_Rmost() { return (_Head->_Right); }
	static node *_Max(node *_P) { while (!_P->_Right->_Isnil) _P = _P->_Right; return (_P); }
	static node *_Min(node *_P) { while (!_P->_Left->_Isnil) _P = _P->_Left; return (_P); }
	// HYPOTHESIS: _Lrotate(node); the code is shared with other trees.
	void FUN_00556fd0(node *_X);
	// HYPOTHESIS: _Rrotate(node); the code is shared with other trees.
	void FUN_00558526(node *_X);
	// HYPOTHESIS: erase(iterator).
	iterator FUN_005bc645(iterator _P);
	// HYPOTHESIS: _Erase(node).
	void FUN_005bc8b0(node *_X);
	iterator FUN_005bc1d5(iterator _F, iterator _L);
	// The tree's destructor.
	void FUN_005bbe0a();
	// HYPOTHESIS: _Buynode(parent, colour); this tree's copy also clears the
	// nil flag.
	node *_Buynode(node *_Parg, char _Carg)
		{node *_S = (node *)operator new(sizeof (node));
		_S->_Parent = _Parg;
		_S->_Color = _Carg;
		_S->_Isnil = 0;
		return (_S); }
	// HYPOTHESIS: _Init(), with a nil node per tree.
	void FUN_005bc8e8();
};

#endif	// fn_005bc1d5_tree_h
