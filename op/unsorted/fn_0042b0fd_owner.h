#ifndef FN_0042B0FD_OWNER_H
#define FN_0042B0FD_OWNER_H

#include "Common/Database/DatabaseID.h"
#include <xmemory>

// HYPOTHESIS: a container of tIDs laid out like this compiler's std::vector (allocator, first,
// last, end of storage); 0x0042add2 appends one tID. The names are placeholders.
#if defined( FN_0042B0FD_OWNER_VECTOR_DESTRUCTOR )
#include <vector>
// Defined in unsorted/fn_0053D691.cpp (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();
#endif

class fn_0042b0fd_owner
{
public:
#if defined( FN_0042B0FD_OWNER_VECTOR_DESTRUCTOR )
	// MATCH-ONLY: the vector's own destructor under its claimed name, for the unit that emits the
	// implicit destructor (0x0053ebd1) of a class with a member of this type.
	~fn_0042b0fd_owner()
	{
		typedef std::vector< nDatabase::tID > tVector;
		( (tVector*)this )->tVector::~tVector();
	}
#endif
	// MATCH-ONLY: sets nothing; tPreparedMissions' copy constructor (0x0054f971) calls the vector's
	// copy constructor on the member itself.
	fn_0042b0fd_owner()
	{
	}
	// MATCH-ONLY: the library's constructor from an allocator, inlined by the original (0x0053eb2a).
	fn_0042b0fd_owner( const std::allocator< nDatabase::tID >& a ) :
		m_00( a ), m_04( 0 ), m_08( 0 ), m_0c( 0 )
	{
	}
	nDatabase::tID *fn_0042b0fd(nDatabase::tID *a, nDatabase::tID *b );
	void fn_0042add2( const nDatabase::tID &id );
	void fn_0053f46d( const nDatabase::tID *first, const nDatabase::tID *last );
	void fn_0053f5d9( nDatabase::tID *pos, const nDatabase::tID *first, const nDatabase::tID *last );
	nDatabase::tID *fn_00544725( nDatabase::tID *pos );
	// HYPOTHESIS: the library's clear(), inlined: an erase of the whole range (0x00541499).
	nDatabase::tID *begin()
	{
		return m_04;
	}
	nDatabase::tID *end()
	{
		return m_08;
	}
	void clear()
	{
		fn_0042b0fd( begin(), end() );
	}
	// MATCH-ONLY: the original read the size through an inlined accessor.
	unsigned int size() const
	{
		return ( m_04 == 0 ? 0 : m_08 - m_04 );
	}
	// MATCH-ONLY: the library's element destroy and uninitialized copy, inlined by the original.
	void _Destroy( nDatabase::tID *first, nDatabase::tID *last )
	{
		for( ; first != last; ++first )
			m_00.destroy( first );
	}
	nDatabase::tID *_Ucopy( const nDatabase::tID *first, const nDatabase::tID *last, nDatabase::tID *dst )
	{
		for( ; first != last; ++dst, ++first )
			m_00.construct( dst, *first );
		return dst;
	}

	std::allocator< nDatabase::tID > m_00;
	nDatabase::tID *m_04;
	nDatabase::tID *m_08;
	nDatabase::tID *m_0c;
};

#endif
