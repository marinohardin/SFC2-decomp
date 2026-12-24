//	fn_0052aad3_Iterator.h: shared by unsorted/fn_0052A000.cpp and unsorted/fn_005CA000.cpp.

#if !defined( fn_0052aad3_Iterator_h )
#define fn_0052aad3_Iterator_h 1

// HYPOTHESIS: owning class unknown; an in-order iterator over a red-black tree node.
struct fn_0052aad3_Node
{
	fn_0052aad3_Node*	left;
	fn_0052aad3_Node*	parent;
	fn_0052aad3_Node*	right;
	char	pad0c[0x21 - 0x0c];
	char	isnil;
};

class fn_0052aad3_Iterator
{
public:
	fn_0052aad3_Node*	ptr;
	void fn_0052aad3();
};

#endif
