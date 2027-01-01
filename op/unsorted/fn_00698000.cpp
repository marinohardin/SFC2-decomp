// Unit:      unsorted/fn_00698000.cpp
// Functions: 0x00698480 to 0x00698a90, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#define TCONTROL_INLINE_DESTRUCTOR	// MATCH-ONLY: ~tTextEdit has it expanded
#include "unsorted/tTextEdit.h"
#include "unsorted/fn_006868b0.h"
#include <vector>

class tCoopThread;

// MATCH-ONLY: a whole-class specialization that only declares, so that VC6 calls the folded
// _Destroy (0x006dfe40) and emits none of its own; as unsorted/fn_0067aef0_vector.h does.
namespace std
{
template<> class vector< tCoopThread* >
{
protected:
	void _Destroy( tCoopThread** first, tCoopThread** last );
};
}

// MATCH-ONLY: for the protected _Destroy (0x006dfe40), under the element type the symbol table
// knows the folded copy by.
struct fn_006985f0_access : public std::vector< tCoopThread* >
{
	void destroy( void *first, void *last ) { _Destroy( (tCoopThread**)first, (tCoopThread**)last ); }
};

// HYPOTHESIS: constructs a rectangle at p from x, as the library's _Construct does.
void fn_00698a90( tRect *p, const tRect &x );

// HYPOTHESIS: the object 0x006985f0 works on is a vector of rectangles, though its callers hand it
// on as a tRect.
// MATCH-ONLY: the library vector's members, written out so that the calls the original makes out of
// line name their targets.
struct fn_006987e0_vector
{
	typedef tRect *iterator;

	fn_006987e0_vector( const std::allocator< tRect > &al = std::allocator< tRect >() )
		: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 ) {}
	~fn_006987e0_vector()
	{
		operator delete( m_first );
		m_first = 0, m_last = 0, m_end = 0;
	}
	iterator begin() { return m_first; }
	iterator end() { return m_last; }
	static iterator copy( iterator first, iterator last, iterator dest )
	{
		// HYPOTHESIS: 0x006868b0 is the rectangle's copy; the tree knows it as a constructor.
		for ( ; first != last; ++dest, ++first )
			( (fn_006868b0*)dest )->fn_006868b0::fn_006868b0( first );
		return dest;
	}
	iterator erase( iterator where )
	{
		copy( where + 1, end(), where );
		( (fn_006985f0_access*)this )->destroy( m_last - 1, m_last );
		--m_last;
		return where;
	}
	unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
	iterator ucopy( const tRect *first, const tRect *last, iterator dest )
	{
		for ( ; first != last; ++dest, ++first )
			fn_00698a90( dest, *first );
		return dest;
	}
	void destroy( iterator first, iterator last )
	{
		for ( ; first != last; ++first )
			m_allocator.destroy( first );
	}
	void ufill( iterator first, unsigned int n, const tRect &x )
	{
		for ( ; 0 < n; --n, ++first )
			fn_00698a90( first, x );
	}
	void fn_006987e0( iterator where, unsigned int n, const tRect &x );
	void push_back( const tRect &x ) { fn_006987e0( end(), 1, x ); }

	std::allocator< tRect > m_allocator;
	iterator m_first;
	iterator m_last;
	iterator m_end;
};

// FUNCTION: STARFLEETOP 0x00698480
tTextEdit::~tTextEdit()
{
}

// FUNCTION: STARFLEETOP 0x00698540
void *tTextEdit::vfunction23()
{
	return &field_1b0;
}

// FUNCTION: STARFLEETOP 0x00698550
void tTextEdit::vfunction24( const tString &s )
{
	fn_00697400( (int)&s );
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x00698560
void *tTextEdit::scalar_deleting_destructor( unsigned char flags )
{
	this->tTextEdit::~tTextEdit();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00698580 ??_EtTextEdit@@WOE@AEPAXI@Z

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006985b0_Type
{
	~g_006985b0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006985b0 _$E4
g_006985b0_Type g_006985b0;

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006985e0_Type
{
	~g_006985e0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006985e0 _$E9
g_006985e0_Type g_006985e0;

// Adds a rectangle to the list, unless one there encloses it; those it encloses go.
// FUNCTION: STARFLEETOP 0x006985f0
void tRect::fn_006985f0( const tRect *r )
{
	fn_006987e0_vector &list = *(fn_006987e0_vector*)this;
	bool add = true;
	tRect rect( *r );
	fn_006987e0_vector unused;

	fn_006987e0_vector::iterator it = list.begin();
	while ( it != list.end() )
	{
		tRect other = *it;
		if ( rect.mIntersects( &other ) )
		{
			if ( rect.mIsEnclosedBy( &other ) )
				goto done;
			if ( it->mIsEnclosedBy( &rect ) )
			{
				if ( add )
				{
					*it = rect;
					add = false;
					++it;
				}
				else
					it = list.erase( it );
				continue;
			}
		}
		++it;
	}
	if ( add )
		list.push_back( rect );
done:
	;
}

// The library vector's insert( iterator, size_type, const T & ).
// FUNCTION: STARFLEETOP 0x006987e0
void fn_006987e0_vector::fn_006987e0( iterator where, unsigned int n, const tRect &x )
{
	if ( (unsigned int)( m_end - m_last ) < n )
	{
		unsigned int count = size() + ( n < size() ? size() : n );
		iterator s = m_allocator.allocate( count, (void*)0 );
		iterator q = ucopy( m_first, where, s );
		ufill( q, n, x );
		ucopy( where, m_last, q + n );
		destroy( m_first, m_last );
		m_allocator.deallocate( m_first, m_end - m_first );
		m_end = s + count;
		m_last = s + size() + n;
		m_first = s;
	}
	else if ( (unsigned int)( m_last - where ) < n )
	{
		ucopy( where, m_last, where + n );
		ufill( m_last, n - ( m_last - where ), x );
		std::fill( where, m_last, x );
		m_last += n;
	}
	else if ( 0 < n )
	{
		ucopy( m_last - n, m_last, m_last );
		std::copy_backward( where, m_last - n, m_last );
		std::fill( where, where + n, x );
		m_last += n;
	}
}

// FUNCTION: STARFLEETOP 0x00698a90
void fn_00698a90( tRect *p, const tRect &x )
{
	new ( (void*)p ) tRect( x );
}
