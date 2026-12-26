//	fn_00558656_map.h: the map from tID to tShip whose operator[] is 0x00558656, and its tree.

#ifndef fn_00558656_map_h
#define fn_00558656_map_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: an iterator of a red-black tree (node: left +0, parent +4, right +8,
// colour +0x450, is-nil +0x451); the owning class is unknown.
// HYPOTHESIS: the same iterator and node as fn_00558569_Iterator, fn_00558569_Node in
// unsorted/fn_005584ee_Tree.h (its increment); to be merged once they share a header.
struct fn_0055895c_Node
{
	fn_0055895c_Node* left;
	fn_0055895c_Node* parent;
	fn_0055895c_Node* right;
	char pad[0x450 - 0x0c];
	char color;
	char isnil;
};

class fn_0055895c_Iterator
{
public:
	void fn_0055895c();

	fn_0055895c_Node* ptr;
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_005587e4 is its _Insert(_X, _Y, _V).
struct fn_0055873f_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		nDatabase::tID _Value;
		// HYPOTHESIS: the rest of the value, up to the colour and is-nil bytes.
		char _Rest[0x450 - 0x0c - sizeof(nDatabase::tID)];
		char _Color;
		char _Isnil;
	};
	class iterator : public fn_0055895c_Iterator
	{
	public:
		iterator() {}
		iterator(node *_P) { ptr = (fn_0055895c_Node *)_P; }
		iterator &operator--() { fn_0055895c(); return (*this); }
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
	// The left and the right rotation.
	void fn_00556fd0(node *_X);
	void fn_00558526(node *_X);
	iterator fn_005587e4(node *_X, node *_Y, const nDatabase::tID &_V);
	_Pairib fn_0055873f(const nDatabase::tID &_V);
};

// HYPOTHESIS: the owner of that tree, a map from tID to tShip.
class fn_00558656_map
{
public:
	tShip& fn_00558656(const nDatabase::tID& key);

	fn_0055873f_tree m_0x00;
};

#endif	// fn_00558656_map_h
