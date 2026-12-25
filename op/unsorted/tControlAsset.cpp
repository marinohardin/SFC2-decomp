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
#include "unsorted/fn_0067c580_Record.h"



























































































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

// The library's copy( first, last, dest ) for the 0x30-byte entries.
void fn_0067c390( const c_00678500_members::entry* first, const c_00678500_members::entry* last, c_00678500_members::entry* dest );

// MATCH-ONLY: the same copy, for 0x00678f50, which expands it once and calls it once.
inline c_00678500_members::entry* fn_0067c390_inline( const c_00678500_members::entry* first, const c_00678500_members::entry* last, c_00678500_members::entry* dest )
{
	for( ; first != last; ++dest, ++first )
		( (fn_0067c580_Record*)dest )->fn_0067c580( *(const fn_0067c580_Record*)first );
	return dest;
}

// MATCH-ONLY: levels of inline calls for 0x00678f50, which put the entry's deleting destructor
// (0x006848e0, folded with the pair of the request queue map) past VC6's inline depth, so that it
// is called as in the original and not expanded.
inline void fn_006848e0_destroy1( fn_00684120_tree::value_type* p ) { std::allocator< fn_00684120_tree::value_type >().destroy( p ); }
inline void fn_006848e0_destroy2( fn_00684120_tree::value_type* p ) { fn_006848e0_destroy1( p ); }
inline void fn_006848e0_destroy3( fn_00684120_tree::value_type* p ) { fn_006848e0_destroy2( p ); }
inline void fn_006848e0_destroy4( fn_00684120_tree::value_type* p ) { fn_006848e0_destroy3( p ); }

// The library vector's operator=. MATCH-ONLY: size(), copy and _Destroy are written out where the
// original expands them and called by their addresses where it does not.
inline c_00678500_members::vector& c_00678500_members::vector::operator=( const vector& x )
{
	if( this == &x )
		;
	else if( x.size() <= size() )
	{
		entry* s = fn_0067c390_inline( x.begin(), x.end(), m_first );
		for( entry* last = m_last; s != last; ++s )
			fn_006848e0_destroy4( (fn_00684120_tree::value_type*)s );
		m_last = m_first + x.size();
	}
	else if( x.size() <= (unsigned int)( (fn_00679140_vector*)this )->fn_00679140() )
	{
		const entry* s = x.begin() + ( (fn_00679140_vector*)this )->fn_00679170();
		fn_0067c390( x.begin(), s, m_first );
		( (fn_006791d0_vector*)this )->fn_006791d0( (fn_006791d0_vector::entry*)s, (fn_006791d0_vector::entry*)x.end(), (fn_006791d0_vector::entry*)m_last );
		m_last = m_first + ( (fn_00679140_vector*)&x )->fn_00679170();
	}
	else
	{
		( (fn_006791a0_vector*)this )->fn_006791a0( (fn_006791a0_vector::entry*)m_first, (fn_006791a0_vector::entry*)m_last );
		deallocate( m_first, m_end - m_first );
		int n = ( (fn_00679140_vector*)&x )->fn_00679170();
		if( n < 0 )
			n = 0;
		m_first = (entry*)operator new( n * sizeof( entry ) );
		m_last = (entry*)( (fn_006791d0_vector*)this )->fn_006791d0( (fn_006791d0_vector::entry*)x.begin(), (fn_006791d0_vector::entry*)x.end(), (fn_006791d0_vector::entry*)m_first );
		m_end = m_last;
	}
	return *this;
}

// The library tree's operator=.
inline c_00678500_members::tree& c_00678500_members::tree::operator=( const tree& x )
{
	if( this != &x )
	{
		erase( begin(), end() );
		m_less = x.m_less;
		fn_00679210( x );
	}
	return *this;
}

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

// FUNCTION: STARFLEETOP 0x006791a0
void fn_006791a0_vector::fn_006791a0( entry* first, entry* last )
{
	for( ; first != last; ++first )
		first->m_pair.~pair();
}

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
