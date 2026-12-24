//	fn_005bc5a0_tree.h: a tree of database ids, shared by its insert and _Insert.

#ifndef fn_005bc5a0_tree_h
#define fn_005bc5a0_tree_h 1

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: a balanced tree of database ids laid out like
// fn_005bc3de_tree, its value at +0x0c of a node and ordered by
// tID::operator<.
struct fn_005bc5a0_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the node's 0x3c-byte value, then the colour and nil bytes.
		char m10[0x48 - 0x0c - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void FUN_005bd1f0();
		iterator &operator--() { FUN_005bd1f0(); return (*this); }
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
	// HYPOTHESIS: _Insert(_X, _Y, _V).
	iterator FUN_005bd0a6(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib FUN_005bc5a0(const nDatabase::tID &_V);
};

#endif
