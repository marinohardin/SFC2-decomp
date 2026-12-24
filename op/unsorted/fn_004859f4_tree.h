//	fn_004859f4_tree.h: the tree whose range erase is 0x004859f4.

#ifndef fn_004859f4_tree_h
#define fn_004859f4_tree_h 1

#include <map>
#include <utility>

#include "unsorted/tHexPoint.h"

// The increment of the tree of std::map<std::pair<int, int>, tHexPoint> (0x00485d0b).
typedef std::map<std::pair<int, int>, tHexPoint>::_Imp fn_00485d0b_tree;
template<> void fn_00485d0b_tree::iterator::_Inc();

// HYPOTHESIS: a reduced declaration of the tree's node: the three links.
struct fn_004859f4_node
{
	fn_004859f4_node* left;
	fn_004859f4_node* parent;
	fn_004859f4_node* right;
};

// HYPOTHESIS: the range erase of that tree; 0x00485cd3 erases a subtree and 0x00485a68 one node.
class fn_004859f4_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_004859f4_node* n) : m_node(n) {}
		iterator operator++(int)
			{iterator tmp = *this; ((fn_00485d0b_tree::iterator*)this)->_Inc(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_004859f4_node* m_node;
	};

	iterator fn_004859f4(iterator first, iterator last);
	iterator fn_00485a68(iterator where);
	void fn_00485cd3(fn_004859f4_node* n);
	// HYPOTHESIS: the tree's assignment (0x005f6a3f) and its copy of another tree (0x00558f02).
	fn_004859f4_tree& operator=(const fn_004859f4_tree& other);
	void fn_00558f02(const fn_004859f4_tree& other);
	iterator begin() { return iterator(m_head->left); }

	char m_00[4];
	fn_004859f4_node* m_head;
	fn_004859f4_node* m_nil;
	char m_0c[4];
	long m_size;
};

#endif
