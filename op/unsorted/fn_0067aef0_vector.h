//	fn_0067aef0_vector.h: the reader of tVisGroupAsset's vector of cells, which 0x0067aef0 and
//	0x0067b5e0 expand.

#ifndef fn_0067aef0_vector_h
#define fn_0067aef0_vector_h 1

#include <vector>
#include "Tiger/tStream.h"
#include "unsorted/tGroupCell.h"
#include "unsorted/fn_0067b0b0_owner.h"
#include "unsorted/fn_0067c740_vector.h"
#include "unsorted/fn_0067caf0_Object.h"

class tCoopThread;
namespace CryptoPP { struct EC2NPoint; }
void fn_00676a00( unsigned short* p );

// MATCH-ONLY: whole-class specializations that only declare, so that VC6 calls the folded copies
// the original shares instead of expanding the library's: size() (0x0067c710, the encryption
// library's copy, whose point is 0x14 bytes as tGroupCell is) and _Destroy (0x006dfe40).
namespace std
{
template<> class vector< CryptoPP::EC2NPoint >
{
public:
	unsigned int size() const;
};
template<> class vector< tCoopThread* >
{
protected:
	void _Destroy( tCoopThread** first, tCoopThread** last );
};
}
typedef std::vector< CryptoPP::EC2NPoint > fn_0067c710_vector;

struct fn_006dfe40_vector : public std::vector< tCoopThread* >
{
	void destroy( void* first, void* last ) { _Destroy( (tCoopThread**)first, (tCoopThread**)last ); }
};

// HYPOTHESIS: field_5C's elements are tGroupCells: 0x0067aef0 builds one (vftable 0x007b7d0c) and
// inserts it.
// MATCH-ONLY: the library vector's members, written out so that the calls the original makes out of
// line name their targets.
struct fn_0067aef0_vector
{
	typedef tGroupCell* iterator;

	iterator begin() { return m_first; }
	iterator end() { return m_last; }
	unsigned int capacity() const { return m_first == 0 ? 0 : m_end - m_first; }
	unsigned int size() const { return ( (const fn_0067c710_vector*)this )->size(); }
	static iterator copy( iterator first, iterator last, iterator dest )
	{
		for( ; first != last; ++dest, ++first )
			( (fn_0067caf0_Object*)dest )->fn_0067caf0( *(const fn_0067caf0_Object*)first );
		return dest;
	}
	static void destroyRange( iterator first, iterator last )
	{
		for( ; first != last; ++first )
			;
	}
	iterator erase( iterator first, iterator last )
	{
		iterator s = copy( last, end(), first );
		destroyRange( s, end() );
		m_last = s;
		return first;
	}
	void clear() { erase( begin(), end() ); }
	static iterator allocate( int n )
	{
		if( n < 0 )
			n = 0;
		return (iterator)operator new( n * sizeof( tGroupCell ) );
	}
	void reserve( unsigned int n )
	{
		if( capacity() < n )
		{
			iterator s = allocate( n );
			( (fn_0067c740_vector*)this )->fn_0067c740( (fn_0067c740_vector::entry*)m_first,
				(fn_0067c740_vector::entry*)m_last, (fn_0067c740_vector::entry*)s );
			( (fn_006dfe40_vector*)this )->destroy( m_first, m_last );
			operator delete( m_first );
			m_end = s + n;
			m_last = s + size();
			m_first = s;
		}
	}
	void fn_0067c780( iterator where, unsigned int n, const tGroupCell& x );
	void push_back( const tGroupCell& x ) { fn_0067c780( end(), 1, x ); }

	char	m_allocator;
	iterator	m_first;
	iterator	m_last;
	iterator	m_end;
};

// MATCH-ONLY: tGroupCell::vfunction2 (0x0067b1e0) as the original expands it here; a derived class
// for the protected members.
struct fn_0067aef0_cell : public tGroupCell
{
	static void read( tGroupCell& cell, tStream& s )
	{
		fn_0067aef0_cell& c = (fn_0067aef0_cell&)cell;
		s.fn_slot2( &c.field_04, 4 );
		if ( s.fSwap )
			fn_00676a00( (unsigned short*)&c.field_04 );
		( (fn_0067b0b0_owner&)s ).fn_0067b0b0( c.field_08 ).fn_0067b0b0( c.field_0c ).fn_0067b0b0( c.field_10 );
	}
};

// HYPOTHESIS: the reader of a vector was an inline template of the stream's; the original has the
// vector's address before it reads the count.
inline tStream& operator>>( tStream& s, fn_0067aef0_vector& cells )
{
	int count;
	s.fn_slot2( &count, 4 );
	if ( s.fSwap )
		fn_00676a00( (unsigned short*)&count );
	cells.clear();
	cells.reserve( count );
	tGroupCell cell;
	for ( int i = 0; i < count; i++ )
	{
		fn_0067aef0_cell::read( cell, s );
		cells.push_back( cell );
	}
	return s;
}

#endif	// fn_0067aef0_vector_h
