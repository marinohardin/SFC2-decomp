//	fn_00559047_Tree.h: the tree whose copy is 0x00558f64 (unsorted/fn_00558F02.cpp).

#ifndef fn_00559047_Tree_h
#define fn_00559047_Tree_h 1

// HYPOTHESIS: a second tree of the same shape with 0x7c-byte nodes (colour at +0x78, is-nil at
// +0x79), whose subtree copy is 0x00559047. Its value type is not known.
struct fn_00559047_Node
{
	fn_00559047_Node* m00_left;
	fn_00559047_Node* m04_parent;
	fn_00559047_Node* m08_right;
	char m0c_value[0x6c];
	char m78_color;
	char m79_isnil;
};

class fn_00559047_Tree
{
public:
	void fn_00558f64(const fn_00559047_Tree& other);
	fn_00559047_Node* fn_00559047(fn_00559047_Node* x, fn_00559047_Node* parent);
	// MATCH-ONLY: the library's inline _Min and _Max, inlined into the copy.
	static fn_00559047_Node* min_node(fn_00559047_Node* p) { while (!p->m00_left->m79_isnil) p = p->m00_left; return p; }
	static fn_00559047_Node* max_node(fn_00559047_Node* p) { while (!p->m08_right->m79_isnil) p = p->m08_right; return p; }
	// MATCH-ONLY: the library's inline accessor of the head node's parent.
	fn_00559047_Node*& root_node() const { return m04_head->m04_parent; }

	char m00_pad[0x4];
	fn_00559047_Node* m04_head;
	fn_00559047_Node* m08_nil;
	char m0c_multi;
	int m10_size;
};

#endif
