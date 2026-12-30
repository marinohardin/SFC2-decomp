//	c_00678500_members.h: the members of c_00678500, and the inline ~tControlAsset that the
//	derived assets' destructors expand.

#ifndef c_00678500_members_h
#define c_00678500_members_h 1

#include "unsorted/tAsset.h"
#ifdef c_00678500_shared_entry
// MATCH-ONLY: the pair of the request queue map with the vector entry's members, for the two units whose
// 0x00679cf0 and 0x0067a030 call its deleting destructor (0x006848e0, folded with the entry's). As the
// entry itself it leaves their copies of the base destructors as the other units compile them.
#include <utility>
#include "Tiger/tstring.h"
class twQueueName;
class twIORequestQueue;
namespace std
{
template<> struct pair< const twQueueName, twIORequestQueue* >
{
	tString	first;
	twIORequestQueue*	second;
	int	m_pad;
};
}
#endif
#include "unsorted/fn_00678ea0_tree.h"
#ifdef c_00678500_calls	// MATCH-ONLY: the units that see the inline members (c_00678500_inline.h)
#include "unsorted/fn_006791a0_vector.h"
#include "unsorted/fn_00679a30_tree.h"
#endif
#ifdef c_00678500_shared_calls	// MATCH-ONLY: ~tVisGroupAsset calls the folded begin() and the entry's deleting destructor
#include "unsorted/fn_006dc5c0_tree.h"
#endif

// MATCH-ONLY: tAsset.h declares c_00678500 as bytes, because declaring its members there lowers
// the factory fn_00676a30. The destructors 0x0067a650, 0x0067a8e0 and 0x0067abe0 need them.
// HYPOTHESIS: a vector of 0x30-byte entries (a tString first), a map keyed by tString, an int
// and a tString; the names are not known.
struct c_00678500_members
{
#ifdef c_00678500_shared_entry
	typedef std::pair< const twQueueName, twIORequestQueue* > entry;
#else
	struct entry
	{
		tString	m_string;
		char	m_pad[8];
	};
#endif

	// MATCH-ONLY: the library vector's destructor, written out: with std::vector the entry's
	// destructor is past VC6's inline depth and is called instead of ~tString.
	struct vector
	{
#ifdef c_00678500_shared_calls
		// MATCH-ONLY: levels of inline calls, which put the entry's deleting destructor (0x006848e0,
		// folded with the pair of the request queue map) past VC6's inline depth, so that it is
		// called as in the original and not expanded.
		void destroy1( fn_00684120_tree::value_type* p ) { ( (std::allocator< fn_00684120_tree::value_type >&)m_allocator ).destroy( p ); }
		void destroy2( fn_00684120_tree::value_type* p ) { destroy1( p ); }
#endif
#ifdef c_00678500_calls
		// MATCH-ONLY: the limit lets VC6 expand 0x006791a0 in ~tControlAsset (level 4) and ~tButtonAsset
		// (level 5) and makes it call it in ~tPushBtnAsset and ~tValueBtnAsset (level 6).
#pragma inline_depth( 5 )
		void _Destroy( entry* first, entry* last )
		{
			( (fn_006791a0_vector*)this )->fn_006791a0( (fn_006791a0_vector::entry*)first, (fn_006791a0_vector::entry*)last );
		}
#pragma inline_depth()
#else
		void _Destroy( entry* first, entry* last )
		{
			for( ; first != last; ++first )
#ifdef c_00678500_shared_entry
				first->~pair();
#else
				first->~entry();
#endif
		}
#endif
		void deallocate( entry* p ) { operator delete( p ); }
		~vector()
		{
#ifdef c_00678500_shared_calls
			// MATCH-ONLY: _Destroy written out: ~tRadioGroupAsset, one inline level deeper than
			// ~tVisGroupAsset, would call it.
			// The last pointer is read first, as the call's arguments were.
			for( entry *last = m_last, *first = m_first; first != last; ++first )
				destroy2( (fn_00684120_tree::value_type*)first );
#else
			_Destroy( m_first, m_last );
#endif
			deallocate( m_first );
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}

		vector( const std::allocator< entry >& al = std::allocator< entry >() )
			: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 ) {}
		const entry* begin() const { return m_first; }
		const entry* end() const { return m_last; }
		unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
		// The library allocator's form, whose unused count 0x00678f50 needs for its registers.
		void deallocate( entry* p, unsigned int ) { operator delete( p ); }
		vector& operator=( const vector& x );	// expanded by 0x00678f50; defined in tControlAsset.cpp

		std::allocator< entry >	m_allocator;
		entry*	m_first;
		entry*	m_last;
		entry*	m_end;
	};

	// The library's inline tree destructor and _Freenode, for the tree with a nil node of its own.
	struct tree : public fn_00678ea0_tree
	{
		void _Freenode( node* n ) { operator delete( n ); }
#ifdef c_00678500_shared_calls
		// MATCH-ONLY: one level of inline calls more (the library's ~_Tree under ~map), without
		// which VC6 expands the shared begin() (0x006dc5c0).
		void destroy()
		{
			erase( (const iterator&)( (fn_006dc5c0_tree*)this )->begin(), iterator( m_head ) );
			_Freenode( m_head );
			m_head = 0;
			m_size = 0;
			_Freenode( m_nil );
			m_nil = 0;
		}
#endif
#ifdef c_00678500_calls
		// MATCH-ONLY: as in vector::_Destroy, for 0x00679a30.
#pragma inline_depth( 5 )
		void destroy() { ( (fn_00679a30_tree*)this )->fn_00679a30(); }
#pragma inline_depth()
#endif
		~tree()
		{
#ifdef c_00678500_calls
			destroy();
#elif defined( c_00678500_shared_calls )
			destroy();
#else
			erase( iterator( m_head->left ), iterator( m_head ) );
			_Freenode( m_head );
			m_head = 0;
			m_size = 0;
			_Freenode( m_nil );
			m_nil = 0;
#endif
		}
		tree( const std::less< tString >& less = std::less< tString >(),
			const std::allocator< int >& al = std::allocator< int >() )
			: fn_00678ea0_tree( less, false, al ) {}
		tree& operator=( const tree& x );	// as vector's
	};

	c_00678500_members() { field_24 = 0; }

	vector	field_00;
	tree	field_10;
	int	field_24;
	tString	field_28;
};
typedef char c_00678500_members_size_check[ sizeof( c_00678500_members ) == sizeof( c_00678500 ) ? 1 : -1 ];

// MATCH-ONLY: inline, as the original expands it into 0x00678ce0 and 0x006793d0.
inline c_00678500::c_00678500()
{
	( (c_00678500_members*)this )->c_00678500_members::c_00678500_members();
}

// MATCH-ONLY: inline, as the original expands it into the derived destructors.
// FUNCTION: STARFLEETOP 0x006793b0
// FUNCTION: STARFLEETOP 0x00678db0
inline tControlAsset::~tControlAsset()
{
#ifdef c_00678500_calls
	// MATCH-ONLY: the qualified name saves an inline level, the deleting destructor's.
	( (c_00678500_members*)&field_60 )->c_00678500_members::~c_00678500_members();
#else
	( (c_00678500_members*)&field_60 )->~c_00678500_members();
#endif
}

#endif	// c_00678500_members_h
