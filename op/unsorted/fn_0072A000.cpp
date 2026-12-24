// Unit:      unsorted/fn_0072A000.cpp
// Functions: 0x0072a330 to 0x0072ae00, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0072a380 is not defined in a unit yet.
void fn_0072a380();

// FUNCTION: STARFLEETOP 0x0072a370
void fn_0072a370()
{
	atexit(fn_0072a380);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde0; its name is not known.
// FUNCTION: STARFLEETOP 0x0072a3b0
// FUNCTION: STARFLEETOP 0x0072a3a0
fn_0074d8ad_Object g_00c7fde0;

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

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x0072a3d0
void fn_0072a3d0_tree::fn_0072a3d0()
{
	eraseRange( iterator( m_head->left ), iterator( m_head ) );
	operator delete( m_head );
	m_head = 0;
	m_size = 0;
	operator delete( m_nil );
	m_nil = 0;
}

// FUNCTION: STARFLEETOP 0x0072aa40
fn_0072aa40_tree::iterator fn_0072aa40_tree::fn_0072aa40( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			fn_0072b0b0( first++ );
		return first;
	}
	else
	{
		fn_0072b510( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}
