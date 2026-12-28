//	fn_005f3c4f_tree.h: the tree whose range erase is 0x005f3d32.

#ifndef fn_005f3c4f_tree_h
#define fn_005f3c4f_tree_h 1

// HYPOTHESIS: a reduced declaration of a tree whose range erase is 0x005f3d32; its types are not
// known. 0x005f3c4f is its destructor, written as a member of the stand-in.
struct fn_005f3c4f_node
{
	fn_005f3c4f_node* left;
	fn_005f3c4f_node* parent;
	fn_005f3c4f_node* right;
};

class fn_005f3c4f_tree
{
public:
	class iterator
	{
	public:
		iterator(fn_005f3c4f_node* n) : m_node(n) {}
		void fn_0052aad3();
		iterator operator++(int) { iterator tmp = *this; fn_0052aad3(); return tmp; }
		bool operator!=(const iterator& other) const { return m_node != other.m_node; }
		fn_005f3c4f_node* m_node;
	};

	iterator fn_005f3d32(iterator first, iterator last);
	void fn_005f3c4f();
	void fn_005f3da6();
	// MATCH-ONLY: lets an owner hold the tree as a member; the destructor itself is 0x005f3c4f.
	~fn_005f3c4f_tree() { fn_005f3c4f(); }
	iterator fn_005f3ea0(iterator where);
	void fn_005f410b(fn_005f3c4f_node* root);

	char m_00[4];
	fn_005f3c4f_node* m_head;
	fn_005f3c4f_node* m_nil;
	char m_0c[4];
	long m_size;
};

#endif
