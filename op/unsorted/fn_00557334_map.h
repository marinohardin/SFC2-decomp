//	fn_00557334_map.h: the map from tID to tAuctionItem whose operator[] is 0x00557334.

#ifndef fn_00557334_map_h
#define fn_00557334_map_h 1

#include "Common/Database/DatabaseID.h"

class tAuctionItem;

// HYPOTHESIS: the tree insert(_V) of fn_0055873f_tree (unsorted/fn_005580F9.cpp), for another
// instance: here the key sits at +0x10 of the node, after four bytes of unknown use.
// dc_MoveToPrevious is the iterator's decrement and dc_InsertNode the _Insert(_X, _Y, _V).
// HYPOTHESIS: the node of that tree: the colour and the nil flag sit at +0xc8 and +0xc9.
struct fn_0055763a_Node
{
	fn_0055763a_Node* left;
	fn_0055763a_Node* parent;
	fn_0055763a_Node* right;
	char pad0c[0xc8 - 0x0c];
	char color;
	char isnil;
};

class fn_0055763a_Iterator
{
public:
	void dc_MoveToPrevious();

	fn_0055763a_Node* ptr;
};

struct fn_0055741d_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		char _Pad[4];
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0xc8 - 0x10 - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
		char _Tail[0xd0 - 0xca];
	};
	class iterator : public fn_0055763a_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { ptr = (fn_0055763a_Node*)_P; }
		iterator &operator--() { dc_MoveToPrevious(); return (*this); }
		bool operator==(const iterator &_X) const { return (ptr == _X.ptr); }
		node *_Node() const { return ((node *)ptr); }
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
	// HYPOTHESIS: the tree's _Ubound.
	node* fn_005f42c2(const nDatabase::tID& key) const;
	// The left and the right rotation.
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator dc_InsertNode(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib dc_InsertUniqueKey(const nDatabase::tID &_V);
};

// HYPOTHESIS: the owner of that tree, a map from tID to tAuctionItem.
class fn_00557334_map
{
public:
	tAuctionItem& dc_GetOrInsertAuctionItem(const nDatabase::tID& key);
	// HYPOTHESIS: the map's clear(), from its one known caller, 0x005570b5.
	void dc_ClearAuctionItems();
	// HYPOTHESIS: the map's erase of a key, from its one known caller, 0x005f3afb, which drops the
	// count the library's returns.
	unsigned int fn_005f3ce1(const nDatabase::tID& key);

	fn_0055741d_tree m_0x00;
};

#endif	// fn_00557334_map_h
