// Unit:      unsorted/fn_00558F02.cpp
// Functions: 0x00558f02 to 0x00558fc6, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: a red-black tree of the library's map/set: 0x30-byte nodes with a 0x18-byte,
// 8-byte-aligned value at +0x10, a colour byte at +0x28 and an is-nil byte at +0x29; the head
// node sits at +0x08. The value's members are not known.
struct fn_00558fc6_Value
{
	double m00_data[3];
};

struct fn_00558fc6_Node
{
	fn_00558fc6_Node* m00_left;
	fn_00558fc6_Node* m04_parent;
	fn_00558fc6_Node* m08_right;
	fn_00558fc6_Value m10_value;
	char m28_color;
	char m29_isnil;
};

// HYPOTHESIS: constructs a node value in place from another; the symbol table's name for 0x005590cb
// is a constructor of nDatabase::tID, which does not fit this two-argument call.
void fn_005590cb(void* dest, const void* src);

class fn_00558fc6_Tree
{
public:
	fn_00558fc6_Node* fn_00558fc6(fn_00558fc6_Node* x, fn_00558fc6_Node* parent);

	char m00_pad[0x8];
	fn_00558fc6_Node* m08_head;
	// The fields the copy below reads; +0x08 above is the tree's nil node.
	char m0c_multi;
	int m10_size;

	void fn_00558f02(const fn_00558fc6_Tree& other);
	fn_00558fc6_Node*& head() const { return *(fn_00558fc6_Node**)(m00_pad + 4); }
	// MATCH-ONLY: the library's inline accessor of the head node's parent.
	fn_00558fc6_Node*& root_node() const { return head()->m04_parent; }
	// MATCH-ONLY: the library's inline _Min and _Max, inlined into the copy.
	static fn_00558fc6_Node* min_node(fn_00558fc6_Node* p) { while (!p->m00_left->m29_isnil) p = p->m00_left; return p; }
	static fn_00558fc6_Node* max_node(fn_00558fc6_Node* p) { while (!p->m08_right->m29_isnil) p = p->m08_right; return p; }
};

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

// HYPOTHESIS: the library's tree copy of another tree's nodes, as 0x0053aab4.
// FUNCTION: STARFLEETOP 0x00558f02
void fn_00558fc6_Tree::fn_00558f02(const fn_00558fc6_Tree& other)
{
	root_node() = fn_00558fc6(other.root_node(), head());
	m10_size = other.m10_size;
	if (root_node() != m08_head)
	{
		head()->m00_left = min_node(root_node());
		head()->m08_right = max_node(root_node());
	}
	else
	{
		head()->m00_left = head(), head()->m08_right = head();
	}
}

// HYPOTHESIS: the same copy for the second tree.
// FUNCTION: STARFLEETOP 0x00558f64
void fn_00559047_Tree::fn_00558f64(const fn_00559047_Tree& other)
{
	root_node() = fn_00559047(other.root_node(), m04_head);
	m10_size = other.m10_size;
	if (root_node() != m08_nil)
	{
		m04_head->m00_left = min_node(root_node());
		m04_head->m08_right = max_node(root_node());
	}
	else
	{
		m04_head->m00_left = m04_head, m04_head->m08_right = m04_head;
	}
}

// FUNCTION: STARFLEETOP 0x00558fc6
fn_00558fc6_Node* fn_00558fc6_Tree::fn_00558fc6(fn_00558fc6_Node* x, fn_00558fc6_Node* parent)
{
	fn_00558fc6_Node* root = m08_head;
	if (!x->m29_isnil)
	{
		char color = x->m28_color;
		fn_00558fc6_Node* y = (fn_00558fc6_Node*)operator new(sizeof(fn_00558fc6_Node));
		y->m04_parent = parent;
		y->m29_isnil = 0;
		y->m28_color = color;
		fn_005590cb(&y->m10_value, &x->m10_value);
		y->m00_left = m08_head;
		y->m08_right = m08_head;
		if (root == m08_head)
			root = y;
		y->m00_left = fn_00558fc6(x->m00_left, y);
		y->m08_right = fn_00558fc6(x->m08_right, y);
	}
	return root;
}
