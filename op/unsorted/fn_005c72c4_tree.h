//	fn_005c72c4_tree.h: the tree of the clock relay's map. Its functions are in
//	unsorted/fn_005C7000.cpp.

#if !defined( fn_005c72c4_tree_h )
#define fn_005c72c4_tree_h

#include "unsorted/nSwitch__tUniqueName.h"

// HYPOTHESIS: the tree's value, whose key is a unique name: 0x00715c00, the order of its keys, is the
// operator< of that class. Its other members are not recovered.
struct fn_00715c00_key
{
	bool fn_00715c00(const fn_00715c00_key &_X) const
	{
		return (*(const nSwitch::tUniqueName *)this < *(const nSwitch::tUniqueName *)&_X);
	}
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_005c73b9 is its _Insert(_X, _Y, _V).
struct fn_005c7369_node;

struct fn_005c72c4_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		fn_00715c00_key _Value;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void fn_005c7503();
		iterator &operator--() { fn_005c7503(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		node *_Ptr;
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator fn_005c73b9(node *_X, node *_Y, const fn_00715c00_key &_V);
	_Pairib fn_005c72c4(const fn_00715c00_key &_V);
	// HYPOTHESIS: _Init(), with a nil node per tree.
	void fn_005c7369();
	// HYPOTHESIS: 0x00556fd0 and 0x00558526 are the tree's left and right rotations.
	void fn_00556fd0(fn_005c7369_node *_X);
	void fn_00558526(fn_005c7369_node *_X);
};

#endif
