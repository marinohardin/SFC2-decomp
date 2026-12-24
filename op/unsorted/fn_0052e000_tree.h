//	fn_0052e000_tree.h: the tree whose insert step is 0x0052e000, with its node and iterator.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0052e000_tree_h
#define fn_0052e000_tree_h 1

// HYPOTHESIS: an 8-byte value with an unsigned key first, as the tree's insert step uses it.
struct fn_0052e000_value
{
	unsigned int key;
	int m_04;
};

// HYPOTHESIS: owning class unknown; an in-order iterator over a red-black tree node whose flag
// is at +0x15.
struct fn_0052e144_Node
{
	fn_0052e144_Node* left;
	fn_0052e144_Node* parent;
	fn_0052e144_Node* right;
	fn_0052e000_value value;
	char color;	// 0 red, 1 black
	char isnil;
};

class fn_0052e144_Iterator
{
public:
	fn_0052e144_Iterator(fn_0052e144_Node* p) : ptr(p) {}
	fn_0052e144_Node* ptr;
	void fn_0052e144();
};

// HYPOTHESIS: the tree of those nodes; its class is unknown.
class fn_0052e000_tree
{
public:
	fn_0052e144_Iterator fn_0052e000(fn_0052e144_Node* x, fn_0052e144_Node* y, const fn_0052e000_value& v);
	// The left and the right rotation; the code is shared with other trees.
	void fn_00556fd0(fn_0052e144_Node* x);
	void fn_00558526(fn_0052e144_Node* x);

	char	m_00[4];
	fn_0052e144_Node*	m_head;
	fn_0052e144_Node*	m_nil;
	char	m_0c[4];
	int	m_size;
};

#endif // fn_0052e000_tree_h
