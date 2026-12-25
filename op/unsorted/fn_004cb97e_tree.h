//	fn_004cb97e_tree.h: the tree tSFCAppConnector holds at +0x2c.
// Evidence:  its own functions (original class unknown)

#ifndef fn_004cb97e_tree_h
#define fn_004cb97e_tree_h 1

// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_004cb97e_tree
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
		void fn_0052e144();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		node* mPtr;
	};
	void fn_004cb653();
	iterator fn_004cb97e( iterator first, iterator last );
	iterator fn_0060ac82( iterator it );
	void fn_004cbb73( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

#endif	// fn_004cb97e_tree_h
