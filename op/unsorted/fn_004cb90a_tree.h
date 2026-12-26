#pragma once

// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_004cb90a_tree
{
	struct node
	{
		node* left;
		node* parent;
		node* right;
	};
	struct iterator
	{
		iterator() {}
		iterator( node* p ) : mPtr( p ) {}
		void fn_004253c2();
		iterator operator++( int ) { iterator tmp = *this; fn_004253c2(); return tmp; }
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		node* mPtr;
	};
	iterator fn_004cb90a( iterator first, iterator last );
	// HYPOTHESIS: empties the tree; tSFCAppConnector's destructor (0x004cae98) calls it.
	void fn_004cb8f6();
	iterator fn_004cb68b( iterator it );
	void fn_00556fd0( node* x );
	void fn_00558526( node* x );
	void fn_004cb9f2( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};
