//	fn_0055c249_tree.h: the tree 0x0055c249 inserts into.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0055c249_tree_h
#define fn_0055c249_tree_h 1

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_0055c438 is its _Insert(_X, _Y, _V).
struct fn_0055c249_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0x228 - 0x0c - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void fn_0055c5eb();
		iterator &operator--() { fn_0055c5eb(); return (*this); }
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
	// The left and the right rotation.
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator fn_0055c438(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055c249(const nDatabase::tID &_V);
};

#endif // fn_0055c249_tree_h
