// Unit:      unsorted/fn_0042B000.cpp
// Functions: 0x0042b004 to 0x0042bde8, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>

#include "unsorted/tHexPoint.h"
#include "unsorted/tObject_0042ade3.h"

// FUNCTION: STARFLEETOP 0x0042b15f
tObject_0042ade3::iterator tObject_0042ade3::fn_0042b15f( iterator first, iterator last )
{
	if ( m_10 != 0 && first.m_00 == *m_04 && last.m_00 == m_04 )
	{
		fn_0042ba7f( m_04[1] );
		m_04[1] = m_08;
		m_10 = 0;
		*m_04 = m_04;
		m_04[2] = m_04;
		first = iterator( *m_04 );
	}
	else
	{
		while ( first.m_00 != last.m_00 )
		{
			iterator it = first;
			first.fn_0042c66d();
			fn_0042b81f( it );
		}
	}
	return first;
}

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
	iterator fn_0042b270( iterator first, iterator last );
	void fn_0042c0d4( node* n );
	iterator fn_0042bde8( iterator it );

	char pad_00[4];
	node* mHead;
	node* mNil;
	bool mMulti;
	unsigned int mSize;
};

// FUNCTION: STARFLEETOP 0x0042b270
fn_0042b270_tree::iterator fn_0042b270_tree::fn_0042b270( iterator first, iterator last )
{
	if ( mSize != 0 && first._Mynode() == (void*) mHead->left && last._Mynode() == (void*) mHead )
	{
		fn_0042c0d4( mHead->parent );
		mHead->parent = mNil;
		mSize = 0;
		mHead->left = mHead;
		mHead->right = mHead;
		first = *(iterator*) &mHead->left;
	}
	else
	{
		while ( first != last )
		{
			iterator it = first;
			first._Inc();
			fn_0042bde8( it );
		}
	}
	return first;
}
