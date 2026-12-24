// Unit:      unsorted/fn_004CB000.cpp
// Functions: 0x004cb0ab to 0x004cbba3, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00425066_tree.h"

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

// HYPOTHESIS: a map's operator[] for two 4-byte types, as 0x004d2b4c; the owner and the value's
// type are not known.
struct fn_004cb62a_pair
{
	unsigned long first;
	long second;
};

struct fn_004cb62a_node
{
	char pad_00[0xc];
	fn_004cb62a_pair value;
};

struct fn_004cb62a_iterator
{
	fn_004cb62a_node* mPtr;
};

struct fn_004cb62a_result
{
	fn_004cb62a_iterator first;
	bool second;
};

class fn_004cb62a_map
{
public:
	long& fn_004cb62a( const unsigned long& key );
	fn_004cb62a_result fn_004cba2a( const fn_004cb62a_pair& value );
};

// FUNCTION: STARFLEETOP 0x004cb62a
long& fn_004cb62a_map::fn_004cb62a( const unsigned long& key )
{
	fn_004cb62a_pair value;
	value.first = key;
	value.second = 0;
	fn_004cb62a_result r = fn_004cba2a( value );
	return r.first.mPtr->value.second;
}

// FUNCTION: STARFLEETOP 0x004cb653
void fn_004cb97e_tree::fn_004cb653()
{
	fn_004cb97e( iterator( mHead->left ), iterator( mHead ) );
	::operator delete( mHead );
	mHead = 0;
	mSize = 0;
	::operator delete( mNil );
	mNil = 0;
}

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

#include "unsorted/fn_0055dd78_erase.h"

// HYPOTHESIS: that tree's single-element erase, as 0x0055dd78.
// FUNCTION: STARFLEETOP 0x004cb68b
fn_004cb90a_tree::iterator fn_004cb90a_tree::fn_004cb68b( iterator it )
{
	FN_0055DD78_ERASE_BODY( node, it, mPtr, mHead, mNil, mSize, 0x38,
		( (fn_00425066_value*)( (char*)y + 0xc ) )->~fn_00425066_value() )
}

// FUNCTION: STARFLEETOP 0x004cb90a
fn_004cb90a_tree::iterator fn_004cb90a_tree::fn_004cb90a( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_004cb9f2( mHead->parent );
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
			first.fn_004253c2();
			fn_004cb68b( it );
		}
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x004cb97e
fn_004cb97e_tree::iterator fn_004cb97e_tree::fn_004cb97e( iterator first, iterator last )
{
	if ( mSize != 0 && first.mPtr == mHead->left && last.mPtr == mHead )
	{
		fn_004cbb73( mHead->parent );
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

// HYPOTHESIS: as 0x004d3951; the value at +0xc is destroyed by 0x004bd853, as fn_00425066_value is.
// FUNCTION: STARFLEETOP 0x004cb9f2
void fn_004cb90a_tree::fn_004cb9f2( node* n )
{
	node* next = n;
	if ( n != mNil )
	{
		do
		{
			fn_004cb9f2( next->right );
			next = next->left;
			( (fn_00425066_value*) ( n + 1 ) )->~fn_00425066_value();
			::operator delete( n );
			n = next;
		} while ( next != mNil );
	}
}

// FUNCTION: STARFLEETOP 0x004cbb73
void fn_004cb97e_tree::fn_004cbb73( node* n )
{
	for ( node* y = n; n != mNil; n = y )
	{
		fn_004cbb73( y->right );
		y = y->left;
		::operator delete( n );
	}
}
