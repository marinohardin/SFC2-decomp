#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0059a45c _$E3
fn_004bd431_Object g_0059a45c_object;

// HYPOTHESIS: a tree container's teardown (head at +4, nil at +8, size at +0x10); neither the
// class nor the node's value type is known. Only the node's left link at +0 is read here.
struct fn_0059a46d_Node
{
	fn_0059a46d_Node* left;
};

class fn_0059a46d_Tree
{
public:
	class iterator
	{
	public:
		iterator() {}
		iterator(fn_0059a46d_Node* node) : ptr(node) {}
		fn_0059a46d_Node* ptr;
	};

	iterator begin() { return iterator(head->left); }
	iterator end() { return iterator(head); }
	iterator fn_00599c87(iterator first, iterator last);
	void fn_0059a46d();

	int field_00;
	fn_0059a46d_Node* head;
	fn_0059a46d_Node* nil;
	int field_0c;
	int size;
};

// FUNCTION: STARFLEETOP 0x0059a46d
void fn_0059a46d_Tree::fn_0059a46d()
{
	fn_00599c87(begin(), end());
	::operator delete(head);
	head = 0, size = 0;
	::operator delete(nil);
	nil = 0;
}
