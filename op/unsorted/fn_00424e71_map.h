//	fn_00424e71_map.h: the tree 0x00424e71 frees.
// Evidence:  its own functions and tMainStage's member at +0x4a0 (original class unknown)

#ifndef fn_00424e71_map_h
#define fn_00424e71_map_h 1

#include "unsorted/fn_004253c2_iterator.h"

// HYPOTHESIS: a map from string to int in the 0x14-byte tree layout (head at +4, nil node of
// its own at +8, multi flag at +0xc, size at +0x10); this is the body that frees it.
struct fn_00424e71_map
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
	};
	class iterator
	{
	public:
		iterator(node* n) : fNode(n) {}
		bool operator!=(const iterator& o) const { return fNode != o.fNode; }
		// MATCH-ONLY: the increment is the body claimed on fn_004253c2_iterator.
		iterator operator++(int)
		{
			iterator tmp = *this;
			((fn_004253c2_iterator*)this)->fn_004253c2();
			return tmp;
		}
		node* fNode;
	};
	iterator fn_00424f27(iterator first, iterator last);
	void fn_00424e71();

	char fPad[4];
	node* fHead;
	node* fNil;
	bool fMulti;
	unsigned int fSize;
};

#endif // fn_00424e71_map_h
