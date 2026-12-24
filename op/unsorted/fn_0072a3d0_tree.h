//	fn_0072a3d0_tree.h: the tree whose destructor is 0x0072a3d0.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0072a3d0_tree_h
#define fn_0072a3d0_tree_h 1

#include "unsorted/fn_0072aa40_tree.h"

// MATCH-ONLY: the same tree with its _Erase (0x0072b510) only declared, since the destructor calls
// the out-of-line copy; the base's inline one would be expanded a second time.
struct fn_0072a3d0_tree : public fn_0072aa40_tree
{
	void fn_0072a3d0();
	void fn_0072b510( node* root );
	// MATCH-ONLY: the library's _Erase and range erase, which the original expanded here.
	void eraseNodes( node* root )
	{
		for( node* y = root; y != m_nil; root = y )
		{
			fn_0072b510( y->right );
			y = y->left;
			root->value.fn_0072d230( 0 );
			operator delete( root );
		}
	}
	void eraseRange( iterator first, iterator last )
	{
		if( m_size == 0 || first != iterator( m_head->left ) || last != iterator( m_head ) )
		{
			while( first != last )
				fn_0072b0b0( first++ );
		}
		else
		{
			eraseNodes( m_head->parent );
			m_head->parent = m_nil;
			m_size = 0;
			m_head->left = m_head;
			m_head->right = m_head;
		}
	}
};

#endif // fn_0072a3d0_tree_h
