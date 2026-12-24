//	fn_0042c053_Tree.h: the tree whose subtree copy is 0x0042c053.
#ifndef fn_0042c053_Tree_h
#define fn_0042c053_Tree_h 1

#include "unsorted/fn_0042c4e6_Tree.h"

class fn_0042c053_Tree
{
public:
	fn_0042c053_Node* fn_0042c053(fn_0042c053_Node* x, fn_0042c053_Node* parent);
	void fn_0042c0d4(fn_0042c053_Node* x);

	char m00_pad[0x8];
	fn_0042c053_Node* m08_head;
};

#endif // fn_0042c053_Tree_h
