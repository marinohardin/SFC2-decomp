//	fn_00671710_tree.h: the map tConnector holds at +0x4.
// Evidence:  its destructor, expanded in tConnector's (0x00671710); original class unknown

#ifndef fn_00671710_tree_h
#define fn_00671710_tree_h 1

#include <memory>

#include "unsorted/fn_004253c2_iterator.h"
#include "unsorted/fn_00425066_tree.h"
#include "unsorted/fn_004cb90a_tree.h"
#ifdef fn_00685000_cpp
#include "unsorted/fn_0067eaa0_map.h"
#endif

struct fn_004832eb_owner;

struct fn_0047f8af_empty
{
};

// HYPOTHESIS: a library tree (<xtree>) whose single-element erase is 0x004cb68b and whose _Erase is
// 0x004cb9f2, both written on fn_004cb90a_tree; 0x00482c00 files a value object in it by name.
class fn_00671710_tree
{
public:
	typedef fn_004cb90a_tree::node node;
	class iterator
	{
	public:
		iterator( node *n ) : _Ptr( n ) {}
		iterator &operator++() { ( (fn_004253c2_iterator *)this )->fn_004253c2(); return *this; }
		iterator operator++( int ) { iterator tmp = *this; ++*this; return tmp; }
		bool operator==( const iterator &other ) const { return _Ptr == other._Ptr; }
		bool operator!=( const iterator &other ) const { return !( *this == other ); }
		node *_Ptr;
	};

	// HYPOTHESIS: as tConnector's constructor (0x0047f8af) builds it: two empty objects (the
	// allocator and the comparison), the flag, then 0x0042509e makes the nodes.
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which calls 0x0067eaa0 for the same work
	fn_00671710_tree( const std::less< tString > &aLess = std::less< tString >(),
		const std::allocator< int > &aAlloc = std::allocator< int >() )
	{
		( (fn_0067eaa0_map *)this )->fn_0067eaa0( aLess, aAlloc );
	}
#else
	fn_00671710_tree( const fn_0047f8af_empty &aLess = fn_0047f8af_empty(),
		const fn_0047f8af_empty &aAlloc = fn_0047f8af_empty() )
	{
		( (char *)this )[0] = *(const char *)&aAlloc;
		( (char *)this )[1] = *(const char *)&aLess;
		mMulti = false;
		( (fn_00425066_tree *)this )->fn_0042509e();
	}
#endif
	~fn_00671710_tree();

	// MATCH-ONLY: 0x00482c00 reaches the map's operator[] (0x004832eb) through this view of it.
	operator fn_004832eb_owner *() { return (fn_004832eb_owner *)this; }

	// MATCH-ONLY: the library's accessors and range erase, which the original expanded.
	node *&_Root() { return mHead->parent; }
	node *&_Lmost() { return mHead->left; }
	node *&_Rmost() { return mHead->right; }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( mHead ); }
	unsigned int size() const { return mSize; }
	void _Freenode( node *n ) { mAllocator.deallocate( n, 1 ); }
	iterator erase( iterator first, iterator last )
	{
		if( size() == 0 || first != begin() || last != end() )
		{
			while( first != last )
				( (fn_004cb90a_tree *)this )->fn_004cb68b( *(fn_004cb90a_tree::iterator *)&( first++ ) );
			return first;
		}
		else
		{
			( (fn_004cb90a_tree *)this )->fn_004cb9f2( _Root() );
			_Root() = mNil;
			mSize = 0;
			_Lmost() = mHead;
			_Rmost() = mHead;
			return begin();
		}
	}

	std::allocator<node> mAllocator;
	node *mHead;
	node *mNil;
	bool mMulti;
	unsigned int mSize;
};

#ifndef fn_00685000_cpp	// MATCH-ONLY: that unit makes no copy of it
inline fn_00671710_tree::~fn_00671710_tree()
{
	erase( begin(), end() );
	_Freenode( mHead );
	mHead = 0;
	mSize = 0;
	_Freenode( mNil );
	mNil = 0;
}
#endif

#endif	// fn_00671710_tree_h
