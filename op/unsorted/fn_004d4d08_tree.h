//	fn_004d4d08_tree.h: the tree 0x004d4cd0 frees.
// Evidence:  its own functions and tMainStage's member at +0x48c (original class unknown)

#ifndef fn_004d4d08_tree_h
#define fn_004d4d08_tree_h 1

// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_004d4d08_tree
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
	void fn_004d4cd0();
	iterator fn_004d4d08( iterator first, iterator last );
	iterator fn_0060ac82( iterator it );
	void fn_004d4d7c( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

#endif // fn_004d4d08_tree_h
