// Unit:      unsorted/fn_004D4000.cpp
// Functions: 0x004d406d to 0x004d4d7c, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tUIStage.h"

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

// FUNCTION: STARFLEETOP 0x004d459c
void tUIStage::fn_004d459c( long arg1 )
{
	fn_004d45b4( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d45e6
void tUIStage::fn_004d45e6( long arg1 )
{
	fn_004d45fe( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d4630
void tUIStage::fn_004d4630( long arg1 )
{
	fn_004d4648( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d4cd0
void fn_004d4d08_tree::fn_004d4cd0()
{
	fn_004d4d08( iterator( mHead->left ), iterator( mHead ) );
	::operator delete( mHead );
	mHead = 0;
	mSize = 0;
	::operator delete( mNil );
	mNil = 0;
}

// FUNCTION: STARFLEETOP 0x004d4d08
fn_004d4d08_tree::iterator fn_004d4d08_tree::fn_004d4d08( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_004d4d7c( mHead->parent );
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
			first.fn_0052e144();
			fn_0060ac82( it );
		}
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x004d4d7c
void fn_004d4d08_tree::fn_004d4d7c( node* n )
{
	for ( node* p = n; p != mNil; n = p )
	{
		fn_004d4d7c( p->right );
		p = p->left;
		operator delete( n );
	}
}
