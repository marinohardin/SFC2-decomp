//	fn_005e8f9a_tree.h: the tree that unsorted/fn_005E8000.cpp clears at 0x005e8f9a.

#ifndef fn_005e8f9a_tree_h
#define fn_005e8f9a_tree_h 1

// HYPOTHESIS: the clear() of a tree container: head node at +4, node count at +0x10, and a
// second block at +8; its class is not known.
// HYPOTHESIS: an iterator passed by value (one pointer).
struct fn_005e8f9a_iter
{
	void* node;
};

class fn_005e8f9a_tree
{
public:
	void fn_005e9425( void* result, fn_005e8f9a_iter first, void* last );
	void fn_005e8f9a();
	void* field_0;
	void** field_4;
	void* field_8;
	int field_c;
	int field_10;
};

#endif
