//	fn_0042511e_tree.h: the tree 0x0042511e sets up.
// Evidence:  its own function (original name and file unknown)

#ifndef fn_0042511e_tree_h
#define fn_0042511e_tree_h 1

// HYPOTHESIS: a tree like fn_00425066_tree whose node holds two plain words at +0xc.
struct fn_0042511e_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
		int mKey;
		int mValue;
		bool color;
		bool isnil;
	};
	void fn_0042511e();

	char fPad[4];
	node* fHead;
	node* fNil;
	bool fMulti;
	unsigned int fSize;
};

#endif // fn_0042511e_tree_h
