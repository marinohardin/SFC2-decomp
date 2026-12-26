//	fn_005d0e0c_tree.h: the tree of tVerification's map: its range erase and its destructor.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d0e0c_tree_h
#define fn_005d0e0c_tree_h 1

#include "unsorted/fn_005fb14e_tree.h"

// HYPOTHESIS: a reduced declaration of a tree: a node's three links.
struct fn_005d0e0c_node
{
	fn_005d0e0c_node* left;
	fn_005d0e0c_node* parent;
	fn_005d0e0c_node* right;
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x0055dd78.
class fn_005d0e0c_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005d0e0c_node* n) : m_node(n) {}
		void fn_0052aad3();
		iterator operator++(int) { iterator tmp = *this; fn_0052aad3(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005d0e0c_node* m_node;
	};

	iterator fn_005d0e0c(iterator first, iterator last);
	iterator fn_0055dd78(iterator where);
	void fn_005d0f7f(fn_005d0e0c_node* n);
	// HYPOTHESIS: 0x005d115f calls it on the map before it reads the entries: the tree's clear.
	void fn_005d0e80();
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_005d0e0c_node* m_head;
	fn_005d0e0c_node* m_nil;
	char m_0c[4];
	long m_size;
};

// That tree's destructor, which ~tVerification (0x005d098d) calls on its map.
// MATCH-ONLY: the range erase is called by the name of its stand-in class above.
// FUNCTION: STARFLEETOP 0x005d0dd4
template<> inline fn_0055dd78_tree::~_Tree()
{
	fn_005d0e0c_tree* tree = (fn_005d0e0c_tree*)this;
	tree->fn_005d0e0c(tree->begin(), fn_005d0e0c_tree::iterator(tree->m_head));
	::operator delete(tree->m_head);
	tree->m_head = 0, tree->m_size = 0;
	::operator delete(tree->m_nil);
	tree->m_nil = 0;
}

#endif // fn_005d0e0c_tree_h
