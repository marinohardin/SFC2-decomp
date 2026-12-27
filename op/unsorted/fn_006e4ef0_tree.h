//	fn_006e4ef0_tree.h: shared by fn_006E4000.cpp, fn_006E7E90.cpp and fn_006E8000.cpp.
// Evidence:  calls (original name and file unknown)

#pragma once

#include <string>
#include "unsorted/fn_006e8520_owner.h"
#include "unsorted/fn_006dc5c0_tree.h"

// HYPOTHESIS: a library tree of values that start with a std::string; its erase is 0x006e8090 and
// its _Erase 0x006e8490.
struct fn_006e4ef0_tree
{
	struct node
	{
		node *left;
		node *parent;
		node *right;
	};
	class iterator : public fn_006e8520_owner
	{
	public:
		iterator( node *n ) { _Ptr = (fn_006e8520_node *)n; }
		iterator &operator++() { fn_006e8520(); return *this; }
		iterator operator++( int ) { iterator tmp = *this; ++*this; return tmp; }
		bool operator==( const iterator &other ) const { return _Ptr == other._Ptr; }
		bool operator!=( const iterator &other ) const { return !( *this == other ); }
	};

	std::allocator<node> mAllocator;
	node *mHead;
	node *mNil;
	bool mMulti;
	int mSize;

	iterator fn_006e7e90( iterator first, iterator last );
	iterator fn_006e8090( iterator where );
	void fn_006e8490( node *root );
	fn_006e8520_node *fn_006e8500( fn_006e8520_node *parent, char color );

	// MATCH-ONLY: the library's accessors, _Erase, range erase and ~_Tree, as in 0x0072d270.
	static node *&_Left( node *n ) { return n->left; }
	static node *&_Parent( node *n ) { return n->parent; }
	static node *&_Right( node *n ) { return n->right; }
	node *&_Root() { return _Parent( mHead ); }
	node *&_Lmost() { return _Left( mHead ); }
	node *&_Rmost() { return _Right( mHead ); }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( mHead ); }
	int size() const { return mSize; }
	// MATCH-ONLY: the library's colour, nil flag, _Min, _Max and rotations, for its erase 0x006e8090.
	enum { _Red, _Black };
	static char &_Color( node *n ) { return ( (fn_006e8520_node *)n )->_Color; }
	static char &_Isnil( node *n ) { return ( (fn_006e8520_node *)n )->_Isnil; }
	static node *_Max( node *n )
	{
		while( !_Isnil( _Right( n ) ) )
			n = _Right( n );
		return n;
	}
	static node *_Min( node *n )
	{
		while( !_Isnil( _Left( n ) ) )
			n = _Left( n );
		return n;
	}
	void _Lrotate( node *x )
	{
		node *y = _Right( x );
		_Right( x ) = _Left( y );
		if( _Left( y ) != mNil )
			_Parent( _Left( y ) ) = x;
		_Parent( y ) = _Parent( x );
		if( x == _Root() )
			_Root() = y;
		else if( x == _Left( _Parent( x ) ) )
			_Left( _Parent( x ) ) = y;
		else
			_Right( _Parent( x ) ) = y;
		_Left( y ) = x;
		_Parent( x ) = y;
	}
	void _Rrotate( node *x )
	{
		node *y = _Left( x );
		_Left( x ) = _Right( y );
		if( _Right( y ) != mNil )
			_Parent( _Right( y ) ) = x;
		_Parent( y ) = _Parent( x );
		if( x == _Root() )
			_Root() = y;
		else if( x == _Right( _Parent( x ) ) )
			_Right( _Parent( x ) ) = y;
		else
			_Left( _Parent( x ) ) = y;
		_Right( y ) = x;
		_Parent( x ) = y;
	}
	void _Freenode( node *n ) { mAllocator.deallocate( n, 1 ); }
	void eraseNodes( node *root )
	{
		for( node *y = root; y != mNil; root = y )
		{
			fn_006e8490( _Right( y ) );
			y = _Left( y );
			std::_Destroy( (std::string *)( root + 1 ) );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's _Destval and its _Erase through it; 0x006e7e90 needs the extra step.
	void _Destval( std::string *value ) { std::_Destroy( value ); }
	void _Erase( node *root )
	{
		for( node *y = root; y != mNil; root = y )
		{
			fn_006e8490( _Right( y ) );
			y = _Left( y );
			_Destval( (std::string *)( root + 1 ) );
			_Freenode( root );
		}
	}
	fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
	{
		if( size() == 0 || first != begin() || last != end() )
		{
			while( first != last )
				fn_006e8090( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = mNil;
			mSize = 0;
			_Lmost() = mHead;
			_Rmost() = mHead;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	void destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( mHead );
		mHead = 0;
		mSize = 0;
		_Freenode( mNil );
		mNil = 0;
	}

	void fn_006e4ef0();
};
