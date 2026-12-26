//	fn_0055e064_tree.h: the tree 0x0055e064 erases a subtree of.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0055e064_tree_h
#define fn_0055e064_tree_h 1

// HYPOTHESIS: the tree whose range erase is 0x0055dca2; the node's value sits at +0xc.
struct fn_0055e064_node
{
	fn_0055e064_node*	left;
	fn_0055e064_node*	parent;
	fn_0055e064_node*	right;
};

struct fn_0055e064_tree
{
	void fn_0055e064( fn_0055e064_node* node );

	char pad00[0x8];
	fn_0055e064_node* m_nil;	// not nil, which Tiger/tbasic.h defines as a macro
};

#endif // fn_0055e064_tree_h
