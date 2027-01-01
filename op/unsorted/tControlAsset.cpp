// Unit:      unsorted/tControlAsset.cpp
// Functions: 0x00678ce0 to 0x006793b0, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// tControlAsset's destructor is inline in unsorted/c_00678500_members.h, which the derived
// assets' units expand.
#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the trees' single-element erases are called, never emitted here
#define TCONTROLASSET_VFUNCTION4
#include "unsorted/tAsset.h"
#include <map>
#define c_00678500_calls 1	// MATCH-ONLY: see unsorted/c_00678500_inline.h
#include "unsorted/c_00678500_members.h"
#include "unsorted/fn_0067c580_Record.h"














































































































#include "unsorted/c_00678500_assign.h"












































































































// FUNCTION: STARFLEETOP 0x00678f50
void tControlAsset::vfunction3( const c_00678500& x )
{
	(c_00678500_members&)field_60 = (const c_00678500_members&)x;
}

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

// 0x006791a0 and 0x00678ea0, inline; after 0x00678f50, which calls both.
#include "unsorted/c_00678500_inline.h"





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
		std::_Construct( (fn_0067c4d0_value*)&n->value, (const fn_0067c4d0_value&)root->value );
		n->left = m_nil;
		n->right = m_nil;
		if( newroot == m_nil )
			newroot = n;
		n->left = fn_00679310( root->left, n );
		n->right = fn_00679310( root->right, n );
	}
	return newroot;
}

// FUNCTION: STARFLEETOP 0x006793a0
c_00678500 *tControlAsset::vfunction4()
{
	return &field_60;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x00678ce0, claimed on the inline definition in
// tAsset.h.
void fn_00678ce0_emit( tControlAsset* p )
{
	p->tControlAsset::tControlAsset();
}

// MATCH-ONLY: never called; it makes VC6 emit 0x00678db0 and its deleting destructor, claimed on
// the inline definition in the header.
void fn_00678db0_emit( tControlAsset* p )
{
	p->tControlAsset::~tControlAsset();
}
