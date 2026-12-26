//	fn_00672780_tree.h: the tree whose bounds by an unsigned long key are 0x00672780 and 0x006727b0.
// Evidence:  its own functions (original class unknown)

#ifndef fn_00672780_tree_h
#define fn_00672780_tree_h 1

// HYPOTHESIS: a tree's lower bound by an unsigned long key; the class is not known.
struct fn_00672780_node
{
	fn_00672780_node* m00;
	fn_00672780_node* m04;
	fn_00672780_node* m08;
	unsigned long m0c;
};

struct fn_00672780_tree
{
	char m00[4];
	fn_00672780_node* m04;
	fn_00672780_node* m08;
	fn_00672780_node* fn_00672780(const unsigned long& key);
	// HYPOTHESIS: the upper bound (tReconnector, 0x006719e0, erases from the one to the other).
	fn_00672780_node* fn_006727b0(const unsigned long& key);
};

// The _Min of the same tree, defined in unsorted/fn_00672000.cpp.
char **fn_00672510(char **node);

#endif // fn_00672780_tree_h
