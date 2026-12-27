//	c_00678500_assign.h: the operator= of c_00678500's members, which 0x00678f50 and 0x0067b390
//	expand.

#ifndef c_00678500_assign_h
#define c_00678500_assign_h 1

#include "unsorted/c_00678500_members.h"
#include "unsorted/fn_0067c580_Record.h"
#include "unsorted/fn_006791a0_vector.h"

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
c_00678500_members::entry* fn_0067c390( const c_00678500_members::entry* first, const c_00678500_members::entry* last, c_00678500_members::entry* dest );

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

#endif	// c_00678500_assign_h
