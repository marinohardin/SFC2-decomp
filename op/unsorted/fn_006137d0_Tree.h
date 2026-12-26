//	fn_006137d0_Tree.h: the tree whose _Erase is STARFLEETOP 0x006137d0.

#ifndef fn_006137d0_Tree_h
#define fn_006137d0_Tree_h

// HYPOTHESIS: a std::map tree's Erase(node), as at 0x006786d0: left at +0, right at +8, and the
// nil node at +8 of the tree.
struct fn_006137d0_Node
{
	fn_006137d0_Node* left;
	fn_006137d0_Node* parent;
	fn_006137d0_Node* right;
};

class fn_006137d0_Tree
{
public:
	int field_0;
	int field_4;
	fn_006137d0_Node* field_8;
	void fn_006137d0(fn_006137d0_Node* node);
	fn_006137d0_Node* Nil() { return field_8; }
};

#endif // fn_006137d0_Tree_h
