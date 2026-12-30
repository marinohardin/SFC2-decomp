//	fn_00557011_Iterator.h: the tree iterator whose increment is 0x00557011.

#ifndef fn_00557011_Iterator_h
#define fn_00557011_Iterator_h 1

// HYPOTHESIS: a tree iterator's increment (_Inc), of the tree of unsorted/fn_00556ae8_tree.h; the
// nil flag of its node sits at +0xc9. The body returns nothing, unlike that header's declaration,
// so it is written on a class of its own.
struct fn_00557011_Node
{
	fn_00557011_Node* left;
	fn_00557011_Node* parent;
	fn_00557011_Node* right;
	char pad0c[0xc9 - 0x0c];
	char isnil;
};

class fn_00557011_Iterator
{
public:
	void dc_MoveToNext();

	fn_00557011_Node* ptr;
};

#endif	// fn_00557011_Iterator_h
