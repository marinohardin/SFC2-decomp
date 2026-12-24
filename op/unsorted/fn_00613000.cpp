// Unit:      unsorted/fn_00613000.cpp
// Functions: 0x00613240 to 0x00613f80, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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

// FUNCTION: STARFLEETOP 0x006137d0
void fn_006137d0_Tree::fn_006137d0(fn_006137d0_Node* node)
{
	for (fn_006137d0_Node* y = node; y != Nil(); node = y) {
		fn_006137d0(y->right);
		y = y->left;
		operator delete(node);
	}
}
