//	fn_0042c360_Tree.h: the tree 0x0042c360 inserts into, and the iterator of its node layout.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0042c360_Tree_h
#define fn_0042c360_Tree_h 1

// HYPOTHESIS: the 0x0c-byte value (key first) of another library map/set.
struct fn_0042c360_Value
{
	char m00_data[0xc];
};

// HYPOTHESIS: its 0x1c-byte red-black tree node: colour byte at +0x18 (red 0, black 1) and an
// is-nil byte at +0x19.
struct fn_0042c360_Node
{
	fn_0042c360_Node* m00_left;
	fn_0042c360_Node* m04_parent;
	fn_0042c360_Node* m08_right;
	fn_0042c360_Value m0c_value;
	char m18_color;
	char m19_isnil;
};

// HYPOTHESIS: the tree's iterator, returned by value.
struct fn_0042c360_Iterator
{
	fn_0042c360_Node* m00_node;
};

// HYPOTHESIS: the tree: head node at +0x04, nil node at +0x08, size at +0x10.
class fn_0042c360_Tree
{
public:
	fn_0042c360_Iterator fn_0042c360(fn_0042c360_Node* x, fn_0042c360_Node* y, const fn_0042c360_Value& v);
	void fn_00556fd0(fn_0042c360_Node* x);
	void fn_00558526(fn_0042c360_Node* x);

	char m00_pad[0x4];
	fn_0042c360_Node* m04_head;
	fn_0042c360_Node* m08_nil;
	char m0c_pad[0x4];
	unsigned int m10_size;
};

// HYPOTHESIS: the iterator of a library map/set whose 0x1c-byte node has the layout of
// fn_0042c360_Node (colour at +0x18, is-nil at +0x19); which tree it belongs to is not known.
class fn_0042c632_Iterator
{
public:
	void fn_0042c632();
	void fn_0042c66d();

	fn_0042c360_Node* m00_node;
};

#endif // fn_0042c360_Tree_h
