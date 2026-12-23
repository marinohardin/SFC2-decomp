//	fn_0042c4e6_Tree.h: the tree 0x0042c4e6 inserts into, and its iterator.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0042c4e6_Tree_h
#define fn_0042c4e6_Tree_h 1

// HYPOTHESIS: the node's 0x1c-byte value; fn_0042b0f5 destroys it in place.
struct fn_0042c053_Value
{
	void fn_0042b0f5();

	char m00_data[0x1c];
};

struct fn_0042c053_Node
{
	fn_0042c053_Node* m00_left;
	fn_0042c053_Node* m04_parent;
	fn_0042c053_Node* m08_right;
	fn_0042c053_Value m0c_value;
	char m28_color;
	char m29_isnil;
};

// HYPOTHESIS: the iterator of the tree of fn_0042c053_Node, returned by value.
struct fn_0042c4e6_Iterator
{
	fn_0042c053_Node* m00_node;
};

// HYPOTHESIS: the tree of fn_0042c053_Node seen from its insert: head node at +0x04, nil node
// at +0x08, size at +0x10; its rotations folded with fn_0042c360_Tree's.
class fn_0042c4e6_Tree
{
public:
	fn_0042c4e6_Iterator fn_0042c4e6(fn_0042c053_Node* x, fn_0042c053_Node* y, const fn_0042c053_Value& v);
	void fn_00556fd0(fn_0042c053_Node* x);
	void fn_00558526(fn_0042c053_Node* x);

	char m00_pad[0x4];
	fn_0042c053_Node* m04_head;
	fn_0042c053_Node* m08_nil;
	char m0c_pad[0x4];
	unsigned int m10_size;
};

// HYPOTHESIS: the iterator of the tree of fn_0042c053_Node (colour at +0x28, is-nil at +0x29).
class fn_0042c69f_Iterator
{
public:
	void fn_0042c69f();

	fn_0042c053_Node* m00_node;
};

#endif // fn_0042c4e6_Tree_h
