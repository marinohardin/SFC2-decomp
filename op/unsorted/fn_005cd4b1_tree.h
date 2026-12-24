//	fn_005cd4b1_tree.h: the tree whose range erase is 0x005cd4b1.

#ifndef fn_005cd4b1_tree_h
#define fn_005cd4b1_tree_h 1

// HYPOTHESIS: a reduced declaration of a tree: a node's three links.
struct fn_005cd4b1_node
{
	fn_005cd4b1_node* left;
	fn_005cd4b1_node* parent;
	fn_005cd4b1_node* right;
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x005cd8af.
class fn_005cd4b1_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005cd4b1_node* n) : m_node(n) {}
		void fn_0052aad3();
		iterator operator++(int) { iterator tmp = *this; fn_0052aad3(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005cd4b1_node* m_node;
	};

	iterator fn_005cd4b1(iterator first, iterator last);
	iterator fn_005cd8af(iterator where);
	void fn_005cdb1a(fn_005cd4b1_node* n);
	void fn_005ccf19();	// HYPOTHESIS: the destructor; it frees the head and nil nodes
	iterator begin() { return iterator(m_head->left); }
	iterator end() { return iterator(m_head); }

	char m_00[4];
	fn_005cd4b1_node* m_head;
	fn_005cd4b1_node* m_nil;
	char m_0c[4];
	long m_size;
};

#endif	// fn_005cd4b1_tree_h
