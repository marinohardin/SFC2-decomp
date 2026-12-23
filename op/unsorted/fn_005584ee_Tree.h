//	fn_005584ee_Tree.h: the tree 0x005584ee erases a subtree of, and the iterator 0x00558569 increments.
// Evidence:  its own functions (original class unknown)

#ifndef fn_005584ee_Tree_h
#define fn_005584ee_Tree_h 1

// HYPOTHESIS: owning class unknown; a tree container, field_08 is the sentinel node
struct fn_005584ee_Node;
class fn_005584ee_Tree
{
public:
	int field_00;
	int field_04;
	fn_005584ee_Node* field_08;
	void fn_005584ee(fn_005584ee_Node* node);
};

// HYPOTHESIS: owning class unknown; an in-order iterator over a red-black tree node
struct fn_00558569_Node
{
	fn_00558569_Node* left;
	fn_00558569_Node* parent;
	fn_00558569_Node* right;
	char pad[0x451 - 0x0c];
	char isnil;
};

class fn_00558569_Iterator
{
public:
	fn_00558569_Node* ptr;
	void fn_00558569();
};

#endif // fn_005584ee_Tree_h
