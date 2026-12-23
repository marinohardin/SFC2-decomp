#include "unsorted/tEntity.h"

// HYPOTHESIS: a reduced declaration of unsorted/fn_005EA000.cpp's tree, for its iterator's
// increment (0x005ea7c6), which this tree shares.
class tTree_005ea14b {
public:
	class iterator {
	public:
		void fn_005ea7c6();
	};
};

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

	iterator fn_005d6b60(iterator first, iterator last);
	iterator fn_005d6c06(iterator where);
	void fn_005d6e66(fn_005d6b60_node* n);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_005d6b60_node* m_head;
	fn_005d6b60_node* m_nil;
	char m_0c[4];
	long m_size;
};

// FUNCTION: STARFLEETOP 0x005d6b60
fn_005d6b60_tree::iterator fn_005d6b60_tree::fn_005d6b60(iterator first, iterator last)
{
	if (m_size == 0 || first.m_node != m_head->left || last.m_node != m_head)
	{
		while (first != last)
			fn_005d6c06(first++);
		return first;
	}
	else
	{
		fn_005d6e66(m_head->parent);
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return begin();
	}
}

// FUNCTION: STARFLEETOP 0x005d6ef4
void tEntity::vfunction22(unsigned aIndex, void *aRecord)
{
}
