//	fn_0067eba0_tree.h: the tree of unsorted/fn_00678ea0_tree.h with its destructor as STARFLEETOP
//	0x0067eba0 expands it.

#ifndef fn_0067eba0_tree_h
#define fn_0067eba0_tree_h 1

#include "unsorted/fn_00678ea0_tree.h"
#include "unsorted/fn_00678aa0_Tree.h"
#include "unsorted/fn_006dc5c0_tree.h"

class tState;

// The map whose iterator's operator++( int ) the symbol table names at 0x0067ecc0.
typedef std::map< tString, tState * >::_Imp fn_0067ecc0_tree;
// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_0067ecc0_tree::iterator fn_0067ecc0_tree::iterator::operator++( int );

// MATCH-ONLY: the library's inline destructor and range erase, with the calls the original makes
// out of line under the names their addresses have.
struct fn_0067eba0_tree : public fn_00678ea0_tree
{
	fn_0067eba0_tree( const std::less< tString >& less = std::less< tString >(),
		const std::allocator< int >& al = std::allocator< int >() )
		: fn_00678ea0_tree( less, false, al ) {}
	~fn_0067eba0_tree()
	{
		eraseRange( begin(), end() );
		_Freenode( m_head );
		m_head = 0, m_size = 0;
		_Freenode( m_nil );
		m_nil = 0;
	}
	void _Freenode( node* n ) { operator delete( n ); }
	fn_006dc5c0_tree::iterator eraseRange( iterator first, iterator last )
	{
		if( m_size == 0 || first != begin() || last != end() )
		{
			while( first != last )
				( (fn_00684120_tree*)this )->erase( (const fn_00684120_tree::iterator&)( *(fn_0067ecc0_tree::iterator*)&first )++ );
			return *(fn_006dc5c0_tree::iterator*)&first;
		}
		else
		{
			( (fn_00678aa0_Tree*)this )->fn_00678aa0( (fn_00678aa0_Node*)m_head->parent );
			m_head->parent = m_nil, m_size = 0;
			_Lmost() = m_head, _Rmost() = m_head;
			return ( (fn_006dc5c0_tree*)this )->begin();
		}
	}
};

#endif	// fn_0067eba0_tree_h
