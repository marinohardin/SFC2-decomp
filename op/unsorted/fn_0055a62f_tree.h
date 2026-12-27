//	fn_0055a62f_tree.h: the tree of the (tID, tStoresState::tItemRates) map.
// Evidence:  its own functions (original class unknown); claimed in unsorted/fn_0055A000.cpp

#ifndef fn_0055a62f_tree_h
#define fn_0055a62f_tree_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: a tree iterator and its node (value up to +0x78, colour +0x78, is-nil +0x79); the
// owning tree is unknown.
struct fn_0055a821_Node
{
	fn_0055a821_Node* _Left;
	fn_0055a821_Node* _Parent;
	fn_0055a821_Node* _Right;
	char pad[0x78 - 0x0c];
	char _Color;
	char _Isnil;
	// HYPOTHESIS: the padding of an 8-byte-aligned value; the node is 0x80 bytes.
	char m7a[0x80 - 0x7a];
};

class fn_0055a821_Iterator
{
public:
	void fn_0055a821();

	fn_0055a821_Node* _Ptr;
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_0055C000.cpp's fn_0055c1a4_tree, for another
// instance, with its key at +0x10 of the node; fn_0055a6d4 is its _Insert(_X, _Y, _V).
struct fn_0055a62f_tree
{
	typedef fn_0055a821_Node node;
	class iterator : public fn_0055a821_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { _Ptr = _P; }
		iterator &operator--() { fn_0055a821(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	static const nDatabase::tID &_Key(node *_P) { return *reinterpret_cast<const nDatabase::tID *>(_P->pad + 4); }

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator fn_0055a6d4(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055a62f(const nDatabase::tID &_V);
	tStoresState::tItemRates &fn_0055a54c(const nDatabase::tID &_Kv);
	// HYPOTHESIS: the tree's clear.
	void fn_0055a5c9();
};

#endif	// fn_0055a62f_tree_h
