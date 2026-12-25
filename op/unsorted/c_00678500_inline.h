//	c_00678500_inline.h: the library members that the control assets' destructors expand or call:
//	the vector's _Destroy (0x006791a0), the tree's range erase (0x00678ea0) and its destructor
//	(0x00679a30). A unit that includes it defines c_00678500_calls first.

#ifndef c_00678500_inline_h
#define c_00678500_inline_h 1

#include "unsorted/c_00678500_members.h"
#include "unsorted/fn_00678aa0_Tree.h"

// MATCH-ONLY: first in this header, so that the pair's destructors are compiled without the limit set
// below. The copy out of line calls the destructor; the destructors compiled after it expand it.
// FUNCTION: STARFLEETOP 0x006791a0
inline void fn_006791a0_vector::fn_006791a0( entry* first, entry* last )
{
	for( ; first != last; ++first )
		first->m_pair.~pair();
}

// MATCH-ONLY: the limit lets VC6 expand the value's deleting destructor in 0x00678aa0 and 0x00678ea0
// (level 3) and makes it call it in 0x00679a30 (level 4), as in the original.
#pragma inline_depth( 3 )
inline void fn_00678ea0_tree::fn_destroy( value_type* p )
{
	( (fn_00684120_tree::value_type*)p )->~pair();	// by the library map's name
}
#pragma inline_depth()

inline void fn_00678ea0_tree::fn_00678aa0( node* root )
{
	for( node* y = root; y != m_nil; root = y )
	{
		( (fn_00678aa0_Tree*)this )->fn_00678aa0( (fn_00678aa0_Node*)y->right );	// by the name 0x00678aa0 is claimed under
		y = y->left;
		fn_destroy( &root->value );
		operator delete( root );
	}
}

// FUNCTION: STARFLEETOP 0x00678ea0
inline fn_00678ea0_tree::iterator fn_00678ea0_tree::erase( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			erase( first++ );
		return first;
	}
	else
	{
		fn_00678aa0( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}

// MATCH-ONLY: the limit lets VC6 expand the range erase in the copy out of line of 0x00679a30 and
// makes it call it in ~tControlAsset (level 6) and ~tButtonAsset.
#pragma inline_depth( 5 )
inline void fn_00679a30_tree::fn_eraseAll( iterator first, iterator last )
{
	erase( first, last );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00679a30
inline void fn_00679a30_tree::fn_00679a30()
{
	fn_eraseAll( iterator( m_head->left ), iterator( m_head ) );
	node* head = m_head;
	operator delete( head );
	m_head = 0;
	m_size = 0;
	node* last = m_nil;
	operator delete( last );
	m_nil = 0;
}

#endif	// c_00678500_inline_h
