// Unit:      unsorted/fn_0042D5FF.cpp
// Functions: 0x0042d5ff to 0x0042dd36, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a tree in the layout of the library's (head at +4, its own nil node at +8, size at
// +0x10); the class is not known.
struct fn_0042d9ec_tree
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
		void fn_0052aad3();
		bool operator!=( const iterator& o ) const { return mPtr != o.mPtr; }
		node* mPtr;
	};
	iterator fn_0042d9ec( iterator first, iterator last );
	iterator fn_0055dd78( iterator it );
	void fn_0042db44( node* n );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

// FUNCTION: STARFLEETOP 0x0042d9ec
fn_0042d9ec_tree::iterator fn_0042d9ec_tree::fn_0042d9ec( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_0042db44( mHead->parent );
		mHead->parent = mNil;
		mSize = 0;
		mHead->left = mHead;
		mHead->right = mHead;
		first = iterator( mHead->left );
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first.fn_0052aad3();
			fn_0055dd78( it );
		}
	}
	return first;
}

#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0055fe12.
struct fn_0055fe12_elem
{
	fn_0055fe12_elem(const fn_0055fe12_elem&);
};

// FUNCTION: STARFLEETOP 0x0042dd36
void fn_0042dd36(fn_0055fe12_elem* _P, const fn_0055fe12_elem& _V)
{
	new ((void*)_P) fn_0055fe12_elem(_V);
}
