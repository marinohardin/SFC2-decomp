// HYPOTHESIS: an iterator of a red-black tree (node: left +0, parent +4, right +8,
// colour +0x450, is-nil +0x451); the owning class is unknown.
// HYPOTHESIS: the same iterator and node as fn_00558569_Iterator, fn_00558569_Node in
// unsorted/fn_00558000.cpp (its increment); to be merged once they share a header.
struct fn_0055895c_Node
{
	fn_0055895c_Node* left;
	fn_0055895c_Node* parent;
	fn_0055895c_Node* right;
	char pad[0x450 - 0x0c];
	char color;
	char isnil;
};

class fn_0055895c_Iterator
{
public:
	void fn_0055895c();

	fn_0055895c_Node* ptr;
};

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x0055895c
void fn_0055895c_Iterator::fn_0055895c()
{
	if (ptr->color == 0 && ptr->parent->parent == ptr)
		ptr = ptr->right;
	else if (!ptr->left->isnil)
	{
		fn_0055895c_Node* p = ptr->left;
		while (!p->right->isnil)
			p = p->right;
		ptr = p;
	}
	else
	{
		fn_0055895c_Node* p;
		while (ptr == (p = ptr->parent)->left)
			ptr = p;
		ptr = p;
	}
}
