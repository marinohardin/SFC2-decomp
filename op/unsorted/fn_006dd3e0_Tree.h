//	fn_006dd3e0_Tree.h: the tree whose subtree erase unsorted/fn_006DD000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dd3e0_Tree_h
#define fn_006dd3e0_Tree_h 1

// HYPOTHESIS: a std::map tree's _Erase(node) whose value needs no destruction. Its class is not
// known.
struct fn_006dd3e0_Node
{
	fn_006dd3e0_Node* left;
	fn_006dd3e0_Node* parent;
	fn_006dd3e0_Node* right;
};

class fn_006dd3e0_Tree
{
public:
	int field_0;
	int field_4;
	fn_006dd3e0_Node* field_8;
	void fn_006dd3e0(fn_006dd3e0_Node* node);
	fn_006dd3e0_Node* Nil() { return field_8; }
};

#endif	// fn_006dd3e0_Tree_h
