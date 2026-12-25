// Unit:      unsorted/fn_0067ACF0.cpp
// Functions: 0x0067acf0 to 0x0067aef0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The constructor is inline in unsorted/tVisGroupAsset.h, the destructor in
// unsorted/tVisGroupAsset_dtor.h.
#include "unsorted/tVisGroupAsset_dtor.h"
#include "Tiger/tStream.h"
#include "unsorted/tGroupCell.h"
#include "unsorted/fn_0067b0b0_owner.h"
#include "unsorted/fn_0067c740_vector.h"
#include "unsorted/fn_0067caf0_Object.h"

class tCoopThread;
void fn_00676a00( unsigned short* p );

// MATCH-ONLY: whole-class specializations that only declare, so that VC6 calls the folded copies
// the original shares instead of expanding the library's: size() (0x0067c710) and _Destroy
// (0x006dfe40).
namespace std
{
template<> class vector< nDatabase::tStreamDatabaseStorage::tBlock >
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
typedef std::vector< nDatabase::tStreamDatabaseStorage::tBlock > fn_0067c710_vector;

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

// FUNCTION: STARFLEETOP 0x0067aef0
tStream& tVisGroupAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	unsigned short* p = (unsigned short*)&field_BC;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	s >> (fn_0067aef0_vector&)field_5C;
	field_6C.fn_0067f6e0( s );
	return s;
}

// MATCH-ONLY: never called; they make VC6 emit 0x0067acf0 and 0x0067add0, claimed on the inline
// definitions in the headers.
void fn_0067acf0_emit( tVisGroupAsset* p )
{
	p->tVisGroupAsset::tVisGroupAsset();
}

void fn_0067add0_emit( tVisGroupAsset* p )
{
	p->tVisGroupAsset::~tVisGroupAsset();
}
