// Unit:      unsorted/fn_005C764A.cpp

// HYPOTHESIS: a tree container's teardown (head at +4, nil at +8, size at +0x10); neither the
// class nor the node's value type is known. Only the node's left link at +0 is read here.
struct fn_005c764f_Node
{
	fn_005c764f_Node* left;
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
