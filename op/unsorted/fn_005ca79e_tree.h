//	fn_005ca79e_tree.h: the tree whose range erase is 0x005ca79e.
// Evidence:  its own functions, in unsorted/fn_005CA000.cpp (original class unknown)

#ifndef fn_005ca79e_tree_h
#define fn_005ca79e_tree_h 1

// HYPOTHESIS: a reduced declaration of a tree: a node's three links, its value (an unsigned key and
// a vector, as 0x005cad11 copies it) and its two flags.
struct fn_005ca79e_node
{
	fn_005ca79e_node* left;
	fn_005ca79e_node* parent;
	fn_005ca79e_node* right;
	unsigned long key;
	char m_10[0x10];
	char color;	// 0 red, 1 black
	char isnil;
};

// HYPOTHESIS: the range erase of the tree whose single-node erase is 0x005ca8ad.
class fn_005ca79e_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005ca79e_node* n) : m_node(n) {}
		void fn_0052aad3();
		void fn_0042dcfb();
		iterator operator++(int) { iterator tmp = *this; fn_0052aad3(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005ca79e_node* m_node;
	};

	iterator fn_005ca79e(iterator first, iterator last);
	iterator fn_005ca8ad(iterator where);
	void fn_005cab18(fn_005ca79e_node* n);
	iterator fn_005cab50(fn_005ca79e_node* x, fn_005ca79e_node* y, const unsigned long& v);
	// The left and the right rotation; the code is shared with other trees.
	void fn_00556fd0(fn_005ca79e_node* x);
	void fn_00558526(fn_005ca79e_node* x);
	iterator begin() { return iterator(m_head->left); }
	// The library map's default constructor; unsorted/tChatCtlrS_005C8EFD.cpp, which expands it, defines it.
	fn_005ca79e_tree();
	~fn_005ca79e_tree();

	char m_00[4];
	fn_005ca79e_node* m_head;
	fn_005ca79e_node* m_nil;
	char m_0c[4];
	long m_size;
};

#endif // fn_005ca79e_tree_h
