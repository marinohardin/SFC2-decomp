//	fn_00599c87_tree.h
//
//	The balanced tree tCharacterCtlrS holds behind its lock at +0x304. Its functions are in
//	unsorted/fn_00599000.cpp.
//
#if !defined( fn_00599c87_tree_h )
#define fn_00599c87_tree_h

#include <string>
#include <utility>

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"

// HYPOTHESIS: the object behind the value's smart pointer; its constructor is 0x0059918c, its
// destructor 0x005991db and 0x00599224 assigns it. The class and member names are not recovered.
class fn_0059918c_entry
{
public:
	fn_0059918c_entry();
	fn_0059918c_entry( const fn_0059918c_entry& other );
	// HYPOTHESIS: the assignment; 0x00715500 is nSwitch::tUniqueName's.
	fn_0059918c_entry& fn_00599224( const fn_0059918c_entry& other );
	// MATCH-ONLY: ~tCharacterCtlrS (0x00598d0d) passes the leading dword as the value behind
	// the smart pointer.
	operator int32() const { return m00; }

	int32 m00;
	std::string m04;
	nSwitch::tUniqueName m14;
	std::string m44;
	bool m54;
};

// HYPOTHESIS: the tree's value; 0x00599d4b destroys it at node +0x0c with 0x00599aa1.
struct fn_00599aa1_entry
{
	// HYPOTHESIS: the character controller's destructor (0x00598d0d) copies the smart pointer
	// and calls 0x00717d90 on its object with the dword behind it.
	tSmartPtr<nSwitch::tAddress> m00;
	fn_0059918c_entry m04;
};

// HYPOTHESIS: a balanced tree laid out like fn_005bc161_tree (unsorted/fn_005BC000.cpp): a head
// node at +0x04, the nil node at +0x08 and the size at +0x10; this is its erase(first, last).
struct fn_00599c87_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		// HYPOTHESIS: the value, then the colour at +0x68 and the nil flag at +0x69.
		fn_00599aa1_entry _Value;
		char _Color;
		char _Isnil;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's increment.
		void fn_00599b2b();
		iterator operator++(int) { iterator _Tmp = *this; fn_00599b2b(); return (_Tmp); }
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
	void fn_00556fd0(node *_X);
	// HYPOTHESIS: _Rrotate(node); the code is shared with other trees.
	void fn_00558526(node *_X);
	// HYPOTHESIS: the insert step (link and rebalance).
	iterator fn_00599fee(node *_X, node *_Y, const unsigned long &_V);
	// HYPOTHESIS: insert(value), declared by the unsigned key the value starts with.
	std::pair<iterator, bool> fn_00599bec(const unsigned long &_V);
	// HYPOTHESIS: erase(iterator).
	iterator fn_00599d4b(iterator _P);
	// HYPOTHESIS: _Erase(node).
	void fn_00599fb6(node *_X);
	iterator fn_00599c87(iterator _F, iterator _L);
	// HYPOTHESIS: the map's index operator: the value of a key, entered when it is missing.
	fn_0059918c_entry &fn_00599a04(const tSmartPtr<nSwitch::tAddress> &_K);
	// HYPOTHESIS: _Buynode(parent, colour).
	node *_Buynode(node *_Parg, char _Carg)
		{node *_S = (node *)operator new(sizeof (node));
		_S->_Parent = _Parg;
		_S->_Color = _Carg;
		_S->_Isnil = 0;
		return (_S); }
	// HYPOTHESIS: _Init(), with a nil node per tree.
	void fn_00599cfb();
	// HYPOTHESIS: clear().
	void fn_00599add();
};

#endif
