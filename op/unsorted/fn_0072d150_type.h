//	fn_0072d150_type.h: the tree whose deleting destructor is 0x0072d150.
// Evidence:  its own code and its call in 0x00727d20

#pragma once

#include <memory>

#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_0072bba0_Tree.h"

// HYPOTHESIS: the library's red-black tree with a nil node per tree, as fn_0072a3d0_tree in
// fn_0072A000.cpp; its key and value types are not known. fn_0072d270 is its destructor and
// fn_0072d150 the deleting one.
struct fn_0072d150_type : public fn_0072bba0_Tree
{
	class iterator : public fn_00725570_owner
	{
	public:
		iterator( fn_0072bba0_Node *n ) { _Ptr = (fn_00725570_node *)n; }
		iterator &operator++() { fn_00725570(); return *this; }
		iterator operator++( int ) { iterator tmp = *this; ++*this; return tmp; }
		bool operator==( const iterator &other ) const { return _Ptr == other._Ptr; }
		bool operator!=( const iterator &other ) const { return !( *this == other ); }
	};

	iterator fn_0072b7c0( iterator where );

	// MATCH-ONLY: the library's accessors, _Erase, range erase and ~_Tree, which the original
	// expanded in 0x0072d270. The range erase ends in the begin() the original shares between its
	// trees (0x006dc5c0); without the library's nesting of inline calls (_Freenode's and the
	// iterator operators' among them) VC6 expands that one too.
	static fn_0072bba0_Node *&_Left( fn_0072bba0_Node *n ) { return n->left; }
	static fn_0072bba0_Node *&_Parent( fn_0072bba0_Node *n ) { return n->parent; }
	static fn_0072bba0_Node *&_Right( fn_0072bba0_Node *n ) { return n->right; }
	fn_0072bba0_Node *&_Root() { return _Parent( field_4 ); }
	fn_0072bba0_Node *&_Lmost() { return _Left( field_4 ); }
	fn_0072bba0_Node *&_Rmost() { return _Right( field_4 ); }
	iterator begin() { return iterator( _Lmost() ); }
	iterator end() { return iterator( field_4 ); }
	int size() const { return field_10; }
	// The library's allocator is the tree's first member.
	void _Freenode( fn_0072bba0_Node *n ) { ( (std::allocator<fn_0072bba0_Node> *)&field_0 )->deallocate( n, 1 ); }
	void eraseNodes( fn_0072bba0_Node *root );
	fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
	{
		if( size() == 0 || first != begin() || last != end() )
		{
			while( first != last )
				fn_0072b7c0( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = field_8;
			field_10 = 0;
			_Lmost() = field_4;
			_Rmost() = field_4;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	void destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( field_4 );
		field_4 = 0;
		field_10 = 0;
		_Freenode( field_8 );
		field_8 = 0;
	}

	void fn_0072d270();
	fn_0072d150_type *fn_0072d150( unsigned char flags );
};
