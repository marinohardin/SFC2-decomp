// Unit:      unsorted/tControlAsset.cpp
// Functions: 0x00678ce0 to 0x006793b0, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// tControlAsset's destructor is inline in unsorted/c_00678500_members.h, which the derived
// assets' units expand.
#include "unsorted/tAsset.h"
#include <map>

#include "unsorted/fn_00678ea0_tree.h"
#include "unsorted/c_00678500_members.h"



























































































// FUNCTION: STARFLEETOP 0x00678ea0
fn_00678ea0_tree::iterator fn_00678ea0_tree::erase( iterator first, iterator last )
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

// HYPOTHESIS: the library vector's capacity() for 0x30-byte entries (first at +4, end of
// storage at +0xc), in the library's ternary form; the owning class is not known.
struct fn_00679140_vector
{
	struct entry
	{
		char	m_pad[0x30];
	};

	int fn_00679140();
	int fn_00679170();


	char	m_pad[4];
	entry*	m_first;
	entry*	m_last;
	entry*	m_end;
};

// FUNCTION: STARFLEETOP 0x00679140
int fn_00679140_vector::fn_00679140()
{
	return (m_first == 0 ? 0 : m_end - m_first);
}

// HYPOTHESIS: the same library vector's size() (last - first) in the same ternary form.
// FUNCTION: STARFLEETOP 0x00679170
int fn_00679140_vector::fn_00679170()
{
	return (m_first == 0 ? 0 : m_last - m_first);
}

// HYPOTHESIS: the library vector's _Destroy(first, last) for the 0x30-byte entries (a tString
// first); a member function, since the original returns with ret 8 and the owner is not known.
struct fn_006791a0_vector
{
	struct entry
	{
		std::pair< const tString, int >	m_pair;
		char	m_pad[4];
	};

	void fn_006791a0( entry* first, entry* last );
};

// FUNCTION: STARFLEETOP 0x006791a0
void fn_006791a0_vector::fn_006791a0( entry* first, entry* last )
{
	for( ; first != last; ++first )
		first->m_pair.~pair();
}

// HYPOTHESIS: the library vector's _Ucopy(first, last, dest) for the 0x30-byte entries; the
// per-entry copy-construct is the function at 0x0067c460.
struct fn_006791d0_vector
{
	struct entry
	{
		char	m_pad[0x30];
	};

	entry* fn_006791d0( entry* first, entry* last, entry* dest );
};

void fn_0067c460( fn_006791d0_vector::entry* dest, fn_006791d0_vector::entry* src );

// FUNCTION: STARFLEETOP 0x006791d0
fn_006791d0_vector::entry* fn_006791d0_vector::fn_006791d0( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_0067c460( dest, first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00679210
void fn_00678ea0_tree::fn_00679210( const fn_00678ea0_tree& x )
{
	m_head->parent = fn_00679310( x.m_head->parent, m_head );
	m_size = x.m_size;
	if( m_head->parent != m_nil )
	{
		m_head->left = _Min( m_head->parent );
		m_head->right = _Max( m_head->parent );
	}
	else
	{
		m_head->left = m_head;
		m_head->right = m_head;
	}
}

// FUNCTION: STARFLEETOP 0x00679310
inline fn_00678ea0_tree::node* fn_00678ea0_tree::fn_00679310( node* root, node* where )
{
	node* newroot = m_nil;
	if( !root->isnil )
	{
		node* n = _Buynode( where, root->color );
		std::_Construct( &n->value, root->value );
		n->left = m_nil;
		n->right = m_nil;
		if( newroot == m_nil )
			newroot = n;
		n->left = fn_00679310( root->left, n );
		n->right = fn_00679310( root->right, n );
	}
	return newroot;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x00678db0 and its deleting destructor, claimed on
// the inline definition in the header.
void fn_00678db0_emit( tControlAsset* p )
{
	p->tControlAsset::~tControlAsset();
}
