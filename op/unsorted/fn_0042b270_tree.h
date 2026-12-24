//	fn_0042b270_tree.h: the tree unsorted/fn_0042B000.cpp destroys at 0x0042b077.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0042b270_tree_h
#define fn_0042b270_tree_h 1

#include <map>
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the range erase of a tree whose iterator increment is that of a std::map from a pair
// of ints to tHexPoint; the class of the tree itself is not known.
struct fn_0042b270_tree
{
	typedef std::map<std::pair<int, int>, tHexPoint>::iterator iterator;
	struct node
	{
		node* left;
		node* parent;
		node* right;
	};
	void fn_0042b077();
	// MATCH-ONLY: the original builds the two iterators by value, as inline calls do.
	iterator begin() { return *(iterator*) &mHead->left; }
	iterator end() { node* p = mHead; return *(iterator*) &p; }
	iterator fn_0042b270( iterator first, iterator last );
	void fn_0042c0d4( node* n );
	iterator fn_0042bde8( iterator it );
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

#endif	// fn_0042b270_tree_h
