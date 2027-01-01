//	fn_005f3dfb_tree.h: the tree of database IDs whose insert is 0x005f3dfb.
// Evidence:  its own functions (original class unknown)

#ifndef fn_005f3dfb_tree_h
#define fn_005f3dfb_tree_h 1

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: a reduced declaration of a unique-key tree of database IDs: a node's links and
// key, and the tree's header, nil node and multi flag. It is the tree at +0x1a4 of
// tMetaClientShipPanel: 0x005f2ea0 empties it (0x005f3da6), fills it (0x005f3bf1) and looks an ID up
// (0x005f3dba) at that one address, and the panel's destructor ends it with 0x005f3c4f.
struct fn_005f3dfb_node
{
	fn_005f3dfb_node* left;
	fn_005f3dfb_node* parent;
	fn_005f3dfb_node* right;
	nDatabase::tID value;
	// HYPOTHESIS: the rest of the node's 0x14-byte value, then the colour and is-nil bytes.
	char m14[0x20 - 0x0c - sizeof(nDatabase::tID)];
	char color;
	char isnil;
};

struct fn_005f3dfb_iterator
{
	fn_005f3dfb_iterator() {}
	fn_005f3dfb_iterator(fn_005f3dfb_node* p) : node(p) {}
	// As the library's iterator writes them.
	bool operator==(const fn_005f3dfb_iterator& x) const { return (node == x.node); }
	bool operator!=(const fn_005f3dfb_iterator& x) const { return (!(*this == x)); }
	void fn_0042dcfb();
	void fn_0052aad3();
	fn_005f3dfb_iterator operator++(int) { fn_005f3dfb_iterator tmp = *this; fn_0052aad3(); return tmp; }
	fn_005f3dfb_node* node;
};

struct fn_005f3dfb_result
{
	fn_005f3dfb_result(const fn_005f3dfb_iterator& a, bool b) : first(a), second(b) {}
	fn_005f3dfb_iterator first;
	bool second;
};

class fn_005f3dfb_tree
{
public:
	typedef fn_005f3dfb_iterator iterator;

	// MATCH-ONLY: lets an owner hold the tree as a member; the destructor itself is 0x005f3c4f.
	~fn_005f3dfb_tree() { fn_005f3c4f(); }
	void fn_005f3c4f();
	iterator fn_005f3d32(iterator first, iterator last);	// the range erase
	void fn_005f3da6();
	iterator fn_005f3ea0(iterator where);	// the erase of one element
	void fn_005f410b(fn_005f3dfb_node* root);	// the erase of a subtree
	fn_005f3dfb_result fn_005f3dfb(const nDatabase::tID& value);
	// HYPOTHESIS: a map's operator[] over this tree.
	int& fn_005f3bf1(const nDatabase::tID& key);
	fn_005f3dfb_iterator fn_005f4143(fn_005f3dfb_node* x, fn_005f3dfb_node* y, const nDatabase::tID& value);
	fn_005f3dfb_iterator end() { return fn_005f3dfb_iterator(m_head); }
	// HYPOTHESIS: the find (0x005f3dba) and lower bound (0x005f428d) of a tree with the same key offset.
	fn_005f3dfb_iterator fn_005f3dba(const nDatabase::tID& key);
	fn_005f3dfb_node* fn_005f428d(const nDatabase::tID& key) const;
	// HYPOTHESIS: the same find, compiled for another tree with the same key offset.
	fn_005f3dfb_iterator fn_0055b3e1(const nDatabase::tID& key);
	void fn_00556fd0(fn_005f3dfb_node* x);
	void fn_00558526(fn_005f3dfb_node* x);
	char m_00[4];
	fn_005f3dfb_node* m_head;
	fn_005f3dfb_node* m_nil;
	bool m_multi;
	unsigned int m_size;
};

#endif
