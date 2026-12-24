//	fn_005c764f_Tree.h: the tree of 0x005c764f and its node.

#ifndef fn_005c764f_Tree_h
#define fn_005c764f_Tree_h 1

// HYPOTHESIS: a tree container's teardown (head at +4, nil at +8, size at +0x10); neither the
// class nor the node's value type is known. The node's links are at +0 and +8, its value at +0xc.
// HYPOTHESIS: 0x005c7214, called on the value before the node is freed, is the value's teardown.
class fn_005c764f_Value
{
public:
	void fn_005c7214();
};

namespace nSwitch { class tUniqueName; }
struct fn_005c6e0f_entry;

struct fn_005c764f_Node
{
	fn_005c764f_Node* left;
	fn_005c764f_Node* parent;
	fn_005c764f_Node* right;
	fn_005c764f_Value value;
};

class fn_005c764f_Tree
{
public:
	class iterator
	{
	public:
		iterator() {}
		iterator(fn_005c764f_Node* node) : ptr(node) {}
		void fn_005c7249();
		iterator operator++(int) { iterator tmp = *this; fn_005c7249(); return tmp; }
		bool operator==(const iterator& other) const { return ptr == other.ptr; }
		bool operator!=(const iterator& other) const { return !(*this == other); }
		fn_005c764f_Node* ptr;
	};

	iterator begin() { return iterator(head->left); }
	iterator end() { return iterator(head); }
	iterator fn_005c7687(iterator first, iterator last);
	iterator fn_005c76fb(iterator where);
	void fn_005c764f();
	void fn_00556fd0(fn_005c764f_Node* node);
	void fn_00558526(fn_005c764f_Node* node);
	void fn_005c7966(fn_005c764f_Node* node);
	// HYPOTHESIS: the map's operator[]: 0x005c6d63 passes a name and assigns to the result.
	fn_005c6e0f_entry& fn_005c7187(const nSwitch::tUniqueName& key);

	int field_00;
	fn_005c764f_Node* head;
	fn_005c764f_Node* nil;
	int field_0c;
	int size;
};

#endif
