// Unit:      unsorted/fn_005C764A.cpp

// HYPOTHESIS: a tree container's teardown (head at +4, nil at +8, size at +0x10); neither the
// class nor the node's value type is known. The node's links are at +0 and +8, its value at +0xc.
// HYPOTHESIS: 0x005c7214, called on the value before the node is freed, is the value's teardown.
class fn_005c764f_Value
{
public:
	void fn_005c7214();
};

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
		fn_005c764f_Node* ptr;
	};

	iterator begin() { return iterator(head->left); }
	iterator end() { return iterator(head); }
	iterator fn_005c7687(iterator first, iterator last);
	void fn_005c764f();
	void fn_005c7966(fn_005c764f_Node* node);

	int field_00;
	fn_005c764f_Node* head;
	fn_005c764f_Node* nil;
	int field_0c;
	int size;
};

// FUNCTION: STARFLEETOP 0x005c764f
void fn_005c764f_Tree::fn_005c764f()
{
	fn_005c7687(begin(), end());
	::operator delete(head);
	head = 0, size = 0;
	::operator delete(nil);
	nil = 0;
}

// FUNCTION: STARFLEETOP 0x005c7966
void fn_005c764f_Tree::fn_005c7966(fn_005c764f_Node* node)
{
	for (fn_005c764f_Node* next = node; next != nil; node = next)
	{
		fn_005c7966(next->right);
		next = next->left;
		node->value.fn_005c7214();
		::operator delete(node);
	}
}
