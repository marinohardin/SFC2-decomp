#pragma once

// HYPOTHESIS: an iterator of a red-black tree (node: left +0, parent +4, right +8, isnil +0x39);
// this advances it to the in-order successor.
struct fn_004253c2_iterator
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
		char fPad[0x2c];
		bool color;
		bool isnil;
	};
	void fn_004253c2();

	// MATCH-ONLY: helper the original inlined, it has no address
	static node* fn_Min(node* p)
	{
		while (!p->left->isnil)
			p = p->left;
		return p;
	}

	node* fNode;
};
