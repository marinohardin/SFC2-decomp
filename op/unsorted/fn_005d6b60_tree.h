//	fn_005d6b60_tree.h: shared by fn_005D6000.cpp and fn_006DE000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6b60_tree_h
#define fn_005d6b60_tree_h 1

#include "unsorted/tTree_005ea14b.h"

// HYPOTHESIS: a reduced declaration of a tree: a node's three links.
struct fn_005d6b60_node
{
	fn_005d6b60_node* left;
	fn_005d6b60_node* parent;
	fn_005d6b60_node* right;
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x005d6c06.
class fn_005d6b60_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005d6b60_node* n) : m_node(n) {}
		iterator operator++(int)
			{iterator tmp = *this; ((tTree_005ea14b::iterator*)this)->fn_005ea7c6(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005d6b60_node* m_node;
	};

	~fn_005d6b60_tree();
	iterator fn_005d6b60(iterator first, iterator last);
	iterator fn_005d6c06(iterator where);
	void fn_005d6e66(fn_005d6b60_node* n);
	// HYPOTHESIS: 0x00556fd0 and 0x00558526 are the tree's left and right rotations.
	void fn_00556fd0(fn_005d6b60_node* n);
	void fn_00558526(fn_005d6b60_node* n);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_005d6b60_node* m_head;
	fn_005d6b60_node* m_nil;
	char m_0c[4];
	long m_size;
};

#endif
